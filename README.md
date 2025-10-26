# ESP32 NFC Attendance System with Google Sheets

ESP32-based attendance system using MFRC522 RFID/NFC reader module that automatically logs attendance to Google Sheets in real-time.

## Overview

This project consists of two ESP32 programs:
- **MainCode.ino** - Reads NFC cards and logs attendance to Google Sheets
- **uploadcode.ino** - Writes names to NFC cards (one-time setup for each card)

## Hardware Required

- ESP32 Development Board
- MFRC522 RFID Reader Module
- MIFARE Classic 1K NFC Cards/Tags
- Active Buzzer
- Jumper Wires

## Pin Connections

| MFRC522 Module | ESP32 Pin |
|----------------|-----------|
| SDA (SS)       | GPIO 21   |
| SCK            | GPIO 18   |
| MOSI           | GPIO 23   |
| MISO           | GPIO 19   |
| RST            | GPIO 22   |
| GND            | GND       |
| 3.3V           | 3.3V      |

| Buzzer | ESP32 Pin |
|--------|-----------|
| +      | GPIO 15   |
| -      | GND       |

## Required Libraries

Install these libraries in Arduino IDE:
- MFRC522 by GithubCommunity
- WiFi (built-in for ESP32)
- HTTPClient (built-in for ESP32)
- SPI (built-in)

## Setup Instructions

### 1. Google Sheets Configuration

1. Create a new Google Sheet
2. Note your Sheet ID from the URL
3. Create three columns: **Name** (A), **Date** (B), **Time** (C)

### 2. Deploy Google Apps Script

1. In your Google Sheet: Extensions → Apps Script
2. Paste the provided `Code.gs` script
3. Replace `YOUR_GOOGLE_SHEET_ID_HERE` with your actual Sheet ID
4. Deploy as Web App:
   - Execute as: Me
   - Who has access: Anyone
5. Copy the Web App URL

### 3. Configure Arduino Code

#### For MainCode.ino (Attendance System):

Update these lines with your information:

```cpp
// Line 14: Google Apps Script URL
const String sheet_url = "YOUR_WEB_APP_URL?name=";

// Lines 16-17: WiFi Credentials
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
```

#### For uploadcode.ino (Card Programmer):

Update this line with the name to write:

```cpp
// Line 11: Name to write on card (max 16 characters)
byte blockData[16] = {"YOUR_NAME_HERE"};
```

## Usage

### Step 1: Program NFC Cards

1. Open `uploadcode.ino` in Arduino IDE
2. Change the name in `blockData` array
3. Upload to ESP32
4. Open Serial Monitor (9600 baud)
5. Scan your NFC card
6. Wait for success beep and confirmation
7. Repeat for each person/card with different names

### Step 2: Run Attendance System

1. Open `MainCode.ino` in Arduino IDE
2. Configure WiFi and Google Apps Script URL
3. Upload to ESP32
4. Wait for WiFi connection
5. Scan programmed NFC cards to log attendance
6. Check Google Sheet for entries

## How It Works

**Card Programming (uploadcode.ino)**:
- Writes name to block 4 of MIFARE card
- Uses default authentication key (FF FF FF FF FF FF)
- Verifies write operation by reading back data
- Provides audio feedback via buzzer

**Attendance Logging (MainCode.ino)**:
- Connects to WiFi network
- Scans NFC cards and reads stored name
- Sends HTTPS GET request to Google Apps Script
- Script logs name, date, and time to Google Sheet
- Provides audio confirmation

## Audio Feedback

| Beep Pattern | Meaning |
|--------------|---------|
| Single short beep (150ms) | Card detected |
| Double short beeps | Card read successful |
| Long beep (300ms) | Card write successful |
| Very long beep (500ms) | Read failed |
| Extra long beep (1000ms) | Network/HTTP error |

## Troubleshooting

**Card Not Detected:**
- Check wiring connections
- Ensure MFRC522 is powered with 3.3V (not 5V)
- Try different NFC cards

**WiFi Connection Failed:**
- Verify SSID and password
- Use 2.4GHz WiFi (ESP32 doesn't support 5GHz)
- Check WiFi signal strength

**Data Not Logging to Google Sheets:**
- Verify Google Apps Script deployment URL
- Check Script permissions (Anyone can access)
- Ensure Sheet ID is correct
- Check Serial Monitor for error codes

**Authentication Errors:**
- Some cards may use different authentication keys
- Try different memory blocks if block 4 doesn't work

## Technical Details

- **Memory Block**: Block 4 (better compatibility than block 2)
- **Authentication**: MIFARE Classic key A (0xFF x 6)
- **Data Size**: 16 bytes per block
- **Communication**: SPI protocol for RFID, HTTPS for Google Sheets
- **Timezone**: Asia/Kolkata (IST) - configurable in Google Apps Script

## Project Structure

```
ESP32-NFC-Attendance/
├── MainCode.ino           # Main attendance system
├── uploadcode.ino         # Card programmer
├── Code.gs                # Google Apps Script
└── README.md              # This file
```

## Security Notes

- WiFi credentials are stored in plaintext - do not share your code publicly with real credentials
- Use environment variables or config files for sensitive data
- HTTPS is used for secure communication with Google Sheets
- Consider changing default MIFARE authentication key for production use

## Credits

Built with MFRC522 library and ESP32 Arduino core.
