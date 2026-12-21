#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/entity.h"
#define CANDIDATE_SLOTS ((char*) g_slot_table)
#else
#define CANDIDATE_SLOTS gm_EntitySlotTable
#endif
extern char str_Z_s[9];
extern float flt_350_0;
extern float flt_650_0;

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_ClearWindowChildren(int, int);
int amt_FindOfficeSlotsByKind(int, int, char*);
int amt_CollectOfficeGroup7(int, int, char*);
int gm_LookupEntityRecordById(int);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, ...);
HE_ACTION_RECORD* he_fn_Handlung(void);
int CountMatchingStraftatEntries(int, unsigned short);
float gm_GetEntityHealth(char*);
int d2_DrawOfficeCandidateGrid(int, int, int, int, int, short*);
int d2_DrawPersonCardGrid(int, int, int, int, int, int);
void d2_SetElementEnabled(int, int);
void d2_SetFormVisibility(int, int);
void d2_ShowAmtInfo(int, int);
int main_RunFrameLoop(int, int);
void d2_DestroyForm(int);

typedef struct {
	int candidateEntity;
	int infoElementId;
	int selectionElementId;
	int text;
	int pad10;
	int pad14;
	int pad18;
	int text1;
	int text2;
	int text3;
	int text4;
	int pad2c;
	int pad30;
	int pad34;
} D2_AMT_CANDIDATE_REC;

/* ADDRESS: GOLD 0x005c1650 */
/* ADDRESS: GOLDTL 0x005cd810 */
/* ADDRESS: GOLDDETL 0x005af2a0 */
/* ADDRESS: GOLDDE 0x005c1500 */
void d2_RunAmtCandidatesDialog(int office)
{
	char officeSlots[0x90];
	char group7Slots[0x90];
	D2_AMT_CANDIDATE_REC candidates[8];
	short* selectedEntity;
	int hasSelection;
	int formId;
	char* candidateEntity;
	char* gridFocus;
	float health;
	int candidateCount;
	int refreshGrid;
	int i;
	int candidateId;
	HE_ACTION_RECORD* action;
	D2_AMT_CANDIDATE_REC* candidate;

	candidateCount = 0;
	selectedEntity = 0;
	formId = d2_LoadForm(0, 0, "special\\amt2");
#if defined(REBREW_GOLD)
	d2_CenterTopLevelWindows(formId);
#else
	d2_CenterDialogWindows(formId);
#endif
	hasSelection = 0;
	refreshGrid = 1;
	for (;;) {
		if (refreshGrid) {
			d2_SetForm(formId, 2);
			io_AppendText(str_dollar_C);
			if (hasSelection) {
				io_AppendText((char*) (0xa0), (unsigned short) *selectedEntity);
			}
			else {
				io_AppendText(str_Z_s, office + 0x12b2);
			}
			d2_SetForm(formId, 3);
			io_AppendText(str_dollar_C);
			d2_SetForm(formId, 1);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			for (i = 0; i < 8; i++) {
				candidates[i].candidateEntity = 0;
				candidates[i].infoElementId = -1;
				candidates[i].text = 0;
			}
			if (((0 < office) && (office < 7)) || (office == 8)) {
				candidateCount = amt_FindOfficeSlotsByKind(office, 6, officeSlots);
				for (i = 0; i < candidateCount; i++) {
					candidates[i].candidateEntity = gm_LookupEntityRecordById(*(int*) (officeSlots + i * 0x18 + 4));
					candidates[i].text = *(unsigned char*) (officeSlots + i * 0x18 + 8);
				}
			}
			else if (office == 7) {
				candidateCount = amt_CollectOfficeGroup7(0, 6, group7Slots);
				for (i = 0; i < candidateCount; i++) {
					candidates[i].candidateEntity = gm_LookupEntityRecordById(*(int*) (group7Slots + i * 0x18 + 4));
					candidates[i].text = *(unsigned char*) (group7Slots + i * 0x18 + 8);
				}
			}
			else {
				return;
			}
			if (!candidateCount) {
				return;
			}
			for (i = 0; i < candidateCount; i++) {
				candidate = &candidates[i];
				candidateEntity = (char*) candidate->candidateEntity;
				if (!candidateEntity) {
					continue;
				}
				candidate->text1 = candidateEntity[0xc] ? 0x6c9 : 0x6ca;
				candidate->text2 = 0;
				if ((*(unsigned char*) (CANDIDATE_SLOTS + gm_LocalPlayerSlot * 0x21c + 9) !=
					 *(unsigned char*) (candidateEntity + 9)) &&
					(*(unsigned int*) (candidateEntity + 0x1c8) & 0x800000)) {
					action = he_StartHandlungSearch(1, 0, 0x6f);
					while (action) {
						if ((action->f_ac.s32 == *(int*) (gm_LocalPlayerSlot * 0x21c + gm_EntityIdField)) &&
							(*(int*) (candidateEntity + 4) == action->f_b0)) {
							candidate->text2 = 0x6cc;
							break;
						}
						action = he_fn_Handlung();
					}
				}
				candidateId = *(int*) (candidateEntity + 4);
				candidate->text3 = 0;
				if (CountMatchingStraftatEntries(candidateId, gm_LocalPlayerSlot) > 0) {
					candidate->text3 = 0x6cd;
				}
				else {
					action = he_StartHandlungSearch(1, 0, 0x18);
					while (action) {
						if ((action->house == gm_LocalPlayerSlot) &&
							(*(int*) (candidateEntity + 4) == action->f_c4.s32)) {
							candidate->text3 = 0x6ce;
							break;
						}
						action = he_fn_Handlung();
					}
				}
				candidate->text4 = 0;
				action = he_StartHandlungSearch(1, 0, 0x45);
				while (action) {
					if ((action->f_ac.s32 == *(int*) (gm_LocalPlayerSlot * 0x21c + gm_EntityIdField)) &&
						(*(int*) (candidateEntity + 4) == action->f_b0)) {
						candidate->text4 = 0x6cb;
						goto check4;
					}
					action = he_fn_Handlung();
				}
			check4:
				if (!candidate->text4) {
					health = gm_GetEntityHealth(candidateEntity);
					if (health < flt_100_0) {
						candidate->text4 = 0x6d2;
					}
					else if (health < flt_350_0) {
						candidate->text4 = 0x6d1;
					}
					else if (health < flt_650_0) {
						candidate->text4 = 0x6d0;
					}
					else {
						candidate->text4 = 0x6cf;
					}
				}
			}
			if (office && (office != 7)) {
				gridFocus = (char*) selectedEntity;
				if (!gridFocus) {
					gridFocus = (gm_LocalPlayerSlot * 0x21c + CANDIDATE_SLOTS);
				}
				d2_DrawOfficeCandidateGrid(
					d2_CurrentWindowId,
					office,
					0,
					candidateCount,
					(int) candidates,
					(short*) gridFocus
				);
			}
			else {
				gridFocus = (char*) selectedEntity;
				if (!gridFocus) {
					gridFocus = (gm_LocalPlayerSlot * 0x21c + CANDIDATE_SLOTS);
				}
				d2_DrawPersonCardGrid(d2_CurrentWindowId, office, 0, candidateCount, (int) candidates, (int) gridFocus);
			}
			for (i = 0; i < candidateCount; i++) {
#if defined(REBREW_GOLD)
				d2_SetElementEnabledVisibility(candidates[i].infoElementId, 1);
#else
				d2_SetElementEnabled(candidates[i].infoElementId, 1);
#endif
				if (candidates[i].selectionElementId != -1) {
#if defined(REBREW_GOLD)
					d2_SetElementEnabledVisibility(candidates[i].selectionElementId, 1);
#else
					d2_SetElementEnabled(candidates[i].selectionElementId, 1);
#endif
				}
			}
			refreshGrid = 0;
		}
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
		else {
			if (io_MiddleButtonHeld) {
				if (!hasSelection) {
					selectedEntity = 0;
					for (i = 0; i < candidateCount; i++) {
						if (candidates[i].selectionElementId == d2_CurrentElementId) {
							goto found2;
						}
					}
					goto loopend;
				found2:
					if ((i > -1) && (i < candidateCount)) {
						candidateEntity = (char*) candidates[i].candidateEntity;
						if (candidateEntity) {
							selectedEntity = 0;
							refreshGrid = 1;
							if (*(unsigned short*) candidateEntity != 0xffff) {
								selectedEntity = (short*) candidateEntity;
								hasSelection = 1;
							}
						}
					}
					goto loopend;
				}
			}
			else if (hasSelection) {
				hasSelection = 0;
				selectedEntity = 0;
				refreshGrid = 1;
				goto loopend;
			}
			if (io_LeftButtonPressed && (d2_DialogButtonAction != -1)) {
				for (i = 0; i < candidateCount; i++) {
					if (candidates[i].infoElementId == d2_CurrentElementId) {
						goto found1;
					}
				}
				goto setagain1;
			found1:
				if ((i > -1) && (i < candidateCount)) {
					candidateEntity = (char*) candidates[i].candidateEntity;
					if (!candidateEntity || (*(unsigned short*) candidateEntity == 0xffff)) {
						selectedEntity = 0;
						hasSelection = 0;
					}
					d2_SetFormVisibility(formId, 0);
					d2_ShowAmtInfo(candidates[i].text, (int) candidateEntity);
					d2_SetFormVisibility(formId, 1);
				}
			setagain1:
				refreshGrid = 1;
			}
		}
	loopend:
		if (!main_RunFrameLoop((int) d2_RunAmtCandidatesDialog, 0x657c7)) {
#if defined(REBREW_GOLD)
			d2_FreeWindowSlot(formId);
#else
			d2_DestroyForm(formId);
#endif
			return;
		}
	}
}
