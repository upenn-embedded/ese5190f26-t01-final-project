
import asyncio
from bleak import BleakScanner, BleakClient

DEVICE_NAME = "BLE Server Example"
CHARACTERISTIC_UUID = "beb5483e-36e1-4688-b7f5-ea07361b26a8"

async def main():
    print("Searching for ESP32...")
 device = await BleakScanner.find_device_by_name(
        DEVICE_NAME, timeout=15
    )
 if device is None:
        print("ESP32 not found!")
        return

    print("ESP32 found!")

    async with BleakClient(device) as client:
        print("Bluetooth connected!")
        data = await client.read_gatt_char(CHARACTERISTIC_UUID)
        print("Received:", data.decode("utf-8"))

asyncio.run(main())
