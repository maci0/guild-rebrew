/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
ENTITY_SLOT* gm_LookupEntityRecordById(int);
void gm_ModifyHealth(int, int);
void cm_RequestChangeBits(int, int, int, int, int);
int __ftol(void);
void cm_RequestCopyEntityData(int, int, int, int);
void he_ShowZigeunerGroupMessage(void*, int, int*);

/* GOLD twin of ai_RunBlutrache (GOLDTL 0x004ab7d0). */
/* ADDRESS: GOLD 0x004ab6b0 */
int ai_ExecuteBlutrache(int actor, char* a2, char* a3)
{
	int h;
	ENTITY_SLOT* entity;
	int participants[4];
	int count;
	int i;
	int t;

	h = *(int*) (a2 + 0x10);
	if (a3 == 0 || actor == 0) {
		return 0;
	}
	entity = gm_LookupEntityRecordById(*(int*) (a2 + 4));
	if (entity == 0) {
		return 0;
	}
	participants[0] = (int) gm_LookupEntityRecordById(*(int*) (a2 + 0xc));
	if (participants[0] == 0) {
		return 0;
	}
	count = 1;
	participants[1] = (int) gm_LookupEntityRecordById(*(int*) (a2 + 8));
	if (participants[1] == 0) {
		count = 2;
	}
	participants[count] = (int) gm_LookupEntityRecordById(*(int*) (a3 + 0xc));
	if (participants[count] == 0) {
		count++;
	}
	participants[count] = (int) gm_LookupEntityRecordById(*(int*) (a3 + 8));
	if (participants[count] == 0) {
		count++;
	}
	gm_ModifyHealth(*(int*) (actor + 4), -h);
	cm_RequestChangeBits(*(int*) (actor + 4), 0x1cc, 4, 8, 0);
	for (i = 0; i < count; i++) {
		t = 0x32 - (int) (gm_CalcSkillDuelScore((char*) actor, (char*) participants[i], 4) * -50.0f);
		cm_RequestCopyEntityData(entity->entity_index.u16, *(unsigned short*) participants[i], -t, 1);
	}
	he_ShowZigeunerGroupMessage(entity, count, participants);
	return 0x44;
}
