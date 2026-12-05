# Auto-Cool

The Arduino code runs on a Heltec ESP32 wifi LoRa v3. The HTML code also resides on the ESP32. The HTML code is a replica of the Airscape local web control site for the fan, but it includes a button which can turn on an automatic mode.
The display is used to show the IP address assigned for the webserver when it first signs into the local network. After that initial 1-minute display, the display is used to show the AutoCool status (ON/OFF), as well as the inside and outside temperature measured by the Airscape.
All communication between the ESP32 and the Airscape takes place via the Airscape API.
clicking the PRG button on the ESP32 turns on the display for 1-minute. Holding the PRG button turns on AutoCool mode and turns on the display for 1-minute.
The STL files will let you 3d print a custom faceplate for a 2-gang outlet box. This faceplate has key and display holes. It can mount the Airscape 4-button board, as well as the ESP32 with display and PRG and RST buttons.
There are also 3d print STL files for a 2-gang wall bracket and the mounting arm
