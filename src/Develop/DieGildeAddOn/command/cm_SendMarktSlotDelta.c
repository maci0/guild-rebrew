typedef struct {
	unsigned short id;
	char pad2[0xe];
	int f10;
	int f14;
	int f18;
	int f1c;
	float f20;
	float f24;
	float f28;
	float f2c;
	int f30;
	int f34;
	float f38;
	char pad3c[0x44];
} MARKT_SLOT;
/* SIZE 0x80 */

#pragma pack(1)
typedef struct {
	char kind;
	char pad1[0xf];
	unsigned char f10;
	unsigned short f11;
	int f13;
	int f17;
	int f1b;
	float f1f;
	float f23;
	float f27;
	float f2b;
	char pad2f[0x6d];
} MARKT_SLOT_DELTA_MSG;
/* SIZE 0x9c */
#pragma pack()

#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_internal.h"

/* ADDRESS: GOLD 0x004c5710 */
/* ADDRESS: GOLDTL 0x004c61d0 */
/* ADDRESS: GOLDDE 0x004b3a90 */
int cm_SendMarktSlotDelta(MARKT_SLOT* source_slot, unsigned char kind)
{
	MARKT_SLOT slot_delta;
	MARKT_SLOT_DELTA_MSG packet;
	MARKT_SLOT* current_slot;

	current_slot = (MARKT_SLOT*) gm_FindSlotById(kind, source_slot->id);
	slot_delta = *source_slot;
	packet.kind = 0x40;
	slot_delta.f10 -= current_slot->f10;
	slot_delta.f14 -= current_slot->f14;
	slot_delta.f18 -= current_slot->f18;
	slot_delta.f20 -= current_slot->f20;
	slot_delta.f24 -= current_slot->f24;
	slot_delta.f2c -= current_slot->f2c;
	slot_delta.f38 -= current_slot->f38;
	packet.f10 = kind;
	packet.f11 = source_slot->id;
	packet.f13 = slot_delta.f10;
	packet.f17 = slot_delta.f14;
	packet.f1b = slot_delta.f18;
	packet.f1f = slot_delta.f20;
	packet.f23 = slot_delta.f24;
	packet.f27 = slot_delta.f2c;
	packet.f2b = slot_delta.f38;
	return cm_EnqueueClientPacket((struct pkt99*) &packet);
}
