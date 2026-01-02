# Bluetooth low energy to REST gateway

## How to setup in Windows
- Make sure you have installed VS code with the PlatformIO extension
- Check if the driver for serial port is installed (Plug in your ESP32, open "Device Manager", search for COMx port)
- If no COMx port is available, check if you see any unknown device under "Other devices" (Search for "CP210x"). If you've found that, you need to install the driver which can be found [here](https://www.silabs.com/software-and-tools/usb-to-uart-bridge-vcp-drivers?tab=downloads)