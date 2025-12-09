#ifndef RELAY_H
#define RELAY_H

void initRelays();
void lockCar();
void unLockCar();
void toggleLock();
void handleFollowMeLights();
void turnFollowMeLightsOn();
void remoteFollowMeLights(bool isStarted);
void flash(int count);
void honk(int count);
void determineLockStatus(int status);
void unLockTrunk();
void notify(int count);
void panic();
void statusButtonPin();
#endif // RELAY_H