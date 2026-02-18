#include <Arduino.h>
#include <BleKeyboard.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define BUTTON1 4      // D4 -> Browser
#define BUTTON2 5      // D5 -> Spotify
#define LED_PIN 2      // onboard LED

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
BleKeyboard bleKeyboard("ESP32 StreamDeck", "Devanshu", 100);

bool lastButton1State = HIGH;
bool lastButton2State = HIGH;

void showMessage(const char* line1, const char* line2 = "", const char* line3 = "") {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 10);
  display.println(line1);
  display.println(line2);
  display.println(line3);
  display.display();
}

void setup() {
  Serial.begin(115200);

  pinMode(BUTTON1, INPUT_PULLUP);
  pinMode(BUTTON2, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH); 

  Wire.begin(21, 22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found");
    while (true);
  }

  showMessage("ESP32 StreamDeck", "Waiting for BT...");

  bleKeyboard.begin();
}

void loop() {
  if (bleKeyboard.isConnected()) {

    showMessage("Connected!", "D4: Browser", "D5: Spotify");

    bool button1State = digitalRead(BUTTON1);
    bool button2State = digitalRead(BUTTON2);

    if (lastButton1State == HIGH && button1State == LOW) {
      Serial.println("Opening Browser");

      digitalWrite(LED_PIN, LOW); 
      showMessage("Opening Browser...", "LeetCode", "ChatGPT & YouTube");

      bleKeyboard.press(KEY_LEFT_CTRL);
      bleKeyboard.press(KEY_LEFT_ALT);
      bleKeyboard.press(KEY_LEFT_SHIFT);

      bleKeyboard.press('k');
      delay(100);
      bleKeyboard.releaseAll();

      delay(1000);
    }

    if (lastButton2State == HIGH && button2State == LOW) {
      Serial.println("Opening Spotify");

      digitalWrite(LED_PIN, LOW); 
      showMessage("Opening Spotify...");

      bleKeyboard.press(KEY_LEFT_CTRL);
      bleKeyboard.press(KEY_LEFT_ALT);
      bleKeyboard.press(KEY_LEFT_SHIFT);
      bleKeyboard.press('j');
      delay(100);
      bleKeyboard.releaseAll();

      delay(1000);
    }

    if (button1State == HIGH && button2State == HIGH) {
      digitalWrite(LED_PIN, HIGH); 
    }

    lastButton1State = button1State;
    lastButton2State = button2State;
  }
  else {
    showMessage("Waiting for", "Bluetooth...");
  }

  delay(100);
}
