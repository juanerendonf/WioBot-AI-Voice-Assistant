# WioBot — Multimodal AI Voice Assistant for Seeed Wio Terminal

**WioBot** turns the **Seeed Wio Terminal** (SAMD51 + RTL8720DN Wi-Fi) into a standalone, expressive desktop voice assistant with animated eyes, synthesized buzzer audio feedback, and real-time voice conversation across **three AI providers**:

* **Google Gemini** (`wiobot-gemini.ino`) — Direct HTTPS connection, native audio understanding (`gemini-2.5-flash`), free tier available.
* **Groq** (`wiobot-groq.ino`) — Ultra-fast Speech-to-Text (`whisper-large-v3-turbo`) + LLM (`openai/gpt-oss-20b`) routed via **Cloudflare AI Gateway**, free tier available.
* **OpenAI** (`wiobot-openai.ino`) — Native multimodal audio (`gpt-audio-mini`) routed via **Cloudflare AI Gateway**, requires prepaid OpenAI API credits.

## Preview

| Idle / Happy | Listening |
| :---: | :---: |
| ![WioBot Idle Happy](assets/wiobot-idle-happy.gif) | ![WioBot Listening](assets/wiobot-listening.gif) |

## Repository Structure

```text
WioBot-Voice-Assistant/
├── README.md
├── assets/
│   ├── wiobot-idle-happy.gif
│   └── wiobot-listening.gif
├── wiobot-gemini/
│   └── wiobot-gemini.ino
├── wiobot-groq/
│   └── wiobot-groq.ino
└── wiobot-openai/
    └── wiobot-openai.ino
```

---

## Features

* **Built-in Hardware Only:** Uses the onboard microphone (`WIO_MIC`), top button **A** (`WIO_KEY_A`), LCD screen (`TFT_eSPI`), and buzzer (`WIO_BUZZER`) — no external modules required.
* **Expressive Animated Face:** Smooth eye movement, natural blinking, idle sleep mode (`zZz...`), and color-coded facial expressions (`HAPPY`, `SURPRISED`, `SAD`, `ANGRY`, `LISTENING`, `THINKING`, `ASLEEP`) paired with custom melodies.
* **Multilingual & ASCII-Safe Output:** Automatically detects the spoken language and enforces unaccented ASCII responses so every character renders cleanly on the standard `TFT_eSPI` bitmap font.
* **Low-RAM Streaming Upload:** Captures 3.5 seconds of 10 kHz 16-bit PCM WAV audio (70 KB) and streams it in chunks over TLS without exhausting the SAMD51's 192 KB SRAM.

---

## Provider Comparison & Architecture

| Variant | Sketch File | Connection Path | Models Used | API Cost |
| :--- | :--- | :--- | :--- | :--- |
| **Google Gemini** | `wiobot-gemini/wiobot-gemini.ino` | **Direct** (`generativelanguage.googleapis.com`) | `gemini-2.5-flash` (native audio) | Free tier |
| **Groq** | `wiobot-groq/wiobot-groq.ino` | **Cloudflare AI Gateway** (`/groq/...`) | `whisper-large-v3-turbo` + `openai/gpt-oss-20b` | Free tier |
| **OpenAI** | `wiobot-openai/wiobot-openai.ino` | **Cloudflare AI Gateway** (`/openai/...`) | `gpt-audio-mini` (native audio) | Pay-as-you-go |

### Why OpenAI and Groq Require Cloudflare AI Gateway on Wio Terminal

The Wio Terminal's Wi-Fi coprocessor (**Realtek RTL8720DN**) runs an older `mbedTLS` stack that fails the TLS handshake directly against `api.openai.com` and `api.groq.com` due to modern elliptic-curve cipher suites and certificate chains.

**Cloudflare AI Gateway** solves this cleanly without needing an external proxy server:
1. `gateway.ai.cloudflare.com` terminates TLS using a cipher suite and **Google Trust Services (`GTS Root R1`)** root certificate fully supported by the RTL8720DN.
2. Cloudflare forwards the authenticated request over modern TLS to OpenAI or Groq and logs latency, tokens, and errors in your dashboard.

---

## Prerequisites

### 1. Hardware & Firmware
* **Seeed Wio Terminal** with updated **RTL8720DN Wi-Fi firmware** (`v2.1.x` or newer).
* **Arduino IDE** with **Seeed SAMD Boards** installed (`Tools > Board > Seeeduino Wio Terminal`).

### 2. Required Arduino Libraries
Install via Arduino Library Manager:
* `TFT_eSPI` (included with Seeed Wio Terminal board package)
* `Seeed_Arduino_rpcWiFi`
* `Seeed_Arduino_rpcUnified`
* `Seeed_Arduino_mbedtls`
* `ArduinoJson` (v6.x or v7.x)

---

## Setting Up Cloudflare AI Gateway (Required for OpenAI & Groq)

If you use `wiobot-gemini.ino`, **skip this section** — Gemini connects directly.

For `wiobot-openai.ino` and `wiobot-groq.ino`, configure a free Cloudflare AI Gateway once:

1. **Create an AI Gateway:**
   * Log in to the [Cloudflare Dashboard](https://dash.cloudflare.com/).
   * Go to **AI > AI Gateway** and click **Create Gateway**.
   * Set the Gateway name to `wiobot` (or update `cfGatewayId` in the sketch to match).
   * Copy your **Cloudflare Account ID** (32-character hex string shown in the dashboard URL or right sidebar).

2. **Configure Gateway Authentication (`cf-aig-authorization`):**
   * In **AI > AI Gateway > wiobot > Settings**, check whether **Authenticated Gateway** is enabled:
     * **Recommended (Secure):** Keep **Authenticated Gateway** **ON**, create a Cloudflare API Token under **My Profile > API Tokens** with permission **Account > AI Gateway > Run**, and paste it into `cfApiToken`.
     * **Alternative (Open):** Turn **Authenticated Gateway** **OFF** and remove the `cf-aig-authorization` header line from the sketch.
   * *(Optional)* Enable **Log requests and responses** in **Settings** to inspect full JSON payloads and debug model/billing errors in real time.

3. **Provider Endpoints Used by the Sketches:**
   * **Groq Speech-to-Text:** `POST https://gateway.ai.cloudflare.com/v1/{cfAccountId}/{cfGatewayId}/groq/audio/transcriptions`
   * **Groq Chat Completions:** `POST https://gateway.ai.cloudflare.com/v1/{cfAccountId}/{cfGatewayId}/groq/chat/completions`
   * **OpenAI Chat Completions:** `POST https://gateway.ai.cloudflare.com/v1/{cfAccountId}/{cfGatewayId}/openai/chat/completions`
   * Both sketches pass your provider API key directly (`Authorization: Bearer ...`) in pass-through mode—you do **not** need to store OpenAI or Groq keys inside Cloudflare Secrets Store.

---

## Provider-Specific Notes

### Google Gemini (`wiobot-gemini.ino`)
* Get a free API key from [Google AI Studio](https://aistudio.google.com/apikey).
* Uses `gemini-2.5-flash` with `"thinkingConfig": {"thinkingBudget": 0}` and `"maxOutputTokens": 300` so the model responds immediately without spending output tokens on internal reasoning.

### Groq (`wiobot-groq.ino`)
* Get a free API key (`gsk_...`) from [Groq Console](https://console.groq.com/keys).
* **Two-step pipeline:** First transcribes the WAV file with `whisper-large-v3-turbo`, then generates the reply with `openai/gpt-oss-20b`.
* **Reasoning model tuning:** Because `openai/gpt-oss-20b` is a reasoning model, `max_tokens` is set to `300` with `"reasoning_effort": "low"` so reasoning tokens never truncate the final reply.
* Verify in [Groq Console > Settings > Limits](https://console.groq.com/settings/limits) that both `whisper-large-v3-turbo` and `openai/gpt-oss-20b` are enabled in your project.

### OpenAI (`wiobot-openai.ino`)
* Get an API key (`sk-...`) from [OpenAI Platform](https://platform.openai.com/api-keys).
* Uses `gpt-audio-mini` (`modalities: ["text"]`, `max_completion_tokens: 150`) to process the base64-encoded WAV audio in a single request.
* **Billing requirement:** OpenAI does not provide free API credits; ensure you have a positive prepaid credit balance under **Settings > Billing** and `gpt-audio-mini` enabled under **Settings > Limits**.

---

## Quick Start

1. Open the `.ino` sketch for your chosen provider (`wiobot-gemini`, `wiobot-groq`, or `wiobot-openai`).
2. Fill in your credentials at the top of the file:
   ```cpp
   const char* ssid = "YOUR_WIFI_SSID";
   const char* password = "YOUR_WIFI_PASSWORD";
   // Plus your provider API key and (for Groq/OpenAI) cfAccountId & cfApiToken
   ```
3. Select **Seeeduino Wio Terminal** in Arduino IDE and click **Upload**.
4. Wait for the happy cyan eyes and `"Press A to speak"` prompt.
5. Press the top-left button (**A**), speak for up to 3.5 seconds after the high beep, and wait for WioBot's reply.

---

## License

MIT License — feel free to fork, modify, and build upon this project.
