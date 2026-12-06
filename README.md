# Auto-Cool

The Arduino code runs on a Heltec ESP32 wifi LoRa v3. The HTML code also resides on the ESP32. The HTML code is a replica of the Airscape local web control site for the fan, but it includes a button which can turn on an automatic mode.
The display is used to show the IP address assigned for the webserver when it first signs into the local network. After that initial 1-minute display, the display is used to show the AutoCool status (ON/OFF), as well as the inside and outside temperature measured by the Airscape.
All communication between the ESP32 and the Airscape takes place via the Airscape API.
clicking the PRG button on the ESP32 turns on the display for 1-minute. Holding the PRG button turns on AutoCool mode and turns on the display for 1-minute.
The STL files will let you 3d print a custom faceplate for a 2-gang outlet box. [Here is a link to the Onshape design.](https://cad.onshape.com/documents/23fa7b7a3f37c25c50caa2bf/w/60f49ba3b3300b2bd06263c6/e/72c7aba55459c37690b1dea2?renderMode=0&uiState=6b159f38db49fc105074556e) This faceplate has key and display holes. It can mount the Airscape 4-button board, as well as the ESP32 with display and PRG and RST buttons.
There are also 3d print STL files for a 2-gang wall bracket and the mounting arm

<img src="https://mail.google.com/mail/u/0/?ui=2&amp;ik=84bd99c55b&amp;attid=0.1&amp;permmsgid=msg-a:r2994614841199683044&amp;th=1a24c42bd85686bb&amp;view=fimg&amp;fur=ip&amp;permmsgid=msg-a:r2994614841199683044&amp;sz=s0-l75-ft&amp;attbid=ANGjdJ9Sw6lU9quvJ13BT3HGfBbteVVIZWhqeGMhy6B-zMPrw-KouMbAkubznWiWDOL9MazIWxFsnEoyAuvC2O2m-c6wW65Z593cvVBfU9l1cZz184Cy5P6SNDyYwRA&amp;disp=emb&amp;realattid=ii_1a24c42af43e916d1d71&amp;zw"/><img width="270" height="600" alt="image" src="https://github.com/user-attachments/assets/c69d272c-f796-497b-bc4b-0ebbb9713ba2" />
<img width="685" height="566" alt="image" src="https://github.com/user-attachments/assets/9f8ecef9-af6e-4cd5-bd43-af29e239dc52" />

<img width="999" height="1331" alt="PXL_20261206_170927549 MP" src="https://github.com/user-attachments/assets/c78b5aa8-c5fe-4477-bc86-42a66cdc7785" />
