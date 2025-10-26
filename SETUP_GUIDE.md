# Quick Setup Guide

## 1. Hardware Setup
Connect components as per the pin diagram in README.md

## 2. Install Arduino IDE Libraries
- Open Arduino IDE
- Go to Sketch → Include Library → Manage Libraries
- Search and install: **MFRC522**

## 3. Configure Google Sheets
1. Create a new Google Sheet
2. Note the Sheet ID from URL
3. Go to Extensions → Apps Script
4. Paste the code from `Code.gs`
5. Replace `YOUR_GOOGLE_SHEET_ID_HERE` with your Sheet ID
6. Deploy as Web App (Anyone can access)
7. Copy the deployment URL

## 4. Program Your ESP32

### A. Write Names to NFC Cards (First Time Only)
1. Open `uploadcode.ino` in Arduino IDE
2. Change line 11: `byte blockData[16] = {"YOUR_NAME"};`
3. Select Board: ESP32 Dev Module
4. Upload to ESP32
5. Scan NFC card to write name
6. Repeat for each person

### B. Run Attendance System
1. Open `MainCode.ino` in Arduino IDE
2. Update WiFi credentials (lines 22-23)
3. Update Google Apps Script URL (line 21)
4. Upload to ESP32
5. Wait for WiFi connection
6. Start scanning cards!

## 5. Troubleshooting
- **Card not detected**: Check wiring, use 3.3V (not 5V)
- **WiFi failed**: Verify credentials, use 2.4GHz WiFi
- **No data in sheets**: Check Script URL and permissions
