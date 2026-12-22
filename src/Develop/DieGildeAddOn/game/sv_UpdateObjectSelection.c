#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d3/d3_object.h"

#include <string.h>

/* SIZE 0x2c */
typedef struct {
	float ox;
	float oy;
	float oz;
	int pad0c;
	float sx;
	float sy;
	float sz;
	int pad1c;
	int n;
	int* cells;
	unsigned char* data;
} SELECTION_SCENE_MAP;

/* SIZE 0x1c */
typedef struct {
	int id;
	char pad4[0x18];
} SELECTION_MAP_CELL;

/* SIZE 0x21c */
typedef struct {
	unsigned short id;
	short pad2;
	int handle;
	char f8;
	char pad9[0x163];
	int f16c;
	char pad170[0x14];
	char* owner;
	char flag;
	char pad189[3];
	int f18c;
	char pad190[0x8c];
} SELECTION_ENTITY_SLOT;

extern int sv_ClickedObjekt;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
extern char str_dummy_s[9];

void* evt_FindScriptById(int);
int evt_RequestScriptExit(char*);
int d3_FindSceneObject(char* rootObj, int flags, char* matchPtr, char* matchName);
char d3sm_RaycastScreenPoint(int, int, int, int*, int*);
void d2_AddDisplayCounter(int key, int amt);
void ResetDisplayCounters(void);
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
#include "Develop/DieGildeAddOn/game/he_action.h"
int init_EnsureObjektSceneContext(char*);
int init_AllocateGebaeudeSceneSlot(unsigned char*);

/* ADDRESS: GOLDTL 0x00531620 */
/* ADDRESS: GOLDDETL 0x00519fa0 */
/* ADDRESS: GOLDDE 0x0052bec0 */
void sv_UpdateObjectSelection(void)
{
	SELECTION_SCENE_MAP* volatile map;
	SELECTION_ENTITY_SLOT* s;
	char* ent;
	char** pp;
	char* p;
	char* e;
	char* f;
	int one;
	union {
		char buf[0x80];
		int offs[9][2];
	} u;
	int a;
	int b;
	int ix;
	int iy;
	int k;
	int cell;
	SELECTION_SCENE_MAP* m;
	int idx;
	int ei;
	int w;

	b = -1;
	a = -1;
	ent = 0;
	one = 1;
	map = *(SELECTION_SCENE_MAP**) ((char*) d3_ActiveScene + 0xb0);
	if (d2_VisitedBuilding != 0) {
		ent = d2_VisitedBuilding;
	}
	else if (d2_InteriorBuilding != 0) {
		ent = (char*) d2_InteriorBuilding;
	}
	if (io_LeftButtonDoubleClicked != 0) {
		goto L684;
	}
	if (d3_SelectionBoxActive != 0) {
		d3snd_PlaySelectedObjectClickSound();
		d3_ClearSelectionBox();
		if (io_LeftButtonDoubleClicked != 0) {
			goto L684;
		}
	}
	goto L6d3;

L684:
	if (io_RightButtonHeld == 0) {
		if (d3_SelectionBoxActive == 0 && CursorOsBypass != 0 && d2_HoveredWindow == -1 && ent != 0 &&
			*(unsigned short*) (ent + 0x27) == gm_LocalPlayerSlot) {
			d3_BeginSelectionBox();
		}
		goto La5d;
	}

L6d3:
	if (sv_SelectedPersonCount == 0) {
		goto La5d;
	}
	if (sv_SelectedInteriorItem != 0) {
		goto L192f;
	}
	if (sv_ClickedObjekt != 0) {
		goto La50;
	}
	if ((*(int*) &sv_SelectedObjekt) != 0) {
		goto La50;
	}
	if (he_StreifeTargetGroup != 0) {
		he_RedirectStreifeSelection();
		goto La5d;
	}
	if (map == 0 || ent == 0 || io_LeftButtonClicked == 0 || d2_HoveredWindow != -1) {
		goto La5d;
	}
	k = 0;
	for (idx = 0; idx < 0x300; idx++) {
		s = &((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx];
		if (((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].flag == 0) {
			continue;
		}
		if (((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].f8 == 0) {
			continue;
		}
		if ((gm_GetEntityUiFlags(gm_LocalPlayerSlot, 0, 0, (int) s) & 0x800) == 0) {
			continue;
		}
		if (((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].owner == 0) {
			continue;
		}
		cell = 0;
		u.offs[0][0] = 0;
		u.offs[0][1] = 0;
		u.offs[1][0] = -1;
		u.offs[1][1] = 0;
		u.offs[2][0] = -1;
		u.offs[2][1] = -1;
		u.offs[3][0] = 0;
		u.offs[3][1] = -1;
		u.offs[4][0] = one;
		u.offs[4][1] = -1;
		u.offs[5][0] = one;
		u.offs[5][1] = 0;
		u.offs[6][0] = one;
		u.offs[6][1] = one;
		u.offs[7][0] = 0;
		u.offs[7][1] = one;
		u.offs[8][0] = -1;
		u.offs[8][1] = one;
		if (d3sm_RaycastScreenPoint((int) map, io_ActiveCursorX, io_ActiveCursorY, &b, &a) != 0) {
			m = map;
			for (;;) {
				ix = (int) (u.offs[k][0] * (50.0 / m->sx) + b);
				iy = (int) (u.offs[k][1] * (50.0 / m->sz) + a);
				if (ix < m->n && iy < m->n) {
					cell = ((SELECTION_MAP_CELL*) map->cells)[m->n * iy + ix].id;
				}
				k++;
				if (k >= 8) {
					ix = b;
					iy = a;
					break;
				}
				if (ix < 0 || ix >= m->n || iy < 0 || iy >= m->n || cell == 0 || cell == 0xd) {
					continue;
				}
				break;
			}
			if (((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].f16c != 0) {
				((void (*)(int, int, int, int)) he_AssignActionSlot)(
					((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].f16c,
					0,
					((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].id,
					0
				);
			}
			f = ((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].owner;
			w = *(int*) (f + 0x28);
			if (w != -1) {
				f = evt_FindScriptById(w);
				if (f != 0) {
					evt_RequestScriptExit(f);
				}
			}
			cm_RequestWalkOnPath(
				((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].handle,
				ix,
				iy,
				d3_CurrentContextIndex
			);
		}
	}
	if (sv_SelectedInteriorItem == 0) {
		goto La50;
	}

L192f:
	if (map == 0 || io_LeftButtonClicked == 0 || d2_HoveredWindow != -1) {
		goto La50;
	}
	ei = -1;
	sprintf(u.buf, str_dummy_s, (char*) sv_ClickedObjekt + 8);
	if (d3_FindSceneObject((char*) sv_ClickedObjekt, 0x100, 0, u.buf) == 0) {
		strcpy(u.buf, (char*) sv_ClickedObjekt);
	}
	for (pp = ch_ContextCharacters; (int) pp < (int) (ch_ContextCharacters + 32); pp++) {
		e = *pp;
		p = 0;
		if (e == 0) {
			continue;
		}
		if (e[0x188] == 0) {
			continue;
		}
		cm_SendCancelCharacterActions(*(int*) (e + 4));
		if (*(int*) (e + 0x16c) != 0) {
			((void (*)(int, int, int, int)) he_AssignActionSlot)(*(int*) (e + 0x16c), 0, *(unsigned short*) e, 0);
		}
		if (*(unsigned short*) sv_SelectedInteriorItem != 0xfd) {
			ei = init_EnsureObjektSceneContext((char*) sv_SelectedInteriorItem);
		}
		else if (d2_InteriorBuilding != 0) {
			ei = init_AllocateGebaeudeSceneSlot(d2_InteriorBuilding);
		}
		else if (d2_VisitedBuilding != 0) {
			ei = 0;
		}
		if (d2_InteriorBuilding != 0) {
			p = (char*) d2_InteriorBuilding;
		}
		else if (d2_VisitedBuilding != 0) {
			p = d2_VisitedBuilding;
		}
		if (ei >= 0) {
			cm_RequestUseGate(*(int*) (e + 4), *(int*) (p + 1), *(int*) ((char*) sv_SelectedInteriorItem + 2));
		}
	}
	sv_ClearObjectSelection();
	sv_SelectedInteriorItem = 0;

La50:
	if (he_StreifeTargetGroup != 0) {
		he_RedirectStreifeSelection();
	}

La5d:
	sv_SelectedPersonCount = 0;
	ResetDisplayCounters();
	for (idx = 0; idx < 0x300; idx++) {
		e = ((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].owner;
		if (e != 0) {
			if (((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].flag != sv_EntityGreyTintFlags[idx] &&
				(*(unsigned char*) (e + 0x8c) & 0x40) == 0) {
				if (((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].flag != 0) {
					d3_SetObjectGreyTint(*(int*) (e + 0x34), one);
				}
				else {
					d3_SetObjectGreyTint(*(int*) (e + 0x34), 0);
				}
			}
			if (((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].flag != 0) {
				if (sv_SelectedPersonCount == 0) {
					d2_SelectedPerson = (int) &((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx];
				}
				sv_SelectedPersonCount = sv_SelectedPersonCount + 1;
				f = (char*) ((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].f16c;
				if (f != 0 &&
					*(int*) (f + 1) == *(int*) (((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].owner + 0x2c) &&
					!(d2_InteriorBuilding == 0 &&
					  (sv_SelectedBuilding == 0 || *(unsigned short*) sv_SelectedBuilding == 0x120))) {
					((void (*)(int, int)) d2_AddDisplayCounter)(
						((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].f18c,
						one
					);
				}
			}
		}
		sv_EntityGreyTintFlags[idx] = ((SELECTION_ENTITY_SLOT*) gm_EntitySlotTable)[idx].flag;
	}
	if (io_RightButtonReleased != 0 && sv_SelectedPersonCount != 0) {
		sv_ClearObjectSelection();
	}
}
