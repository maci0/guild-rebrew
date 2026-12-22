#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern void gm_ResolveEntityById(char**, int, int, int);
extern char* gm_QueryEntities(int, ...);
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
/* ADDRESS: GOLDDETL 0x00532130 */
void he_RunInvitation(char* action)
{
	char text[512];
	char* invitation_host_action;
	char* host_building;
	char* guest_list_object;
	int guest_slot_or_removed_id;
	int idx;
	int guest_kind_or_host_slot;
	ENTITY_SLOT* host_entity;
	ENTITY_SLOT* guest_entity;

	host_building = 0;
	guest_list_object = 0;
	invitation_host_action = 0;
	if (((HE_ACTION_RECORD*) action)->action_state == -1 || ((HE_ACTION_RECORD*) action)->action_state == -2) {
		if (*(int*) (action + 0x74)) {
			d2_CloseActionPopup(action);
		}
		he_FreeAction(action);
		return;
	}
	if (((HE_ACTION_RECORD*) action)->f_bc == 0) {
		gm_ResolveEntityById(&host_building, 0, 0, *(unsigned int*) (action + 0x10));
		if (host_building == 0) {
			if (*(int*) (action + 0x74)) {
				d2_CloseActionPopup(action);
			}
			he_FreeAction(action);
			return;
		}
		guest_list_object = gm_QueryEntities(((BUILDING_RECORD*) host_building)->object_list_head.u32, 1, 0, 0x17);
		if (guest_list_object == 0) {
			if (*(int*) (action + 0x74)) {
				d2_CloseActionPopup(action);
			}
			he_FreeAction(action);
			return;
		}
		if (((BUILDING_RECORD*) host_building)->slot_index.u16 == 0xffff) {
			if (*(int*) (action + 0x74)) {
				d2_CloseActionPopup(action);
			}
			he_FreeAction(action);
			return;
		}
		host_entity = (ENTITY_SLOT*) ((char*) &gm_EntitySlotTable +
									  (unsigned int) ((BUILDING_RECORD*) host_building)->slot_index.u16 * 0x21c);
		if (host_entity == 0) {
			if (*(int*) (action + 0x74)) {
				d2_CloseActionPopup(action);
			}
			he_FreeAction(action);
			return;
		}
	}
	else if (((HE_ACTION_RECORD*) action)->f_bc == 1) {
		invitation_host_action = he_StartHandlungSearch(2, 1, *(unsigned int*) (action + 0xc0), 0, 0x37);
		if (invitation_host_action == 0) {
			if (*(int*) (action + 0x74)) {
				d2_CloseActionPopup(action);
			}
			he_FreeAction(action);
			return;
		}
		host_entity = (ENTITY_SLOT*) ((char*) &gm_EntitySlotTable +
									  (unsigned int) ((HE_ACTION_RECORD*) invitation_host_action)->house * 0x21c);
		if (host_entity == 0) {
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
	idx = ((HE_ACTION_RECORD*) action)->house;
	guest_entity = (ENTITY_SLOT*) ((char*) &gm_EntitySlotTable + (unsigned int) idx * 0x21c);
	guest_kind_or_host_slot = *(char*) ((char*) &gm_SlotTableKindView + (unsigned int) idx * 0x21c);
	if (guest_kind_or_host_slot != 6 && guest_kind_or_host_slot != 7) {
		((HE_ACTION_RECORD*) action)->action_state = 2;
	}
	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 2:
		if (ai_CheckFavorRankAcceptance((unsigned short*) host_entity, (unsigned short*) guest_entity) == 1) {
			if (((HE_ACTION_RECORD*) action)->f_bc == 0) {
				idx = 0;
				if (idx < 4 && *(int*) (guest_list_object + 0x1c + idx * 4) != guest_entity->entity_id.s32) {
					do {
						idx++;
					} while (idx < 4 && *(int*) (guest_list_object + 0x1c + idx * 4) != guest_entity->entity_id.s32);
				}
			}
			else {
				idx = 0;
				while (idx < 4 && *(int*) (invitation_host_action + 0xac + idx * 4) != guest_entity->entity_id.s32) {
					idx++;
				}
			}
			if (idx < 4) {
				guest_slot_or_removed_id = guest_entity->entity_index.u16;
				io_FormatTextBuffer(text, 0x1785, guest_slot_or_removed_id);
				he_PostEntityMessage(host_entity->entity_id.s32, -1, text, 0, 0x5ec, 0);
			}
			he_FreeAction(action);
			return;
		}
		guest_slot_or_removed_id = -1;
		if (((HE_ACTION_RECORD*) action)->f_bc == 0) {
			idx = 0;
			while (idx < 4 && *(int*) (guest_list_object + 0x1c + idx * 4) != guest_entity->entity_id.s32) {
				idx++;
			}
			if (idx >= 4) {
				he_FreeAction(action);
				return;
			}
			cm_BeginPacketFieldDelta(guest_list_object, ((OBJECT_INSTANCE*) guest_list_object)->entity_id.u32);
			cm_AppendPacketFieldDelta(4, 1, idx * 4 + 0x1c, (char*) &guest_slot_or_removed_id);
			cm_RequestChangeAttribute();
		}
		else {
			idx = 0;
			while (idx < 4 && *(int*) (invitation_host_action + 0xac + idx * 4) != guest_entity->entity_id.s32) {
				idx++;
			}
			if (idx >= 4) {
				he_FreeAction(action);
				return;
			}
			*(int*) (invitation_host_action + 0xac + idx * 4) = -1;
			cm_SendSetHE(0, action);
		}
		if (idx < 4) {
			guest_slot_or_removed_id = guest_entity->entity_index.u16;
			io_FormatTextBuffer(text, 0x1786, guest_slot_or_removed_id);
			he_PostEntityMessage(host_entity->entity_id.s32, -1, text, 0, 0x5ec, 0);
		}
		he_FreeAction(action);
		return;
	case 1:
		if (gm_CompareGameTime((char*) &gm_GameTime, action + 0x52) > 0) {
			d2_CloseActionPopup(action);
			((HE_ACTION_RECORD*) action)->action_state = ((HE_ACTION_RECORD*) action)->action_state + 1;
			return;
		}
		if (*(int*) (*(int*) (action + 0x74) + 8) != he_ActivePromptActorId) {
			return;
		}
		guest_slot_or_removed_id = -1;
		if (*&d2_DialogButtonAction == -1) {
			return;
		}
		if (*&d2_DialogButtonAction == 2) {
			if (((HE_ACTION_RECORD*) action)->f_bc == 0) {
				idx = 0;
				while (idx < 4 && *(int*) (guest_list_object + 0x1c + idx * 4) != guest_entity->entity_id.s32) {
					idx++;
				}
			}
			else {
				idx = 0;
				while (idx < 4 && *(int*) (invitation_host_action + 0xac + idx * 4) != guest_entity->entity_id.s32) {
					idx++;
				}
			}
			if (idx <= (4) - 1) {
				guest_slot_or_removed_id = guest_entity->entity_index.u16;
				io_FormatTextBuffer(text, 0x1785, guest_slot_or_removed_id);
				he_PostEntityMessage(host_entity->entity_id.s32, -1, text, 0, 0x5ec, 0);
			}
		}
		else if (*&d2_DialogButtonAction == 1) {
			if (((HE_ACTION_RECORD*) action)->f_bc == 0) {
				idx = 0;
				if (idx < 4 && *(int*) (guest_list_object + 0x1c + idx * 4) != guest_entity->entity_id.s32) {
					do {
						idx++;
					} while (idx < 4 && *(int*) (guest_list_object + 0x1c + idx * 4) != guest_entity->entity_id.s32);
				}
				if (idx < 4) {
					cm_BeginPacketFieldDelta(guest_list_object, ((OBJECT_INSTANCE*) guest_list_object)->entity_id.u32);
					cm_AppendPacketFieldDelta(4, 1, idx * 4 + 0x1c, (char*) &guest_slot_or_removed_id);
					cm_RequestChangeAttribute();
				}
			}
			else {
				idx = 0;
				if (idx < 4 && *(int*) (invitation_host_action + 0xac + idx * 4) != guest_entity->entity_id.s32) {
					do {
						idx++;
					} while (idx < 4 &&
							 *(int*) (invitation_host_action + 0xac + idx * 4) != guest_entity->entity_id.s32);
				}
				if (idx < 4) {
					*(int*) (invitation_host_action + 0xac + idx * 4) = -1;
					cm_SendSetHE(0, action);
				}
			}
			if (idx < 4) {
				guest_slot_or_removed_id = guest_entity->entity_index.u16;
				io_FormatTextBuffer(text, 0x1786, guest_slot_or_removed_id);
				he_PostEntityMessage(host_entity->entity_id.s32, -1, text, 0, 0x5ec, 0);
			}
		}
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
		guest_kind_or_host_slot = host_entity->entity_index.u16;
		if (((HE_ACTION_RECORD*) action)->f_bc == 0) {
			io_AppendText(
				(char*) (0x1770),
				((BUILDING_RECORD*) host_building)->slot_index.u16,
				guest_entity->entity_index.u16,
				action + 0xac,
				host_building,
				guest_kind_or_host_slot,
				guest_entity->entity_index.u16
			);
		}
		else {
			io_AppendText(
				(char*) (0x1771),
				((BUILDING_RECORD*) host_building)->slot_index.u16,
				guest_entity->entity_index.u16,
				action + 0xac,
				guest_kind_or_host_slot,
				guest_entity->entity_index.u16
			);
		}
		*(pos14_7f4c00*) (action + 0x44) = gm_GameTime;
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
		gm_AddTime(action + 0x52, 0x18, 0, 0);
		d3snd_PlaySoundEffect(-7, 0, str_NACHRICHTEN_HS_28, 0);
		((HE_ACTION_RECORD*) action)->action_state = ((HE_ACTION_RECORD*) action)->action_state + 1;
		return;
	}
}
