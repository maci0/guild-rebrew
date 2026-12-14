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
int cm_SendMarktSlotDelta(MARKT_SLOT* e, unsigned char kind)
{
	MARKT_SLOT l;
	MARKT_SLOT_DELTA_MSG m;
	MARKT_SLOT* s;

	s = (MARKT_SLOT*) gm_FindSlotById(kind, e->id);
	l = *e;
	m.kind = 0x40;
	l.f10 -= s->f10;
	l.f14 -= s->f14;
	l.f18 -= s->f18;
	l.f20 -= s->f20;
	l.f24 -= s->f24;
	l.f2c -= s->f2c;
	l.f38 -= s->f38;
	m.f10 = kind;
	m.f11 = e->id;
	m.f13 = l.f10;
	m.f17 = l.f14;
	m.f1b = l.f18;
	m.f1f = l.f20;
	m.f23 = l.f24;
	m.f27 = l.f2c;
	m.f2b = l.f38;
	return cm_EnqueueClientPacket((struct pkt99*) &m);
}
