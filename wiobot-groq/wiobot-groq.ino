#include <TFT_eSPI.h>
#include <rpcWiFi.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>

// --- CREDENTIALS (Fill in your details here) ---
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
const char* groqApiKey = "YOUR_GROQ_API_KEY"; // Starts with gsk_...

// --- CLOUDFLARE AI GATEWAY SETTINGS ---
const char* host = "gateway.ai.cloudflare.com";
const char* cfAccountId = "YOUR_CF_ACCOUNT_ID";
const char* cfGatewayId = "wiobot";
const char* cfApiToken = "YOUR_CF_API_TOKEN";

const char* whisperModel = "whisper-large-v3-turbo";
const char* chatModel = "openai/gpt-oss-20b";

// --- ROOT CERTIFICATE GTS ROOT R1 (Cloudflare AI Gateway) ---
const char* root_ca = \
"-----BEGIN CERTIFICATE-----\n" \
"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\n" \
"-----END CERTIFICATE-----\n";

// --- AUDIO CONFIGURATION (3.5 sec at 10000 Hz, 16-bit linear PCM mono = 70 KB) ---
const int SAMPLE_RATE = 10000;
const int NUM_SAMPLES = 35000;
const int DATA_SIZE = NUM_SAMPLES * 2;
const int WAV_HEADER_SIZE = 44;
uint8_t wavBuffer[WAV_HEADER_SIZE + DATA_SIZE];

TFT_eSPI tft;
TFT_eSprite faceSprite = TFT_eSprite(&tft);

// --- STATE & ANIMATION VARIABLES ---
String currentEmotion = "HAPPY";
float currentGazeX = 0;
float targetGazeX = 0;
unsigned long lastActivity = 0;
unsigned long nextBlink = 0;
unsigned long nextEyeMove = 0;
bool isAsleep = false;

// --- FUNCTION PROTOTYPES ---
void recordAudio();
String transcribeWithGroq();
String chatWithGroq(String userText);
String sendAudioToGroq();
void parseAndDisplay(String fullText);
void drawEmotion(String emotion, int offsetX = 0, bool blink = false);
void updateIdleAnimation();
void playEmotionSound(String emotion);
void showText(String text);

void setup() {
  pinMode(WIO_KEY_A, INPUT_PULLUP);
  pinMode(WIO_BUZZER, OUTPUT);
  pinMode(WIO_MIC, INPUT);
  randomSeed(analogRead(WIO_MIC));

  tft.begin();
  tft.setRotation(3);
  tft.fillScreen(TFT_BLACK);

  faceSprite.setColorDepth(1);
  faceSprite.createSprite(320, 165);

  drawEmotion("THINKING");
  showText("Connecting...");

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(200);

  WiFi.begin(ssid, password);
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    attempts++;
    if (attempts % 20 == 0) {
      WiFi.disconnect();
      delay(200);
      WiFi.begin(ssid, password);
    }
  }

  currentEmotion = "HAPPY";
  drawEmotion(currentEmotion);
  playEmotionSound("HAPPY");
  showText("Press A to speak");

  lastActivity = millis();
  nextBlink = millis() + 3000;
  nextEyeMove = millis() + 4500;
}

void loop() {
  if (digitalRead(WIO_KEY_A) == LOW) {
    isAsleep = false;
    currentGazeX = 0;
    targetGazeX = 0;

    recordAudio();
    drawEmotion("THINKING");
    playEmotionSound("THINKING");
    showText("Thinking...");

    String response = sendAudioToGroq();
    parseAndDisplay(response);

    lastActivity = millis();
    nextBlink = millis() + random(3000, 5000);
    nextEyeMove = millis() + random(4000, 7000);
    delay(250);
  } else {
    updateIdleAnimation();
  }
}

void updateIdleAnimation() {
  unsigned long now = millis();

  if (!isAsleep && (now - lastActivity > 25000)) {
    isAsleep = true;
    currentGazeX = 0;
    targetGazeX = 0;
    drawEmotion("ASLEEP");
    showText("zZz... Press A");
    tone(WIO_BUZZER, 330, 120);
    return;
  }

  if (isAsleep) return;

  if (abs(targetGazeX - currentGazeX) > 0.2) {
    currentGazeX += (targetGazeX - currentGazeX) * 0.25;
    drawEmotion(currentEmotion, (int)currentGazeX, false);
    delay(16);
  }

  if (now >= nextEyeMove) {
    int options[] = {-18, -9, 0, 0, 9, 18};
    targetGazeX = options[random(0, 6)];
    nextEyeMove = millis() + random(2800, 5500);
  }

  if (now >= nextBlink) {
    drawEmotion(currentEmotion, (int)currentGazeX, true);
    delay(95);
    drawEmotion(currentEmotion, (int)currentGazeX, false);
    nextBlink = millis() + random(3000, 5500);
  }
}

void recordAudio() {
  drawEmotion("LISTENING");
  showText("Listening...");
  tone(WIO_BUZZER, 1000, 80);
  delay(100);

  uint32_t dataSize = DATA_SIZE;
  uint32_t fileSize = dataSize + 36;
  memcpy(wavBuffer, "RIFF", 4);
  memcpy(wavBuffer + 4, &fileSize, 4);
  memcpy(wavBuffer + 8, "WAVEfmt ", 8);
  uint32_t fmtSize = 16; uint16_t audioFmt = 1; uint16_t numChannels = 1;
  uint32_t byteRate = SAMPLE_RATE * 2; uint16_t blockAlign = 2; uint16_t bitsPerSample = 16;
  memcpy(wavBuffer + 16, &fmtSize, 4);
  memcpy(wavBuffer + 20, &audioFmt, 2);
  memcpy(wavBuffer + 22, &numChannels, 2);
  memcpy(wavBuffer + 24, &SAMPLE_RATE, 4);
  memcpy(wavBuffer + 28, &byteRate, 4);
  memcpy(wavBuffer + 32, &blockAlign, 2);
  memcpy(wavBuffer + 34, &bitsPerSample, 2);
  memcpy(wavBuffer + 36, "data", 4);
  memcpy(wavBuffer + 40, &dataSize, 4);

  long sum = 0;
  for (int k = 0; k < 16; k++) {
    sum += analogRead(WIO_MIC);
    delayMicroseconds(50);
  }
  int center = sum / 16;

  unsigned long interval = 1000000 / SAMPLE_RATE;
  for (int i = 0; i < NUM_SAMPLES; i++) {
    unsigned long startMicros = micros();
    int raw = analogRead(WIO_MIC);
    int16_t sample16 = (int16_t)constrain((raw - center) << 5, -32768, 32767);
    wavBuffer[WAV_HEADER_SIZE + i * 2] = (uint8_t)(sample16 & 0xFF);
    wavBuffer[WAV_HEADER_SIZE + i * 2 + 1] = (uint8_t)((sample16 >> 8) & 0xFF);
    while (micros() - startMicros < interval);
  }
  tone(WIO_BUZZER, 600, 80);
}

String sendAudioToGroq() {
  String transcript = transcribeWithGroq();
  if (transcript.startsWith("ERR:")) {
    return "[SAD] " + transcript.substring(4);
  }
  transcript.trim();
  if (transcript.length() == 0) {
    return "[SAD] Did not hear anything";
  }
  return chatWithGroq(transcript);
}

String transcribeWithGroq() {
  WiFiClientSecure client;
  client.setCACert(root_ca);
  client.setTimeout(30000);

  if (!client.connect(host, 443)) {
    return "ERR:Gateway TLS fail";
  }

  String boundary = "----WioBotBoundary7MA4YWxkTrZu0gW";
  String head = "--" + boundary + "\r\n"
                "Content-Disposition: form-data; name=\"model\"\r\n\r\n" +
                String(whisperModel) + "\r\n"
                "--" + boundary + "\r\n"
                "Content-Disposition: form-data; name=\"response_format\"\r\n\r\n"
                "json\r\n"
                "--" + boundary + "\r\n"
                "Content-Disposition: form-data; name=\"file\"; filename=\"audio.wav\"\r\n"
                "Content-Type: audio/wav\r\n\r\n";
  String tail = "\r\n--" + boundary + "--\r\n";

  size_t totalBytes = WAV_HEADER_SIZE + DATA_SIZE;
  size_t contentLength = head.length() + totalBytes + tail.length();
  String path = "/v1/" + String(cfAccountId) + "/" + String(cfGatewayId) + "/groq/audio/transcriptions";

  client.print("POST " + path + " HTTP/1.1\r\n");
  client.print("Host: " + String(host) + "\r\n");
  client.print("Authorization: Bearer " + String(groqApiKey) + "\r\n");
  client.print("cf-aig-authorization: Bearer " + String(cfApiToken) + "\r\n");
  client.print("Content-Type: multipart/form-data; boundary=" + boundary + "\r\n");
  client.print("Content-Length: " + String(contentLength) + "\r\n");
  client.print("Connection: close\r\n\r\n");

  client.print(head);

  size_t offset = 0;
  while (offset < totalBytes) {
    size_t chunkBytes = min((size_t)1024, totalBytes - offset);
    size_t written = client.write(wavBuffer + offset, chunkBytes);
    if (written == 0) {
      client.stop();
      return "ERR:Audio send fail";
    }
    offset += chunkBytes;
    delay(3);
  }

  client.print(tail);
  client.flush();

  unsigned long timeout = millis();
  int thinkStep = 0;
  while (!client.available()) {
    int pos = (int)(sin(thinkStep * 0.25) * 18);
    drawEmotion("THINKING", pos, false);
    thinkStep++;

    if (!client.connected() && !client.available()) {
      client.stop();
      return "ERR:Whisper closed";
    }
    if (millis() - timeout > 30000) {
      client.stop();
      return "ERR:Whisper timeout";
    }
    delay(35);
  }

  String statusLine = client.readStringUntil('\n');
  statusLine.trim();

  while (client.connected()) {
    String line = client.readStringUntil('\n');
    if (line == "\r") break;
  }

  String payload = "";
  timeout = millis();
  while ((client.connected() || client.available()) && (millis() - timeout < 5000)) {
    while (client.available()) {
      char c = client.read();
      payload += c;
      timeout = millis();
    }
  }
  client.stop();

  int firstBrace = payload.indexOf('{');
  int lastBrace = payload.lastIndexOf('}');
  if (firstBrace != -1 && lastBrace > firstBrace) {
    payload = payload.substring(firstBrace, lastBrace + 1);
  }

  DynamicJsonDocument doc(2048);
  if (deserializeJson(doc, payload)) {
    return "ERR:STT " + statusLine;
  }
  if (doc.containsKey("error") || doc.containsKey("errors")) {
    String rawErr = payload;
    rawErr.replace("\n", " ");
    rawErr.replace("\"", "");
    if (rawErr.length() > 110) rawErr = rawErr.substring(0, 110);
    return "ERR:" + rawErr;
  }

  const char* text = doc["text"];
  return text ? String(text) : "ERR:Empty STT";
}

String chatWithGroq(String userText) {
  WiFiClientSecure client;
  client.setCACert(root_ca);
  client.setTimeout(30000);

  if (!client.connect(host, 443)) {
    return "[SAD] Chat TLS fail";
  }

  DynamicJsonDocument reqDoc(1536);
  reqDoc["model"] = chatModel;
  reqDoc["max_tokens"] = 300;
  reqDoc["reasoning_effort"] = "low";
  JsonArray messages = reqDoc.createNestedArray("messages");

  JsonObject sysMsg = messages.createNestedObject();
  sysMsg["role"] = "system";
  sysMsg["content"] = "Reply in the SAME language as the user in at most 12 words using ONLY basic unaccented ASCII characters (no accents, no tildes, no inverted question or exclamation marks, no special symbols). ALWAYS start with one tag: [HAPPY], [SURPRISED], [SAD] or [ANGRY].";

  JsonObject usrMsg = messages.createNestedObject();
  usrMsg["role"] = "user";
  usrMsg["content"] = userText;

  String body;
  serializeJson(reqDoc, body);

  String path = "/v1/" + String(cfAccountId) + "/" + String(cfGatewayId) + "/groq/chat/completions";

  client.print("POST " + path + " HTTP/1.1\r\n");
  client.print("Host: " + String(host) + "\r\n");
  client.print("Authorization: Bearer " + String(groqApiKey) + "\r\n");
  client.print("cf-aig-authorization: Bearer " + String(cfApiToken) + "\r\n");
  client.print("Content-Type: application/json\r\n");
  client.print("Content-Length: " + String(body.length()) + "\r\n");
  client.print("Connection: close\r\n\r\n");
  client.print(body);
  client.flush();

  unsigned long timeout = millis();
  int thinkStep = 0;
  while (!client.available()) {
    int pos = (int)(sin(thinkStep * 0.25) * 18);
    drawEmotion("THINKING", pos, false);
    thinkStep++;

    if (!client.connected() && !client.available()) {
      client.stop();
      return "[SAD] Chat closed";
    }
    if (millis() - timeout > 30000) {
      client.stop();
      return "[SAD] Chat timeout";
    }
    delay(35);
  }

  String statusLine = client.readStringUntil('\n');
  statusLine.trim();

  while (client.connected()) {
    String line = client.readStringUntil('\n');
    if (line == "\r") break;
  }

  String payload = "";
  timeout = millis();
  while ((client.connected() || client.available()) && (millis() - timeout < 5000)) {
    while (client.available()) {
      char c = client.read();
      payload += c;
      timeout = millis();
    }
  }
  client.stop();

  int firstBrace = payload.indexOf('{');
  int lastBrace = payload.lastIndexOf('}');
  if (firstBrace != -1 && lastBrace > firstBrace) {
    payload = payload.substring(firstBrace, lastBrace + 1);
  }

  DynamicJsonDocument resDoc(4096);
  if (deserializeJson(resDoc, payload)) {
    return "[SAD] LLM " + statusLine;
  }
  if (resDoc.containsKey("error") || resDoc.containsKey("errors")) {
    String rawErr = payload;
    rawErr.replace("\n", " ");
    rawErr.replace("\"", "");
    if (rawErr.length() > 110) rawErr = rawErr.substring(0, 110);
    return "[SAD] " + rawErr;
  }

  const char* text = resDoc["choices"][0]["message"]["content"];
  return text ? String(text) : "[SAD] Empty reply";
}

void parseAndDisplay(String fullText) {
  if (fullText.length() == 0) return;

  fullText.trim();
  int startIdx = fullText.indexOf('[');
  int endIdx = fullText.indexOf(']');

  if (startIdx != -1 && endIdx != -1 && endIdx > startIdx) {
    String emotion = fullText.substring(startIdx + 1, endIdx);
    String message = fullText.substring(endIdx + 1);
    message.trim();

    currentEmotion = emotion;
    drawEmotion(currentEmotion, 0, true);
    delay(80);
    drawEmotion(currentEmotion, 0, false);

    playEmotionSound(emotion);
    showText(message);
  } else {
    currentEmotion = "HAPPY";
    drawEmotion(currentEmotion);
    playEmotionSound("HAPPY");
    showText(fullText);
  }
}

void drawEmotion(String emotion, int offsetX, bool blink) {
  faceSprite.fillSprite(0);

  uint16_t activeColor = TFT_CYAN;
  if (emotion == "ASLEEP") activeColor = TFT_DARKGREY;
  else if (emotion == "ANGRY") activeColor = TFT_RED;
  else if (emotion == "SAD") activeColor = TFT_BLUE;
  else if (emotion == "SURPRISED") activeColor = TFT_YELLOW;
  else if (emotion == "LISTENING") activeColor = TFT_GREEN;
  else if (emotion == "THINKING") activeColor = TFT_ORANGE;

  if (emotion == "ASLEEP" || blink) {
    faceSprite.fillRoundRect(65 + offsetX, 82, 55, 8, 4, 1);
    faceSprite.fillRoundRect(200 + offsetX, 82, 55, 8, 4, 1);

    if (emotion == "ASLEEP") {
      faceSprite.setTextColor(1, 0);
      faceSprite.setTextSize(2);
      faceSprite.setCursor(265, 35);
      faceSprite.print("z");
      faceSprite.setTextSize(3);
      faceSprite.setCursor(282, 18);
      faceSprite.print("Z");
    }
    faceSprite.setBitmapColor(activeColor, TFT_BLACK);
    faceSprite.pushSprite(0, 0);
    return;
  }

  if (emotion == "HAPPY") {
    faceSprite.fillRoundRect(65 + offsetX, 50, 55, 65, 22, 1);
    faceSprite.fillRoundRect(200 + offsetX, 50, 55, 65, 22, 1);
    faceSprite.fillCircle(92 + offsetX, 110, 34, 0);
    faceSprite.fillCircle(227 + offsetX, 110, 34, 0);
  } 
  else if (emotion == "SURPRISED") {
    faceSprite.fillCircle(92 + offsetX, 85, 36, 1);
    faceSprite.fillCircle(227 + offsetX, 85, 36, 1);
    faceSprite.fillCircle(92 + (int)(offsetX * 1.3), 85, 14, 0);
    faceSprite.fillCircle(227 + (int)(offsetX * 1.3), 85, 14, 0);
  } 
  else if (emotion == "SAD") {
    faceSprite.fillRoundRect(65 + offsetX, 65, 55, 45, 15, 1);
    faceSprite.fillRoundRect(200 + offsetX, 65, 55, 45, 15, 1);
    faceSprite.fillTriangle(55 + offsetX, 45, 125 + offsetX, 65, 125 + offsetX, 45, 0);
    faceSprite.fillTriangle(265 + offsetX, 45, 195 + offsetX, 65, 195 + offsetX, 45, 0);
  } 
  else if (emotion == "ANGRY") {
    faceSprite.fillRoundRect(65 + offsetX, 60, 55, 50, 10, 1);
    faceSprite.fillRoundRect(200 + offsetX, 60, 55, 50, 10, 1);
    faceSprite.fillTriangle(60 + offsetX, 50, 125 + offsetX, 80, 125 + offsetX, 50, 0);
    faceSprite.fillTriangle(260 + offsetX, 50, 195 + offsetX, 80, 195 + offsetX, 50, 0);
  } 
  else if (emotion == "LISTENING") {
    faceSprite.fillCircle(92, 85, 28, 1);
    faceSprite.fillCircle(227, 85, 28, 1);
    faceSprite.drawCircle(92, 85, 38, 1);
    faceSprite.drawCircle(227, 85, 38, 1);
  } 
  else {
    faceSprite.fillRoundRect(65 + offsetX, 55, 55, 40, 12, 1);
    faceSprite.fillRoundRect(200 + offsetX, 75, 55, 22, 10, 1);
  }

  faceSprite.setBitmapColor(activeColor, TFT_BLACK);
  faceSprite.pushSprite(0, 0);
}

void playEmotionSound(String emotion) {
  if (emotion == "HAPPY") {
    tone(WIO_BUZZER, 880, 90); delay(100);
    tone(WIO_BUZZER, 1175, 90); delay(100);
    tone(WIO_BUZZER, 1568, 160);
  } 
  else if (emotion == "SURPRISED") {
    for (int f = 500; f <= 1500; f += 200) {
      tone(WIO_BUZZER, f, 35); delay(40);
    }
  } 
  else if (emotion == "SAD") {
    tone(WIO_BUZZER, 440, 180); delay(200);
    tone(WIO_BUZZER, 349, 200); delay(220);
    tone(WIO_BUZZER, 293, 350);
  } 
  else if (emotion == "ANGRY") {
    tone(WIO_BUZZER, 180, 120); delay(140);
    tone(WIO_BUZZER, 150, 220);
  } 
  else {
    tone(WIO_BUZZER, 659, 60); delay(80);
    tone(WIO_BUZZER, 587, 60);
  }
}

void showText(String text) {
  tft.fillRect(0, 165, 320, 75, TFT_BLACK);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(10, 175);
  tft.println(text);
}
