#include <Arduino.h>
#include "esp_pm.h"
#include "display.h"
#include "relay.h"
#include "rfid.h"
#include "esp_now_manager.h"

bool isLocked = false;
bool isLock = false;
unsigned long autoLockTimeout = 15000;
int lockStatusButtonPin = 20;
bool lastButtonState = HIGH; // Assume the button starts unpressed (HIGH)
int unAunthorized = 0;       // Counter for unauthorized attempts
bool displayOn = true;
unsigned long displayTimeout = 30000;
unsigned long deactivatedTimeout = 60000;
const int ledPin = 7;
unsigned long previousMillis = 0;
const unsigned long interval = 750;
bool ledState = LOW;
static bool isStarted = true;
unsigned long maxBlinkTime = 3600000;
bool blinkEnabled = true;
unsigned long startMillis = 0;
bool carUnlocked = true;
unsigned long lastScanTime = 0;
const unsigned long scanInterval = 200;
bool triggerPanic = false;
bool panicInvoked=false;
unsigned long panicSetTime = 0;

void blinkLED()
{
  unsigned long currentMillis = millis();
  if (currentMillis - startMillis >= maxBlinkTime)
  {
    blinkEnabled = false;
    digitalWrite(ledPin, LOW);
    return;
  }

  if (isLock && blinkEnabled)
  {
    if (currentMillis - previousMillis >= interval)
    {
      previousMillis = currentMillis;
      ledState = !ledState;
      digitalWrite(ledPin, ledState);
    }
  }
  else
  {
    digitalWrite(ledPin, LOW);
    ledState = LOW;
  }
}

void setup()
{
  Serial.begin(9600);
  while (!Serial)
  {
    delay(10);
  }

  esp_pm_config_esp32c3_t pm_config = {
      .max_freq_mhz = 160,
      .min_freq_mhz = 160,
      .light_sleep_enable = false};
  esp_pm_configure(&pm_config);

  pinMode(ledPin, OUTPUT);
  initDisplay();
  initRFID();
  delay(300);
  initESPNow();
  initRelays();
  pinMode(lockStatusButtonPin, INPUT_PULLUP);
  delay(300);
  drawDefaultScreen();
}

void loop()
{
  blinkLED();
  unsigned int currentMillis = millis();
  if (currentMillis > displayTimeout && displayOn)
  {
    blankDisplay();
    displayOn = false;
  }

  if (millis() - lastScanTime > scanInterval)
  {
    lastScanTime = millis();
    scanCard();
  }

  remoteFollowMeLights(isStarted);

  if (isStarted)
  {
    isStarted = false;
  }

  statusButtonPin();
     
  if (panicInvoked && millis() - panicSetTime >= 30000)
  {
    triggerPanic = false;
    panicInvoked=false;
  }
}
