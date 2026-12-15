#include "Develop/DieGildeAddOn/game/he_message_header.h"
void d2_ShowFestInvitation(int a0);
#define FEST_CALLBACK ((int) d2_ShowFestInvitation)
#if defined(REBREW_GOLD)
extern unsigned char g_slot_table[];
#define FEST_PLAYER_TABLE ((int) g_slot_table)
#define FEST_FORM 0x62ce70
#define FEST_LIST_LABEL 0x62ce64
#define FEST_LAST_LABEL 0x62ce58
#define FEST_GUEST_FORM 0x62ce40
#define FEST_PICKER_LABEL 0x62ce2c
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
} Party5c18e0;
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
int d3_AnimateCameraToStoredTransform();
void sv_ResetSelectionState(void);
int d3_EndCameraAndUiMode();
int d2_CreateButtonRow();
int d2_InitWindowBounds();
int main_RunFrameLoop();
int he_fn_Handlung();
int he_StartHandlungSearch();
int d2_OpenTargetPicker();

/* ADDRESS: GOLDTL 0x005c18e0 */
/* ADDRESS: GOLDDE 0x005a3d20 */
void d2_ShowFestInvitation(int a0, int a1)
{
	unsigned int* v1;
	int v10;
	unsigned int localized_label_id;
	int v12;
	unsigned int v13;
	unsigned int* v14;
	unsigned int target_picker_query[20];
	pos14_7f4c00 timer;
	Party5c18e0 party;
	int buttons[2];
	int dialog_item_ids[6];
	int rebuild_guest_dialog;
	unsigned short* guest_entity_record;
	int selected_guest_records[4];
	int commit;
	char buttonLabelA[256];
	char buttonLabelB[256];
	char message[0xf0];
	int v27;
	unsigned int current_form_id;
	unsigned int first_choice_value;

	unsigned int second_choice_value;
	int party_summary_item_id;
	unsigned int entity_query_has_result;
	int cancel_button_id;

	unsigned int candidate_guest_record;
	unsigned int v56;
	int v57;
	int v58;
	int v59;
	unsigned char v6;
	int v60;
	int v61;
	unsigned int v62;
	unsigned short* v7;
	int v8;
	unsigned int v9;

	timer = gm_GameTime;
	memset(target_picker_query, 0, sizeof(target_picker_query));
	first_choice_value = 6;
	target_picker_query[4] = 6;
	v27 = 0;
	selected_guest_records[0] = 0;
	selected_guest_records[1] = 0;
	selected_guest_records[2] = 0;
	selected_guest_records[3] = 0;
	second_choice_value = 5;
	target_picker_query[1] = 0x400;
	target_picker_query[2] = gm_TargetPersonTypeMask;
	target_picker_query[3] = gm_TargetPersonFilter;
	gm_AddTime(&timer, 0x18, 0, 0);
	timer.b = 0x14;
	*(unsigned int*) &timer.c = 0;
	v12 = he_StartHandlungSearch(1, 0, 0x37);
	v10 = a0;
	while ((v12 && (*(int*) (v12 + 0x10) != *(int*) (v10 + 1)))) {
		v12 = he_fn_Handlung();
	}
	v8 = gm_QueryEntities(*(unsigned int*) (v10 + 0x5d), 1, 0, 0x18);
	v10 = a1;
	entity_query_has_result = -(v8 ? -1 : 0);
	if (v12 == 0) {
		v9 = d2_LoadForm(0, 0, (char*) FEST_FORM);
		current_form_id = v9;
		d2_SetForm(v9, 0);
		d2_InitWindowBounds(d2_CurrentWindowId);
		d2_CenterDialogWindows(v9);
		d2_SetOverlayAnimation(0, 0);
		d2_DialogButtonAction = 0xffffffff;
		d2_SetForm(v9, 1);
		io_AppendText(str_dollar_C);
		io_AppendText((char*) (0x1772));
		v6 = 0;
		do {
			v12 = d2_GetWindowListItem(v9, 1, io_AppendText((char*) FEST_LIST_LABEL, v6 + 0x1773));
			dialog_item_ids[v6] = v12;
			v6 = v6 + 1;
		} while (v6 < 5);
		v10 = d2_GetWindowListItem(v9, 1, io_AppendText((char*) FEST_LAST_LABEL, v6 + 0x1773));
		v12 = a1;
		d2_DialogButtonAction = -1;
		dialog_item_ids[v6 & 0xff] = v10;
		v10 = v27;
		do {
			if (io_RightButtonReleased) {
				v10 = 0;
				d2_DialogCloseRequested = 1;
			}
			if (d2_DialogButtonAction != -1) {
				v6 = 0;
				do {
					if (d2_CurrentElementId == dialog_item_ids[v6]) {
						cm_BeginPacketFieldDelta(v12, *(unsigned int*) (v12 + 2));
						cm_AppendPacketFieldDelta(1, 1, 0x2c, &v6);
						cm_RequestChangeAttribute();
						d2_DialogCloseRequested = 1;
						first_choice_value = v6;
						v10 = 1;
						break;
					}
					v6 = v6 + 1;
				} while (v6 < 6);
			}
			v8 = main_RunFrameLoop((int) d2_ShowFestInvitation, 0x677c7);
			v9 = current_form_id;
		} while (v8);
		v27 = v10;
		if (v10) {
			if (entity_query_has_result) {
				d2_SetForm(current_form_id, 1);
				io_AppendText(str_dollar_C);
				io_AppendText((char*) (0x1779));
				v6 = 0;
				do {
					v12 = d2_GetWindowListItem(v9, 1, io_AppendText((char*) FEST_LIST_LABEL, v6 + 0x177a));
					dialog_item_ids[v6] = v12;
					v6 = v6 + 1;
				} while (v6 < 5);
				v12 = d2_GetWindowListItem(v9, 1, io_AppendText((char*) FEST_LAST_LABEL, v6 + 0x177a));
				v10 = a1;
				d2_DialogButtonAction = -1;
				dialog_item_ids[v6 & 0xff] = v12;
				v12 = v27;
				do {
					if (io_RightButtonReleased) {
						v12 = 0;
						d2_DialogCloseRequested = 1;
					}
					if (d2_DialogButtonAction != -1) {
						v6 = 0;
						do {
							if (d2_CurrentElementId == dialog_item_ids[v6]) {
								cm_BeginPacketFieldDelta(v10, *(unsigned int*) (v10 + 2));
								cm_AppendPacketFieldDelta(1, 1, 0x2d, &v6);
								cm_RequestChangeAttribute();
								d2_DialogCloseRequested = 1;
								second_choice_value = v6;
								v12 = 1;
								break;
							}
							v6 = v6 + 1;
						} while (v6 < 6);
					}
				} while (main_RunFrameLoop((int) d2_ShowFestInvitation, 0x677c7));
				v27 = v12;
			}
			else {
				v6 = 5;
				cm_BeginPacketFieldDelta(a1, *(unsigned int*) (a1 + 2));
				cm_AppendPacketFieldDelta(1, 1, 0x2d, &v6);
				cm_RequestChangeAttribute();
				v12 = v27;
			}
			if (v12) {
				d2_DestroyForm(current_form_id);
				party_summary_item_id = -1;
				rebuild_guest_dialog = 1;
				commit = -1;
				cancel_button_id = -1;
				v9 = d2_LoadForm(0, 0, (char*) FEST_GUEST_FORM);
				current_form_id = v9;
				d2_SetForm(v9, 0);
				d2_InitWindowBounds(d2_CurrentWindowId);
				d2_CenterDialogWindows(v9);
				d2_SetOverlayAnimation(0, 0);
				d2_DialogButtonAction = -1;
				v12 = -1;
				do {
					if (rebuild_guest_dialog) {
						v12 = 0;
						rebuild_guest_dialog = 0;
						d2_SetForm(v9, 1);
						io_AppendText(str_dollar_C);
						io_AppendText((char*) (0x1769), &timer);
						party.text = 0;
						v10 = 0;
						party.count = 0;
						party.b = second_choice_value;
						party.ent = (unsigned int) gm_LocalPlayerSlot * 0x21c + FEST_PLAYER_TABLE;
						party.a = first_choice_value;
						do {
							guest_entity_record = *(unsigned short**) ((int) selected_guest_records + v12);
							if (guest_entity_record != 0) {
								localized_label_id = io_AppendText((char*) (0x176a), *guest_entity_record);
								*(unsigned int*) ((int) dialog_item_ids + v12) =
									d2_GetWindowListItem(v9, 1, localized_label_id);
								party.members[party.count++].ent = (unsigned int) guest_entity_record;
								v10 += 1;
							}
							else {
								*(unsigned int*) ((int) dialog_item_ids + v12) = 0xffffffff;
							}
							v12 += 4;
						} while (v12 < 0x10);
						gm_ResolveDinnerParty(&party, 0);
						d2_SetForm(v9, 2);
						io_AppendText(str_dollar_C);
						localized_label_id = io_AppendText((char*) (0x176b), party.text);
						party_summary_item_id = d2_GetWindowListItem(v9, 2, localized_label_id);
						if (v10 == 4) {
							d2_SetElementEnabled(v12, 0);
						}
						d2_SetForm(v9, 3);
						io_AppendText(str_dollar_C);
						io_FormatTextBuffer(buttonLabelA, 0x176c);
						io_FormatTextBuffer(buttonLabelB, 0x176d);
						d2_CreateButtonRow(d2_CurrentWindowId, 0, buttons, 2, buttonLabelA, buttonLabelB);
						commit = buttons[0];
						cancel_button_id = buttons[1];
						if (!v10) {
							d2_SetElementEnabled(buttons[0], 0);
						}
					}
					if (d2_DialogButtonAction != -1) {
						if (io_RightButtonReleased) {
							v27 = 0;
							d2_DialogCloseRequested = 1;
						}
						if (d2_CurrentElementId == party_summary_item_id) {
							memset(target_picker_query + 7, 0xff, 8 * sizeof(int));
							v14 = target_picker_query + 7;
							target_picker_query[5] |= 2;
							v10 = 0;
							do {
								if ((unsigned short*) selected_guest_records[v10]) {
									*(unsigned short*) v14 = *(unsigned short*) selected_guest_records[v10];
									v14 = (unsigned int*) ((int) v14 + 2);
								}
								v10 += 1;
							} while (v10 < 4);
							v10 = d2_OpenTargetPicker(target_picker_query, (char*) FEST_PICKER_LABEL, 0, 0);
							if (v10) {
								v8 = 0;
								do {
									if ((candidate_guest_record = selected_guest_records[v8]) == 0) {
										selected_guest_records[v8] = v10;
										rebuild_guest_dialog = 1;
										break;
									}
									v8 += 1;
								} while (v8 < 4);
							}
						}
						else if (d2_CurrentElementId == commit) {
							v8 = 0;
							v27 = -1;
							((HE_MESSAGE_HEADER*) message)->f_4.u8 = 0x37;
							*(unsigned int*) (message + 0x6c) = 0;
							((HE_MESSAGE_HEADER*) message)->f_36.u8 = 2;
							((HE_MESSAGE_HEADER*) message)->f_8.u32 =
								*((unsigned int*) gm_EntityIdField + (unsigned int) gm_LocalPlayerSlot * 135);
							((HE_MESSAGE_HEADER*) message)->f_c.u32 = *(unsigned int*) (a0 + 1);
							cm_SendCopyEntityData(message);
							v10 = 0;
							do {
								v12 = selected_guest_records[v8];
								if (v12) {
									cm_BeginPacketFieldDelta(a1, *(unsigned int*) (a1 + 2));
									cm_AppendPacketFieldDelta(4, 1, v10 * 4 + 0x1c, (unsigned int*) (v12 + 4));
									cm_RequestChangeAttribute();
									((HE_MESSAGE_HEADER*) message)->f_4.u8 = 0x36;
									((HE_MESSAGE_HEADER*) message)->f_8.u32 = *(unsigned int*) (v12 + 4);
									*(unsigned int*) (message + 0x68) = 0;
									((HE_MESSAGE_HEADER*) message)->f_c.u32 = *(unsigned int*) (a0 + 1);
									*(int*) (message + 0x5c) = timer.b;
									*(int*) (message + 0x60) = timer.c;
									*(int*) (message + 0x58) = timer.a;
									*(unsigned short*) (message + 0x64) = timer.d;
									v6 = *(unsigned char*) (v12 + 2);
									if (v6 == 6) {
										((HE_MESSAGE_HEADER*) message)->f_36.u8 = 9;
									}
									else {
										((HE_MESSAGE_HEADER*) message)->f_36.u8 = 1;
										if (v6 == 7) {
											((HE_MESSAGE_HEADER*) message)->f_36.u8 = 9;
										}
									}
									cm_SendCopyEntityData(message);
									v10 += 1;
								}

								v8 += 1;
								v9 = current_form_id;
								v12 = party_summary_item_id;
							} while (v8 < 4);
							for (v8 = v10; v8 < 4; v8++) {
								cm_BeginPacketFieldDelta(a1, *(unsigned int*) (a1 + 2));
								cm_AppendPacketFieldDelta(4, 1, v8 * 4 + 0x1c, &v27);
								cm_RequestChangeAttribute();
							}
							v27 = 1;
							d2_DialogCloseRequested = 1;
						}
						else if (d2_CurrentElementId == cancel_button_id) {
							v27 = 0;
							d2_DialogCloseRequested = 1;
						}
						else {
							v10 = 0;
							do {
								if (d2_CurrentElementId == *(int*) ((int) dialog_item_ids + v10)) {
									*(unsigned int*) ((int) selected_guest_records + v10) = 0;
									rebuild_guest_dialog = 1;
								}
								v10 += 4;
							} while (v10 < 0x10);
						}
					}
				} while (main_RunFrameLoop((int) d2_ShowFestInvitation, 0x677c7));
				if (v27) {
					d2_DestroyForm(v9);
					goto label_5c221e;
				}
			}
		}
	}
	else {
		timer = *(pos14_7f4c00*) (v12 + 0x52);
		v14 = (unsigned int*) (a1 + 0x1c);
		v12 = 0;
		do {
			v9 = *v14;
			selected_guest_records[v12] = gm_LookupEntityRecordById(v9);
			v12 += 1;
			v14 = &v14[1];
		} while (v12 < 4);
		first_choice_value = *(unsigned char*) (v10 + 0x2c);
		second_choice_value = *(unsigned char*) (v10 + 0x2d);
	label_5c221e:

		party.b = second_choice_value;
		party.a = first_choice_value;
		party.text = 0;
		party.ent = (unsigned int) gm_LocalPlayerSlot * 0x21c + FEST_PLAYER_TABLE;
		v9 = d2_LoadForm(0, 0, (char*) FEST_FORM);
		current_form_id = v9;
		d2_SetForm(v9, 0);
		d2_InitWindowBounds(d2_CurrentWindowId);
		d2_CenterDialogWindows(v9);
		d2_SetOverlayAnimation(0, 0);
		d2_SetForm(v9, 1);
		io_AppendText(str_dollar_C);
		io_AppendText((char*) (0x1780), &timer);
		party.count = 0;
		v12 = 0;
		do {
			guest_entity_record = (unsigned short*) selected_guest_records[v12];
			if (guest_entity_record != 0) {
				party.members[party.count].ent = (unsigned int) guest_entity_record;
				party.count++;
				io_AppendText((char*) (0x1781), *guest_entity_record);
			}
			v12 += 1;
		} while (v12 < 4);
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
