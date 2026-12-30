#include <TFT_eSPI.h>
#include <rpcWiFi.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>

// --- CREDENTIALS (Fill in your details here) ---
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
const char* openaiApiKey = "YOUR_OPENAI_API_KEY";
const char* host = "api.openai.com";
const char* model = "gpt-4o-mini-audio-preview";

// --- FULL ROOT CERTIFICATE ISRG ROOT X1 (Let's Encrypt / api.openai.com) ---
const char* root_ca = \
"-----BEGIN CERTIFICATE-----\n" \
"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\n" \
"-----END CERTIFICATE-----\n";

// --- AUDIO CONFIGURATION (3.5 sec at 10000 Hz, 16-bit linear PCM mono = 70 KB) ---
const int SAMPLE_RATE = 10000;
const int NUM_SAMPLES = 35000; // 3.5 seconds at 10000 Hz
const int DATA_SIZE = NUM_SAMPLES * 2;
const int WAV_HEADER_SIZE = 44;
uint8_t wavBuffer[WAV_HEADER_SIZE + DATA_SIZE];

const char b64_alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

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
size_t encodeBase64(const uint8_t* input, size_t length, char* output);
String sendAudioToOpenAI();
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

    String response = sendAudioToOpenAI();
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

size_t encodeBase64(const uint8_t* input, size_t length, char* output) {
  size_t i = 0, j = 0;
  while (i < length) {
    uint32_t octet_a = i < length ? input[i++] : 0;
    uint32_t octet_b = i < length ? input[i++] : 0;
    uint32_t octet_c = i < length ? input[i++] : 0;
    uint32_t triple = (octet_a << 0x10) + (octet_b << 0x08) + octet_c;

    output[j++] = b64_alphabet[(triple >> 3 * 6) & 0x3F];
    output[j++] = b64_alphabet[(triple >> 2 * 6) & 0x3F];
    output[j++] = (i > length + 1) ? '=' : b64_alphabet[(triple >> 1 * 6) & 0x3F];
    output[j++] = (i > length) ? '=' : b64_alphabet[(triple >> 0 * 6) & 0x3F];
  }
  output[j] = '\0';
  return j;
}

String sendAudioToOpenAI() {
  WiFiClientSecure client;
  client.setCACert(root_ca);
  client.setTimeout(30000);

  if (!client.connect(host, 443)) {
    return "[SAD] No connection";
  }

  size_t totalBytes = WAV_HEADER_SIZE + DATA_SIZE;
  size_t base64Len = 4 * ((totalBytes + 2) / 3);

  String jsonPrefix = "{\"model\":\"" + String(model) + "\",\"modalities\":[\"text\"],\"messages\":[{\"role\":\"user\",\"content\":[{\"type\":\"text\",\"text\":\"Listen to the audio, detect the language spoken, and reply in that SAME language in at most 12 words using ONLY basic unaccented ASCII characters (no accents, no tildes, no special symbols). ALWAYS start with one tag: [HAPPY], [SURPRISED], [SAD] or [ANGRY].\"},{\"type\":\"input_audio\",\"input_audio\":{\"data\":\"";
  String jsonSuffix = "\",\"format\":\"wav\"}}]}]}";

  size_t contentLength = jsonPrefix.length() + base64Len + jsonSuffix.length();

  client.print("POST /v1/chat/completions HTTP/1.1\r\n");
  client.print("Host: " + String(host) + "\r\n");
  client.print("Authorization: Bearer " + String(openaiApiKey) + "\r\n");
  client.print("Content-Type: application/json\r\n");
  client.print("Content-Length: " + String(contentLength) + "\r\n");
  client.print("Connection: close\r\n\r\n");

  client.print(jsonPrefix);

  char b64Chunk[684];
  size_t offset = 0;
  while (offset < totalBytes) {
    size_t chunkBytes = min((size_t)510, totalBytes - offset);
    size_t encodedLen = encodeBase64(wavBuffer + offset, chunkBytes, b64Chunk);
    size_t written = client.write((const uint8_t*)b64Chunk, encodedLen);
    if (written == 0) {
      client.stop();
      return "[SAD] Send error";
    }
    offset += chunkBytes;
    delay(4);
  }

  client.print(jsonSuffix);

  unsigned long timeout = millis();
  int thinkStep = 0;
  while (!client.available()) {
    int pos = (int)(sin(thinkStep * 0.25) * 18);
    drawEmotion("THINKING", pos, false);
    thinkStep++;

    if (millis() - timeout > 35000) {
      client.stop();
      return "[SAD] Request timed out";
    }
    delay(35);
  }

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

  DynamicJsonDocument responseDoc(4096);
  if (deserializeJson(responseDoc, payload) || responseDoc.containsKey("error")) {
    return "[SAD] Try again";
  }

  const char* text = responseDoc["choices"][0]["message"]["content"];
  return text ? String(text) : "[SAD] Did not catch that";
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
