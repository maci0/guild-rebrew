#include <math.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern int d3_ActiveScene;
extern unsigned short* cut_CombatDefenderEntity;
#include "Develop/DieGildeAddOn/game/game_data.h"

ENTITY_SLOT* __cdecl gm_LookupEntityRecordIn32SlotTable(int);
char __cdecl d3_GridPointToWorld(void*, int, int, float*);

/* ADDRESS: GOLDTL 0x004d3070 */
/* ADDRESS: GOLDDE 0x004c0360 */
float __cdecl gm_ScorePositionBalance(char* self, int x, int z, float range)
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
		e = gm_LookupEntityRecordIn32SlotTable(listA[i]);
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
			e = gm_LookupEntityRecordIn32SlotTable(listB[i]);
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
