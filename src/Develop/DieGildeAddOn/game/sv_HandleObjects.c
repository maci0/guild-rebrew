#include <string.h>
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
extern char* d2_SelectedPerson;
extern char* sv_ClickedObjekt;
extern char* d2_HoveredSceneObject;
extern char* d2_ActiveCameraSceneObject;
extern char* sv_HoveredObjekt;
extern char* sv_HoveredBuilding;
extern char* sv_HoveredCharacter;
extern int sv_SelectedInteriorItem;
extern unsigned short* sv_HoveredInteriorItem;
extern char* d3_FocusedEntityObject;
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
extern int d3_ViewportLeft_2;
extern int d3_ViewportRight_2;
extern int d3_ViewportTop_2;
extern int d3_ViewportBottom_2;
extern int sv_ActiveSceneDialogId;
extern char* lpObjektePROT;
extern char* sv_SelectedCharacter;
extern int main_FrameLoopDepth;
extern int d2_CameraUiFrameLoopDepth;
extern int g_6b5c48;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern char s_6a3004[];
extern char s_6a301c[];
extern int d3_CameraAnimDuration;
#include "Develop/DieGildeAddOn/game/entity_record.h"
extern char* d3_FindSceneObject(int, int, int, char*);
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
extern void sv_ClearObjectSelection(void);
extern void d3snd_PlayObjectClickSound(char*);
extern void sv_ResetSelectionState(void);

typedef int (* Fn_5305d0)(char*, int, char*, int);


/* Aktualisiert die Szenenauswahl aus den Quickjump-Kontaktfeldern; die
 * Auswahl wird auf die Objektliste abgebildet und neu gezeichnet. */
/* ADDRESS: GOLDTL 0x005305d0 */
/* ADDRESS: GOLDDE 0x00518f50 */
void sv_HandleObjects(void)
{
	char buf[0x80];
	char* selected;
	char* p;
	char* list;
	int created;
	int match;
	char* v;
	int r;
	int i;

	match = 0;
	p = 0;
	he_StreifeTargetGroup = 0;
	sv_SelectedObjekt = 0;
	sv_ClickedObjekt = 0;
	sv_ActiveSceneCharacter = 0;
	sv_SelectedInteriorItem = 0;
	created = 0;
	list = 0;
	selected = d2_HoveredSceneObject;
	if (d2_SelectedPerson != 0 && d2_SelectedPerson[0x188] == 0) {
		d2_SelectedPerson = 0;
	}
	if (d2_InsideBuildingActive != 0) {
		v = d2_VisitedBuilding;
		if (v == 0) {
			v = d2_InteriorBuilding;
		}
		if (v == d2_EnteredBuildingEntity) {
			if (d2_EnteredBuildingObjekt == sv_SelectedBuilding ||
				(d2_InteriorBuilding != 0 && sv_SelectedBuilding == 0 && d2_EnteredBuildingObjekt != 0 &&
				 *(short*) d2_EnteredBuildingObjekt == 0xfd)) {
				if (d2_EnteredBuildingObjektName[0] != 0) {
					p = d3_FindSceneObject(0, 0x60, 0, d2_EnteredBuildingObjektName);
					if (p != 0) {
						selected = p;
						d2_HoveredSceneObject = p;
						created = 1;
						d2_InsideBuildingActive = 0;
						goto L_103;
					}
					sprintf(buf, s_6a301c, d2_EnteredBuildingObjektName);
				}
				selected = d2_HoveredSceneObject;
				d2_InsideBuildingActive = 0;
				goto L_103;
			}
			else {
				selected = d2_HoveredSceneObject;
			}
		L_103:
			if (v == d2_EnteredBuildingEntity) {
				if (d2_EnteredBuildingObjekt != 0 && *(short*) d2_EnteredBuildingObjekt != 0xfd) {
					goto L_174;
				}
				if (d2_EnteredBuildingObjektName[0] != 0) {
					p = d3_FindSceneObject(0, 0x60, 0, d2_EnteredBuildingObjektName);
					if (p != 0) {
						selected = p;
						created = 1;
						d2_HoveredSceneObject = p;
						d2_InsideBuildingActive = 0;
						goto L_174;
					}
					sprintf(buf, s_6a301c, d2_EnteredBuildingObjektName);
					selected = d2_HoveredSceneObject;
				}
				d2_InsideBuildingActive = 0;
			}
		}
		else {
			selected = d2_HoveredSceneObject;
		}
	}
L_174:
	if (io_LeftButtonClicked != 0 && d3_ActiveCameraAnimation == 0 && io_ActiveCursorX > d3_ViewportLeft_2 &&
		io_ActiveCursorX < d3_ViewportRight_2 && io_ActiveCursorY > d3_ViewportTop_2 &&
		io_ActiveCursorY < d3_ViewportBottom_2 && (d2_HoveredWindow == -1 || sv_ActiveSceneDialogId == -1)) {
	}
	else if (created != 0) {
	}
	else {
		return;
	}
	if (selected != 0) {
		list = sv_HoveredObjekt;
		if (list != 0) {
			p = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[(unsigned int) *(unsigned short*) list]);
		}
		else {
			p = 0;
		}
		if (memcmp(selected, s_6a3004, 8) != 0) {
			if ((p != 0 && *p == 6) || sv_HoveredInteriorItem != 0) {
				match = 1;
			}
		}
		else {
			match = 1;
		}
		he_StreifeTargetGroup = (int) sv_HoveredBuilding;
		sv_SelectedObjekt = (unsigned short*) sv_HoveredObjekt;
		sv_ActiveSceneCharacter = sv_HoveredCharacter;
		sv_SelectedInteriorItem = (int) sv_HoveredInteriorItem;
		sv_ClickedObjekt = selected;
		if ((*(unsigned char*) (selected + 0x214) & 0x40) != 0 && match == 0) {
			d3_AnimateCameraToNode(selected, d3_CameraAnimDuration);
			d2_ActiveCameraSceneObject = d2_HoveredSceneObject;
			selected = d2_HoveredSceneObject;
			if (selected != 0) {
				p = *(char**) (selected + 0x1d4);
				if (p != 0 && *(Fn_5305d0*) (p + 0x108) != 0) {
					(*(Fn_5305d0*) (p + 0x108))(selected, 2, p + 0x10c, 0);
					selected = d2_HoveredSceneObject;
				}
			}
			d2_CameraUiFrameLoopDepth = main_FrameLoopDepth;
			list = sv_HoveredObjekt;
		}
		sv_SelectedCharacter = selected;
		if (sv_HoveredCharacter != 0 && sv_HoveredCharacter[8] != 0) {
			r = ((int (*)(int, int, int, void*)) gm_GetEntityUiFlags)(gm_LocalPlayerSlot, 0, 0, sv_HoveredCharacter);
			sv_ClearObjectSelection();
			p = sv_HoveredCharacter;
			if ((r & 0x800) != 0 && (p[0x165] != 0x1c || (*(unsigned char*) (p + 0x1b4) & 1) == 0)) {
				d2_SelectedPerson = p;
				*(char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) p].unk_17c[12] = 1;
				sv_SelectedPersonCount = 1;
				g_6b5c48 = *(int*) &((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) p].unk_17c[8];
				d3snd_PlayObjectClickSound(p);
				p = sv_HoveredCharacter;
			}
			g_6b5c48 = *(int*) &((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) p].unk_17c[8];
			selected = d2_HoveredSceneObject;
			list = sv_HoveredObjekt;
		}
		if (sv_SelectedPersonCount == 0 && sv_SelectionGuardFlag == 0 && sv_HoveredBuilding != 0 &&
			d2_SelectedItem == 0) {
			d3_FocusedEntityObject = selected;
		}
		d2_SelectedBuilding = sv_HoveredBuilding;
		d2_SelectedItem = sv_HoveredObjekt;
		if (sv_HoveredBuilding != 0) {
			d3_FocusedEntityObject = selected;
		}
		if (list != 0) {
			d3_FocusedEntityObject = selected;
			if (*(((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[(unsigned int) *(unsigned short*) list])) == 0x1d) {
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
