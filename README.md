# RK Chat — Offline Wireless Messenger

### Connecting beyond the internet.

RK Chat is an ESP32-based messaging application for phones, computers, and other Wi-Fi devices on a local wireless network. The ESP32 runs the access point, web server, and messaging backend, so the chat does not require internet access, cellular service, or an external server.

## Features

### Messaging

- General group conversation and private one-to-one conversations.
- Multiple Wi-Fi clients, with automatic message synchronization.
- Delivery and read receipts, typing indicators, and unread counts.
- Emoji picker and message timestamps.
- Recent messages are held in RAM and reset when the ESP32 restarts.

### Accounts

- User registration and login with individual profiles.
- Password hashes derived with PBKDF2-HMAC-SHA-256 and unique per-account salts.
- Accounts stored persistently in ESP32 NVS.
- Session-based authentication with a 12-hour inactivity limit.
- Online status, contact search, and logout.

### Interface

- Responsive desktop and mobile layouts.
- Contact list, connection status, and connected Wi-Fi device count.
- Incoming and outgoing message bubbles, typing status, and message receipts.

## How it works

The ESP32 creates a Wi-Fi access point named `RK_Chat` and serves the application in the browser. The browser communicates with the firmware through a small HTTP REST API. No cloud service is involved.

```text
 Phones / computers
         |
   Wi-Fi: RK_Chat
         |
   ESP32 access point
         |
 Embedded web server and REST API
         |
 +-------+--------+
 |                |
Accounts/NVS   Messages/RAM
```

Private conversations are access-controlled by the application, but are **not end-to-end encrypted**.

## Project structure

```text
RK_Chat/
├── src/
│   ├── main.cpp       # Wi-Fi, accounts, sessions, messages, and REST API
│   └── dashboard.h    # Embedded HTML, CSS, and JavaScript interface
├── platformio.ini     # PlatformIO board and framework configuration
├── .gitignore
└── README.md
```

## Requirements

- ESP32 development board and USB data cable.
- Visual Studio Code with the PlatformIO IDE extension, or PlatformIO Core.
- Phone or computer with Wi-Fi and a web browser.

No sensors, SIM card, breadboard, or internet connection are required for local chat.

## Setup

1. Clone or download this repository and open it in VS Code.
2. Install the PlatformIO IDE extension if it is not already installed.
3. Open `src/main.cpp` and change the `ssid` and `password` values to your preferred access point credentials. The current defaults are `RK_Chat` and `ESP32Test123`; replace the example password with a unique one before use.
4. Connect the ESP32 over USB. If needed, set the correct upload and monitor ports in `platformio.ini`.
5. Build and upload the firmware.

The default PlatformIO environment is:

```ini
[env:esp32dev]
platform = espressif32 @ 9.0.0
board = esp32dev
framework = arduino
monitor_speed = 115200
```

Build:

```sh
pio run
```

Upload:

```sh
pio run -t upload
```

Open the serial monitor:

```sh
pio device monitor
```

## Use

1. Power on the ESP32.
2. Connect your phone or computer to the Wi-Fi network using the SSID and password configured in `main.cpp` (defaults: `RK_Chat` / `ESP32Test123`).
3. Open [http://192.168.4.1](http://192.168.4.1) in a browser.
4. Create an account or sign in.
5. Select the general conversation or a contact to start chatting.

## Message receipts

| Indicator | Meaning |
| --- | --- |
| ✓ | Message stored by the ESP32 |
| ✓✓ grey | Delivered to the recipient's browser |
| ✓✓ blue | Visible in the recipient's conversation |

A read receipt indicates message visibility; it does not guarantee that a person has read or understood the message.

## Storage

| Data | Storage | Persistence |
| --- | --- | --- |
| Accounts and password hashes | ESP32 NVS flash | Survive restart |
| Active sessions and online status | RAM | Lost on restart |
| Recent messages (up to 40) | RAM | Lost on restart |
| Typing status | RAM | Lost on restart |

## Security notes

- The application uses local HTTP, not HTTPS. Traffic on the Wi-Fi network is not encrypted by TLS.
- Passwords are stored as PBKDF2-HMAC-SHA-256 hashes with unique salts, not as plaintext.
- Private conversations have application-level access controls, but no end-to-end encryption.
- Use a unique Wi-Fi password and a unique test account password. Do not reuse sensitive passwords.
- This is an educational and experimental project, not a production-ready secure messenger.

## Roadmap

- Permanent message history.
- User-created groups.
- Profile pictures.
- Message editing, deletion, replies, and forwarding.
- Image, file, and voice-note sharing.
- Push notifications.
- End-to-end encryption.
- Administrative dashboard.
- Network performance improvements.

## Learning objectives

RK Chat demonstrates embedded systems, IoT architecture, wireless networking, client-server design, REST APIs, authentication, password hashing, memory management, frontend/backend integration, and responsive web development.

## Developer

**Kajjubi Ramathan**  
BSc Computer Science  
Islamic University in Uganda (IUIU), Kampala Campus

Research interests include artificial intelligence, software engineering, computer networking, cybersecurity, IoT, and embedded systems.

## Contributions

Suggestions, improvements, bug reports, and contributions are welcome. If you find the project useful, consider starring the repository.

---

**RK Chat — Connecting beyond the internet.**  
Designed and developed in Uganda 🇺🇬