
import asyncio
from bleak import BleakClient

ADDRESS = "68:EE:8F:73:66:F9"

CHARACTERISTIC_UUID = "beb5483e-36e1-4688-b7f5-ea07361b26a8"

def receive_data(sender, data):
    print(data.decode("utf-8"))

async def main():
    print("Connecting to Rocket IMU...")

    async with BleakClient(ADDRESS) as client:
        print("Connected!")

        await client.start_notify(
            CHARACTERISTIC_UUID, receive_data
        )

        print("Receiving Bluetooth data...")

        while client.is_connected:
            await asyncio.sleep(1)

asyncio.run(main())
