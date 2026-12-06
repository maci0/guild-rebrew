#ifndef GAME_TAX_SLOTS_H
#define GAME_TAX_SLOTS_H

typedef struct GM_TAX_SLOTS {
	unsigned char used[6];
	char pad6[2];
	int value[6];
	int amount[6];
} GM_TAX_SLOTS;

int gm_CollectCityTaxOffers(unsigned short id, GM_TAX_SLOTS* slots, unsigned char flags);
int gm_ApplySteuerLaw0aToSlots(unsigned short id, GM_TAX_SLOTS* slots, unsigned char flags);
int gm_CalcLaw0x0dTaxSlot(unsigned short id, GM_TAX_SLOTS* slots, unsigned char flags);
int gm_CalcLaw0x0cTaxSlot(unsigned short id, GM_TAX_SLOTS* slots, unsigned char flags);

#endif
