extern int d2_WindowMetricsView[1];
extern int d2_WindowVerticalMetricsView[1];
#if defined(REBREW_GOLDDETL)
#define PROFESSION_FORM (((int) "privillegien\\CHOOSEPROFESSION2"))
#define PROFESSION_STAT_FORMAT (((int) txt_TextEntries + 0x74e4))
#define PROFESSION_CALLBACK (((int) d2_RunProfessionSelectDialog))
#define PROFESSION_ENTITY_TABLE gm_EntitySlotTable
#define PROFESSION_ICON_TABLE ((unsigned int*) ((char*) txt_TextEntries + 0x7bc))
#else
#define PROFESSION_FORM (((int) "privillegien\\CHOOSEPROFESSION2"))
#define PROFESSION_STAT_FORMAT (((int) txt_TextEntries + 0x74e4))
#define PROFESSION_CALLBACK (((int) d2_RunProfessionSelectDialog))
#define PROFESSION_ENTITY_TABLE (gm_EntitySlotTable)
#define PROFESSION_ICON_TABLE ((unsigned int*) g_14a5adc)
#endif

/* clang-format off */
#include <stdio.h>
/* clang-format on */
/* Declared ahead of game_data.h: after it, GOLDTL swaps two loads at +0xe6. */
extern char* g_14a5adc[15];
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
/* clang-format on */

/* Gold keeps the base of the title text id in the variable of the column width. */
#ifdef REBREW_GOLD
#define TITLE_BASE colW
#else
#define TITLE_BASE base
#endif

void d2_DispatchTutorialInput(int, char*, int, int);
int d2_LoadForm(D2_COORD, D2_COORD, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_AddElementToWindow(D2_COORD, D2_COORD, int, int);
void d2_SetElementFont(int, int);
void d2_SetControlText(int, int);
void d2_SetElementEnabled(int, int);
int main_RunFrameLoop(void*, int);
int he_StartHandlungSearch(int, int, int, int, int);
int io_FormatTextBuffer(void*, ...);
int d2_ShowModalMessageBox(int, int);
void d2_SetGroupVisibility(int, int);
int d2_CheckActionBlocker(char*, int);
int gm_GetRangeStatId(int, int);
void d2_DestroyForm(int);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/gold_window.h"
#define PROFESSION_ICON_NAME 0xbc
#define PROFESSION_WINDOW_WIDTH (*(short*) (d2_CurrentWindowId * 0x3c4 + (int) d2_Windows + 8))
#define PROFESSION_WINDOW_HEIGHT (*(short*) (d2_CurrentWindowId * 0x3c4 + (int) d2_Windows + 10))
#else
#define PROFESSION_ICON_NAME 0xcc
#define PROFESSION_WINDOW_WIDTH (*(int*) (d2_CurrentWindowId * D2_WINDOW_SIZE + (int) d2_WindowMetricsView))
#define PROFESSION_WINDOW_HEIGHT (*(int*) (d2_CurrentWindowId * D2_WINDOW_SIZE + (int) d2_WindowVerticalMetricsView))
#endif
#include "Develop/DieGildeAddOn/game/gold_client_globals.h"
extern unsigned int d2_RunProfessionSelectDialog(unsigned short* actor);
/* clang-format on */
/* Build the stat-level button row for the character sheet: lay out the
   fourteen stat gauges, label them from the opposite-stat table, then run
   the modal input loop that adjusts one stat at a time. */
/* ADDRESS: GOLD 0x005cd550 */
/* ADDRESS: GOLDDE 0x005cd400 */
/* ADDRESS: GOLDDETL 0x005bb050 */
/* ADDRESS: GOLDTL 0x005d97f0 */
unsigned int d2_RunProfessionSelectDialog(unsigned short* actor)
{
	int nextIdx;
	int dialog;
	int profId;
	int ctrlId;
	int rowH;
	int idx;
	int textBase;
	int padOrProf;
	int colW;
	char ch;
	char* srcIcon;
	unsigned short* ent;
	unsigned int result;
	char buf[512];
	char promptBuf[1024];
	unsigned int* iconPtr;
	char* dstIcon;

	ent = actor;
	if (*(char*) &actor[1] == '\x06') {
		result = 0;
		d2_DispatchTutorialInput(9, 0, 0, 0);
		dialog = d2_LoadForm(0, 0, (char*) PROFESSION_FORM);
		d2_CenterDialogWindows(dialog);
		d2_SetForm(dialog, 0);
		colW = (PROFESSION_WINDOW_WIDTH - 0x40) / 5;
		rowH = (PROFESSION_WINDOW_HEIGHT - 0x84) / 3;
		padOrProf = (colW - *(short*) ((int) d2_FileObjTable + 0x1d978)) / 2;
		io_AppendText((char*) (0x1d36));
		textBase = *((char*) ent + 9) ? 0x18f : 0x130;
		iconPtr = PROFESSION_ICON_TABLE;
		idx = 0;
		do {
			nextIdx = idx + 1;
			profId = gm_CheckStatLevel(*ent, nextIdx);
			ctrlId = d2_AddElementToWindow(
				(idx % 5) * colW + 0x20 + padOrProf,
				(idx / 5) * rowH + 100 + padOrProf,
				idx + 0x5a2,
				d2_CurrentWindowId
			);
			((D2_GUI_CONTROL*) d2_Controls)[ctrlId].value_05c = 1;
			((D2_GUI_CONTROL*) d2_Controls)[ctrlId].flags_1d0 = 3;
			d2_SetElementFont(ctrlId, 0x56);
			((D2_GUI_CONTROL*) d2_Controls)[ctrlId].value_06c = 1;
			((D2_GUI_CONTROL*) d2_Controls)[ctrlId].value_1dc = 0xffffffce;
			((D2_GUI_CONTROL*) d2_Controls)[ctrlId].value_1e0 = 0x44;
			if (profId) {
				sprintf(
					buf,
					(char*) *(unsigned int*) PROFESSION_STAT_FORMAT,
					gm_GetOppositeStatIndex(profId),
					txt_TextEntries[profId + textBase]
				);
			}
			else {
				buf[0] = 0;
			}
			d2_SetControlText(ctrlId, (int) buf);
			((D2_GUI_CONTROL*) d2_Controls)[ctrlId].width = 0xa4;
			if (profId == *(unsigned char*) ((char*) actor + 0x164)) {
				d2_SetElementEnabled(ctrlId, 0);
			}
			else if (!profId) {
				((D2_GUI_CONTROL*) d2_Controls)[ctrlId].value_1cc = 0x56;
				((D2_GUI_CONTROL*) d2_Controls)[ctrlId].value_1d4 = 0xa4;
				srcIcon = (char*) *iconPtr;
				dstIcon = ((char*) &((D2_GUI_CONTROL*) d2_Controls)[ctrlId] + PROFESSION_ICON_NAME);
				do {
					ch = *srcIcon;
					srcIcon = &srcIcon[1];
					*dstIcon = ch;
					dstIcon = &dstIcon[1];
				} while (ch);
			}
			iconPtr = &iconPtr[1];

			idx = nextIdx;
		} while (idx + 1 <= 0xf);
		d2_DialogButtonAction = -1;
		while (main_RunFrameLoop((void*) PROFESSION_CALLBACK, 0x657c7)) {
			if (io_RightButtonReleased) {
				d2_DialogCloseRequested = 1;
			}
			if (io_LeftButtonPressed && d2_CurrentElementId != -1) {
				if (he_StartHandlungSearch(2, 2, gm_LocalPlayerSlot, 0, 0x26)) {
#ifndef REBREW_GOLD
					int base;
#endif
					if (*(PROFESSION_ENTITY_TABLE + gm_LocalPlayerSlot * 0x21c + 9)) {
						TITLE_BASE = 0x18f;
					}
					else {
						TITLE_BASE = 0x130;
					}
					io_FormatTextBuffer(
						buf,
						0x15bd,
						gm_LocalPlayerSlot,
						*(unsigned char*) (PROFESSION_ENTITY_TABLE + gm_LocalPlayerSlot * 0x21c + 0x164) + TITLE_BASE -
							1
					);
					d2_ShowModalMessageBox((int) buf, 4);
				}
				else {
					d2_SetGroupVisibility(dialog, 0);
					for (idx = 0; idx <= 0xf; idx++) {
						if (d2_DialogButtonAction == idx + 0x5a2) {
							break;
						}
					}
					if (idx <= 0xf) {
						int apDelta;
						profId = gm_CheckStatLevel(*actor, idx + 1);
						apDelta = profId ? -4 : -8;
						if (profId != *(unsigned char*) ((char*) actor + 0x164) &&
							d2_CheckActionBlocker((char*) actor, -apDelta)) {
							for (idx = 0; idx <= 0xf; idx++) {
								if (d2_DialogButtonAction == idx + 0x5a2) {
									int newProf;
									newProf = gm_CheckStatLevel(*actor, idx + 1);
									if (!newProf) {
										newProf = gm_GetRangeStatId(idx + 1, 1);
									}
									io_FormatTextBuffer(promptBuf, 0x1d37, -apDelta, newProf + textBase);
									if (d2_ShowModalMessageBox((int) promptBuf, 1)) {
										cm_RequestSetEntityLevel(*(int*) ((char*) actor + 4), newProf);
										cm_RequestModifyHealth(*(int*) ((char*) actor + 4), apDelta);
										d2_DialogCloseRequested = 1;
										result = 0x10;
									}
									break;
								}
							}
						}
					}
					d2_SetGroupVisibility(dialog, 1);
				}
			}
		}
		d2_DestroyForm(dialog);
		d2_DispatchTutorialInput(9, 0, 1, 0);
		return result;
	}
	return 0;
}
