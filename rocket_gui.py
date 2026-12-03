"""Live vector view of the rocket's BLE pitch and roll telemetry.

Run with: python rocket_gui.py
Requires bleak (pip install bleak); tkinter is included with most Python installs.
"""

import asyncio
import math
import queue
import re
import threading
import tkinter as tk
from tkinter import ttk

from bleak import BleakClient


# Keep these in sync with the ESP32 BLE device used by rocket_bluetooth.py.
ADDRESS = "68:EE:8F:73:66:F9"
CHARACTERISTIC_UUID = "beb5483e-36e1-4688-b7f5-ea07361b26a8"

PITCH_ROLL_RE = re.compile(
    rb"Pitch\s*:\s*(-?\d+(?:\.\d+)?)\s*[,; ]+Roll\s*:\s*(-?\d+(?:\.\d+)?)",
    re.IGNORECASE,
)


class RocketGui:
    def __init__(self, root):
        self.root = root
        self.root.title("ROCKET IMU - FLIGHT DISPLAY")
        self.root.geometry("900x650")
        self.root.minsize(680, 500)
        self.root.configure(bg="#000000")

        self.events = queue.Queue()
        self.pitch = 0.0
        self.roll = 0.0
        self.connected = False
        self.last_packet = "Waiting for telemetry…"
        self._make_widgets()
        self.root.protocol("WM_DELETE_WINDOW", self.close)
        self.root.after(30, self._drain_events)
        self.root.after(40, self._draw)
        threading.Thread(target=self._ble_thread, daemon=True).start()

    def _make_widgets(self):
        style = ttk.Style()
        style.theme_use("clam")
        style.configure(
            "Telemetry.TLabel", background="#080808", foreground="#ffffff",
            font=("Consolas", 12, "bold"), padding=(16, 12),
        )

        header = tk.Frame(self.root, bg="#000000")
        header.pack(fill="x", padx=24, pady=(20, 12))
        tk.Label(
            header, text="ROCKET IMU  //  FLIGHT DECK", bg="#000000", fg="#ffffff",
            font=("Consolas", 18, "bold"),
        ).pack(side="left")
        self.status = tk.Label(
            header, text="CONNECTING", bg="#111111", fg="#ffffff",
            font=("Consolas", 10, "bold"),
        )
        self.status.pack(side="right", pady=6)

        telemetry = tk.Frame(self.root, bg="#000000")
        telemetry.pack(fill="x", padx=24, pady=(0, 12))
        self.pitch_label = ttk.Label(telemetry, text="PITCH   0.0°", style="Telemetry.TLabel")
        self.pitch_label.pack(side="left", fill="x", expand=True, padx=(0, 6))
        self.roll_label = ttk.Label(telemetry, text="ROLL   0.0°", style="Telemetry.TLabel")
        self.roll_label.pack(side="left", fill="x", expand=True, padx=(6, 0))

        self.canvas = tk.Canvas(
            self.root, bg="#000000", highlightthickness=2,
            highlightbackground="#ffffff",
        )
        self.canvas.pack(fill="both", expand=True, padx=24, pady=(0, 10))
        self.packet_label = tk.Label(
            self.root, text=self.last_packet, anchor="w", bg="#000000",
            fg="#c8c8c8", font=("Consolas", 10),
        )
        self.packet_label.pack(fill="x", padx=26, pady=(0, 16))

    def _ble_thread(self):
        try:
            asyncio.run(self._listen())
        except Exception as exc:
            self.events.put(("status", f"DISCONNECTED • {exc}"))

    async def _listen(self):
        self.events.put(("status", "CONNECTING"))
        async with BleakClient(ADDRESS) as client:
            self.events.put(("status", "CONNECTED"))
            pending = bytearray()

            def receive_data(sender, data):
                # Notifications may contain a whole line or only part of one.
                pending.extend(data)
                while b"\n" in pending:
                    line, _, remainder = pending.partition(b"\n")
                    pending[:] = remainder
                    match = PITCH_ROLL_RE.search(line)
                    if match:
                        pitch = float(match.group(1))
                        roll = float(match.group(2))
                        self.events.put(("angles", pitch, roll, line.decode("utf-8", "replace").strip()))

                # Also accept a complete packet without a newline.
                match = PITCH_ROLL_RE.search(pending)
                if match:
                    pitch = float(match.group(1))
                    roll = float(match.group(2))
                    packet = pending.decode("utf-8", "replace").strip()
                    pending.clear()
                    self.events.put(("angles", pitch, roll, packet))

            await client.start_notify(CHARACTERISTIC_UUID, receive_data)
            while client.is_connected:
                await asyncio.sleep(0.25)
        self.events.put(("status", "DISCONNECTED"))

    def _drain_events(self):
        try:
            while True:
                event = self.events.get_nowait()
                if event[0] == "status":
                    message = event[1]
                    self.connected = message == "CONNECTED"
                    self.status.config(
                        text=f"● {message}",
                        fg="#ffffff" if self.connected else "#aaaaaa",
                        bg="#222222" if self.connected else "#111111",
                    )
                else:
                    _, self.pitch, self.roll, self.last_packet = event
                    self.pitch_label.config(text=f"PITCH   {self.pitch:+.1f}°")
                    self.roll_label.config(text=f"ROLL   {self.roll:+.1f}°")
                    self.packet_label.config(text=self.last_packet)
        except queue.Empty:
            pass
        self.root.after(30, self._drain_events)

    @staticmethod
    def _rotate(point, pitch, roll):
        x, y, z = point
        p = math.radians(pitch)
        r = math.radians(roll)
        # Roll around the rocket's long axis, then pitch the rocket in space.
        x, y = x * math.cos(r) - y * math.sin(r), x * math.sin(r) + y * math.cos(r)
        y, z = y * math.cos(p) - z * math.sin(p), y * math.sin(p) + z * math.cos(p)
        return x, y, z

    def _draw(self):
        canvas = self.canvas
        canvas.delete("all")
        width = max(canvas.winfo_width(), 1)
        height = max(canvas.winfo_height(), 1)
        cx, cy = width / 2, height / 2
        scale = min(width, height) * 0.39

        # Starfield, orbital rings and a HUD reticle establish a space-console view.
        for i in range(75):
            sx = (i * 137 + 41) % width
            sy = (i * 83 + 29) % height
            radius = 1 if i % 5 else 2
            star = "#777777" if i % 4 else "#ffffff"
            canvas.create_oval(sx, sy, sx + radius, sy + radius, fill=star, outline="")
        canvas.create_oval(cx - scale * 1.04, cy - scale * 0.68,
                           cx + scale * 1.04, cy + scale * 0.68,
                           outline="#444444", width=1)
        canvas.create_oval(cx - scale * 0.78, cy - scale * 0.51,
                           cx + scale * 0.78, cy + scale * 0.51,
                           outline="#333333", width=1)
        canvas.create_arc(cx - scale * 0.94, cy - scale * 0.62,
                          cx + scale * 0.94, cy + scale * 0.62,
                          start=205, extent=115, style="arc", outline="#888888",
                          width=1, dash=(3, 7))
        canvas.create_line(cx, 18, cx, height - 18, fill="#555555", dash=(2, 8))
        canvas.create_line(18, cy, width - 18, cy, fill="#555555", dash=(2, 8))
        canvas.create_oval(cx - 11, cy - 11, cx + 11, cy + 11, outline="#aaaaaa")
        canvas.create_text(20, 18, anchor="nw", text="LIVE VECTOR DISPLAY", fill="#ffffff",
                           font=("Consolas", 9, "bold"))
        canvas.create_text(width - 20, 18, anchor="ne", text="PITCH / ROLL", fill="#bbbbbb",
                           font=("Consolas", 9))

        # Faceted body, conical nose and swept fins form a small 3D mesh.
        ring_count = 8
        body_radius = 0.17
        ring = [
            (body_radius * math.cos(2 * math.pi * i / ring_count),
             body_radius * math.sin(2 * math.pi * i / ring_count), z)
            for z in (-0.48, 0.48) for i in range(ring_count)
        ]
        vertices = ring + [(0, 0, 0.86)]
        faces = []
        for i in range(ring_count):
            j = (i + 1) % ring_count
            # Alternating facet tones give the body a metallic, rounded look.
            side_tones = ("#555555", "#777777", "#999999", "#cccccc",
                          "#f0f0f0", "#bbbbbb", "#888888", "#666666")
            faces.append(((i, j, ring_count + j, ring_count + i), side_tones[i]))
            faces.append(((ring_count + i, ring_count + j, 2 * ring_count),
                          "#ffffff" if i in (2, 3, 4) else "#aaaaaa"))

        # Firmware uses opposite fins as pairs. Telemetry has pitch/roll only,
        # so these deflections are estimates rather than measured servo angles.
        pitch_fin = max(-45.0, min(45.0, self.pitch))
        roll_fin = max(-45.0, min(45.0, self.roll))
        fin_pairs = (
            (0, pitch_fin, "#ffffff", "#bbbbbb"),
            (180, -pitch_fin, "#ffffff", "#bbbbbb"),
            (90, roll_fin, "#999999", "#eeeeee"),
            (270, -roll_fin, "#999999", "#eeeeee"),
        )
        # Mount the canards around the body's midpoint, trailing toward the tail.
        fin_shape = ((0.12, 0.00), (0.12, -0.15), (0.39, -0.36), (0.35, -0.12))
        hinge_z = 0.00
        for azimuth, deflection, fin_color, edge_color in fin_pairs:
            a = math.radians(azimuth)
            d = math.radians(deflection)
            base = len(vertices)
            # A thin 3D panel rotates at its root hinge.
            for thickness in (-0.018, 0.018):
                for span, z in fin_shape:
                    chord = z - hinge_z
                    tangent = -chord * math.sin(d) + thickness
                    z_deflected = hinge_z + chord * math.cos(d)
                    x = span * math.cos(a) - tangent * math.sin(a)
                    y = span * math.sin(a) + tangent * math.cos(a)
                    vertices.append((x, y, z_deflected))
            faces.extend((
                ((base, base + 1, base + 2, base + 3), fin_color),
                ((base + 7, base + 6, base + 5, base + 4), edge_color),
                ((base, base + 4, base + 5, base + 1), edge_color),
                ((base + 1, base + 5, base + 6, base + 2), fin_color),
                ((base + 2, base + 6, base + 7, base + 3), edge_color),
            ))

        rotated = [self._rotate(v, self.pitch, self.roll) for v in vertices]
        # Oblique perspective: the near side is slightly larger than the far side.
        projected = []
        for x, y, z in rotated:
            perspective = 3.4 / (3.4 - y * 0.55)
            screen_x = cx + (x + y * 0.62) * scale * perspective
            screen_y = cy + (-z + y * 0.38) * scale * perspective
            projected.append((screen_x, screen_y, y))

        # Soft ground shadow anchors the model in space.
        canvas.create_oval(cx - scale * 0.28, cy + scale * 0.86,
                           cx + scale * 0.28, cy + scale * 0.94,
                           fill="#101010", outline="")
        faces.sort(key=lambda face: sum(projected[i][2] for i in face[0]))
        for indices, color in faces:
            coords = []
            for index in indices:
                coords.extend(projected[index][:2])
            canvas.create_polygon(coords, fill=color, outline="#ffffff", width=1.1, joinstyle="round")

        # Highlighted nose point marks the rocket's forward direction.
        nose_x, nose_y, _ = projected[2 * ring_count]
        canvas.create_oval(nose_x - 9, nose_y - 9, nose_x + 9, nose_y + 9,
                           outline="#aaaaaa", width=2)
        canvas.create_oval(nose_x - 4, nose_y - 4, nose_x + 4, nose_y + 4,
                           fill="#ffffff", outline="#000000", width=1)
        canvas.create_rectangle(14, height - 50, 246, height - 14,
                                fill="#080808", outline="#aaaaaa")
        canvas.create_rectangle(22, height - 40, 30, height - 32,
                                fill="#ffffff", outline="")
        canvas.create_text(38, height - 36, anchor="w",
                           text=f"PITCH FINS  {pitch_fin:+.0f} / {-pitch_fin:+.0f} deg",
                           fill="#ffffff", font=("Consolas", 9, "bold"))
        canvas.create_rectangle(width - 246, height - 50, width - 14, height - 14,
                                fill="#080808", outline="#aaaaaa")
        canvas.create_rectangle(width - 238, height - 40, width - 230, height - 32,
                                fill="#999999", outline="")
        canvas.create_text(width - 222, height - 36, anchor="w",
                           text=f"ROLL FINS  {roll_fin:+.0f} / {-roll_fin:+.0f} deg",
                           fill="#dddddd", font=("Consolas", 9, "bold"))
        canvas.create_text(cx, height - 22, anchor="s",
                           text="FIN COMMAND ESTIMATE  |  IMU MODE",
                           fill="#aaaaaa", font=("Consolas", 8, "bold"))
        # Fine CRT scanlines give the vector view a restrained 1980s display feel.
        for y in range(2, height, 6):
            canvas.create_line(0, y, width, y, fill="#171717", width=1)
        self.root.after(40, self._draw)

    def close(self):
        self.root.destroy()


if __name__ == "__main__":
    window = tk.Tk()
    RocketGui(window)
    window.mainloop()
