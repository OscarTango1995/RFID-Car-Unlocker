#ifndef RFID_H
#define RFID_H

void initRFID();
bool isAuthorized(byte *uid, byte uidSize);
void scanCard();

#endif // RFID_H