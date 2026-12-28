#ifndef GAME_TAX_SLOTS_H
#define GAME_TAX_SLOTS_H

typedef struct GM_TAX_SLOTS {
	unsigned char used[6];
	char pad6[2];
	int value[6];
	int amount[6];
} GM_TAX_SLOTS;

int sim_BillTax(unsigned short id, GM_TAX_SLOTS* slots, unsigned char flags);
int sim_BillGildenSteuer(unsigned short id, GM_TAX_SLOTS* slots, unsigned char flags);
int sim_BillErbschaftSteuer(unsigned short id, GM_TAX_SLOTS* slots, unsigned char flags);
int sim_BillZoll(unsigned short id, GM_TAX_SLOTS* slots, unsigned char flags);

#endif
