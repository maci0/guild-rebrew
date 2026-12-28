#ifndef CLIENT_ACTIONS_H
#define CLIENT_ACTIONS_H

extern unsigned char gm_ActiveTownIndex;
extern char* gm_CityEntity;

char* gm_FindPublicTreasury(int modus);
int am_ExecBuergermeister(char* objekt, char* ziel, char* aktion);

#endif
