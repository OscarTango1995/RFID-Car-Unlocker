extern "C"
{
#include "esp_wifi.h"
}
#include <esp_now.h>
#include <WiFi.h>
#include "relay.h"
#include "rfid.h"

extern bool authorizedEntry;
extern bool isLocked;
extern bool triggerPanic;
extern unsigned long panicSetTime;
extern bool panicInvoked;

#define UNLOCK_CMD 0x01
#define LOCK_CMD 0x02
#define TRUNK_RELEASE_CMD 0x03
#define PANIC_CMD 0x04
#define AUTH_CHECK_CMD 0xA6
#define AUTH_ACK_CMD 0xA7
#define DOORS_NOTIFY_CMD 0xA8
#define LOCK_STATUS_REPORT_CMD 0xB1
#define UNAUTHORIZED_ENTRY_CMD 0xFF

struct CommandPacket
{
    uint8_t cmd;
    uint8_t seqNum;
    uint8_t payload;
};

uint8_t immobilizerMac[] = {0x6C, 0xC8, 0x40, 0x07, 0x27, 0x80}; // replace with real MAC

void sendAck(uint8_t command, uint8_t sequence, const uint8_t *mac)
{
    CommandPacket ack = {command, sequence};
    esp_now_send(mac, (uint8_t *)&ack, sizeof(ack));
}

void onDataRecv(const uint8_t *mac, const uint8_t *incomingData, int len)
{
    if (len != sizeof(CommandPacket))
    {
        Serial.println("Invalid packet length");
        return;
    }

    CommandPacket packet;
    memcpy(&packet, incomingData, sizeof(CommandPacket));

    switch (packet.cmd)
    {

    case UNLOCK_CMD:
        Serial.println("unlock car");
        unLockCar();
        sendAck(packet.cmd, packet.seqNum, mac);
        break;
    case LOCK_CMD:
        Serial.println("lock car");
        lockCar();
        sendAck(packet.cmd, packet.seqNum, mac);
        break;
    case TRUNK_RELEASE_CMD:
        Serial.println("unlock trunk");
        unLockTrunk();
        sendAck(packet.cmd, packet.seqNum, mac);
        break;
    case PANIC_CMD:
        Serial.println("panic");
        panic();
        sendAck(packet.cmd, packet.seqNum, mac);
        break;
    case DOORS_NOTIFY_CMD:
        Serial.println("door notify");
        notify(3);
        sendAck(packet.cmd, packet.seqNum, mac);
        break;
    case AUTH_CHECK_CMD:
        sendAck(packet.cmd, packet.seqNum, mac);
        if (authorizedEntry)
        {
            Serial.println("Authorized Entry");
            CommandPacket authorizedPacket{AUTH_ACK_CMD, packet.seqNum};
            sendAck(authorizedPacket.cmd, authorizedPacket.seqNum, mac);
        }
        else
        {
            Serial.println("Un-Authorized Entry");
            CommandPacket unAuhorizedPacket{UNAUTHORIZED_ENTRY_CMD, packet.seqNum};
            sendAck(unAuhorizedPacket.cmd, unAuhorizedPacket.seqNum, mac);
            if (!triggerPanic)
            {
                panicSetTime = millis();
                panic();
                panicInvoked = true;
                triggerPanic = true;
            }
        }
        break;
    case LOCK_STATUS_REPORT_CMD:
        sendAck(packet.cmd, packet.seqNum, mac);
        Serial.println("Lock status request received");
        CommandPacket lockStatusPacket{LOCK_STATUS_REPORT_CMD, packet.seqNum, isLocked};
        sendAck(lockStatusPacket.cmd, lockStatusPacket.seqNum, mac);
        break;
    }
}

void sendLockStatus()
{
    CommandPacket lockStatusPacket = {LOCK_STATUS_REPORT_CMD, 0, isLocked};
    esp_now_send(immobilizerMac, (uint8_t *)&lockStatusPacket, sizeof(lockStatusPacket));
}

void initESPNow()
{
    WiFi.mode(WIFI_STA);
    WiFi.setSleep(false);
    esp_wifi_set_channel(0, WIFI_SECOND_CHAN_NONE);

    if (esp_now_init() != ESP_OK)
    {
        Serial.println("ESP-NOW init failed");
        return;
    }
    esp_now_register_recv_cb(onDataRecv);

    // Add the master's MAC address as a peer
    esp_now_peer_info_t immobilizerPeerInfo = {};
    memcpy(immobilizerPeerInfo.peer_addr, immobilizerMac, 6); // Set master's MAC address
    immobilizerPeerInfo.channel = 0;                          // Use default channel
    immobilizerPeerInfo.encrypt = false;                      // No encryption

    if (esp_now_add_peer(&immobilizerPeerInfo) != ESP_OK)
    {
        Serial.println("Failed to add master peer");
        return;
    }
}

void wifiMacAddress()
{
    Serial.print("Wifi Mac:");
    Serial.println(WiFi.macAddress());
}