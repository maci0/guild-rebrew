#include "../../Units/Error/error.h"
#include "../../Units/m_alloc/m_alloc.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "rebrew_types.h"
#include "rebrew_globals.h"
#include "entity.h"

#pragma intrinsic(memcpy, memset)

void gm_KillAllSpieler(void);
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "spiel.h"


/* Inferred 32-slot entity lookup. */
#ifdef REBREW_GOLD
#define gm_SMALL_ENTITY_BASE ((int)gm_SmallEntityTable)
#elif defined(REBREW_GOLDDE)
#define gm_SMALL_ENTITY_BASE 0x95c7c0
#else
#define gm_SMALL_ENTITY_BASE 0x9b4a40
#endif

/* ADDRESS: GOLDTL 0x004cef30 */
/* ADDRESS: GOLDDE 0x004bc490 */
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

#include <math.h>
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern unsigned short* cut_CombatDefenderEntity;
char d3_GridPointToWorld(void*, int, int, float*);

/* ADDRESS: GOLDTL 0x004d3070 */
/* ADDRESS: GOLDDE 0x004c0360 */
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
	} else {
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
		p = (float*) (*(int*) (e->f_184.s32 + 0x34));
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
			if (e != 0 && e->health.u8 > 0 && ((char *) e) != self) {
				p = (float*) (*(int*) (e->f_184.s32 + 0x34));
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
