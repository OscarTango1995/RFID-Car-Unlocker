#include <Arduino.h>
#include "relay.h"
#include "esp_now_manager.h"

const int hornRelayPin = 6;     // IN3
const int unLockRelayPin = 4;   // DS1
const int lockRelayPin = 3;     // DS2
const int flasherRelayPin = 5;  // IN2

extern bool isLocked;
extern int lockStatusButtonPin;
extern bool lastButtonState;
const int buzzerPin = 0; // Buzzer connected to GPIO 21
extern bool isStarted;
extern bool isLock;
static bool skipLockCheck = false;
extern bool carUnlocked;
extern bool authorizedEntry;

void initRelays()
{
    pinMode(hornRelayPin, OUTPUT);
    digitalWrite(hornRelayPin, HIGH); // Turn relay off initially
    pinMode(unLockRelayPin, OUTPUT);
    digitalWrite(unLockRelayPin, LOW); // Turn relay off initially
    pinMode(lockRelayPin, OUTPUT);
    digitalWrite(lockRelayPin, LOW); // Turn relay off initially
    pinMode(flasherRelayPin, OUTPUT);
    digitalWrite(flasherRelayPin, HIGH); // Turn relay off initially

}

void determineLockStatus(int status)
{
    if (status == HIGH) // locked
    {
        flash(2);
        isLocked = true;
        carUnlocked = false;
        sendLockStatus();
    }
    else
    {
        // notify(2);
        flash(3); // un-locked
        isLocked = false;
        carUnlocked = true;
        sendLockStatus();
    }
}

void honk(int count)
{
    for (int i = 0; i < count; i++)
    {
        digitalWrite(hornRelayPin, LOW);    // Turn relay on
        digitalWrite(flasherRelayPin, LOW); // Turn relay on
        delay(1000);
        digitalWrite(hornRelayPin, HIGH);    // Turn relay off
        digitalWrite(flasherRelayPin, HIGH); // Turn relay off
        delay(1000);
    }
}

void notify(int count)
{
    for (int i = 0; i < count; i++)
    {
        digitalWrite(hornRelayPin, LOW); // Turn relay on
        delay(100);
        digitalWrite(hornRelayPin, HIGH); // Turn relay off
        delay(100);
    }
}

void flash(int count)
{
    for (int i = 0; i < count; i++)
    {
        digitalWrite(flasherRelayPin, LOW);  // Turn relay on
        delay(500);                          // Delay for visibility
        digitalWrite(flasherRelayPin, HIGH); // Turn relay off
        delay(500);                          // Pause between flashes
    }
}

void panic()
{
    honk(5);
    flash(3);
}

void lockCar()
{
    if (carUnlocked)
    {
        skipLockCheck = true;
        digitalWrite(lockRelayPin, HIGH); // Turn relay on
        delay(500);
        digitalWrite(lockRelayPin, LOW); // Turn relay off
        flash(2);
        statusButtonPin();
        isLocked = true;
        authorizedEntry=false;
        sendLockStatus();
    }
}

void unLockCar()
{
    if (!carUnlocked)
    {
        skipLockCheck = true;
        digitalWrite(unLockRelayPin, HIGH); // Turn relay on
        delay(500);
        digitalWrite(unLockRelayPin, LOW); // Turn relay off
        flash(3);
        isLocked = false;
        statusButtonPin();
        sendLockStatus();
    }
}

void toggleLock()
{
    int currentButtonState = digitalRead(lockStatusButtonPin);
    if (currentButtonState == LOW) // unlocked
    {
        lockCar();
    }
    else
    {
        unLockCar();
    }
}

void statusButtonPin() // check actual status button pin status
{
    int currentButtonState = digitalRead(lockStatusButtonPin);
    if (currentButtonState == LOW) // unlocked
    {
        isLocked = false;
        carUnlocked = true;
    }
    else
    {
        isLocked = true;
        carUnlocked = false;
    }
}

void remoteFollowMeLights(bool isStarted)
{
    int currentButtonState = digitalRead(lockStatusButtonPin);
    // Serial.printf("Current btn state:%d - isLock:%d\n", currentButtonState, isLock);
    if (currentButtonState != lastButtonState)
    {
        if (!isStarted && !skipLockCheck)
        {
            determineLockStatus(currentButtonState);
        }

        lastButtonState = currentButtonState;
        skipLockCheck = false;
    }

    if (currentButtonState == HIGH) // locked
    {
        isLock = true;
    }
    else
    {
        isLock = false;
    }
}
