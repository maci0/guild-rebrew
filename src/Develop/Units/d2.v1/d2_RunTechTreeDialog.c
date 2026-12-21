/* clang-format off */
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include <string.h>
#include "Develop/client_types.h"
/* clang-format on */
/* SIZE 0x21c */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
/* clang-format on */
typedef struct {
	unsigned short f0;
	int f2;
	int f4;
	char pad8[0x18c];
	int f194;
} House;
extern char* lpObjektePROT;
extern char* d2_VisitedBuilding;
extern int d2_InteriorBuilding;
extern int d2_HudTreasuryCitySlot;
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */
extern int gm_DifficultyLevel;
extern int d2_DependencyNodeCount;
extern int io_RightButtonReleased;
extern char* gm_CityEntity;
extern unsigned char gm_ActiveTownIndex;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
/* clang-format on */
extern char g_7f3f24[];
extern char* g_14a5398;
extern char s_6aa330[];
extern char s_6aa328[];
extern char s_68b7ac[];
extern pos14_7f4c00 gm_GameTime;

void d2_DispatchTutorialInput(int, int, int, int);
OBJECT_INSTANCE* gm_QueryEntities(int, int, ...);
int d2_OpenDependencyDiagram(char*, char*, void*);
int d2_ShowModalMessageBox(char*, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int d2_GetWindowListItem(int, int, int);
int io_AppendText(char*, ...);
void gm_CollectGebaeudeUpgrades(char*);
int main_RunFrameLoop(void*, int);
void d2_ShowTechTreeEffects(char*);
void d2_UpdateDependencyDiagram(char*, char*);
float eval_ObjektPreis2Credits(int, int);
int gm_CheckEntityStock(char*, int, char);
int d2_CheckFundsAndNotify(char*, int, int, char);
void io_FormatTextBuffer(char*, int, ...);
void d2_EnterBuildingObjekt(char* buildingRecord, int objektId, char* entryText);
char* gm_FindBuildingTreasury(char*);
void cm_SendLogAction(char*);
void cm_SendTraceEnd(char*);
void cm_RequestMoveCredits(int, int, char, int);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
void cm_RequestModifyHealth(int, int);
int cm_SendCopyEntityData(void*);
int cm_GetCommandStatus(int);
char* gm_GetEntityTableEntry(char*);

/* ADDRESS: GOLDTL 0x0059aa10 */
/* ADDRESS: GOLD 0x00591cd0 */
/* ADDRESS: GOLDDETL 0x0057fd30 */
/* ADDRESS: GOLDDE 0x00591bf0 */
void d2_RunTechTreeDialog(char* a0, int a1)
{
	char msg[0xf8];
	char buf[0x100];
	char name[0x80];
	char text[0x80];
	ENTITY_SLOT* house;
	OBJECT_INSTANCE* q;
	int h;
	int i;
	int sel;
	int ok;
	int item;
	float f;
	int n;
	int amount;
	int req;
	char* p;
	int s;

	if (a0 == d2_VisitedBuilding) {
		if (!d2_TutorialAllowsFlag(0x200)) {
			return;
		}
		d2_DispatchTutorialInput(0x11, (int) a0, 0, a1);
	}
	house = (ENTITY_SLOT*) ((char*) gm_EntitySlotTable + (unsigned int) gm_LocalPlayerSlot * 0x21c);
	q = gm_QueryEntities(*(int*) (a0 + 0x5d), 1, 0, a1);
	if (!q) {
		q = gm_QueryEntities(*(int*) (a0 + 0x5d), 1, 4, 2);
		if (!q) {
			return;
		}
	}
	h = d2_OpenDependencyDiagram(s_6aa330, a0, q);
	if (h < 0) {
		d2_ShowModalMessageBox(g_14a5398, 0);
		return;
	}
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 4);
	h = d2_GetWindowListItem(h, 4, io_AppendText((char*) (0x17e2)));
	gm_CollectGebaeudeUpgrades(a0);
	while (main_RunFrameLoop((void*) d2_RunTechTreeDialog, 0x657c7)) {
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1 && d2_CurrentElementId == h) {
			d2_ShowTechTreeEffects(a0);
		}
		if (d2_DialogButtonAction >= 0xdf && d2_DialogButtonAction <= 0x3bb) {
			for (i = 0; i < d2_DependencyNodeCount; i++) {
				p = &g_7f3f24[i * 0x34];
				if (*(int*) p != -1 && d2_CurrentElementId == *(int*) p) {
					break;
				}
			}
			if (i < d2_DependencyNodeCount) {
				sel = d2_DialogButtonAction - 0xdf;
				memset(msg, 0, sizeof msg);
				if (!d2_DispatchTutorialEvent(0x2b, (int) a0, 0, sel)) {
					continue;
				}
				{
					p = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[sel];
					if (q) {
						item = (int) gm_QueryEntities(q->children, 1, 0, sel);
					}
					else {
						item = (int) gm_QueryEntities(*(int*) (a0 + 0x5d), 2, 6, 0, sel);
					}
					if (!item) {
						((HE_MESSAGE_HEADER*) msg)->f_36.u8 = 1;
						if (*(unsigned char*) ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[sel]) == 6) {
							((HE_MESSAGE_HEADER*) msg)->f_4.u8 = 0x0c;
							((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (a0 + 1);
							*(int*) (msg + 0x58) = *(int*) (a0 + 1);
							*(int*) (msg + 0x60) = sel;
							*(pos14_7f4c00*) (msg + 0x28) = gm_GameTime;
							((HE_MESSAGE_HEADER*) msg)->f_8.s32 =
								*(int*) ((char*) &(
											 (ENTITY_RECORD*) gm_EntitySlotTable
										 )[(unsigned int) *(unsigned short*) (a0 + 0x25)] +
										 4);
							*(int*) (msg + 0x5c) = ((HE_MESSAGE_HEADER*) msg)->f_8.s32;
						}
						else {
							((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (a0 + 1);
							((HE_MESSAGE_HEADER*) msg)->f_4.u8 = 2;
							((HE_MESSAGE_HEADER*) msg)->f_8.s32 =
								*(int*) ((char*) &(
											 (ENTITY_RECORD*) gm_EntitySlotTable
										 )[(unsigned int) *(unsigned short*) (a0 + 0x25)] +
										 4);
							*(pos14_7f4c00*) (msg + 0x28) = gm_GameTime;
							*(short*) (msg + 0x58) = sel;
							*(int*) (msg + 0x5c) = q->entity_id.s32;
						}
						req = *(unsigned char*) (p + 0x40);
						if (req == 0) {
							ok = 0;
							f = (gm_DifficultyLevel * 0.25 + 0.5);
							n = eval_ObjektPreis2Credits(sel, 100);
							amount = (n * f);
							if (*(unsigned short*) (a0 + 0x27) != *(unsigned short*) gm_CityEntity) {
								if (gm_CheckEntityStock(
										(char*) &((ENTITY_RECORD*)
													  gm_EntitySlotTable)[(unsigned int) gm_LocalPlayerSlot],
										amount,
										gm_ActiveTownIndex
									)) {
									ok = 1;
								}
								io_FormatTextBuffer(buf, 0x1a, amount, a0, sel * 2 + 0x9a8);
							}
							else {
								p = gm_FindBuildingTreasury(a0);
								if (d2_CheckFundsAndNotify(p, *(int*) (p + 0x14), amount, gm_ActiveTownIndex)) {
									ok = 1;
								}
								io_FormatTextBuffer(buf, 0x1c, amount, a0, sel * 2 + 0x9a8);
							}

							if (ok && d2_ShowModalMessageBox(buf, 1)) {
								d2_DispatchTutorialInput(0x2b, (int) a0, 0, sel);
								cm_SendLogAction(s_6aa328);
								if (*(unsigned short*) (a0 + 0x27) != *(unsigned short*) gm_CityEntity) {
									cm_RequestMoveCredits(
										-1,
										*(int*) ((char*) &(
													 (ENTITY_RECORD*) gm_EntitySlotTable
												 )[(unsigned int) *(unsigned short*) (a0 + 0x27)] +
												 4),
										gm_ActiveTownIndex,
										amount
									);
									p = gm_GetEntityTableEntry((char*) &(
										(ENTITY_RECORD*) gm_EntitySlotTable
									)[(unsigned int) gm_LocalPlayerSlot]);
									if (p) {
										*(int*) (p + 0x40) += amount;
									}
								}
								else {
									p = gm_FindBuildingTreasury(a0);
									if (p) {
										cm_RequestTransferCurrencyNoKill(
											-1,
											*(int*) (p + 2),
											gm_ActiveTownIndex,
											amount
										);
									}
								}
								s = cm_SendCopyEntityData(msg);
								cm_SendTraceEnd(s_6aa328);
								goto wait;
							}
						}
						else {
							io_FormatTextBuffer(buf, 0x1b, req, a0, sel * 2 + 0x9a8);
							if (d2_ShowModalMessageBox(buf, 1)) {
								if (req > house->f_194.s32) {
									io_FormatTextBuffer(buf, 0x74, req);
									d2_ShowModalMessageBox(buf, 0);
								}
								else {
									cm_SendLogAction(s_6aa328);
									cm_RequestModifyHealth(house->entity_id.s32, -req);
									s = cm_SendCopyEntityData(msg);
									cm_SendTraceEnd(s_6aa328);
									goto wait;
								}
							}
						}
					}
					else {
						if (q) {
							if (((q->type.u16 == 0) == 0xfd) || d2_InteriorBuilding) {
								p = p + 1;
								{
									char* d = name;
									do {
										*d++ = *p++;
									} while (*(d - 1) != 0);
								}
								_strupr(name);
								sprintf(text, s_68b7ac, name);
								d2_EnterBuildingObjekt(a0, q->entity_id.s32, text);
							}
						}
					}
				}
			}
		}
		goto tail;
	wait:
		if (s != -1) {
			while (cm_GetCommandStatus(s) == 0) {
				main_RunFrameLoop(0, 0x657c7);
			}
		}
	tail:
		d2_UpdateDependencyDiagram(a0, (void*) q);
	}
	d2_CloseDependencyDiagram();
	d2_HudTreasuryCitySlot = 0;
	if (a0 == d2_VisitedBuilding) {
		d2_DispatchTutorialInput(0x11, (int) a0, 1, a1);
	}
}
