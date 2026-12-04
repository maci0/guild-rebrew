#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#pragma pack(push, 1)







// SIZE 0xe
#pragma pack(pop)

// SIZE 0x21c
#include "Develop/DieGildeAddOn/game/entity_record.h"






extern pos14_7f4c00 gm_GameTime;


int __cdecl cm_GetCommandStatus(int id);
void __cdecl he_FreeAction(char* t);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int id);
int __cdecl cm_SendSetHE(int a1, char* e);
void __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl he_PostEntityMessage(int, int, char*, int, int, int);
void __cdecl he_RegisterApEvent(int, char*, int, int);
#include "Develop/DieGildeAddOn/game/spiel.h"

/* ADDRESS: GOLDDE 0x00537dd0 */
void __cdecl he_RunApTraitAction(char* t)
{
	char buf[0x100];
	ENTITY_RECORD* e;
	ENTITY_SLOT* p;
	ENTITY_TABLE_ENTRY* q;

	if (((HE_ACTION_RECORD*) t)->f_70 == -2 || ((HE_ACTION_RECORD*) t)->f_70 == -1) {
		he_FreeAction(t);
		return;
	}
	if (t[0x78] & 4)
		return;
	if (((HE_ACTION_RECORD*) t)->f_84 != -1 && cm_GetCommandStatus(((HE_ACTION_RECORD*) t)->f_84) == 0)
		return;
	((HE_ACTION_RECORD*) t)->f_84 = -1;
	switch (((HE_ACTION_RECORD*) t)->f_70) {
	case 0:
		e = ((ENTITY_RECORD*)&((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[((HE_ACTION_RECORD*) t)->house]);
		p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) t)->f_ac.s32);
		if (p == 0) {
			*(pos14_7f4c00*) (t + 0x52) = (*&gm_GameTime);
			cm_SendSetHE(-1, t);
			return;
		}
		gm_IncreaseEntitySkill(e, *(unsigned char*) (t + 0xb8));
		gm_IncreaseEntitySkill(e, *(unsigned char*) (t + 0xb9));
		io_FormatTextBuffer(buf, 0x1a9e, e->entity_index);
		((HE_ACTION_RECORD*) t)->f_70 = (unsigned char) (++t[0xba]) >= 5;
		((HE_ACTION_RECORD*) t)->f_56.s16 += 0x18;
		he_RegisterApEvent(p->entity_index.u16, buf, 0, -((HE_ACTION_RECORD*) t)->f_b4.s32);
		return;
	case 1:
		e = ((ENTITY_RECORD*)&((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[((HE_ACTION_RECORD*) t)->house]);
		p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) t)->f_ac.s32);
		if (p == 0) {
			*(pos14_7f4c00*) (t + 0x52) = (*&gm_GameTime);
			cm_SendSetHE(-1, t);
			return;
		}
		io_FormatTextBuffer(buf, 0x1a9f, e->entity_index);
		he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, 0, 0x5f4, 0);
		q = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry((char*) (p));
		if (q != 0) {
			(q->f_64)++;
		}
		*(pos14_7f4c00*) (t + 0x52) = (*&gm_GameTime);
		cm_SendSetHE(-1, t);
		return;
	}
}
