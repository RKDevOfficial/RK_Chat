#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <esp_random.h>
#include <psa/crypto.h>

#include "dashboard.h"

const char* ssid = "RK_Chat";
const char* password = "ESP32Test123"; // Change before sharing the network.

WebServer server(80);
Preferences prefs;

constexpr int MAX_USERS = 12;
constexpr int MAX_MESSAGES = 40;
constexpr uint32_t ONLINE_MS = 15000;
constexpr uint32_t SESSION_MS = 12UL * 60 * 60 * 1000;

struct Account {
    char username[25];
    char display[65];
    uint8_t salt[16];
    uint8_t hash[32];
};

struct Session {
    String token;
    uint32_t seen = 0;
    uint32_t typingAt = 0;
    int typingTo = -2;
};

struct Message {
    uint32_t id = 0;
    uint32_t time = 0;
    int from = -1;
    int to = -1;
    String body;
    uint16_t delivered = 0;
    uint16_t read = 0;
};

Account accounts[MAX_USERS] = {};
Session sessions[MAX_USERS];
Message messages[MAX_MESSAGES];

int count = 0;
int users = 0;
uint32_t nextId = 1;
String bootId;
bool storageOK = false;
uint32_t lastAuth = 0;
bool authAttempted = false;

String quote(const String& s) {
    String result = "\"";

    for (size_t i = 0; i < s.length(); i++) {
        unsigned char c = s[i];
        if (c == '"' || c == '\\') {
            result += '\\';
            result += (char)c;
        } else if (c < 32) {
            char buffer[7];
            snprintf(buffer, sizeof(buffer), "\\u%04x", (unsigned)c);
            result += buffer;
        } else {
            result += (char)c;
        }
    }

    result += '"';
    return result;
}

void json(int code, const String& body) {
    server.sendHeader("Cache-Control", "no-store");
    server.send(code, "application/json; charset=utf-8", body);
}

void fail(int code, const char* message) {
    json(code, String("{\"error\":") + quote(message) + "}");
}

String randomHex(size_t length) {
    String result;
    const char* hex = "0123456789abcdef";

    for (size_t i = 0; i < length; i++) {
        uint8_t value = (uint8_t)esp_random();
        result += hex[value >> 4];
        result += hex[value & 15];
    }

    return result;
}

// PBKDF2-HMAC-SHA256, 20,000 rounds, using the supported PSA Crypto API.
// Same salt, iteration count and output as V2; existing accounts remain compatible.
bool passwordHash(const String& pass, const uint8_t* salt, uint8_t* out) {
    psa_status_t rc = psa_crypto_init();
    if (rc != PSA_SUCCESS) {
        Serial.printf("PSA init failed: %ld\n", (long)rc);
        return false;
    }

    const psa_algorithm_t alg = PSA_ALG_HMAC(PSA_ALG_SHA_256);
    psa_key_attributes_t attrs = PSA_KEY_ATTRIBUTES_INIT;
    psa_set_key_type(&attrs, PSA_KEY_TYPE_HMAC);
    psa_set_key_usage_flags(&attrs, PSA_KEY_USAGE_SIGN_MESSAGE);
    psa_set_key_algorithm(&attrs, alg);
    psa_set_key_bits(&attrs, pass.length() * 8);

    psa_key_id_t key = 0;
    rc = psa_import_key(
        &attrs, (const uint8_t*)pass.c_str(), pass.length(), &key);
    psa_reset_key_attributes(&attrs);
    if (rc != PSA_SUCCESS) {
        Serial.printf("PSA key import failed: %ld\n", (long)rc);
        return false;
    }

    uint8_t block[20] = {};
    memcpy(block, salt, 16);
    block[19] = 1;

    uint8_t u[32] = {};
    uint8_t next[32] = {};
    size_t written = 0;
    rc = psa_mac_compute(key, alg, block, sizeof(block), u, sizeof(u), &written);
    bool ok = rc == PSA_SUCCESS && written == sizeof(u);
    if (ok) {
        memcpy(out, u, sizeof(u));
    }

    for (unsigned i = 1; i < 20000 && ok; i++) {
        written = 0;
        rc = psa_mac_compute(key, alg, u, sizeof(u), next, sizeof(next), &written);
        ok = rc == PSA_SUCCESS && written == sizeof(next);
        if (ok) {
            for (size_t j = 0; j < sizeof(u); j++) {
                u[j] = next[j];
                out[j] ^= u[j];
            }
        }
        if (i % 128 == 0) {
            delay(1);
        }
    }

    psa_status_t cleanup = psa_destroy_key(key);
    if (!ok || cleanup != PSA_SUCCESS) {
        Serial.printf(
            "PSA password hash failed: %ld; cleanup: %ld\n",
            (long)rc, (long)cleanup);
        memset(out, 0, 32);
        return false;
    }

    return true;
}

bool equalHash(const uint8_t* a, const uint8_t* b) {
    uint8_t diff = 0;
    for (int i = 0; i < 32; i++) {
        diff |= a[i] ^ b[i];
    }
    return diff == 0;
}

bool validUsername(const String& s) {
    if (s.length() < 3 || s.length() > 24) {
        return false;
    }

    for (size_t i = 0; i < s.length(); i++) {
        char c = s[i];
        if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') ||
              c == '_')) {
            return false;
        }
    }

    return true;
}

int findUser(const String& username) {
    for (int i = 0; i < MAX_USERS; i++) {
        if (accounts[i].username[0] && username == accounts[i].username) {
            return i;
        }
    }
    return -1;
}

bool exists(int i) {
    return i >= 0 && i < MAX_USERS && accounts[i].username[0];
}

uint16_t userBit(int i) {
    return uint16_t(1u << i);
}

bool online(int i) {
    return sessions[i].token.length() &&
           uint32_t(millis() - sessions[i].seen) < ONLINE_MS;
}

String userJSON(int i) {
    return String("{\"id\":") + i + ",\"username\":" +
           quote(accounts[i].username) + ",\"name\":" +
           quote(accounts[i].display) + ",\"online\":" +
           (online(i) ? "true" : "false") + "}";
}

int auth() {
    String header = server.header("Authorization");
    if (!header.startsWith("Bearer ")) {
        fail(401, "Please sign in.");
        return -1;
    }

    String token = header.substring(7);
    if (token.length() != 48) {
        fail(401, "Session expired.");
        return -1;
    }

    for (int i = 0; i < MAX_USERS; i++) {
        if (sessions[i].token.length() && sessions[i].token == token) {
            if (uint32_t(millis() - sessions[i].seen) > SESSION_MS) {
                sessions[i] = Session();
                break;
            }
            sessions[i].seen = millis();
            return i;
        }
    }

    fail(401, "Session expired. Sign in again.");
    return -1;
}

bool throttle() {
    uint32_t now = millis();
    if (authAttempted && uint32_t(now - lastAuth) < 1500) {
        fail(429, "Too many attempts. Try again in a moment.");
        return false;
    }

    authAttempted = true;
    lastAuth = now;
    return true;
}

void startSession(int i) {
    sessions[i] = Session();
    sessions[i].token = randomHex(24);
    sessions[i].seen = millis();
    json(200, String("{\"token\":") + quote(sessions[i].token) +
                  ",\"user\":" + userJSON(i) + "}");
}

void registerUser() {
    if (!throttle()) {
        return;
    }

    String username = server.arg("username");
    String display = server.arg("name");
    String pass = server.arg("password");
    username.trim();
    username.toLowerCase();
    display.trim();

    if (!validUsername(username) || !display.length() ||
        display.length() > 64 || pass.length() < 8 || pass.length() > 72) {
        fail(400,
             "Use a 3–24 character username, a display name and an 8–72 byte "
             "password.");
        return;
    }
    if (findUser(username) >= 0) {
        fail(409, "Username is already taken.");
        return;
    }
    if (!storageOK) {
        fail(503, "Account storage unavailable.");
        return;
    }

    int i = 0;
    while (i < MAX_USERS && exists(i)) {
        i++;
    }
    if (i == MAX_USERS) {
        fail(409, "Account limit reached.");
        return;
    }

    Account account = {};
    strlcpy(account.username, username.c_str(), sizeof(account.username));
    strlcpy(account.display, display.c_str(), sizeof(account.display));
    for (auto& value : account.salt) {
        value = (uint8_t)esp_random();
    }
    if (!passwordHash(pass, account.salt, account.hash)) {
        fail(500, "Password processing failed.");
        return;
    }

    String key = String("u") + i;
    if (prefs.putBytes(key.c_str(), &account, sizeof(account)) !=
        sizeof(account)) {
        fail(507, "Could not save account.");
        return;
    }

    accounts[i] = account;
    users++;
    startSession(i);
}

void login() {
    if (!throttle()) {
        return;
    }

    String name = server.arg("username");
    String pass = server.arg("password");
    name.trim();
    name.toLowerCase();
    int i = findUser(name);

    if (pass.length() < 8 || pass.length() > 72) {
        fail(401, "Invalid username or password.");
        return;
    }

    uint8_t hash[32];
    uint8_t dummy[16] = {};
    if (!passwordHash(pass, i >= 0 ? accounts[i].salt : dummy, hash)) {
        fail(500, "Password processing failed.");
        return;
    }
    if (i < 0 || !equalHash(hash, accounts[i].hash)) {
        fail(401, "Invalid username or password.");
        return;
    }

    startSession(i);
}

void logout() {
    int i = auth();
    if (i < 0) {
        return;
    }

    sessions[i] = Session();
    json(200, "{\"ok\":true}");
}

bool parseRoom(const String& raw, int& room) {
    if (raw == "-1") {
        room = -1;
        return true;
    }
    if (!raw.length() || raw.length() > 2) {
        return false;
    }
    for (size_t i = 0; i < raw.length(); i++) {
        if (raw[i] < '0' || raw[i] > '9') {
            return false;
        }
    }

    room = raw.toInt();
    return exists(room);
}

bool inRoom(const Message& message, int me, int room) {
    return room == -1
               ? message.to == -1
               : ((message.from == me && message.to == room) ||
                  (message.from == room && message.to == me));
}

bool incoming(const Message& message, int me) {
    return message.from != me && (message.to == -1 || message.to == me);
}

bool receiptState(const Message& message, uint16_t flags) {
    return message.to == -1 ? (flags & ~userBit(message.from)) != 0
                            : (flags & userBit(message.to)) != 0;
}

int unread(int me, int room) {
    int unreadCount = 0;
    for (int i = 0; i < count; i++) {
        if (inRoom(messages[i], me, room) && incoming(messages[i], me) &&
            !(messages[i].read & userBit(me))) {
            unreadCount++;
        }
    }
    return unreadCount;
}

String preview(int me, int room) {
    for (int i = count - 1; i >= 0; i--) {
        if (inRoom(messages[i], me, room)) {
            return messages[i].body;
        }
    }
    return "Start a conversation";
}

void getState() {
    int me = auth();
    int room;
    if (me < 0) {
        return;
    }
    if (!parseRoom(server.arg("room"), room) || room == me) {
        fail(400, "Invalid conversation.");
        return;
    }

    String response;
    response.reserve(8192);
    response = "{\"boot\":" + quote(bootId) + ",\"me\":" + userJSON(me) +
               ",\"devices\":" + String(WiFi.softAPgetStationNum()) +
               ",\"groupUnread\":" + String(unread(me, -1)) +
               ",\"groupPreview\":" + quote(preview(me, -1)) +
               ",\"contacts\":[";

    bool first = true;
    for (int i = 0; i < MAX_USERS; i++) {
        if (!exists(i) || i == me) {
            continue;
        }
        if (!first) {
            response += ',';
        }
        first = false;

        String user = userJSON(i);
        user.remove(user.length() - 1);
        response += user + ",\"unread\":" + String(unread(me, i)) +
                    ",\"preview\":" + quote(preview(me, i)) + "}";
    }

    response += "],\"typing\":[";
    first = true;
    for (int i = 0; i < MAX_USERS; i++) {
        bool typingInRoom =
            (room == -1 && sessions[i].typingTo == -1) ||
            (room == i && sessions[i].typingTo == me);
        if (i == me || !exists(i) || !online(i) ||
            uint32_t(millis() - sessions[i].typingAt) >= 3500 ||
            !typingInRoom) {
            continue;
        }
        if (!first) {
            response += ',';
        }
        first = false;
        response += quote(accounts[i].display);
    }

    response += "],\"messages\":[";
    first = true;
    for (int i = 0; i < count; i++) {
        const Message& message = messages[i];
        if (!inRoom(message, me, room)) {
            continue;
        }
        if (!first) {
            response += ',';
        }
        first = false;

        response +=
            String("{\"id\":") + message.id + ",\"from\":" + message.from +
            ",\"sender\":" + quote(accounts[message.from].display) +
            ",\"message\":" + quote(message.body) + ",\"time\":" +
            message.time + ",\"delivered\":" +
            (receiptState(message, message.delivered) ? "true" : "false") +
            ",\"read\":" +
            (receiptState(message, message.read) ? "true" : "false") +
            ",\"myDelivered\":" +
            ((message.delivered & userBit(me)) ? "true" : "false") +
            ",\"myRead\":" +
            ((message.read & userBit(me)) ? "true" : "false") + "}";
    }

    response += "]}";
    json(200, response);
}

void sendMessage() {
    int me = auth();
    int room;
    if (me < 0) {
        return;
    }
    if (!parseRoom(server.arg("room"), room) || room == me) {
        fail(400, "Invalid recipient.");
        return;
    }

    String body = server.arg("message");
    body.trim();
    if (!body.length() || body.length() > 640) {
        fail(400, "Message must be 1–640 bytes.");
        return;
    }

    if (count == MAX_MESSAGES) {
        for (int i = 1; i < count; i++) {
            messages[i - 1] = messages[i];
        }
        count--;
    }

    Message& message = messages[count++];
    message = Message();
    message.id = nextId++;
    message.time = millis() / 1000;
    message.from = me;
    message.to = room;
    message.body = body;
    sessions[me].typingTo = -2;
    json(201, "{\"ok\":true}");
}

void receipts() {
    int me = auth();
    int room;
    if (me < 0) {
        return;
    }
    if (server.arg("boot") != bootId) {
        fail(409, "Server restarted.");
        return;
    }
    if (!parseRoom(server.arg("room"), room) || room == me) {
        fail(400, "Invalid conversation.");
        return;
    }

    String delivered = server.arg("delivered");
    String read = server.arg("read");
    if (delivered.length() > 480 || read.length() > 480) {
        fail(400, "Invalid receipts.");
        return;
    }
    delivered = String(",") + delivered + ",";
    read = String(",") + read + ",";

    for (int i = 0; i < count; i++) {
        Message& message = messages[i];
        if (!inRoom(message, me, room) || !incoming(message, me)) {
            continue;
        }

        String token = String(",") + message.id + ",";
        if (delivered.indexOf(token) >= 0) {
            message.delivered |= userBit(me);
        }
        if (read.indexOf(token) >= 0) {
            message.delivered |= userBit(me);
            message.read |= userBit(me);
        }
    }

    json(200, "{\"ok\":true}");
}

void typing() {
    int me = auth();
    int room;
    if (me < 0) {
        return;
    }
    if (!parseRoom(server.arg("room"), room) || room == me) {
        fail(400, "Invalid conversation.");
        return;
    }

    sessions[me].typingTo = server.arg("active") == "1" ? room : -2;
    sessions[me].typingAt = millis();
    json(200, "{\"ok\":true}");
}

void setup() {
    Serial.begin(115200);
    storageOK = prefs.begin("rkchat2", false);
    if (storageOK) {
        for (int i = 0; i < MAX_USERS; i++) {
            String key = String("u") + i;
            if (prefs.getBytesLength(key.c_str()) == sizeof(Account)) {
                prefs.getBytes(key.c_str(), &accounts[i], sizeof(Account));
                accounts[i].username[24] = 0;
                accounts[i].display[64] = 0;
                if (exists(i)) {
                    users++;
                }
            }
        }
    }

    WiFi.mode(WIFI_AP);
    if (!WiFi.softAP(ssid, password, 1, 0, 10) &&
        !WiFi.softAP(ssid, password)) {
        Serial.println("AP failed");
        return;
    }

    bootId = randomHex(12);
    const char* headers[] = {"Authorization"};
    server.collectHeaders(headers, 1);
    server.on("/", HTTP_GET, [] {
        server.sendHeader("Cache-Control", "no-store");
        server.send_P(200, "text/html; charset=utf-8", DASHBOARD);
    });
    server.on("/api/register", HTTP_POST, registerUser);
    server.on("/api/login", HTTP_POST, login);
    server.on("/api/logout", HTTP_POST, logout);
    server.on("/api/state", HTTP_GET, getState);
    server.on("/api/messages", HTTP_POST, sendMessage);
    server.on("/api/receipts", HTTP_POST, receipts);
    server.on("/api/typing", HTTP_POST, typing);
    server.onNotFound([] { fail(404, "Not found."); });
    server.begin();

    Serial.println("RK Chat V2.1 - PSA password fix ready");
    Serial.print("Accounts: ");
    Serial.println(users);
    Serial.println(WiFi.softAPIP());
}

void loop() {
    server.handleClient();
    delay(2);
}
