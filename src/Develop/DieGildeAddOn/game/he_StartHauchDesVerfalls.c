


// SIZE 0x21c
#include "Develop/DieGildeAddOn/game/entity_record.h"







#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;


ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, int, int);
HE_ACTION_RECORD* __cdecl he_fn_Handlung(void);
void __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl he_PostEntityMessage(int, int, char*, int, int, int);
int __cdecl cm_SendSetHE(int, char*);
void __cdecl he_FreeAction(char*);
void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
void __cdecl gm_ModifyHealth(int, int);
void __cdecl gm_TryRecordCrime(int, int, int, int, int);

/* ADDRESS: GOLDDE 0x0055e730 */
void __cdecl he_StartHauchDesVerfalls(char* e)
{
	char buf[0x400];
	ENTITY_SLOT* p;
	HE_ACTION_RECORD* o;

	if ((e[0x78] & 4) != 0) {
		return;
	}
	p = gm_LookupEntityRecordById(*(int*) (e + 0xb0));
	for (o = he_StartHandlungSearch(1, 0, 0x89); o != 0; o = he_fn_Handlung()) {
		if (((char *) o) != e && o->house == *(unsigned short*) (e + 8) && o->f_b0 == *(int*) (e + 0xb0)) {
			if (p != 0) {
				io_FormatTextBuffer(buf, 0x40a2, p->entity_index.u16);
				he_PostEntityMessage(((ENTITY_RECORD_VIEW *)&((ENTITY_RECORD_VIEW *)gm_EntitySlotTable)[*(unsigned short*) (e + 8)])->entity_id, -1, buf, 0, 0x5fa, 0);
			}
			*(int*) (e + 0x84) = cm_SendSetHE(-1, e);
			he_FreeAction(e);
			return;
		}
	}
	if (gm_LookupEntityRecordById(*(int*) (e + 0xb4)) == 0) {
		he_FreeAction(e);
		return;
	}
	*(int*) (e + 0xbc) = 0;
	*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 1, 0);
	gm_ModifyHealth(((ENTITY_RECORD_VIEW *)&((ENTITY_RECORD_VIEW *)gm_EntitySlotTable)[*(unsigned short*) (e + 8)])->entity_id, -*(int*) (e + 0xb8));
	*(int*) (e + 0x70) = 0;
	gm_TryRecordCrime(0x1b, 1, ((ENTITY_RECORD_VIEW *)&((ENTITY_RECORD_VIEW *)gm_EntitySlotTable)[*(unsigned short*) (e + 8)])->entity_id, p != 0 ? p->entity_id.s32 : -1,
	    p != 0 && p->current_building.p != 0 ? *(int*) (p->current_building.p + 1) : -1);
}
