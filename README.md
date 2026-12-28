# MIDI Keypad 
<img width="750" height="761" alt="image" src="https://github.com/user-attachments/assets/00e0cb3c-8a86-42a5-aec8-cd0af36424b8" />

A custom-built MIDI controller featuring capacitive touch keys, mechanical switches, rotary encoders, sliders, and RGB lighting.
Designed to be a compact, customizable MIDI input device for music production, live performance, and experimenting with electronics.

# Why I Made It

I wanted to build my own MIDI controller instead of buying an expensive commercial one.
The goal was to combine my interests in electronics, PCB design, and music into one project. Building a MIDI keypad from scratch makes it possible to experiment with different input methods, customize the layout, and learn how hardware and firmware work together.

# Features
Capacitive touch keys using exposed copper pads.
Kailh Choc low-profile mechanical switches.
EC11 rotary encoders for adjustable controls.
Bourns slide potentiometers.
SK6812 MINI-E RGB LEDs for customizable lighting.
ESP32-S3 microcontroller.
USB connectivity.
Custom PCB designed in KiCad.

# Hardware
 microcontroller :
Waveshare ESP32-S3-Zero

Other components include:
EC11 rotary encoders
SK6812 MINI-E addressable LEDs
Bourns slide potentiometers
Kailh Choc switches
Custom capacitive touch pads
PCB and USB connections

The exact components and quantities are listed in the Bill of Materials.

# Assembly Guide
1. Order the PCB

Download the Gerber files from the PCB project and upload them to a PCB manufacturer such as JLCPCB.
Check that the board dimensions, copper layers, and manufacturing options match the design.

2. Gather the Components

Use the BOM.csv file to source all the required components.
Make sure you have the correct versions of the microcontroller, switches, encoders, LEDs, and potentiometers before starting assembly.

3. Solder the Components

Once the PCB arrives:
Inspect the PCB for manufacturing defects.
Solder the smaller SMD components first, including the SK6812 MINI-E LEDs.
Install the capacitive touch connections and other passive components.
Solder the rotary encoders and slide potentiometers.
Install the Kailh Choc switches.
Solder the ESP32-S3 development board or module.
Inspect all solder joints for bridges and poor connections.

Important: The SK6812 LEDs are mounted on the back of the PCB so they can shine through the board.

4. Inspect the Board

Before powering the device:
Check for solder bridges.
Verify power and ground connections.
Check component orientation.
Make sure the USB connector is accessible.
Check for shorts between 3.3V and GND.

Do not connect the board to your computer until you have checked for obvious electrical faults.

# Firmware

The keypad uses an ESP32-S3 microcontroller. Its firmware reads the different inputs and translates them into MIDI messages.
The firmware source is located in the firmware directory.

Flashing the Firmware
Install the required development environment and USB drivers for your ESP32-S3 board.

Open the firmware directory and follow any included setup instructions.
Connect the ESP32-S3 to your computer using a USB data cable.
Put the board into bootloader/download mode if it is not automatically detected.
Select the correct ESP32-S3 board and serial port in your flashing environment.
Build and upload the firmware.
Wait for the upload to finish, then reset the board.

# Bill of Materials

The complete parts list, including footprints, quantities, component values, and costs, is available here:
https://docs.google.com/spreadsheets/d/1Ql0OO-7epU3M1m-dbv4MBYUl3Hzy8_X4SfjLcMe7YuA/edit?usp=sharing
