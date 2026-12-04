#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char g_6a59fc[];
extern char g_7f4c00[];
extern int g_100f884;
extern int d2_DialogButtonAction;
#include "Develop/client_types.h"

unsigned short* __cdecl gm_LookupEntityRecordById(int);
float __cdecl gm_CalcSkillDuelScore(char*, char*, int);
float __cdecl gm_RandomFloat01(void);
void __cdecl he_FreeAction(char*);
void __cdecl d2_CloseActionPopup(char*);
int __cdecl d2_CreateActionPopupSlot(char*, int, int, char*, int);
void __cdecl he_PostEntityMessage(int, int, void*, int, int, void*);
void __cdecl io_FormatTextBuffer(int, int, ...);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_SetForm(int, int);
int __cdecl d3snd_PlaySoundEffect(int, int, char*, int);
void __cdecl cm_RequestCopyEntityData(int, int, int, int);
int __cdecl gm_CompareGameTime(void*, void*);
void __cdecl gm_AddTime(void*, int, int, int);

extern pos14_7f4c00 gm_GameTime;
extern float flt_1_0;
/* ADDRESS: GOLDTL 0x0054b450 */
/* ADDRESS: GOLDDE 0x00531910 */
void __cdecl he_RunSkillDuelEvent(char* a0)
{
	float dist;
	char buf[0x100];
	ENTITY_SLOT* entityA;
	unsigned short* v4;
	ENTITY_SLOT* entityC;
	char* a;

	a = a0;
	entityA = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) a)->f_ac.s32);
	v4 = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) a)->f_b0);
	entityC = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) a)->f_b4.s32);
	if (((HE_ACTION_RECORD*) a)->f_70 == -2 || entityA == 0 || v4 == 0 || entityC == 0) {
		he_FreeAction(a);
		if (*(int*) (a + 0x74) != 0)
			d2_CloseActionPopup(a);
		return;
	}
	if (((HE_ACTION_RECORD*) a)->f_70 == -1 ||
	    (entityC->entity_state.c != 6 && entityC->entity_state.c != 7))
		((HE_ACTION_RECORD*) a)->f_70 = 2;
	switch (((HE_ACTION_RECORD*) a)->f_70) {
	case 0:
		d2_CreateActionPopupSlot(a, 0, 0, (char*) ((int) &g_6a59fc + 0x14), 0x5ec);
		if (*(int*) (a + 0x74) == 0) {
			he_FreeAction(a);
			return;
		}
		d2_SetForm(*(int*) (*(int*) (a + 0x74) + 8), 0);
		io_AppendText((char*) (0x1763), *v4, entityA->entity_index.u16);
		*(pos14_7f4c00*) (a + 0x44) = gm_GameTime;
		*(pos14_7f4c00*) (a + 0x52) = gm_GameTime;
		gm_AddTime(a + 0x52, 0x18, 0, 0);
		d3snd_PlaySoundEffect(-7, 0, (char*) &g_6a59fc, 0);
		(((HE_ACTION_RECORD*) a)->f_70)++;
		return;
	case 1:
		if (gm_CompareGameTime((void*) &g_7f4c00, a0 + 0x52) > 0) {
			d2_CloseActionPopup(a);
			((HE_ACTION_RECORD*) a)->f_70 = 2;
			return;
		}
		if (g_100f884 == *(int*) (*(int*) (a + 0x74) + 8) &&
		    *&d2_DialogButtonAction != -1) {
			if (*&d2_DialogButtonAction == 2) {
				io_FormatTextBuffer((int) buf, 0x1764, entityC->entity_index.u16,
				             entityA->entity_index.u16);
				he_PostEntityMessage(*(int*) (v4 + 2), *(int*) (v4 + 2), buf, 0, 0x5fa, 0);
				cm_RequestCopyEntityData(entityA->entity_id.s32, entityC->entity_id.s32, -0x14, 1);
			} else if (*&d2_DialogButtonAction == 1) {
				io_FormatTextBuffer((int) buf, 0x1765, entityC->entity_index.u16,
				             entityA->entity_index.u16);
				he_PostEntityMessage(*(int*) (v4 + 2), *(int*) (v4 + 2), buf, 0, 0x5fa, 0);
				cm_RequestCopyEntityData(*(int*) (v4 + 2), entityC->entity_id.s32, -0xf, 1);
				cm_RequestCopyEntityData(entityC->entity_id.s32, *(int*) (v4 + 2), -0xf, 1);
			}
			d2_CloseActionPopup(a);
			he_FreeAction(a);
			return;
		}
		return;
	case 2:
		dist = gm_CalcSkillDuelScore((char*) v4, (char*) entityA, 4);
		if (1.0f <= gm_RandomFloat01() + dist) {
			io_FormatTextBuffer((int) buf, 0x1764, entityC->entity_index.u16, entityA->entity_index.u16);
			v4 = (unsigned short*) *(int*) (v4 + 2);
			he_PostEntityMessage((int) v4, (int) v4, buf, 0, 0x5fa, 0);
			cm_RequestCopyEntityData(entityA->entity_id.s32, entityC->entity_id.s32, -0x14, 1);
		} else {
			io_FormatTextBuffer((int) buf, 0x1765, entityC->entity_index.u16, entityA->entity_index.u16);
			he_PostEntityMessage(*(int*) (v4 + 2), *(int*) (v4 + 2), buf, 0, 0x5fa, 0);
			cm_RequestCopyEntityData(*(int*) (v4 + 2), entityC->entity_id.s32, -0xf, 1);
			cm_RequestCopyEntityData(entityC->entity_id.s32, *(int*) (v4 + 2), -0xf, 1);
		}
		he_FreeAction(a);
	}
}
