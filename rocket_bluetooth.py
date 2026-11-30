
# This code uses the BleakClient API documented at:
# https://bleak.readthedocs.io/en/latest/api/client.html

#import libraries for Bluetooth communication
import asyncio
from bleak import BleakClient

##this is the blueooth address of the esp32
ADDRESS = "68:EE:8F:73:66:F9"

# this identifies which data to access inside the device
CHARACTERISTIC_UUID = "beb5483e-36e1-4688-b7f5-ea07361b26a8"

#anytime bluetooth data is recieved, this function runs
def receive_data(sender, data):
    #this converts the data from bytes into text
    print(data.decode("utf-8"))


async def main():
    print("Connecting to Rocket IMU...")

# connect the laptop to the bluetooth address of the esp32
    async with BleakClient(ADDRESS) as client:
        print("Connected!")

# subscribe to the characteristic UUID of the esp32, and run the receive_data function when data is received
# requesting updates from the esp32
        await client.start_notify(
            CHARACTERISTIC_UUID, receive_data
        )

        print("Receiving Bluetooth data...")
#keep program running while bluetooth is connected
        while client.is_connected:
            #waits one second while the program is running, so it doesn't crash
            await asyncio.sleep(1)

#starts the program
asyncio.run(main())
