#include "Develop/DieGildeAddOn/game/building_record.h"
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* SIZE 0x21c */
typedef struct
{
	unsigned short id;
	unsigned char kind;
	char pad3;
	int h;
	char pad8[4];
	unsigned char side;
	char padd[0x1b0 - 0xd];
	unsigned char rank;
	char pad1b1[0x1d0 - 0x1b1];
	float mood;
	char pad1d4[0x21c - 0x1d4];
} PREDIGT_ENTITY;

typedef struct
{
	char pad0[0x18];
	int side;
	char pad1c[0x2c - 0x1c];
	float fb;
} PREDIGT_LAW_STAT;

typedef struct
{
	int count;
	int total;
	char* who;
} PREDIGT_RESULT;

extern PREDIGT_ENTITY gm_EntitySlotTable[];
extern char gm_ActiveTownIndex;

#include "Develop/DieGildeAddOn/game/spiel.h"
float gm_GetEntitySkill(PREDIGT_ENTITY* e, int k);
#include "Develop/DieGildeAddOn/game/game_law.h"
int gm_GetBuildingTechEffect(char* a, int b, int c);
float gm_RandomFloat01(void);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
void cm_RequestChangeFloat(int a1, int a2, float a3);
float gm_CalcSkillDuelScore(PREDIGT_ENTITY* a, PREDIGT_ENTITY* b, int k);
void cm_RequestCopyEntityData(int a1, int a2, int a3, int a4);

/* ADDRESS: GOLDTL 0x004fd4f0 */
/* ADDRESS: GOLDDE 0x004e9020 */
int gm_ApplyPredigtCollection(BUILDING_RECORD* building, PREDIGT_RESULT* out)
{
	float mult;
	int count;
	int total;
	int n;
	PREDIGT_LAW_STAT st;
	PREDIGT_ENTITY* me;
	PREDIGT_ENTITY* ent;
	float v;
	int i;
	unsigned char* p;

	total = 0;
	count = 0;
	gm_FindRichestEntity((int*) &mult, (int*) &st);
	if (building->slot_index.u16 == 0xffff) {
		return 0;
	}
	me = &gm_EntitySlotTable[building->slot_index.u16];
	gm_GetEntitySkill(me, 4);
	gm_GetLawEntry(2, &st);
	mult = gm_GetBuildingTechEffect((char*) building, 9, 1) * 0.0125f + 1.0f;
	for (p = (unsigned char*) gm_EntitySlotTable + 2;
		 p < (unsigned char*) gm_EntitySlotTable + 2 + 768 * sizeof(PREDIGT_ENTITY);
		 p += sizeof(PREDIGT_ENTITY)) {
		ent = (PREDIGT_ENTITY*) (p - 2);
		if (ent->id == 0xffff || ent->kind == 6 || ent->kind == 7 || ent->kind == 8 || ent->kind >= 10) {
			continue;
		}
		if (ent->h == me->h) {
			continue;
		}
		n = ent->side == me->side;
		v = ent->rank * 0.25f;
		if (n) {
			v *= mult;
			*(int*) ((char*) &st + 8) = 0x3d4ccccd;
		}
		else {
			if (st.side == 2) {
				v *= mult * 0.8;
			}
			else if (me->side == st.side) {
				v *= mult * 0.7;
			}
			else {
				v *= mult * 0.6;
			}
			*(int*) ((char*) &st + 8) = 0xbd4ccccd;
		}
		if (!(gm_RandomFloat01() * 2.0f <= v)) {
			continue;
		}
		st.fb = *(int*) &st;
		n = ((MAX(gm_CalcPersonWealth(ent->id) / st.fb * 160.0f, 0.0f) + 160.0f) * v);
		total += n;
		cm_RequestTransferCurrencyNoKill(-1, ent->h, gm_ActiveTownIndex, n);
		count++;
		if (ent->mood < 0.95f && ent->mood > 0.05f) {
			cm_RequestChangeFloat(ent->h, 0x1d0, *(float*) ((char*) &st + 8));
		}
		if (out->who != 0) {
			n = (gm_CalcSkillDuelScore(me, ent, 4) * 10.0f + 1.0f);
			cm_RequestCopyEntityData(*(int*) (out->who + 4), ent->h, n, 1);
		}
	}
	out->count = count;
	out->total = total;
	return 1;
}
