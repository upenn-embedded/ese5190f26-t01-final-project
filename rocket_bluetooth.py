import asyncio
from bleak import BleakScanner, BleakClient
async def main():
    print("Searching for ESP32...")

    device = await BleakScanner.find_device_by_name(
        "BLE Server Example", timeout=15
    )

    if device is None:
        print("ESP32 not found!")
        return

    print("ESP32 found!")

    async with BleakClient(device) as client:
        print("Bluetooth connected!")

        print("Available Bluetooth services:")

        for service in client.services:
            print("Service:", service.uuid)

            for characteristic in service.characteristics:
                print("  Characteristic:", characteristic.uuid)
                print("  Properties:", characteristic.properties)

asyncio.run(main())