#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern void gm_ResolveEntityById(char**, int, int, int); extern char* gm_QueryEntities(int, ...);
extern void he_FreeAction(char*);
extern char* he_StartHandlungSearch(int, int, int, ...);
extern int ai_CheckFavorRankAcceptance(unsigned short*, unsigned short*);
extern void io_FormatTextBuffer(char*, int, ...);
extern void cm_BeginPacketFieldDelta(char*, unsigned int);
extern int cm_AppendPacketFieldDelta(unsigned char, unsigned char, unsigned short, char*);
extern void cm_RequestChangeAttribute(void);
extern int cm_SendSetHE(int, char*);
extern int gm_CompareGameTime(char*, char*);
extern int he_PostEntityMessage(int, int, char*, unsigned char, int, char*);
extern int d2_CreateActionPopupSlot(char*, int, int, char*, int);
extern int d2_SetForm(int, int);
int io_AppendText(char*, ...);
extern void gm_AddTime(void*, int, int, int);
extern int d3snd_PlaySoundEffect(int, int, char*, int);
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_Berufe_Messagebox_Meisterpruefung[34];
extern char str_NACHRICHTEN_HS_28[19];
/* ADDRESS: GOLDTL 0x0054bc90 */
/* ADDRESS: GOLDDE 0x00532130 */
void he_RunInvitation(char* action)
{
	char text[512];
	char* v10;
	ENTITY_SLOT* v3;
	char* v13;
	char* v15;
	int v11;
	int v16;
	int idx;
	int v6;
	ENTITY_SLOT* v7;
	char v4;

	v10 = 0;
	v13 = 0;
	v15 = 0;
	if (((HE_ACTION_RECORD*) action)->f_70 == -1 || ((HE_ACTION_RECORD*) action)->f_70 == -2) {
		if (*(int*) (action + 0x74)) {
			d2_CloseActionPopup(action);
		}
		he_FreeAction(action);
		return;
	}
	if (((HE_ACTION_RECORD*) action)->f_bc == 0) {
		gm_ResolveEntityById(&v10, 0, 0, *(unsigned int*) (action + 0x10));
		if (v10 == 0) {
			if (*(int*) (action + 0x74)) {
				d2_CloseActionPopup(action);
			}
			he_FreeAction(action);
			return;
		}
		v13 = gm_QueryEntities(((BUILDING_RECORD*) v10)->f_5d.u32, 1, 0, 0x17);
		if (v13 == 0) {
			if (*(int*) (action + 0x74)) {
				d2_CloseActionPopup(action);
			}
			he_FreeAction(action);
			return;
		}
		if (((BUILDING_RECORD*) v10)->slot_index.u16 == 0xffff) {
			if (*(int*) (action + 0x74)) {
				d2_CloseActionPopup(action);
			}
			he_FreeAction(action);
			return;
		}
		v7 = (ENTITY_SLOT*) ((char*) &gm_EntitySlotTable +
							 (unsigned int) ((BUILDING_RECORD*) v10)->slot_index.u16 * 0x21c);
		if (v7 == 0) {
			if (*(int*) (action + 0x74)) {
				d2_CloseActionPopup(action);
			}
			he_FreeAction(action);
			return;
		}
	}
	else if (((HE_ACTION_RECORD*) action)->f_bc == 1) {
		v15 = he_StartHandlungSearch(2, 1, *(unsigned int*) (action + 0xc0), 0, 0x37);
		if (v15 == 0) {
			if (*(int*) (action + 0x74)) {
				d2_CloseActionPopup(action);
			}
			he_FreeAction(action);
			return;
		}
		v7 = (ENTITY_SLOT*) ((char*) &gm_EntitySlotTable + (unsigned int) ((HE_ACTION_RECORD*) v15)->house * 0x21c);
		if (v7 == 0) {
			if (*(int*) (action + 0x74)) {
				d2_CloseActionPopup(action);
			}
			he_FreeAction(action);
			return;
		}
	}
	else {
		he_FreeAction(action);
		return;
	}
	v3 = (ENTITY_SLOT*) ((char*) &gm_EntitySlotTable + (unsigned int) ((HE_ACTION_RECORD*) action)->house * 0x21c);
	v4 = *(char*) ((char*) &gm_SlotTableKindView + (unsigned int) ((HE_ACTION_RECORD*) action)->house * 0x21c);
	if (v4 != 6 && v4 != 7) {
		((HE_ACTION_RECORD*) action)->f_70 = 2;
	}
	switch (((HE_ACTION_RECORD*) action)->f_70) {
	case 2:
		if (ai_CheckFavorRankAcceptance((unsigned short*) v7, (unsigned short*) v3) == 1) {
			v16 = v3->entity_id.s32;
			if (((HE_ACTION_RECORD*) action)->f_bc == 0) {
				for (idx = 0; idx < 4; idx++) {
					if (*(int*) (v13 + 0x1c + idx * 4) == v16) {
						break;
					}
				}
			}
			else {
				for (idx = 0; idx < 4; idx++) {
					if (*(int*) (v15 + 0xac + idx * 4) == v16) {
						break;
					}
				}
			}
			if (idx >= 4) {
				he_FreeAction(action);
				return;
			}
			io_FormatTextBuffer(text, 0x1785, v3->entity_index.u16);
		}
		else {
			v11 = -1;
			v16 = v3->entity_id.s32;
			if (((HE_ACTION_RECORD*) action)->f_bc == 0) {
				for (idx = 0; idx < 4; idx++) {
					if (*(int*) (v13 + 0x1c + idx * 4) == v16) {
						break;
					}
				}
				if (idx >= 4) {
					he_FreeAction(action);
					return;
				}
				cm_BeginPacketFieldDelta(v13, ((OBJECT_INSTANCE*) v13)->entity_id.u32);
				cm_AppendPacketFieldDelta(4, 1, idx * 4 + 0x1c, (char*) &v11);
				cm_RequestChangeAttribute();
			}
			else {
				for (idx = 0; idx < 4; idx++) {
					if (*(int*) (v15 + 0xac + idx * 4) == v16) {
						break;
					}
				}
				if (idx >= 4) {
					he_FreeAction(action);
					return;
				}
				*(int*) (v15 + 0xac + idx * 4) = -1;
				cm_SendSetHE(0, action);
			}
			if (idx >= 4) {
				he_FreeAction(action);
				return;
			}
			io_FormatTextBuffer(text, 0x1786, v3->entity_index.u16);
		}
		he_PostEntityMessage(v7->entity_id.s32, -1, text, 0, 0x5ec, 0);
		he_FreeAction(action);
		return;
	case 1:
		if (gm_CompareGameTime((char*) &gm_GameTime, action + 0x52) > 0) {
			d2_CloseActionPopup(action);
			((HE_ACTION_RECORD*) action)->f_70 = ((HE_ACTION_RECORD*) action)->f_70 + 1;
			return;
		}
		if (he_ActivePromptActorId != *(int*) (*(int*) (action + 0x74) + 8)) {
			return;
		}
		v11 = -1;
		if (*&d2_DialogButtonAction == -1) {
			return;
		}
		if (*&d2_DialogButtonAction == 2) {
			v16 = v3->entity_id.s32;
			if (((HE_ACTION_RECORD*) action)->f_bc == 0) {
				for (idx = 0; idx < 4; idx++) {
					if (*(int*) (v13 + 0x1c + idx * 4) == v16) {
						break;
					}
				}
			}
			else {
				for (idx = 0; idx < 4; idx++) {
					if (*(int*) (v15 + 0xac + idx * 4) == v16) {
						break;
					}
				}
			}
			if (idx >= 4) {
				goto L_CloseFree;
			}
			io_FormatTextBuffer(text, 0x1785, v3->entity_index.u16);
			he_PostEntityMessage(v7->entity_id.s32, -1, text, 0, 0x5ec, 0);
		}
		else if (*&d2_DialogButtonAction == 1) {
			v16 = v3->entity_id.s32;
			if (((HE_ACTION_RECORD*) action)->f_bc == 0) {
				for (idx = 0; idx < 4; idx++) {
					if (*(int*) (v13 + 0x1c + idx * 4) == v16) {
						break;
					}
				}
				if (idx >= 4) {
					goto L_CloseFree;
				}
				cm_BeginPacketFieldDelta(v13, ((OBJECT_INSTANCE*) v13)->entity_id.u32);
				cm_AppendPacketFieldDelta(4, 1, idx * 4 + 0x1c, (char*) &v11);
				cm_RequestChangeAttribute();
			}
			else {
				for (idx = 0; idx < 4; idx++) {
					if (*(int*) (v15 + 0xac + idx * 4) == v16) {
						break;
					}
				}
				if (idx >= 4) {
					goto L_CloseFree;
				}
				*(int*) (v15 + 0xac + idx * 4) = -1;
				cm_SendSetHE(0, action);
			}
			if (idx < 4) {
				io_FormatTextBuffer(text, 0x1786, v3->entity_index.u16);
				he_PostEntityMessage(v7->entity_id.s32, -1, text, 0, 0x5ec, 0);
			}
		}
	L_CloseFree:
		d2_CloseActionPopup(action);
		he_FreeAction(action);
		return;
	case 0:
		d2_CreateActionPopupSlot(action, 0, 0, str_Berufe_Messagebox_Meisterpruefung, 0x5ec);
		if (*(int*) (action + 0x74) == 0) {
			he_FreeAction(action);
			return;
		}
		d2_SetForm(*(int*) (*(int*) (action + 0x74) + 8), 0);
		v6 = v7->entity_index.u16;
		if (((HE_ACTION_RECORD*) action)->f_bc == 0) {
			io_AppendText(
				(char*) (0x1770),
				((BUILDING_RECORD*) v10)->slot_index.u16,
				v3->entity_index.u16,
				action + 0xac,
				v10,
				v6,
				v3->entity_index.u16
			);
		}
		else {
			io_AppendText(
				(char*) (0x1771),
				((BUILDING_RECORD*) v10)->slot_index.u16,
				v3->entity_index.u16,
				action + 0xac,
				v6,
				v3->entity_index.u16
			);
		}
		*(pos14_7f4c00*) (action + 0x44) = gm_GameTime;
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
		gm_AddTime(action + 0x52, 0x18, 0, 0);
		d3snd_PlaySoundEffect(-7, 0, str_NACHRICHTEN_HS_28, 0);
		((HE_ACTION_RECORD*) action)->f_70 = ((HE_ACTION_RECORD*) action)->f_70 + 1;
		return;
	}
}
