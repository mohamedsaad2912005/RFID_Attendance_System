# RFID Attendance System

An ESP8266 reads RFID cards, shows the result on an OLED with a buzzer, and logs IN/OUT records to Google Sheets through Google Apps Script. A web dashboard displays the records.

![Wiring diagram](wiring.png)

## Components
NodeMCU ESP8266, RC522 reader with card and tag, SSD1306 OLED, buzzer, jumper wires.

## Setup
1. Create a Google Sheet with a tab named `Sheet1` and the headers Name, Date, Time, Status.
2. In Apps Script, add `apps-script/Code.gs` and an HTML file named `Dashboard` with the contents of `apps-script/Dashboard.html`.
3. Set `YOUR_SHEET_ID` and `YOUR_KEY`, then deploy as a web app accessible to anyone.
4. In `attendance/attendance.ino`, set the Wi-Fi name, password, deployment URL and card UIDs.
5. Install the MFRC522, Adafruit GFX and Adafruit SSD1306 libraries, then upload.
6. Open the dashboard at `<deployment URL>?key=YOUR_KEY`.
