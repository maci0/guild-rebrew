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
	int created;
	char* v;
	char* selected;
	char* list;
	int match;
	int r;
	int i;
	int zero;
	char* p;
	char* a;
	char* b;

	zero = 0;
	created = 0;
	match = 0;
	p = 0;
	he_StreifeTargetGroup = 0;
	sv_SelectedObjekt = 0;
	sv_ClickedObjekt = 0;
	sv_ActiveSceneCharacter = 0;
	sv_SelectedInteriorItem = 0;
	list = 0;
	if (d2_SelectedPerson != zero && d2_SelectedPerson[0x188] == zero) {
		d2_SelectedPerson = zero;
	}
	if (d2_InsideBuildingActive != 0) {
		v = d2_VisitedBuilding;
		if (v == 0) {
			v = d2_InteriorBuilding;
		}
		if (v == d2_EnteredBuildingEntity) {
			if (sv_SelectedBuilding == d2_EnteredBuildingObjekt ||
				(d2_InteriorBuilding != 0 && sv_SelectedBuilding == 0 && d2_EnteredBuildingObjekt != 0 &&
				 *(short*) d2_EnteredBuildingObjekt == 0xfd)) {
				if (d2_EnteredBuildingObjektName[0] != zero) {
					selected = d3_FindSceneObject(zero, 0x60, zero, d2_EnteredBuildingObjektName);
					if (selected != zero) {
						d2_HoveredSceneObject = selected;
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
				if (d2_EnteredBuildingObjektName[0] != zero) {
					selected = d3_FindSceneObject(zero, 0x60, zero, d2_EnteredBuildingObjektName);
					if (selected != zero) {
						created = 1;
						d2_HoveredSceneObject = selected;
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
	else {
		selected = d2_HoveredSceneObject;
	}
L_174:
	if (io_LeftButtonClicked != 0 && d3_ActiveCameraAnimation == 0 && io_ActiveCursorX > d3_ViewportLeft_2 &&
		io_ActiveCursorX < d3_ViewportRight_2 && io_ActiveCursorY > d3_ViewportTop_2 &&
		io_ActiveCursorY < d3_ViewportBottom_2 && d2_HoveredWindow == -1 && sv_ActiveSceneDialogId == -1) {
	}
	else if (created != zero) {
	}
	else {
		return;
	}
	if (selected != zero) {
		list = sv_HoveredObjekt;
		v = sv_HoveredCharacter;
		he_StreifeTargetGroup = (int) sv_HoveredBuilding;
		sv_SelectedObjekt = (unsigned short*) list;
		sv_ClickedObjekt = selected;
		sv_ActiveSceneCharacter = v;
		sv_SelectedInteriorItem = (int) sv_HoveredInteriorItem;
		if (list != zero) {
			p = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[(unsigned int) *(unsigned short*) list]);
		}
		a = selected;
		b = s_6a3004;
		i = 8;
		while (i-- && *a++ == *b++) {
		}
		match = (i == -1) || (p != 0 && *p == 6) || sv_HoveredInteriorItem != 0;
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
			v = sv_HoveredCharacter;
		}
		sv_SelectedCharacter = selected;
		if (v != 0 && v[8] != 0) {
			r = gm_GetEntityUiFlags(gm_LocalPlayerSlot, 0, 0, v);
			sv_ClearObjectSelection();
			p = sv_HoveredCharacter;
			if ((r & 0x800) != 0) {
				if (p[0x165] == 0x1c && (*(unsigned char*) (p + 0x1b4) & 1) != 0) {
				}
				else {
					d2_SelectedPerson = p;
					*(char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) p].unk_17c[12] = 1;
					sv_SelectedPersonCount = 1;
					g_6b5c48 = *(int*) &((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) p].unk_17c[8];
					d3snd_PlayObjectClickSound(p);
					p = sv_HoveredCharacter;
				}
			}
			g_6b5c48 = *(int*) &((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) p].unk_17c[8];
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
			p = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[(unsigned int) *(unsigned short*) list]);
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
