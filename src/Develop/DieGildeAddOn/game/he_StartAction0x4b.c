


#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;
extern char str_NACHRICHTEN_HS_20[];

void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
void __cdecl io_FormatTextBuffer(char*, int, ...);
int __cdecl he_PostEntityMessage(int, int, char*, unsigned char, int, char*);
int __cdecl cm_SendSetHE(int, char*);

/* ADDRESS: GOLDDE 0x00536770 */
void __cdecl he_StartAction0x4b(char* u)
{
	char text[0x400];
	ENTITY_SLOT* a;
	ENTITY_SLOT* b;

	((HE_ACTION_RECORD*) u)->f_84 = -1;
	if (u[0x78] & 4) {
		return;
	}
	*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (u + 0x52), 0x18, 0, 0);
	if (u[0x78] & 2) {
		b = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_b0);
		a = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
		if (a == 0 || b == 0) {
			*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
			cm_SendSetHE(-1, u);
			return;
		}
		if (b->entity_state.c == 6 || b->entity_state.c == 7) {
			io_FormatTextBuffer(text, 0x1d64, a->entity_index.u16, (pos14_7f4c00*) (u + 0x52), a->entity_index.u16);
			he_PostEntityMessage(b->entity_id.s32, -1, text, 0, 0x5fb, str_NACHRICHTEN_HS_20);
		}
	}
	cm_SendSetHE(0, u);
}
