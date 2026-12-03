#include <WiFi.h>
#include <WebServer.h>

// Hotspot credentials (ESP32 creates this Wi-Fi network)
const char* AP_SSID = "ESP32-Counter";
const char* AP_PASS = "12345678";

WebServer server(80);

// Pin definitions
const int IR_OUTER_PIN = 26; // Sensor A (Outer / Entry)
const int IR_INNER_PIN = 25; // Sensor B (Inner / Exit)
const int BUZZER_PIN   = 13; // 2-pin Active Buzzer (+)

// Sequence state machine
enum State {
  IDLE,
  OUTER_FIRST, // Triggered A first -> expecting B for IN (+1)
  INNER_FIRST  // Triggered B first -> expecting A for OUT (-1)
};

State state = IDLE;
unsigned long sequenceStartTime = 0;
const unsigned long SEQUENCE_TIMEOUT_MS = 1500;
const unsigned long COOLDOWN_MS         = 350;

unsigned long lastCountTime = 0;
int countValue = 0;
int inCount    = 0;
int outCount   = 0;

// Non-blocking buzzer state
unsigned long buzzerEndTime = 0;
bool buzzerActive = false;

void triggerBeep(int durationMs = 80) {
  digitalWrite(BUZZER_PIN, HIGH);
  buzzerEndTime = millis() + durationMs;
  buzzerActive = true;
}

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8" />
  <meta name="viewport" content="width=device-width, initial-scale=1.0" />
  <title>Up/Down Counter</title>
  <style>
    * { box-sizing: border-box; margin: 0; padding: 0; font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif; }
    body { background: #09090b; color: #fafafa; min-height: 100vh; display: flex; align-items: center; justify-content: center; padding: 20px; }
    .card { width: 100%; max-width: 380px; background: #18181b; border: 1px solid #27272a; border-radius: 20px; padding: 28px; text-align: center; }
    .badge { display: inline-block; font-size: 11px; letter-spacing: 1.5px; text-transform: uppercase; color: #a1a1aa; border: 1px solid #27272a; padding: 5px 12px; border-radius: 999px; margin-bottom: 18px; }
    .count { font-size: 84px; font-weight: 800; line-height: 1; color: #facc15; margin: 8px 0 6px; }
    .label { font-size: 13px; color: #a1a1aa; margin-bottom: 24px; }
    .grid { display: grid; grid-template-columns: 1fr 1fr; gap: 12px; margin-bottom: 22px; }
    .stat { background: #09090b; border: 1px solid #27272a; border-radius: 14px; padding: 14px; }
    .stat-title { font-size: 11px; color: #a1a1aa; letter-spacing: 1px; margin-bottom: 4px; }
    .stat-val { font-size: 28px; font-weight: 700; color: #fafafa; }
    button { width: 100%; padding: 13px; border: none; border-radius: 12px; background: #fafafa; color: #09090b; font-size: 14px; font-weight: 700; cursor: pointer; }
    button:active { opacity: 0.8; }
  </style>
</head>
<body>
  <div class="card">
    <div class="badge">Live People Counter</div>
    <div class="count" id="count">0</div>
    <div class="label">Currently Inside</div>
    <div class="grid">
      <div class="stat">
        <div class="stat-title">IN</div>
        <div class="stat-val" id="in">0</div>
      </div>
      <div class="stat">
        <div class="stat-title">OUT</div>
        <div class="stat-val" id="out">0</div>
      </div>
    </div>
    <button onclick="resetCounter()">Reset Counter</button>
  </div>
  <script>
    async function refresh() {
      try {
        const res = await fetch('/data');
        const d = await res.json();
        document.getElementById('count').textContent = d.count;
        document.getElementById('in').textContent = d.in;
        document.getElementById('out').textContent = d.out;
      } catch (e) {}
    }
    async function resetCounter() {
      await fetch('/reset', { method: 'POST' });
      refresh();
    }
    setInterval(refresh, 300);
    refresh();
  </script>
</body>
</html>
)rawliteral";

void handleRoot() {
  server.send(200, "text/html", INDEX_HTML);
}

void handleData() {
  String json = "{\"count\":" + String(countValue) +
                ",\"in\":" + String(inCount) +
                ",\"out\":" + String(outCount) + "}";
  server.send(200, "application/json", json);
}

void handleReset() {
  countValue = 0;
  inCount = 0;
  outCount = 0;
  state = IDLE;
  Serial.println("Counter Reset via Web Dashboard");
  server.send(200, "text/plain", "OK");
}

void setup() {
  Serial.begin(115200);

  pinMode(IR_OUTER_PIN, INPUT_PULLUP);
  pinMode(IR_INNER_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  WiFi.softAP(AP_SSID, AP_PASS);
  Serial.println();
  Serial.print("Hotspot Ready! SSID: ");
  Serial.println(AP_SSID);
  Serial.print("Open in browser: http://");
  Serial.println(WiFi.softAPIP());

  server.on("/", HTTP_GET, handleRoot);
  server.on("/data", HTTP_GET, handleData);
  server.on("/reset", HTTP_POST, handleReset);
  server.begin();
}

void loop() {
  server.handleClient();

  if (buzzerActive && millis() >= buzzerEndTime) {
    digitalWrite(BUZZER_PIN, LOW);
    buzzerActive = false;
  }

  bool outerTriggered = (digitalRead(IR_OUTER_PIN) == LOW);
  bool innerTriggered = (digitalRead(IR_INNER_PIN) == LOW);
  unsigned long now = millis();

  if (state != IDLE && (now - sequenceStartTime > SEQUENCE_TIMEOUT_MS)) {
    state = IDLE;
  }

  if (now - lastCountTime >= COOLDOWN_MS) {
    if (state == IDLE) {
      if (outerTriggered && !innerTriggered) {
        state = OUTER_FIRST;
        sequenceStartTime = now;
      } else if (innerTriggered && !outerTriggered) {
        state = INNER_FIRST;
        sequenceStartTime = now;
      }
    } else if (state == OUTER_FIRST) {
      if (innerTriggered) {
        countValue++;
        inCount++;
        lastCountTime = now;
        state = IDLE;
        Serial.printf("IN (+1) | Count: %d | IN: %d | OUT: %d\n", countValue, inCount, outCount);
        triggerBeep(70);
      }
    } else if (state == INNER_FIRST) {
      if (outerTriggered) {
        if (countValue > 0) countValue--;
        outCount++;
        lastCountTime = now;
        state = IDLE;
        Serial.printf("OUT (-1) | Count: %d | IN: %d | OUT: %d\n", countValue, inCount, outCount);
        triggerBeep(140);
      }
    }
  }

  delay(10);
}