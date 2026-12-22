#include "Develop/DieGildeAddOn/game/he_message_header.h"
#if defined(REBREW_GOLD)
extern unsigned char g_slot_table[];
#define FEST_PLAYER_TABLE ((int) g_slot_table)
#define FEST_FORM "locations\\wohnsitz\\fest2"
#define FEST_LIST_LABEL "$L%ia[%s]$A"
#define FEST_LAST_LABEL "$L%in[%s]"
#define FEST_GUEST_FORM "locations\\wohnsitz\\fest"
#define FEST_PICKER_LABEL "$ZZum Fest einladen"
#else
extern char gm_EntitySlotTable[];
extern char str_locations_wohnsitz_fest2[25];
extern char str_L_ia_s_A[12];
extern char str_L_in_s[10];
extern char str_locations_wohnsitz_fest[24];
extern char str_ZZum_Fest_einladen[20];
#define FEST_PLAYER_TABLE ((int) gm_EntitySlotTable)
#define FEST_FORM ((int) str_locations_wohnsitz_fest2)
#define FEST_LIST_LABEL ((int) str_L_ia_s_A)
#define FEST_LAST_LABEL ((int) str_L_in_s)
#define FEST_GUEST_FORM ((int) str_locations_wohnsitz_fest)
#define FEST_PICKER_LABEL ((int) str_ZZum_Fest_einladen)
#endif

/* Reconstructed from native disassembly; frame slots follow the decompiler map. */

#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"

#include <math.h>
#include <string.h>

typedef struct {
	unsigned int ent;
	struct {
		unsigned int ent;
		int value;
	} members[4];
	unsigned int a;
	unsigned int b;
	int text;
	unsigned char count;
} FEST_PARTY_PREVIEW;
extern pos14_7f4c00 gm_GameTime;
extern char gm_EntityIdField[];
extern int d2_DialogButtonAction, io_RightButtonReleased, d2_CurrentElementId;
extern int gm_TargetPersonTypeMask, gm_TargetPersonFilter, d2_CurrentWindowId, d2_DialogCloseRequested;
extern unsigned short gm_LocalPlayerSlot;
int d3_FreeObjectAnimation();
int d3_SetNodePosition();
int d3_SetObjectRotation();
int CompareVector3WithinTolerance();
int d2_LoadForm();
int d2_CenterDialogWindows();
int d2_DestroyForm();
int d2_GetWindowListItem();
int d2_SetElementEnabled();
int d2_SetForm();
int d2_SetOverlayAnimation();
int gm_ResolveDinnerParty();
int cm_BeginPacketFieldDelta();
int cm_AppendPacketFieldDelta();
int cm_RequestChangeAttribute();
int cm_SendCopyEntityData();
int gm_AddTime();
int gm_NextEntityQueryMatch();
int gm_QueryEntities();
int gm_StartFilteredEntitySearch();
int gm_LookupEntityRecordById();
int io_AppendText(char*, ...);
int io_FormatTextBuffer();
void d3_AnimateCameraToStoredTransform(void);
void sv_ResetSelectionState(void);
void d3_EndCameraAndUiMode(void);
int d2_CreateButtonRow();
int d2_InitWindowBounds();
int main_RunFrameLoop();
int he_fn_Handlung();
int he_StartHandlungSearch();
int d2_OpenTargetPicker();

/* ADDRESS: GOLDTL 0x005c18e0 */
/* ADDRESS: GOLDDETL 0x005a3d20 */
/* ADDRESS: GOLDDE 0x005b5e80 */
void d2_ShowFestInvitation(int venue_record, int invitation_record)
{
	int record_or_guest_selection;
	unsigned int localized_label_id;
	int action_record_or_list_value;
	unsigned int* guest_id_cursor;
	unsigned int target_picker_query[20];
	pos14_7f4c00 timer;
	FEST_PARTY_PREVIEW party;
	int buttons[2];
	int dialog_item_ids[6];
	int rebuild_guest_dialog;
	unsigned short* guest_entity_record;
	int selected_guest_records[4];
	int commit;
	char buttonLabelA[256];
	char buttonLabelB[256];
	char message[0xf0];
	int invitation_result_or_empty_guest;
	unsigned int current_form_id;
	unsigned int first_choice_value;

	unsigned int second_choice_value;
	int party_summary_item_id;
	unsigned int entity_query_has_result;
	int cancel_button_id;

	unsigned int candidate_guest_record;
	unsigned char choice_index_or_guest_type;
	int query_result_or_guest_index;
	unsigned int form_or_guest_id;

	timer = gm_GameTime;
	first_choice_value = 6;
	memset(target_picker_query, 0, sizeof(target_picker_query));
	target_picker_query[4] = 6;
	invitation_result_or_empty_guest = 0;
	selected_guest_records[2] = 0;
	selected_guest_records[1] = 0;
	selected_guest_records[0] = 0;
	selected_guest_records[3] = 0;
	second_choice_value = 5;
	target_picker_query[1] = 0x400;
	target_picker_query[2] = gm_TargetPersonTypeMask;
	target_picker_query[3] = gm_TargetPersonFilter;
	gm_AddTime(&timer, 0x18, 0, 0);
	timer.b = 0x14;
	*(unsigned int*) &timer.c = 0;
	action_record_or_list_value = he_StartHandlungSearch(1, 0, 0x37);
	record_or_guest_selection = venue_record;
	while (
		(action_record_or_list_value &&
		 (*(int*) (action_record_or_list_value + 0x10) != *(int*) (record_or_guest_selection + 1)))) {
		action_record_or_list_value = he_fn_Handlung();
	}
	query_result_or_guest_index = gm_QueryEntities(*(unsigned int*) (record_or_guest_selection + 0x5d), 1, 0, 0x18);
	record_or_guest_selection = invitation_record;
	entity_query_has_result = -(query_result_or_guest_index ? -1 : 0);
	if (action_record_or_list_value == 0) {
		form_or_guest_id = d2_LoadForm(0, 0, (char*) FEST_FORM);
		current_form_id = form_or_guest_id;
		d2_SetForm(form_or_guest_id, 0);
		d2_InitWindowBounds(d2_CurrentWindowId);
		d2_CenterDialogWindows(form_or_guest_id);
		d2_SetOverlayAnimation(0, 0);
		d2_DialogButtonAction = 0xffffffff;
		d2_SetForm(form_or_guest_id, 1);
		io_AppendText(str_dollar_C);
		io_AppendText((char*) (0x1772));
		choice_index_or_guest_type = 0;
		do {
			action_record_or_list_value = d2_GetWindowListItem(
				form_or_guest_id,
				1,
				io_AppendText((char*) FEST_LIST_LABEL, choice_index_or_guest_type + 0x1773)
			);
			dialog_item_ids[choice_index_or_guest_type] = action_record_or_list_value;
			choice_index_or_guest_type = choice_index_or_guest_type + 1;
		} while (choice_index_or_guest_type < 5);
		record_or_guest_selection = d2_GetWindowListItem(
			form_or_guest_id,
			1,
			io_AppendText((char*) FEST_LAST_LABEL, choice_index_or_guest_type + 0x1773)
		);
		action_record_or_list_value = invitation_record;
		d2_DialogButtonAction = -1;
		dialog_item_ids[choice_index_or_guest_type & 0xff] = record_or_guest_selection;
		record_or_guest_selection = invitation_result_or_empty_guest;
		do {
			if (io_RightButtonReleased) {
				record_or_guest_selection = 0;
				d2_DialogCloseRequested = 1;
			}
			if (d2_DialogButtonAction != -1) {
				choice_index_or_guest_type = 0;
				do {
					if (d2_CurrentElementId == dialog_item_ids[choice_index_or_guest_type]) {
						cm_BeginPacketFieldDelta(
							action_record_or_list_value,
							*(unsigned int*) (action_record_or_list_value + 2)
						);
						cm_AppendPacketFieldDelta(1, 1, 0x2c, &choice_index_or_guest_type);
						cm_RequestChangeAttribute();
						d2_DialogCloseRequested = 1;
						first_choice_value = choice_index_or_guest_type;
						record_or_guest_selection = 1;
						break;
					}
					choice_index_or_guest_type = choice_index_or_guest_type + 1;
				} while (choice_index_or_guest_type < 6);
			}
			query_result_or_guest_index = main_RunFrameLoop((int) d2_ShowFestInvitation, 0x677c7);
			form_or_guest_id = current_form_id;
		} while (query_result_or_guest_index);
		invitation_result_or_empty_guest = record_or_guest_selection;
		if (record_or_guest_selection) {
			if (entity_query_has_result) {
				d2_SetForm(current_form_id, 1);
				io_AppendText(str_dollar_C);
				io_AppendText((char*) (0x1779));
				choice_index_or_guest_type = 0;
				do {
					action_record_or_list_value = d2_GetWindowListItem(
						form_or_guest_id,
						1,
						io_AppendText((char*) FEST_LIST_LABEL, choice_index_or_guest_type + 0x177a)
					);
					dialog_item_ids[choice_index_or_guest_type] = action_record_or_list_value;
					choice_index_or_guest_type = choice_index_or_guest_type + 1;
				} while (choice_index_or_guest_type < 5);
				action_record_or_list_value = d2_GetWindowListItem(
					form_or_guest_id,
					1,
					io_AppendText((char*) FEST_LAST_LABEL, choice_index_or_guest_type + 0x177a)
				);
				record_or_guest_selection = invitation_record;
				d2_DialogButtonAction = -1;
				dialog_item_ids[choice_index_or_guest_type & 0xff] = action_record_or_list_value;
				action_record_or_list_value = invitation_result_or_empty_guest;
				do {
					if (io_RightButtonReleased) {
						action_record_or_list_value = 0;
						d2_DialogCloseRequested = 1;
					}
					if (d2_DialogButtonAction != -1) {
						choice_index_or_guest_type = 0;
						do {
							if (d2_CurrentElementId == dialog_item_ids[choice_index_or_guest_type]) {
								cm_BeginPacketFieldDelta(
									record_or_guest_selection,
									*(unsigned int*) (record_or_guest_selection + 2)
								);
								cm_AppendPacketFieldDelta(1, 1, 0x2d, &choice_index_or_guest_type);
								cm_RequestChangeAttribute();
								d2_DialogCloseRequested = 1;
								second_choice_value = choice_index_or_guest_type;
								action_record_or_list_value = 1;
								break;
							}
							choice_index_or_guest_type = choice_index_or_guest_type + 1;
						} while (choice_index_or_guest_type < 6);
					}
				} while (main_RunFrameLoop((int) d2_ShowFestInvitation, 0x677c7));
				invitation_result_or_empty_guest = action_record_or_list_value;
			}
			else {
				choice_index_or_guest_type = 5;
				cm_BeginPacketFieldDelta(invitation_record, *(unsigned int*) (invitation_record + 2));
				cm_AppendPacketFieldDelta(1, 1, 0x2d, &choice_index_or_guest_type);
				cm_RequestChangeAttribute();
				action_record_or_list_value = invitation_result_or_empty_guest;
			}
			if (action_record_or_list_value) {
				d2_DestroyForm(current_form_id);
				party_summary_item_id = -1;
				rebuild_guest_dialog = 1;
				commit = -1;
				cancel_button_id = -1;
				form_or_guest_id = d2_LoadForm(0, 0, (char*) FEST_GUEST_FORM);
				current_form_id = form_or_guest_id;
				d2_SetForm(form_or_guest_id, 0);
				d2_InitWindowBounds(d2_CurrentWindowId);
				d2_CenterDialogWindows(form_or_guest_id);
				d2_SetOverlayAnimation(0, 0);
				d2_DialogButtonAction = -1;
				action_record_or_list_value = -1;
				do {
					if (rebuild_guest_dialog) {
						action_record_or_list_value = 0;
						rebuild_guest_dialog = 0;
						d2_SetForm(form_or_guest_id, 1);
						io_AppendText(str_dollar_C);
						io_AppendText((char*) (0x1769), &timer);
						party.text = 0;
						party.ent = (unsigned int) gm_LocalPlayerSlot * 0x21c + FEST_PLAYER_TABLE;
						record_or_guest_selection = 0;
						party.b = second_choice_value;
						party.count = 0;
						party.a = first_choice_value;
						do {
							guest_entity_record =
								*(unsigned short**) ((int) selected_guest_records + action_record_or_list_value);
							if (guest_entity_record != 0) {
								localized_label_id = io_AppendText((char*) (0x176a), *guest_entity_record);
								*(unsigned int*) ((int) dialog_item_ids + action_record_or_list_value) =
									d2_GetWindowListItem(form_or_guest_id, 1, localized_label_id);
								party.members[party.count++].ent = (unsigned int) guest_entity_record;
								record_or_guest_selection += 1;
							}
							else {
								*(unsigned int*) ((int) dialog_item_ids + action_record_or_list_value) = 0xffffffff;
							}
							action_record_or_list_value += 4;
						} while (action_record_or_list_value < 0x10);
						gm_ResolveDinnerParty(&party, 0);
						d2_SetForm(form_or_guest_id, 2);
						io_AppendText(str_dollar_C);
						localized_label_id = io_AppendText((char*) (0x176b), party.text);
						party_summary_item_id = d2_GetWindowListItem(form_or_guest_id, 2, localized_label_id);
						if (record_or_guest_selection == 4) {
							d2_SetElementEnabled(party_summary_item_id, 0);
						}
						d2_SetForm(form_or_guest_id, 3);
						io_AppendText(str_dollar_C);
						io_FormatTextBuffer(buttonLabelA, 0x176c);
						io_FormatTextBuffer(buttonLabelB, 0x176d);
						d2_CreateButtonRow(d2_CurrentWindowId, 0, buttons, 2, buttonLabelA, buttonLabelB);
						commit = buttons[0];
						cancel_button_id = buttons[1];
						if (!record_or_guest_selection) {
							d2_SetElementEnabled(buttons[0], 0);
						}
					}
					if (d2_DialogButtonAction != -1) {
						if (io_RightButtonReleased) {
							invitation_result_or_empty_guest = 0;
							d2_DialogCloseRequested = 1;
						}
						if (d2_CurrentElementId == party_summary_item_id) {
							memset(target_picker_query + 7, 0xff, 8 * sizeof(int));
							guest_id_cursor = target_picker_query + 7;
							target_picker_query[5] |= 2;
							record_or_guest_selection = 0;
							do {
								if ((unsigned short*) selected_guest_records[record_or_guest_selection]) {
									*(unsigned short*) guest_id_cursor =
										*(unsigned short*) selected_guest_records[record_or_guest_selection];
									guest_id_cursor = (unsigned int*) ((int) guest_id_cursor + 2);
								}
								record_or_guest_selection += 1;
							} while (record_or_guest_selection < 4);
							record_or_guest_selection =
								d2_OpenTargetPicker(target_picker_query, (char*) FEST_PICKER_LABEL, 0, 0);
							if (record_or_guest_selection) {
								query_result_or_guest_index = 0;
								do {
									if ((candidate_guest_record =
											 selected_guest_records[query_result_or_guest_index]) == 0) {
										selected_guest_records[query_result_or_guest_index] = record_or_guest_selection;
										rebuild_guest_dialog = 1;
										break;
									}
									query_result_or_guest_index += 1;
								} while (query_result_or_guest_index < 4);
							}
						}
						else if (d2_CurrentElementId == commit) {
							query_result_or_guest_index = 0;
							invitation_result_or_empty_guest = -1;
							((HE_MESSAGE_HEADER*) message)->f_4.u8 = 0x37;
							*(unsigned int*) (message + 0x6c) = 0;
							((HE_MESSAGE_HEADER*) message)->f_36.u8 = 2;
							((HE_MESSAGE_HEADER*) message)->f_8.u32 =
								*((unsigned int*) gm_EntityIdField + (unsigned int) gm_LocalPlayerSlot * 135);
							((HE_MESSAGE_HEADER*) message)->f_c.u32 = *(unsigned int*) (venue_record + 1);
							cm_SendCopyEntityData(message);
							record_or_guest_selection = 0;
							do {
								action_record_or_list_value = selected_guest_records[query_result_or_guest_index];
								if (action_record_or_list_value) {
									cm_BeginPacketFieldDelta(
										invitation_record,
										*(unsigned int*) (invitation_record + 2)
									);
									cm_AppendPacketFieldDelta(
										4,
										1,
										record_or_guest_selection * 4 + 0x1c,
										(unsigned int*) (action_record_or_list_value + 4)
									);
									cm_RequestChangeAttribute();
									((HE_MESSAGE_HEADER*) message)->f_4.u8 = 0x36;
									((HE_MESSAGE_HEADER*) message)->f_8.u32 =
										*(unsigned int*) (action_record_or_list_value + 4);
									*(unsigned int*) (message + 0x68) = 0;
									((HE_MESSAGE_HEADER*) message)->f_c.u32 = *(unsigned int*) (venue_record + 1);
									*(int*) (message + 0x5c) = timer.b;
									*(int*) (message + 0x60) = timer.c;
									*(int*) (message + 0x58) = timer.a;
									*(unsigned short*) (message + 0x64) = timer.d;
									choice_index_or_guest_type = *(unsigned char*) (action_record_or_list_value + 2);
									if (choice_index_or_guest_type == 6) {
										((HE_MESSAGE_HEADER*) message)->f_36.u8 = 9;
									}
									else {
										((HE_MESSAGE_HEADER*) message)->f_36.u8 = 1;
										if (choice_index_or_guest_type == 7) {
											((HE_MESSAGE_HEADER*) message)->f_36.u8 = 9;
										}
									}
									cm_SendCopyEntityData(message);
									record_or_guest_selection += 1;
								}

								query_result_or_guest_index += 1;
								form_or_guest_id = current_form_id;
								action_record_or_list_value = party_summary_item_id;
							} while (query_result_or_guest_index < 4);
							for (query_result_or_guest_index = record_or_guest_selection;
								 query_result_or_guest_index < 4;
								 query_result_or_guest_index++) {
								cm_BeginPacketFieldDelta(invitation_record, *(unsigned int*) (invitation_record + 2));
								cm_AppendPacketFieldDelta(
									4,
									1,
									query_result_or_guest_index * 4 + 0x1c,
									&invitation_result_or_empty_guest
								);
								cm_RequestChangeAttribute();
							}
							invitation_result_or_empty_guest = 1;
							d2_DialogCloseRequested = 1;
						}
						else if (d2_CurrentElementId == cancel_button_id) {
							invitation_result_or_empty_guest = 0;
							d2_DialogCloseRequested = 1;
						}
						else {
							record_or_guest_selection = 0;
							do {
								if (d2_CurrentElementId ==
									*(int*) ((int) dialog_item_ids + record_or_guest_selection)) {
									*(unsigned int*) ((int) selected_guest_records + record_or_guest_selection) = 0;
									rebuild_guest_dialog = 1;
								}
								record_or_guest_selection += 4;
							} while (record_or_guest_selection < 0x10);
						}
					}
				} while (main_RunFrameLoop((int) d2_ShowFestInvitation, 0x677c7));
				if (invitation_result_or_empty_guest) {
					d2_DestroyForm(form_or_guest_id);
					goto initialize_party_invitation;
				}
			}
		}
	}
	else {
		timer = *(pos14_7f4c00*) (action_record_or_list_value + 0x52);
		guest_id_cursor = (unsigned int*) (invitation_record + 0x1c);
		action_record_or_list_value = 0;
		do {
			form_or_guest_id = *guest_id_cursor;
			selected_guest_records[action_record_or_list_value] = gm_LookupEntityRecordById(form_or_guest_id);
			action_record_or_list_value += 1;
			guest_id_cursor = &guest_id_cursor[1];
		} while (action_record_or_list_value < 4);
		first_choice_value = *(unsigned char*) (record_or_guest_selection + 0x2c);
		second_choice_value = *(unsigned char*) (record_or_guest_selection + 0x2d);
	initialize_party_invitation:

		party.b = second_choice_value;
		party.a = first_choice_value;
		party.text = 0;
		party.ent = (unsigned int) gm_LocalPlayerSlot * 0x21c + FEST_PLAYER_TABLE;
		form_or_guest_id = d2_LoadForm(0, 0, (char*) FEST_FORM);
		current_form_id = form_or_guest_id;
		d2_SetForm(form_or_guest_id, 0);
		d2_InitWindowBounds(d2_CurrentWindowId);
		d2_CenterDialogWindows(form_or_guest_id);
		d2_SetOverlayAnimation(0, 0);
		d2_SetForm(form_or_guest_id, 1);
		io_AppendText(str_dollar_C);
		io_AppendText((char*) (0x1780), &timer);
		party.count = 0;
		action_record_or_list_value = 0;
		do {
			guest_entity_record = (unsigned short*) selected_guest_records[action_record_or_list_value];
			if (guest_entity_record != 0) {
				party.members[party.count].ent = (unsigned int) guest_entity_record;
				party.count++;
				io_AppendText((char*) (0x1781), *guest_entity_record);
			}
			action_record_or_list_value += 1;
		} while (action_record_or_list_value < 4);
		io_AppendText((char*) (0x1782), first_choice_value + 0x1773);
		if (entity_query_has_result != 0) {
			io_AppendText((char*) (0x1783), second_choice_value + 0x177a);
		}
		gm_ResolveDinnerParty(&party, 0);
		io_AppendText((char*) (0x1784), party.text);
		d2_DialogButtonAction = -1;
		do {
			if (io_RightButtonReleased) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((int) d2_ShowFestInvitation, 0x677c7));
	}
	d2_DestroyForm(current_form_id);
	d3_EndCameraAndUiMode();
}
