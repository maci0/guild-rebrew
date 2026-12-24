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
#define FEST_PLAYER_TABLE ((int) gm_EntitySlotTable)
#define FEST_FORM ((int) "locations\\wohnsitz\\fest2")
#define FEST_LIST_LABEL ((int) "$L%ia[%s]$A")
#define FEST_LAST_LABEL ((int) "$L%in[%s]")
#define FEST_GUEST_FORM ((int) "locations\\wohnsitz\\fest")
#define FEST_PICKER_LABEL ((int) "$ZZum Fest einladen")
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
extern const __int64 gm_TargetPersonTypeMask;
extern int d2_CurrentWindowId, d2_DialogCloseRequested;
extern unsigned short gm_LocalPlayerSlot;
int d3_FreeObjectAnimation();
int d3_SetNodePosition();
int d3_SetObjectRotation();
int CompareVector3WithinTolerance();
int d2_LoadForm();
int d2_GetWindowListItem();
int d2_SetForm();
int d2_SetOverlayAnimation();
int gm_ResolveDinnerParty();
int cm_BeginPacketFieldDelta();
int cm_AppendPacketFieldDelta(unsigned char, unsigned char, unsigned short, char*);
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
int main_RunFrameLoop();
int he_fn_Handlung();
int he_StartHandlungSearch();
int d2_OpenTargetPicker();

/* ADDRESS: GOLDTL 0x005c18e0 */
/* ADDRESS: GOLDDETL 0x005a3d20 */
/* ADDRESS: GOLDDE 0x005b5e80 */
void d2_ShowFestInvitation(int venue_record, int invitation_record)
{
	int form;
	int action;
	int i;
	int result;
	int first_choice;
	int second_choice;
	int has_result;
	unsigned int query[20];
	pos14_7f4c00 timer;
	FEST_PARTY_PREVIEW party;
	int buttons[2];
	int dialog_item_ids[6];
	int guests[4];
	char buttonLabelA[256];
	char buttonLabelB[256];
	char message[0xf8];

	result = 0;
	timer = gm_GameTime;
	first_choice = 6;
	memset(query, 0, sizeof(query));
	query[4] = 6;
	guests[0] = 0;
	guests[1] = 0;
	guests[2] = 0;
	guests[3] = 0;
	second_choice = 5;
	query[1] = 0x400;
	query[2] = *(int*) &gm_TargetPersonTypeMask;
	query[3] = ((int*) &gm_TargetPersonTypeMask)[1];
	gm_AddTime(&timer, 0x18, 0, 0);
	*(short*) &timer.b = 0x14;
	*(int*) ((char*) &timer + 6) = 0;
	action = he_StartHandlungSearch(1, 0, 0x37);
	while (action != 0 && *(int*) (action + 0x10) != *(int*) (venue_record + 1)) {
		action = he_fn_Handlung();
	}
	has_result = gm_QueryEntities(*(int*) (venue_record + 0x5d), 1, 0, 0x18) != 0;
	if (action == 0) {
		{
			unsigned char choice;

			form = d2_LoadForm(0, 0, (char*) FEST_FORM);
			d2_SetForm(form, 0);
			d2_InitWindowBounds(d2_CurrentWindowId);
			d2_CenterDialogWindows(form);
			d2_SetOverlayAnimation(0, 0);
			d2_DialogButtonAction = -1;
			d2_SetForm(form, 1);
			io_AppendText(str_dollar_C);
			io_AppendText((char*) (0x1772));
			for (choice = 0; choice < 5; choice++) {
				dialog_item_ids[choice] =
					d2_GetWindowListItem(form, 1, io_AppendText((char*) FEST_LIST_LABEL, choice + 0x1773));
			}
			dialog_item_ids[choice] =
				d2_GetWindowListItem(form, 1, io_AppendText((char*) FEST_LAST_LABEL, choice + 0x1773));
			d2_DialogButtonAction = -1;
			do {
				if (io_RightButtonReleased != 0) {
					result = 0;
					d2_DialogCloseRequested = 1;
				}
				if (d2_DialogButtonAction != -1) {
					for (choice = 0; choice < 6; choice++) {
						if (d2_CurrentElementId == dialog_item_ids[choice]) {
							cm_BeginPacketFieldDelta(invitation_record, *(int*) (invitation_record + 2));
							cm_AppendPacketFieldDelta(1, 1, 0x2c, (char*) &choice);
							cm_RequestChangeAttribute();
							d2_DialogCloseRequested = 1;
							first_choice = choice;
							result = 1;
							break;
						}
					}
				}
			} while (main_RunFrameLoop((int) d2_ShowFestInvitation, 0x677c7) != 0);
			if (result == 0) {
				goto done;
			}
			if (has_result != 0) {
				d2_SetForm(form, 1);
				io_AppendText(str_dollar_C);
				io_AppendText((char*) (0x1779));
				for (choice = 0; choice < 5; choice++) {
					dialog_item_ids[choice] =
						d2_GetWindowListItem(form, 1, io_AppendText((char*) FEST_LIST_LABEL, choice + 0x177a));
				}
				dialog_item_ids[choice] =
					d2_GetWindowListItem(form, 1, io_AppendText((char*) FEST_LAST_LABEL, choice + 0x177a));
				d2_DialogButtonAction = -1;
				do {
					if (io_RightButtonReleased != 0) {
						result = 0;
						d2_DialogCloseRequested = 1;
					}
					if (d2_DialogButtonAction != -1) {
						for (choice = 0; choice < 6; choice++) {
							if (d2_CurrentElementId == dialog_item_ids[choice]) {
								cm_BeginPacketFieldDelta(invitation_record, *(int*) (invitation_record + 2));
								cm_AppendPacketFieldDelta(1, 1, 0x2d, (char*) &choice);
								cm_RequestChangeAttribute();
								d2_DialogCloseRequested = 1;
								second_choice = choice;
								result = 1;
								break;
							}
						}
					}
				} while (main_RunFrameLoop((int) d2_ShowFestInvitation, 0x677c7) != 0);
			}
			else {
				unsigned char none = 5;

				cm_BeginPacketFieldDelta(invitation_record, *(int*) (invitation_record + 2));
				cm_AppendPacketFieldDelta(1, 1, 0x2d, (char*) &none);
				cm_RequestChangeAttribute();
			}
			if (result == 0) {
				goto done;
			}
		}
		{
			int rebuild;
			int summary_item;
			int commit;
			int cancel;
			int count;
			int guest;

			d2_DestroyForm(form);
			summary_item = -1;
			rebuild = 1;
			commit = -1;
			cancel = -1;
			form = d2_LoadForm(0, 0, (char*) FEST_GUEST_FORM);
			d2_SetForm(form, 0);
			d2_InitWindowBounds(d2_CurrentWindowId);
			d2_CenterDialogWindows(form);
			d2_SetOverlayAnimation(0, 0);
			d2_DialogButtonAction = -1;
			do {
				if (rebuild != 0) {
					rebuild = 0;
					d2_SetForm(form, 1);
					io_AppendText(str_dollar_C);
					io_AppendText((char*) (0x1769), &timer);
					party.ent = (unsigned int) gm_LocalPlayerSlot * 0x21c + FEST_PLAYER_TABLE;
					party.b = second_choice;
					party.a = first_choice;
					party.text = 0;
					count = 0;
					party.count = 0;
					for (i = 0; i < 4; i++) {
						guest = guests[i];
						if (guest != 0) {
							dialog_item_ids[i] = d2_GetWindowListItem(
								form,
								1,
								io_AppendText((char*) (0x176a), *(unsigned short*) guest)
							);
							party.members[party.count].ent = guest;
							party.count++;
							count++;
						}
						else {
							dialog_item_ids[i] = -1;
						}
					}
					gm_ResolveDinnerParty(&party, 0);
					d2_SetForm(form, 2);
					io_AppendText(str_dollar_C);
					summary_item = d2_GetWindowListItem(form, 2, io_AppendText((char*) (0x176b), party.text));
					if (count == 4) {
						d2_SetElementEnabled(summary_item, 0);
					}
					d2_SetForm(form, 3);
					io_AppendText(str_dollar_C);
					io_FormatTextBuffer(buttonLabelA, 0x176c);
					io_FormatTextBuffer(buttonLabelB, 0x176d);
					d2_CreateButtonRow(d2_CurrentWindowId, 0, buttons, 2, buttonLabelA, buttonLabelB);
					commit = buttons[0];
					cancel = buttons[1];
					if (count == 0) {
						d2_SetElementEnabled(commit, 0);
					}
				}
				if (d2_DialogButtonAction != -1) {
					if (io_RightButtonReleased != 0) {
						result = 0;
						d2_DialogCloseRequested = 1;
					}
					if (d2_CurrentElementId == summary_item) {
						unsigned short* ids;

						memset(query + 7, 0xff, 8 * sizeof(int));
						query[5] |= 2;
						ids = (unsigned short*) (query + 7);
						for (i = 0; i < 4; i++) {
							if (guests[i] != 0) {
								*ids++ = *(unsigned short*) guests[i];
							}
						}
						guest = d2_OpenTargetPicker(query, (char*) FEST_PICKER_LABEL, 0, 0);
						if (guest != 0) {
							for (i = 0; i < 4; i++) {
								if (guests[i] == 0) {
									guests[i] = guest;
									rebuild = 1;
									break;
								}
							}
						}
					}
					else if (d2_CurrentElementId == commit) {
						int empty = -1;

						((HE_MESSAGE_HEADER*) message)->f_4.u8 = 0x37;
						*(unsigned int*) (message + 0x6c) = 0;
						((HE_MESSAGE_HEADER*) message)->f_36.u8 = 2;
						((HE_MESSAGE_HEADER*) message)->f_8.u32 =
							*((unsigned int*) gm_EntityIdField + (unsigned int) gm_LocalPlayerSlot * 135);
						((HE_MESSAGE_HEADER*) message)->f_c.u32 = *(unsigned int*) (venue_record + 1);
						cm_SendCopyEntityData(message);
						count = 0;
						for (i = 0; i < 4; i++) {
							guest = guests[i];
							if (guest != 0) {
								cm_BeginPacketFieldDelta(invitation_record, *(int*) (invitation_record + 2));
								cm_AppendPacketFieldDelta(4, 1, count * 4 + 0x1c, (char*) (guest + 4));
								cm_RequestChangeAttribute();
								((HE_MESSAGE_HEADER*) message)->f_4.u8 = 0x36;
								((HE_MESSAGE_HEADER*) message)->f_8.u32 = *(unsigned int*) (guest + 4);
								((HE_MESSAGE_HEADER*) message)->f_c.u32 = *(unsigned int*) (venue_record + 1);
								*(pos14_7f4c00*) (message + 0x58) = timer;
								*(unsigned int*) (message + 0x68) = 0;
								if (*(unsigned char*) (guest + 2) == 6 || *(unsigned char*) (guest + 2) == 7) {
									((HE_MESSAGE_HEADER*) message)->f_36.u8 = 9;
								}
								else {
									((HE_MESSAGE_HEADER*) message)->f_36.u8 = 1;
								}
								cm_SendCopyEntityData(message);
								count++;
							}
						}
						for (i = count; i < 4; i++) {
							cm_BeginPacketFieldDelta(invitation_record, *(int*) (invitation_record + 2));
							cm_AppendPacketFieldDelta(4, 1, i * 4 + 0x1c, (char*) &empty);
							cm_RequestChangeAttribute();
						}
						result = 1;
						d2_DialogCloseRequested = 1;
					}
					else if (d2_CurrentElementId == cancel) {
						result = 0;
						d2_DialogCloseRequested = 1;
					}
					else {
						for (i = 0; i < 4; i++) {
							if (d2_CurrentElementId == dialog_item_ids[i]) {
								guests[i] = 0;
								rebuild = 1;
							}
						}
					}
				}
			} while (main_RunFrameLoop((int) d2_ShowFestInvitation, 0x677c7) != 0);
			if (result == 0) {
				goto done;
			}
			d2_DestroyForm(form);
		}
	}
	else {
		timer = *(pos14_7f4c00*) (action + 0x52);
		for (i = 0; i < 4; i++) {
			guests[i] = gm_LookupEntityRecordById(((int*) (invitation_record + 0x1c))[i]);
		}
		first_choice = *(unsigned char*) (invitation_record + 0x2c);
		second_choice = *(unsigned char*) (invitation_record + 0x2d);
	}
	party.ent = (unsigned int) gm_LocalPlayerSlot * 0x21c + FEST_PLAYER_TABLE;
	party.b = second_choice;
	party.a = first_choice;
	party.text = 0;
	form = d2_LoadForm(0, 0, (char*) FEST_FORM);
	d2_SetForm(form, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_CenterDialogWindows(form);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(form, 1);
	io_AppendText(str_dollar_C);
	io_AppendText((char*) (0x1780), &timer);
	party.count = 0;
	for (i = 0; i < 4; i++) {
		if (guests[i] != 0) {
			party.members[party.count].ent = guests[i];
			party.count++;
			io_AppendText((char*) (0x1781), *(unsigned short*) guests[i]);
		}
	}
	io_AppendText((char*) (0x1782), first_choice + 0x1773);
	if (has_result != 0) {
		io_AppendText((char*) (0x1783), second_choice + 0x177a);
	}
	gm_ResolveDinnerParty(&party, 0);
	io_AppendText((char*) (0x1784), party.text);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_ShowFestInvitation, 0x677c7) != 0);
done:
	d2_DestroyForm(form);
	d3_EndCameraAndUiMode();
}
