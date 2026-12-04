#ifndef D2_RADIO_SLOT_H
#define D2_RADIO_SLOT_H

/* GOLDTL 0x10058a0 / GOLD 0xf812a0: 8 slots; id is -1 when the slot is free. */
typedef struct {
	int id;
	int b;
} D2_RADIO_SLOT;

extern D2_RADIO_SLOT d2_RadioSlots[8];

#endif
