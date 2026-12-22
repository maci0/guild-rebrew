/* clang-format off */
#include <stdio.h>
#include <string.h>
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern char* d2_SelectedPerson;
extern char* sv_ClickedObjekt;
extern char* d2_HoveredSceneObject;
extern char* d2_ActiveCameraSceneObject;
extern char* sv_HoveredObjekt;
extern char* sv_HoveredBuilding;
extern char* sv_HoveredCharacter;
extern int sv_SelectedInteriorItem;
extern unsigned short* sv_HoveredInteriorItem;
extern char* d2_VisitedBuilding;
extern char* d2_InteriorBuilding;
extern char* sv_SelectedBuilding;
extern int sv_SelectedPersonCount;
extern char sv_SelectionGuardFlag;
extern unsigned short* sv_SelectedObjekt;
extern char* sv_ActiveSceneCharacter;
extern int he_StreifeTargetGroup;
extern int d2_InsideBuildingActive;
extern char* d2_EnteredBuildingEntity;
extern char* d2_EnteredBuildingObjekt;
extern char d2_EnteredBuildingObjektName[];
extern char* d2_SelectedItem;
extern char* d2_SelectedBuilding;
extern int io_LeftButtonClicked;
extern short io_ActiveCursorX;
extern int sv_ActiveSceneDialogId;
extern char* lpObjektePROT;
extern char* sv_SelectedCharacter;
extern int main_FrameLoopDepth;
extern int d2_CameraUiFrameLoopDepth;
extern int g_6b5c48;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
/* clang-format on */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */
extern char* d3_FindSceneObject(int, int, int, char*);
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
extern void d3snd_PlayObjectClickSound(char*);
extern void sv_ResetSelectionState(void);

#ifdef REBREW_GOLD
#define ENTITY_RESET_STATE_1 ((int) &d2_SelectedPerson)
#define ENTITY_RESET_STATE_2 ((int) &d3_FocusedEntityObject)
#define ENTITY_RESET_FIRST 0x770d08
#define ENTITY_RESET_END 0x7d6108
#define ENTITY_RESET_STATE_3 ((int) &sv_SelectedPersonCount)
#elif defined(REBREW_GOLDDETL)
#define ENTITY_RESET_STATE_1 ((int) &d2_SelectedPerson)
#define ENTITY_RESET_STATE_2 ((int) &d3_FocusedEntityObject)
#define ENTITY_RESET_FIRST 0x79cec8
#define ENTITY_RESET_END 0x8022c8
#define ENTITY_RESET_STATE_3 ((int) &sv_SelectedPersonCount)
#else
#define ENTITY_RESET_STATE_1 ((int) &d2_SelectedPerson)
#define ENTITY_RESET_STATE_2 ((int) &d3_FocusedEntityObject)
#define ENTITY_RESET_FIRST 0x7f4e28
#define ENTITY_RESET_END 0x85a228
#define ENTITY_RESET_STATE_3 ((int) &sv_SelectedPersonCount)
#endif

/* ADDRESS: GOLDTL 0x005305a0 */
/* ADDRESS: GOLD 0x0052ae70 */
/* ADDRESS: GOLDDETL 0x00518f20 */
/* ADDRESS: GOLDDE 0x0052ae40 */
void sv_ClearObjectSelection(void)
{
	int p;
	*(int*) ENTITY_RESET_STATE_1 = 0;
	*(int*) ENTITY_RESET_STATE_2 = 0;
	for (p = ENTITY_RESET_FIRST; p < ENTITY_RESET_END; p += 0x21c) {
		*(char*) p = 0;
	}
	*(int*) ENTITY_RESET_STATE_3 = 0;
}

typedef int (*Fn_5305d0)(char*, int, char*, int);

/* Aktualisiert die Szenenauswahl aus den Quickjump-Kontaktfeldern; die
 * Auswahl wird auf die Objektliste abgebildet und neu gezeichnet. */
/* ADDRESS: GOLDTL 0x005305d0 */
/* ADDRESS: GOLD 0x0052aea0 */
/* ADDRESS: GOLDDETL 0x00518f50 */
/* ADDRESS: GOLDDE 0x0052ae70 */
void sv_HandleObjects(void)
{
	char buf[0x80];
	int match;
	char* p;
	char* v;
	int created;
	int flags;
	char* found;
	char* obj;
	Fn_5305d0 fn;

	created = 0;
	match = 0;
	p = 0;
	he_StreifeTargetGroup = 0;
	sv_SelectedObjekt = 0;
	sv_ClickedObjekt = 0;
	sv_ActiveSceneCharacter = 0;
	sv_SelectedInteriorItem = 0;
	if (d2_SelectedPerson != 0 && d2_SelectedPerson[0x188] == 0) {
		d2_SelectedPerson = 0;
	}
	if (d2_InsideBuildingActive != 0) {
		v = d2_VisitedBuilding != 0 ? d2_VisitedBuilding : d2_InteriorBuilding;
		if (v == d2_EnteredBuildingEntity) {
			if (sv_SelectedBuilding == d2_EnteredBuildingObjekt ||
				(d2_InteriorBuilding != 0 && sv_SelectedBuilding == 0 && d2_EnteredBuildingObjekt != 0 &&
				 *(unsigned short*) d2_EnteredBuildingObjekt == 0xfd)) {
				if (d2_EnteredBuildingObjektName[0] != 0) {
					found = d3_FindSceneObject(0, 0x60, 0, d2_EnteredBuildingObjektName);
					if (found != 0) {
						d2_HoveredSceneObject = found;
						created = 1;
						d2_InsideBuildingActive = 0;
					}
					else {
						sprintf(
							buf,
							"sv_HandleObjects(): Could not find QuickJump.ContactName: %s",
							d2_EnteredBuildingObjektName
						);
					}
				}
				d2_InsideBuildingActive = 0;
			}
			if (v == d2_EnteredBuildingEntity &&
				(d2_EnteredBuildingObjekt == 0 || *(unsigned short*) d2_EnteredBuildingObjekt == 0xfd)) {
				if (d2_EnteredBuildingObjektName[0] != 0) {
					found = d3_FindSceneObject(0, 0x60, 0, d2_EnteredBuildingObjektName);
					if (found != 0) {
						d2_HoveredSceneObject = found;
						created = 1;
						d2_InsideBuildingActive = 0;
					}
					else {
						sprintf(
							buf,
							"sv_HandleObjects(): Could not find QuickJump.ContactName: %s",
							d2_EnteredBuildingObjektName
						);
					}
				}
				d2_InsideBuildingActive = 0;
			}
		}
	}
	if ((io_LeftButtonClicked != 0 && d3_ActiveCameraAnimation == 0 && io_ActiveCursorX > d3_ViewportLeft_2 &&
		 io_ActiveCursorX < d3_ViewportRight_2 && io_ActiveCursorY > d3_ViewportTop_2 &&
		 io_ActiveCursorY < d3_ViewportBottom_2 && d2_HoveredWindow == -1 && sv_ActiveSceneDialogId == -1) ||
		created != 0) {
		if (d2_HoveredSceneObject != 0) {
			he_StreifeTargetGroup = (int) sv_HoveredBuilding;
			sv_SelectedObjekt = (unsigned short*) sv_HoveredObjekt;
			sv_ClickedObjekt = d2_HoveredSceneObject;
			sv_ActiveSceneCharacter = sv_HoveredCharacter;
			sv_SelectedInteriorItem = (int) sv_HoveredInteriorItem;
			if (sv_HoveredObjekt != 0) {
				p = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*(unsigned short*) sv_HoveredObjekt]);
			}
			if (strcmp(d2_HoveredSceneObject, "tp_TUER") == 0 || (p != 0 && *p == 6) || sv_HoveredInteriorItem != 0) {
				match = 1;
			}
#if defined(REBREW_GOLD)
			if ((*(unsigned char*) (d2_HoveredSceneObject + 0x211) & 1) != 0 && match == 0) {
#else
			if ((*(unsigned char*) (d2_HoveredSceneObject + 0x214) & 0x40) != 0 && match == 0) {
#endif
				d3_AnimateCameraToNode(d2_HoveredSceneObject, d3_CameraAnimDuration);
				d2_ActiveCameraSceneObject = d2_HoveredSceneObject;
				if (d2_HoveredSceneObject != 0) {
					obj = *(char**) (d2_HoveredSceneObject + 0x1d4);
					if (obj != 0) {
						fn = *(Fn_5305d0*) (obj + 0x108);
						if (fn != 0) {
							(*fn)(d2_HoveredSceneObject, 2, obj + 0x10c, 0);
						}
					}
				}
				d2_CameraUiFrameLoopDepth = main_FrameLoopDepth;
			}
			sv_SelectedCharacter = d2_HoveredSceneObject;
			if (sv_HoveredCharacter != 0 && sv_HoveredCharacter[8] != 0) {
				flags = gm_GetEntityUiFlags((unsigned short) gm_LocalPlayerSlot, 0, 0, (int) sv_HoveredCharacter);
				sv_ClearObjectSelection();
				if ((flags & 0x800) != 0 && (sv_HoveredCharacter[0x165] != 0x1c ||
											 (*(unsigned char*) (sv_HoveredCharacter + 0x1b4) & 1) == 0)) {
					((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) sv_HoveredCharacter].unk_17c[12] = 1;
					d2_SelectedPerson = sv_HoveredCharacter;
					g_6b5c48 = *(int*) &((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) sv_HoveredCharacter]
									.unk_17c[8];
					sv_SelectedPersonCount = 1;
					d3snd_PlayObjectClickSound(sv_HoveredCharacter);
				}
				g_6b5c48 =
					*(int*) &((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) sv_HoveredCharacter].unk_17c[8];
			}
			if (sv_SelectedPersonCount == 0 && sv_SelectionGuardFlag == 0 && sv_HoveredBuilding != 0 &&
				d2_SelectedItem == 0) {
				d3_FocusedEntityObject = d2_HoveredSceneObject;
			}
			d2_SelectedBuilding = sv_HoveredBuilding;
			d2_SelectedItem = sv_HoveredObjekt;
			if (sv_HoveredBuilding != 0) {
				d3_FocusedEntityObject = d2_HoveredSceneObject;
			}
			if (sv_HoveredObjekt != 0) {
				p = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*(unsigned short*) sv_HoveredObjekt]);
				d3_FocusedEntityObject = d2_HoveredSceneObject;
				if (*p == 0x1d) {
					sv_ClearObjectSelection();
					return;
				}
			}
		}
		else if (sv_SelectionGuardFlag == 0) {
			sv_ResetSelectionState();
			return;
		}
	}
}
