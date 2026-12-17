#include "../../Units/Error/error.h"
#include "../../Units/m_alloc/m_alloc.h"
#include "entity.h"
#include "rebrew_globals.h"
#include "rebrew_types.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#pragma intrinsic(memcpy, memset)

void gm_KillAllSpieler(void);
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "spiel.h"

/* Inferred 32-slot entity lookup. */
#ifdef REBREW_GOLD
#define gm_SMALL_ENTITY_BASE ((int) gm_SmallEntityTable)
#elif defined(REBREW_GOLDDETL)
#define gm_SMALL_ENTITY_BASE 0x95c7c0
#else
#define gm_SMALL_ENTITY_BASE 0x9b4a40
#endif

/* ADDRESS: GOLDTL 0x004cef30 */
/* ADDRESS: GOLDDETL 0x004bc490 */
int gm_LookupEntityRecordIn32SlotTable(int search_id)
{
	char* base_cursor;
	int i;
	i = 0;
	base_cursor = (char*) (gm_SMALL_ENTITY_BASE + 4);
	while ((int) base_cursor < (gm_SMALL_ENTITY_BASE + 0x4384)) {
		if (*(unsigned short*) (base_cursor - 4) != 0xFFFF) {
			if (*(int*) base_cursor == search_id) {
				return i * 0x21C + gm_SMALL_ENTITY_BASE;
			}
		}
		base_cursor += 0x21C;
		i++;
	}
	return 0;
}

/* Gets a pointer to an entity's type table entry.
 * Indexes into g_entity_type_table by the entity's type byte. */

#include "Develop/DieGildeAddOn/game/entity_slot.h"

#include <math.h>
extern unsigned short* cut_CombatDefenderEntity;
char d3_GridPointToWorld(void*, int, int, float*);

/* ADDRESS: GOLD 0x004d2010 */
/* ADDRESS: GOLDTL 0x004d3070 */
/* ADDRESS: GOLDDETL 0x004c0360 */
float gm_ScorePositionBalance(char* self, int x, int z, float range)
{
	ENTITY_SLOT* e;
	void* g;
	float* p;
	float best;
	float pos[4];
	float dx;
	float dy;
	float dz;
	float d;
	int* listA;
	int* listB;
	int i;

	g = *(void**) ((char*) d3_ActiveScene + 0xb0);
	best = 0.0f;
	if (*(int*) (self + 0x16c) == (int) cut_CombatDefenderEntity) {
		listB = (int*) (cut_ActiveBattleContext + 0xc0);
		listA = (int*) (cut_ActiveBattleContext + 0x80);
	}
	else {
		listB = (int*) (cut_ActiveBattleContext + 0x80);
		listA = (int*) (cut_ActiveBattleContext + 0xc0);
	}
	d3_GridPointToWorld(g, x, z, pos);
	for (i = 0; i < 16; i++) {
		if (listA[i] == -1) {
			continue;
		}
		e = (ENTITY_SLOT*) gm_LookupEntityRecordIn32SlotTable(listA[i]);
		if (e == 0) {
			continue;
		}
		if (e->health.u8 <= 0) {
			continue;
		}
		p = (float*) (*(int*) (e->character_instance.s32 + 0x34));
		dx = pos[0] - p[0x13];
		dy = pos[1] - p[0x14];
		dz = pos[2] - p[0x15];
		d = sqrt(dz * dz + dy * dy + dx * dx);
		if (d <= range) {
			best += 70.0f / d;
		}
	}
	for (i = 0; i < 16; i++) {
		if (listB[i] != -1) {
			e = (ENTITY_SLOT*) gm_LookupEntityRecordIn32SlotTable(listB[i]);
			if (e != 0 && e->health.u8 > 0 && ((char*) e) != self) {
				p = (float*) (*(int*) (e->character_instance.s32 + 0x34));
				dx = pos[0] - p[0x13];
				dy = pos[1] - p[0x14];
				dz = pos[2] - p[0x15];
				d = sqrt(dz * dz + dy * dy + dx * dx);
				if (d <= range) {
					best -= 70.0f / d;
				}
			}
		}
	}
	return best;
}

extern char* cut_ActiveBattleContext;
extern unsigned short* cut_CombatAttackerEntity;
extern int cut_CombatUnitCount;
extern int d3_CombatFlagObjects[];
extern int cut_CombatActionWeights[];

#ifdef REBREW_GOLD
#define COMBAT_FLAG_OWNER_OFF 0x200
#else
#define COMBAT_FLAG_OWNER_OFF 0x204
#endif

float gm_CalcCombatStrength(char*);
void d3_TransformPoint(char*, char*, float*);

/* ADDRESS: GOLD 0x004d2c00 */
/* ADDRESS: GOLDTL 0x004d3c60 */
/* ADDRESS: GOLDDETL 0x004c0f50 */
int cut_GetCombatActionWeights(int id)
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
	if ((flags & 1) != 0 && (int) cut_CombatDefenderEntity == id) {
		mode = 0;
	}
	else if ((flags & 1) != 0 && (int) cut_CombatAttackerEntity == id) {
		mode = 1;
	}
	else if ((flags & 2) != 0 && (int) cut_CombatDefenderEntity == id) {
		mode = 2;
	}
	else if ((flags & 2) != 0 && (int) cut_CombatAttackerEntity == id) {
		mode = 3;
	}
	else if ((flags & 4) != 0 && (int) cut_CombatDefenderEntity == id) {
		mode = 4;
	}
	else if ((flags & 4) != 0 && (int) cut_CombatAttackerEntity == id) {
		mode = 5;
	}
	sum_lo = 0.0f;
	for (i = 0x20; i < 0x30; i++) {
		ent = *(int*) (cut_ActiveBattleContext + i * 4);
		if (ent != -1) {
			e = (char*) gm_LookupEntityRecordIn32SlotTable(ent);
			if (e[8] != 0 && e[8] != 4) {
				sum_lo = (gm_CalcCombatStrength(e) + sum_lo);
			}
		}
	}
	sum_hi = 0.0f;
	for (i = 0x30; i < 0x40; i++) {
		ent = *(int*) (cut_ActiveBattleContext + i * 4);
		if (ent != -1) {
			e = (char*) gm_LookupEntityRecordIn32SlotTable(ent);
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
			if (ent != 0 && *(int*) (ent + 0x16c) == (int) cut_CombatDefenderEntity) {
				cnt++;
			}
		}
	}
	if (id == (int) cut_CombatDefenderEntity) {
		ratio = sum_hi / sum_lo;
	}
	else {
		ratio = sum_lo / sum_hi;
	}
	if (ratio >= 1.75f) {
		band = 4;
	}
	else if (ratio >= 1.25f) {
		band = 3;
	}
	else if (ratio >= 0.75f) {
		band = 2;
	}
	else if (ratio >= 0.5f) {
		band = 1;
	}
	else {
		band = 0;
	}
	if (id == (int) cut_CombatAttackerEntity) {
		if (cnt == 1) {
			band = cnt;
		}
		else {
			if (cnt == 2 || cnt == 3) {
				band = 0;
			}
		}
	}
	return (band + mode * 5) * 0x18 + (int) cut_CombatActionWeights;
}
