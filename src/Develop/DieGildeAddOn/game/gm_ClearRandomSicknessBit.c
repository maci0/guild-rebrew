#include "Develop/DieGildeAddOn/game/entity_slot.h"
unsigned short gm_RandomMod(int n);
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
void cm_AppendPacketFieldDelta(int a, int b, int off, unsigned int* v);
void cm_RequestChangeAttribute(void);

/* ADDRESS: GOLDDETL 0x004f3ca0 */
/* ADDRESS: GOLDDE 0x00505ad0 */
int gm_ClearRandomSicknessBit(ENTITY_SLOT* o)
{
	int has[4];
	unsigned int flags;
	unsigned int f;
	int result;
	int i;
	int k;
	int idx;

	result = 0;
	has[0] = 0;
	has[1] = 0;
	has[2] = 0;
	has[3] = 0;
	if ((o->affliction_flags.u32 & 0xe0000) > 0) {
		has[0] = 1;
	}
	if ((o->affliction_flags.u32 & 0x700000) > 0) {
		has[1] = 1;
	}
	if ((o->affliction_flags.u32 & 0x1800000) > 0) {
		has[2] = 1;
	}
	if ((o->affliction_flags.u32 & 0xf00) > 0) {
		has[3] = 1;
	}
	i = gm_RandomMod(4);
	idx = -1;
	for (k = 4; k != 0;) {
		if (has[i] == 1) {
			idx = i;
			break;
		}
		k--;
		i = (i + 1) % 4;
	}
	if (idx == -1) {
		return 0;
	}
	f = o->affliction_flags.u32;
	if (idx == 0) {
		f &= ~0xe0000;
		result = 6;
	}
	else if (idx == 1) {
		f &= ~0x700000;
		result = 7;
	}
	else if (idx == 2) {
		f &= ~0x1800000;
		result = 8;
	}
	else if (idx == 3) {
		f &= ~0xf00;
		result = 3;
	}
	flags = f;
	cm_BeginPacketFieldDelta((char*) o, o->entity_id.s32);
	cm_AppendPacketFieldDelta(4, 1, 0x2c, &flags);
	cm_RequestChangeAttribute();
	return result;
}
