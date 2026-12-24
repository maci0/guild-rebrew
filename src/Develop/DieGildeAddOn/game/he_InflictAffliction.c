#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
unsigned short gm_RandomMod(int n);
float gm_RandomFloat01(void);
int gm_GetKindRecord(int type, int* out);
void cm_BeginPacketFieldDelta(char* off, int v);
void cm_AppendPacketFieldDelta(int a, int b, int off, int* v);
void cm_RequestChangeAttribute(void);

/* ADDRESS: GOLDTL 0x0057a890 */
/* ADDRESS: GOLD 0x005723f0 */
/* ADDRESS: GOLDDETL 0x005606f0 */
/* ADDRESS: GOLDDE 0x005720f0 */
int he_InflictAffliction(ENTITY_SLOT* off, float chance, int kind, float* out)
{
	int type;
	int other;
	int result;
	int flags;
	int value;
	struct {
		int unknown00;
		float damage;
		int count;
	} rec;
	int x;
	int damage;
	float f;

	type = 0;
	other = 0;
	if (!(gm_RandomFloat01() >= chance)) {
		if (kind == 2) {
			if ((off->affliction_flags.s32 & 0xf0) == 0) {
				type = 2;
			}
			if ((off->affliction_flags.s32 & 0xf00) == 0) {
				other = 3;
			}
		}
		else if (kind == 1) {
			if ((off->affliction_flags.s32 & 0x3000) == 0) {
				type = 4;
			}
			if ((off->affliction_flags.s32 & 0x1c000) == 0) {
				other = 5;
			}
		}
		else {
			if ((off->affliction_flags.s32 & 0xe0000) == 0) {
				type = 6;
			}
			other = gm_RandomMod(2) ? 7 : 8;
			if ((off->affliction_flags.s32 & 0x1800000) != 0 && other == 8) {
				other = 0;
			}
			if ((off->affliction_flags.s32 & 0x700000) != 0 && other == 7) {
				other = 0;
			}
		}
		if (type != 0) {
			if (other != 0) {
				result = gm_RandomMod(2) ? type : other;
			}
			else {
				result = type;
			}
		}
		else if (other != 0) {
			result = other;
		}
		else {
			return 0;
		}
		flags = off->affliction_flags.s32;
		if (!gm_GetKindRecord(result, (int*) &rec)) {
			return result;
		}
		x = gm_RandomMod(rec.count);
		damage = rec.damage * x;
		if (x == 0) {
			return result;
		}
		if (result == 2) {
			flags ^= ((x << 4) ^ flags) & 0xf0;
		}
		else if (result == 3) {
			flags ^= ((x << 8) ^ flags) & 0xf00;
		}
		else if (result == 4) {
			flags ^= ((x << 12) ^ flags) & 0x3000;
		}
		else if (result == 5) {
			flags ^= ((x << 14) ^ flags) & 0x1c000;
		}
		else if (result == 6) {
			flags ^= ((x << 17) ^ flags) & 0xe0000;
		}
		else if (result == 7) {
			flags ^= ((x << 20) ^ flags) & 0x700000;
		}
		else if (result == 8) {
			flags ^= ((x << 23) ^ flags) & 0x1800000;
		}
		else if (result == 9) {
			flags ^= ((x << 25) ^ flags) & 0x1e000000;
		}
		value = flags;
		cm_BeginPacketFieldDelta((char*) off, off->entity_id.s32);
		cm_AppendPacketFieldDelta(4, 1, 0x2c, &value);
		cm_RequestChangeAttribute();
		f = gm_ApplyEntityHealthDelta(off->entity_index.u16, -damage);
		if (out != 0) {
			*out = f;
		}
		return result;
	}
	return 0;
}
