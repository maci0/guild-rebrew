#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_data.h"

#include <stdlib.h>
typedef struct F8 {
	unsigned int mask;
	int b;
} F8;
/* SIZE 0x8 */
/* role and slot records copied by srv_GetEntityOfficeSlot */
typedef struct OfficeRecord {
	int v[6];
} OfficeRecord;
/* SIZE 0x18 */
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
int gm_ResolveEntityById(void*, int, int, int);
#include "Develop/DieGildeAddOn/game/entity_record.h"
unsigned short gm_RandomMod(int);
int gm_CalcPersonWealth(unsigned short);
void cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
void cm_BeginPacketFieldDelta(void*, int);
void cm_AppendPacketFieldDelta(int, int, int, void*);
void cm_AppendPacketFieldValue(int, int, int, void*);
void cm_RequestChangeAttribute(void);
unsigned int gm_FindEntityCandidatesInRange(
	unsigned short* actor,
	unsigned int requestedCount,
	unsigned int* queryFlags,
	float minimumScore,
	float maximumScore,
	unsigned short* outIds
);
int srv_GetEntityOfficeSlot(void*, void*, void*);
void amt_SendOfficeCommand(void*, int, int, int, int);
void he_PostEntityMessage(int, int, char*, int, int, char*);
void io_FormatTextBuffer(char*, int, ...);
#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDTL 0x005d9000 */
/* ADDRESS: GOLDDETL 0x005ba860 */
/* ADDRESS: GOLDDE 0x005ccc10 */
void gm_ApplyMiracleEffect(char* actor, int mode)
{
	unsigned char* e = (unsigned char*) actor;
	char msg[0x400];
	char t1[0x400];
	char t2[0x400];
	char t4[0x400];
	char t3[0x400];
	unsigned char* ent;
	ENTITY_RECORD* best;
	int found;
	char delta;
	int i;
	int score;

	if (mode < 0 || mode > 5) {
		return;
	}
	io_FormatTextBuffer(msg, 0x1df7, *(unsigned short*) e);
	if (mode == 0) {
		F8 f;
		int v;
		int r;

		f.mask = 0x80;
		f.b = 0;
		if (((int (*)(void*, int, F8, float, float, int*)) ai_FindEntityInFavorRange)(e, 2, f, 0.0f, 100.0f, &found) ==
			0) {
			return;
		}
		gm_ResolveEntityById(&ent, 0, 0, found);
		best = &((ENTITY_RECORD*) gm_EntitySlotTable)[((BUILDING_RECORD*) ent)->slot_index.u16];
		v = gm_CalcPersonWealth(best->entity_index);
		r = gm_RandomMod(3) + 2;
		score = ((double) r * ((double) v * 0.01));
		cm_RequestTransferCurrencyNoKill(best->entity_id, -1, gm_ActiveTownIndex, score);
		io_FormatTextBuffer(
			t1,
			0x1df8,
			best->entity_index,
			ent,
			best->entity_index,
			score,
			&gm_TownTable[gm_ActiveTownIndex * 0x2f4 + 0x20]
		);
		strcat(msg, t1);
	}
	else if (mode == 1) {
		int a;

		io_FormatTextBuffer(t1, 0x1df9);
		io_FormatTextBuffer(t2, 0x1dfa);
		sprintf(t3, "%s%s%s", msg, t1, t2);
		io_FormatTextBuffer(t2, 0x1dfb);
		sprintf(t4, "%s%s", msg, t1, t2);
		strcat(msg, t1);
		for (i = 0; i < 768; i++) {
			best = &((ENTITY_RECORD*) gm_EntitySlotTable)[i];
			if (best->entity_index != 0xffff) {
				if (best->unk_024 < -0x14) {
					if (gm_RandomMod(2) != 0) {
						a = abs(best->unk_024 / 2);
						cm_BeginPacketFieldDelta(best, best->entity_id);
						cm_AppendPacketFieldDelta(4, 1, 0x24, &a);
						cm_RequestChangeAttribute();
						if (best->entity_state == 6 || best->entity_state == 7) {
							he_PostEntityMessage(best->entity_id, -1, t3, 1, 0x601, 0);
						}
					}
					else {
						if (best->entity_state == 6 || best->entity_state == 7) {
							he_PostEntityMessage(best->entity_id, -1, t4, 1, 0x601, 0);
						}
					}
				}
				else if (best->entity_state == 6 || best->entity_state == 7) {
					he_PostEntityMessage(best->entity_id, -1, msg, 1, 0x601, 0);
				}
			}
		}
		return;
	}
	else if (mode == 2) {
		F8 f;

		f.mask = 0xa07c43b0;
		f.b = 1;
		if (((int (*)(void*, int, F8, float, float, int*)) ai_FindEntityInFavorRange)(e, 2, f, 0.0f, 100.0f, &found) ==
			0) {
			return;
		}
		gm_ResolveEntityById(&ent, 0, 0, found);
		best = &((ENTITY_RECORD*) gm_EntitySlotTable)[((BUILDING_RECORD*) ent)->slot_index.u16];
		delta = (ent[0x5c] - gm_RandomMod(0x10) - 10);
		if (delta <= 0) {
			return;
		}
		cm_BeginPacketFieldDelta(ent, ((BUILDING_RECORD*) ent)->entity_id.s32);
		cm_AppendPacketFieldDelta(1, 1, 0x5c, &delta);
		cm_RequestChangeAttribute();
		io_FormatTextBuffer(t1, 0x1dfc, best->entity_index, ent);
		strcat(msg, t1);
	}
	else if (mode == 3) {
		OfficeRecord role;
		OfficeRecord slot;
		unsigned int a;
		unsigned short b;

		a = 0x400800;
		if (gm_FindEntityCandidatesInRange((unsigned short*) e, 1, &a, 0.0f, 100.0f, &b) == 0) {
			return;
		}
		best = &((ENTITY_RECORD*) gm_EntitySlotTable)[b];
		if (srv_GetEntityOfficeSlot(best, &role, &slot) == 0) {
			return;
		}
		amt_SendOfficeCommand((void*) slot.v[0], 0, 0, 4, 0xff);
		io_FormatTextBuffer(t1, 0x1dfd, best->entity_index, best->entity_index, best->entity_index);
		strcat(msg, t1);
	}
	else if (mode == 4) {
		unsigned int a;
		unsigned short b;
		int picked;
		int n;

		a = 0x300000;
		delta = gm_RandomMod(0x15);
		if (gm_FindEntityCandidatesInRange((unsigned short*) e, 1, &a, 0.0f, 100.0f, &b) == 0) {
			return;
		}
		best = &((ENTITY_RECORD*) gm_EntitySlotTable)[b];
		picked = -1;
		n = gm_RandomMod(5);
		for (i = 5; i != 0;) {
			if (*((unsigned char*) best + 0x80 + n) < 0xe7) {
				picked = n;
				break;
			}
			i--;
			n = (n + 1) % 5;
		}
		if (picked == -1) {
			return;
		}
		cm_BeginPacketFieldDelta(best, best->entity_id);
		cm_AppendPacketFieldValue(1, 1, picked + 0x80, &delta);
		cm_RequestChangeAttribute();
		io_FormatTextBuffer(t1, 0x1dfe, best->entity_index, best->entity_index, picked + 0x16b7);
		strcat(msg, t1);
	}
	else if (mode == 5) {
		ENTITY_RECORD* slots[8];
		F8 f;
		int id;
		int n;
		int v;
		int bv;

		n = 0;
		for (i = 0; i < 768 && n < 8; i++) {
			if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_state == 6 ||
				((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_state == 7 ||
				((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_state == 5) {
				slots[n] = &((ENTITY_RECORD*) gm_EntitySlotTable)[i];
				n++;
			}
		}
		best = slots[0];
		bv = gm_CalcPersonWealth(best->entity_index);
		for (i = 1; i < n; i++) {
			v = gm_CalcPersonWealth(slots[i]->entity_index);
			if (v < bv) {
				bv = v;
				best = slots[i];
			}
		}
		f.mask = 0xb07d43b4;
		f.b = 1;
		if (((int (*)(void*, int, F8, float, float, int*)) ai_FindEntityInFavorRange)(best, 4, f, 0.0f, 100.0f, &id) ==
			0) {
			return;
		}
		v = gm_RandomMod(5) + 3;
		score = ((float) v * bv * 0.01f);
		gm_ResolveEntityById(&ent, 0, 0, id);
		cm_RequestTransferCurrencyNoKill(best->entity_id, -1, gm_ActiveTownIndex, score);
		io_FormatTextBuffer(t1, 0x1dff, best->entity_index, ent, best->entity_index, score);
		strcat(msg, t1);
	}
	else {
		return;
	}
	for (i = 0; i < 768; i++) {
		if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_state == 6 ||
			((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_state == 7) {
			he_PostEntityMessage(((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_id, -1, msg, 1, 0x5fe, 0);
		}
	}
}
