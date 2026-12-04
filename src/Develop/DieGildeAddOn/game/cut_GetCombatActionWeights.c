#include <string.h>
extern char* cut_ActiveBattleContext;
extern int cut_CombatDefenderEntity;
extern unsigned short* cut_CombatAttackerEntity;
extern int cut_CombatUnitCount;
extern int d3_CombatFlagObjects[];
extern int cut_CombatActionWeights[];

#ifdef REBREW_GOLD
#define COMBAT_FLAG_OWNER_OFF 0x200
#else
#define COMBAT_FLAG_OWNER_OFF 0x204
#endif

char* __cdecl gm_LookupEntityRecordIn32SlotTable(int);
float __cdecl gm_CalcCombatStrength(char*);
void __cdecl d3_TransformPoint(char*, char*, float*);

/* ADDRESS: GOLDTL 0x004d3c60 */
/* ADDRESS: GOLDDE 0x004c0f50 */
int __cdecl cut_GetCombatActionWeights(int id)
{
	char* e;
	unsigned char flags;
	float sum_lo;
	float sum_hi;
	float ratio;
	float pos[4];
	int mode;
	int band;
	int i;
	int cnt;
	int ent;

	flags = *(unsigned char*) (cut_ActiveBattleContext + 0x7c);
	mode = 6;
	if ((flags & 1) != 0 && cut_CombatDefenderEntity == id) {
		mode = 0;
	} else if ((flags & 1) != 0 && (int) cut_CombatAttackerEntity == id) {
		mode = 1;
	} else if ((flags & 2) != 0 && cut_CombatDefenderEntity == id) {
		mode = 2;
	} else if ((flags & 2) != 0 && (int) cut_CombatAttackerEntity == id) {
		mode = 3;
	} else if ((flags & 4) != 0 && cut_CombatDefenderEntity == id) {
		mode = 4;
	} else if ((flags & 4) != 0 && (int) cut_CombatAttackerEntity == id) {
		mode = 5;
	}
	sum_lo = 0.0f;
	for (i = 0x20; i < 0x30; i++) {
		ent = *(int*) (cut_ActiveBattleContext + i * 4);
		if (ent != -1) {
			e = gm_LookupEntityRecordIn32SlotTable(ent);
			if (e[8] != 0 && e[8] != 4) {
				sum_lo = (gm_CalcCombatStrength(e) + sum_lo);
			}
		}
	}
	sum_hi = 0.0f;
	for (i = 0x30; i < 0x40; i++) {
		ent = *(int*) (cut_ActiveBattleContext + i * 4);
		if (ent != -1) {
			e = gm_LookupEntityRecordIn32SlotTable(ent);
			if (e[8] != 0 && e[8] != 4) {
				sum_hi = (gm_CalcCombatStrength(e) + sum_hi);
			}
		}
	}
	cnt = 0;
	for (i = 0; i < cut_CombatUnitCount; i++) {
		if (strstr((char*) *(int*) ((char*) d3_CombatFlagObjects + i * 4), "sp_CONQUER")) {
			ent = *(int*) ((char*) d3_CombatFlagObjects + i * 4);
			d3_TransformPoint((char*) ent, (char*) (ent + 0x4c), pos);
			ent = *(int*) (*(int*) ((char*) d3_CombatFlagObjects + i * 4) + COMBAT_FLAG_OWNER_OFF);
			if (ent != 0 && *(int*) (ent + 0x16c) == cut_CombatDefenderEntity) {
				cnt++;
			}
		}
	}
	if (id == cut_CombatDefenderEntity) {
		ratio = sum_hi / sum_lo;
	} else {
		ratio = sum_lo / sum_hi;
	}
	if (ratio >= 1.75f) {
		band = 4;
	} else if (ratio >= 1.25f) {
		band = 3;
	} else if (ratio >= 0.75f) {
		band = 2;
	} else if (ratio >= 0.5f) {
		band = 1;
	} else {
		band = 0;
	}
	if (id == (int) cut_CombatAttackerEntity) {
		if (cnt == 1) {
			band = cnt;
		} else {
			if (cnt == 2 || cnt == 3) {
				band = 0;
			}
		}
	}
	return (band + mode * 5) * 0x18 + (int) cut_CombatActionWeights;
}
