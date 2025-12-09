#include <Wire.h>
#include <Arduino.h>
#include <Adafruit_PN532.h>
#include "relay.h"
#include "display.h"

extern bool isLocked;
extern int unAunthorized;
extern unsigned long displayTimeout;
extern bool displayOn;
extern unsigned long maxBlinkTime;
extern bool blinkEnabled;
bool authorizedEntry = false;
// Define pins for the PN532 (for I2C)
#define SDA_PIN 8
#define SCL_PIN 9

// Create an instance of the PN532 using I2C
Adafruit_PN532 nfc(SDA_PIN, SCL_PIN);

// List of authorized UIDs
const String authorizedUIDs[] = {"35.65.238.39", "147.250.113.52"};
const int authorizedCount = sizeof(authorizedUIDs) / sizeof(authorizedUIDs[0]);

String tagId = "None", dispTag = "None";
byte nuidPICC[4];

void initRFID()
{
    // Initialize the NFC module
    if (!nfc.begin())
    {
        while (1)
            ; // Halt execution
    }
    nfc.SAMConfig();
}

String tagToString(byte id[4])
{
    String tagId = "";
    for (byte i = 0; i < 4; i++)
    {
        if (i < 3)
            tagId += String(id[i]) + ".";
        else
            tagId += String(id[i]);
    }
    return tagId;
}

bool isAuthorized(String tagId)
{
    for (int i = 0; i < authorizedCount; i++)
    {
        if (tagId == authorizedUIDs[i])
        {
            return true;
        }
    }

    return false;
}

void scanCard()
{
    static bool busy = false; // Track if we're mid-read

    if (busy) {
        // Skip this call to avoid re-entrancy or bus contention
        return;
    }

    busy = true;

    uint8_t success;
    uint8_t uid[7] = {0}; // Buffer to store UID
    uint8_t uidLength = 0;

    // Longer timeout improves stability
    success = nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLength, 50);

    if (!success) {
        busy = false;
        if (!displayOn) {
            displayTimeout = millis() + 30000;
            displayOn = false;
        }
        return;
    }

    displayOn = true;
    blinkEnabled = true;
    maxBlinkTime = millis() + 60000;

    for (uint8_t i = 0; i < uidLength; i++) {
        nuidPICC[i] = uid[i];
    }

    tagId = tagToString(nuidPICC);
    dispTag = tagId;

    if (isAuthorized(tagId))
    {
        authorizedEntry = true;
        Serial.println("Access Granted!");
        const char *message = isLocked ? "Unlocking Car..." : "Locking Car...";
        drawLockScreen(message);
        delay(150);

        if (message == "Unlocking Car...")
        {
            drawLockScreen("Welcome Back Sir!");
        }
        else
        {
            drawLockScreen("Goodbye Sir!");
        }
        toggleLock();
        delay(300); // Reduce delay to avoid locking I2C
        drawDefaultScreen();
    }
    else
    {
        authorizedEntry = false;
        if (unAunthorized > 2)
        {
            drawLockScreen("GET A LIFE!");
            delay(500);
            drawLockScreen("YOU ASKED FOR IT!");
            honk(5);
            delay(1000);
            unAunthorized = 0;
        }
        else
        {
            drawLockScreen("Incorrect Card!");
            delay(300);
            drawLockScreen("Try Again...!");
            delay(300);
            unAunthorized++;
        }
    }

    delay(100); // Give PN532 time to recover
    busy = false;
}
