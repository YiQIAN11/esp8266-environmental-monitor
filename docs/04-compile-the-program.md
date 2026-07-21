# Conpile the Program
Connect your ESP8266 board to the computer, open Arduino IDE, and you will see an .ino file. This is the Arduino program file, written in C++. It contains two main functions: `setup` and `loop`. `setup` runs only once when the program starts, while `loop` runs repeatedly in an infinite loop. Now you need to copy the code from [main.ino](../src/main.ino) into this .ino file.

## Configure Wi-Fi and Token
After pasting the code, locate these three constants (at the very beginning): `WIFI_SSID`, `WIFI_PASSWORD`, `TOKEN`. Change `WIFI_SSID` to your Wi‑Fi name, `WIFI_PASSWORD` to your Wi‑Fi password, and `TOKEN` to your ThingsBoard device token.

<img src="../assets/configure_wifi_and_token.png" alt="Configure Wi-Fi and Token" width="50%">

## Upload the Program
Click the arrow icon in the top left corner to upload the program.

When the upload is complete, click the **Serial Monitor** button in the top right corner. If you see output similar to the image below in the Serial Monitor, it means the sensor data has been successfully acquired and uploaded. You can now view the real‑time sensor data on the dashboard you created in ThingsBoard, from anywhere.

<img src="../assets/project_screenshot_2.png" alt="Add new device" width="40%">