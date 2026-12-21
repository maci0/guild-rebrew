/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"

#include "Develop/DieGildeAddOn/game/he_action_record.h"
/* clang-format on */
int gm_ResolveEntityById(char**, int, int, int);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int gm_GetBuildingBonusTier(int);
unsigned short gm_RandomMod(int);
float gm_CalcEntityFavor(unsigned int, unsigned int, unsigned int);
int io_FormatTextBuffer(char*, int, int, int, int);
int he_PostEntityMessage(int, int, char*, int, int, char*);
int cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);

/* ADDRESS: GOLD 0x005744b0 */
/* ADDRESS: GOLDTL 0x0057c9f0 */
/* ADDRESS: GOLDDETL 0x00562820 */
/* ADDRESS: GOLDDE 0x005741f0 */
void he_AwardEvent0a0Bonus(char* action)
{
	char buf[512];
	int handle;
	int bonus;
	float radius;
	unsigned int level;
	int kind;
	int count;
	int found;
	int total;
	ENTITY_SLOT* ent;
	char* p;

	gm_ResolveEntityById(&handle, 0, 0, ((HE_ACTION_RECORD*) action)->f_10);
	if (handle == 0) {
		return;
	}
	ent = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->owner);
	if (ent == 0) {
		return;
	}
	kind = gm_GetBuildingBonusTier(handle);
	if (kind == 3) {
		int base;
		int bonusMod;
		level = ((HE_ACTION_RECORD*) action)->f_ac.s32;
		base = 0;
		bonusMod = 0;
		if (level < 4) {
			base = 0x14;
			bonusMod = -0xf;
		}
		else if (level < 7) {
			base = 0xa;
			bonusMod = -5;
		}
		bonus = bonusMod + 0x19;
		radius = (float) base + 40.0f;
		count = (gm_RandomMod(0x18) + 0xf) * 32;
	}
	else if (kind == 2) {
		int base;
		int bonusMod;
		level = ((HE_ACTION_RECORD*) action)->f_ac.s32;
		base = 0;
		bonusMod = 0;
		if (level < 4) {
			base = 0xa;
			bonusMod = -5;
		}
		radius = (float) base + 50.0f;
		bonus = bonusMod + 0xf;
		count = (gm_RandomMod(0x10) + 0xc) * 32;
	}
	else {
		radius = 70.0f;
		bonus = 0xa;
		count = (gm_RandomMod(8) + 0xa) * 32;
	}
	found = 0;
	for (p = gm_EntitySlotTable; (int) p < (int) (gm_EntitySlotTable + 0x65400); p += 0x21c) {
		if (*(unsigned short*) p != 0xffff && p != (char*) ent && *(unsigned char*) (p + 2) < 0xa &&
			radius < gm_CalcEntityFavor(ent->entity_index.u16, *(unsigned short*) p, 1)) {
			found++;
		}
	}
	found += bonus;
	total = found * count;
	io_FormatTextBuffer(buf, 0x41fa, handle, found, total);
	he_PostEntityMessage(ent->entity_id.s32, -1, buf, 1, 0x5fa, 0);
	cm_RequestTransferCurrencyNoKill(ent->entity_id.s32, -1, gm_ActiveTownIndex, total);
}
