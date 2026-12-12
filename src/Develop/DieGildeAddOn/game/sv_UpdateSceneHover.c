#include "Develop/Units/d3/d3_object.h"
#include <string.h>

extern short d2_CursorStateId;
extern int sv_HoverCursorX;
extern int sv_HoverCursorY;
#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x1d0];
	int flags_1d0;
	char pad1d4[0x2f4 - 0x1d4];
} D2_CONTROL_TL;
#endif
extern int d2_ObjektNameTable[];
extern char gm_BuildingNameTable[];
extern int d2_OverlayAnimSlotId;
extern char* sv_PrevHoveredSceneObject;
extern char* sv_HoveredObjekt;
extern char* sv_HoveredBuilding;
extern char* d2_InteriorBuilding;
extern unsigned short* sv_HoveredInteriorItem;
extern char* d2_SelectedBuilding;
extern int sv_HoverHighlightEnabled;
extern int d2_ScratchEntityUiFlags;
extern int sv_HoverBuildingSubstate;
extern int sv_HoverCategoryFlag;
extern int sv_HoverCharacterSubstate;
extern int sv_SceneHoverTimer;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "game_player.h"
extern char s_6a2308[];
extern char s_6a2ff8[];
extern char s_6a3004[];
extern char s_6a300c[];
extern char s_68b3f8[];
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
char* gm_QueryEntities(int a0, int a1, int a2, int a3);
unsigned short* gm_NextEntityQueryMatch(void);
int gm_FormatEntityTitleAndName(int a1, int a2, int a3, char* a4);
int io_FormatTextBuffer(char* buf, int a, int b);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x518760: addresses read from its body (D18) */
#define ADDR_679060 0x623dd8
#define ADDR_14A552C 0x144a48c
#define ADDR_14A5530 0x144a490
#define ADDR_7E46C0 0x78c800
#elif defined(REBREW_GOLD)
#define ADDR_679060 0x5f8318
#define ADDR_14A552C 0x143a3cc
#define ADDR_14A5530 0x143a3d0
#define ADDR_7E46C0 0x760640
#else
#define ADDR_679060 0x679060
#define ADDR_14A552C 0x14a552c
#define ADDR_14A5530 0x14a5530
#define ADDR_7E46C0 0x7e46c0
#endif
/* ADDRESS: GOLDTL 0x0052fde0 */
/* ADDRESS: GOLDDE 0x00518760 */
void sv_UpdateSceneHover(void)
{
	char key[0x60];
	char* cur;
	char* target;
	char* name;
	char* field;
	char* text;
	unsigned short* rec;
	unsigned int v;
	int n;
	char c;
	int limit;
	unsigned short w;
	unsigned int idx;

	d2_HoveredSceneObject = 0;
	w = (unsigned short) d2_CursorStateId;
	if (w >= 1 && w <= 8) {
		d2_HoveredSceneObject = 0;
		return;
	}
	sv_HoverCursorX = io_ActiveCursorX;
	sv_HoverCursorY = io_ActiveCursorY;
	if (sv_HoverCursorX <= d3_ViewportLeft_2 || d3_ViewportRight_2 <= sv_HoverCursorX ||
		sv_HoverCursorY <= d3_ViewportTop_2 || (d3_ViewportBottom_2 <= sv_HoverCursorY || d2_HoveredWindow != -1) ||
		sv_ActiveSceneDialogId != -1 ||
		((d2_HoveredSceneObject = d3_FindSceneObjectAtScreenPoint(sv_HoverCursorX, sv_HoverCursorY, 0x20, 1)) == 0 &&
		 (d2_HoveredSceneObject = d3_FindSceneObjectAtScreenPoint(io_ActiveCursorX, io_ActiveCursorY, 0x40, 1)) == 0)) {
		if (d2_CurrentElementId == -1 ||
			!(*(unsigned char*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[d2_CurrentElementId].flags_1d0)) & 0x40)) {
			d2_HoverTextBuffer[0] = 0;
		}
		if (d2_OverlayAnimSlotId != -1) {
			d2_ClearAnimationSlot(d2_OverlayAnimSlotId);
			d2_OverlayAnimSlotId = -1;
			sv_SceneHoverTimer = -1;
		}
		sv_PrevHoveredSceneObject = 0;
		sv_HoveredObjekt = 0;
		sv_HoveredBuilding = 0;
		sv_HoveredCharacter = 0;
		d2_CursorStateId = 0;
		return;
	}
	if (!(main_LoopFlags & 0x10)) {
		return;
	}
	if (sv_HoverHighlightEnabled) {
		return;
	}
	if (!d2_HoveredSceneObject) {
		return;
	}
	if (d2_HoveredWindow != -1) {
		return;
	}
	if (sv_ActiveSceneDialogId != -1) {
		return;
	}
	target = 0;
	d2_ScratchEntityUiFlags = 0;
	sv_HoverBuildingSubstate = 0;
	sv_HoverCategoryFlag = 0;
	sv_HoverCharacterSubstate = 0;
	d2_CursorStateId = 0;
	sv_HoveredObjekt = 0;
	sv_HoveredBuilding = 0;
	sv_HoveredCharacter = 0;
	sv_HoveredInteriorItem = 0;
	cur = d2_HoveredSceneObject;
	c = cur[0x4b];
	switch (c) {
	case 1:
		sv_HoveredObjekt = *(char**) (cur + 0x204);
		target = d2_InteriorBuilding;
		d2_ScratchEntityUiFlags = ((
			int (*)(int a0, char* a1, unsigned short* a2, int a3)
		) gm_GetEntityUiFlags)(gm_LocalPlayerSlot, target, (unsigned short*) sv_HoveredObjekt, 0);
		if (sv_HoveredObjekt) {
			v = *(unsigned short*) sv_HoveredObjekt;
			c = g_item_def_table[v * 0x41];
			if (!((c != 6 && c != 2) || !(d2_ScratchEntityUiFlags & 0x4000))) {
				sprintf(d2_HoverTextBuffer, s_68b3f8, d2_ObjektNameTable[v * 2], *(char**) ADDR_14A552C);
				d2_CursorStateId = 0xb;
			}
			else {
				sprintf(d2_HoverTextBuffer, (char*) ADDR_679060, d2_ObjektNameTable[v * 2]);
				d2_CursorStateId = 0x16;
			}
		}
		sv_HoverBuildingSubstate = d2_ScratchEntityUiFlags;
		target = sv_HoveredBuilding;
		break;
	case 2:
		sv_HoveredBuilding = *(char**) (cur + 0x204);
		d2_ScratchEntityUiFlags = ((int (*)(int a0, char* a1, unsigned short* a2, int a3))
									   gm_GetEntityUiFlags)(gm_LocalPlayerSlot, sv_HoveredBuilding, 0, 0);
		if (sv_HoveredBuilding && !(sv_HoveredBuilding[0x5a] & 1)) {
			if (sv_HoveredBuilding[5]) {
				idx = *(unsigned char*) sv_HoveredBuilding;
				sprintf(
					d2_HoverTextBuffer,
					s_6a2308,
					*(unsigned int*) (idx * 0x38 + (int) gm_BuildingNameTable),
					sv_HoveredBuilding + 5
				);
				sv_HoverCategoryFlag = d2_ScratchEntityUiFlags;
				target = sv_HoveredBuilding;
			}
			else {
				idx = *(unsigned char*) sv_HoveredBuilding;
				field = *(char**) (idx * 0x38 + (int) gm_BuildingNameTable);
				strcpy(d2_HoverTextBuffer, field);
				target = sv_HoveredBuilding;
				sv_HoverCategoryFlag = d2_ScratchEntityUiFlags;
			}
		}
		else {
			target = sv_HoveredBuilding;
			sv_HoverCategoryFlag = d2_ScratchEntityUiFlags;
		}
		break;
	case 3:
		sv_HoveredCharacter = *(char**) (cur + 0x204);
		d2_ScratchEntityUiFlags = ((int (*)(int a0, char* a1, unsigned short* a2, int a3))
									   gm_GetEntityUiFlags)(gm_LocalPlayerSlot, 0, 0, (int) sv_HoveredCharacter);
		if (sv_HoveredCharacter &&
			(gm_FormatEntityTitleAndName(*(unsigned short*) sv_HoveredCharacter, 1, 4, d2_HoverTextBuffer),
			 *(char*) ((int) sv_HoveredCharacter + 0x165) == 0x1c) &&
			((*(unsigned char*) (sv_HoveredCharacter + 0x1b4) & 1) &&
			 ((d2_ScratchEntityUiFlags & 0x800) && d3_CurrentContextIndex))) {
			io_FormatTextBuffer(d2_HoverTextBuffer, 0x414c, *(unsigned short*) sv_HoveredCharacter);
			d2_CursorStateId = 0x2e;
		}
		sv_HoverCharacterSubstate = d2_ScratchEntityUiFlags;
		target = sv_HoveredBuilding;
		break;
	default:
		d2_HoverTextBuffer[0] = 0;
		target = sv_HoveredBuilding;
		break;
	}
	if (d2_SelectedBuilding && target == d2_SelectedBuilding && (sv_HoverCategoryFlag & 1) && !(target[0x5a] & 1)) {
		d2_CursorStateId = 0xb;
	}
	target = d2_InteriorBuilding;
	if ((d2_InteriorBuilding || (target = d2_VisitedBuilding, d2_VisitedBuilding)) && cur) {
		if (!strncmp(cur, s_6a300c, 0xd)) {
			field = d2_HoveredSceneObject + 0x10;
			strcpy(key, field);
			if (d2_InteriorBuilding) {
				v = *(unsigned int*) (target + 0x5d);
				n = 6;
			}
			else {
				v = *(unsigned int*) (target + 0x5d);
				n = 2;
			}
			rec = (unsigned short*) gm_QueryEntities(v, 1, 4, n);
			while (rec) {
				name = g_item_def_table + *rec * 0x41;
				if (!strcmpi(key, name + 1)) {
					sv_HoveredInteriorItem = rec;
					break;
				}
				rec = gm_NextEntityQueryMatch();
			}
			if (rec == 0) {
				if (d2_InteriorBuilding) {
					rec = (unsigned short*) gm_QueryEntities(*(unsigned int*) (target + 0x5d), 1, 0, 0xfd);
					sv_HoveredInteriorItem = rec;
				}
				else {
					rec = sv_HoveredInteriorItem;
				}
			}
			if (rec) {
				d2_ScratchEntityUiFlags = ((int (*)(int a0, char* a1, unsigned short* a2, int a3))
											   gm_GetEntityUiFlags)(gm_LocalPlayerSlot, target, rec, 0);
				if (d2_ScratchEntityUiFlags & 1) {
					d2_CursorStateId = 0xb;
					if (*sv_HoveredInteriorItem == 0xfd) {
						text = *(char**) ADDR_14A5530;
						if (sv_SelectedBuilding) {
							v = d2_ObjektNameTable[*(unsigned short*) sv_SelectedBuilding * 2];
						}
						else {
							idx = *(unsigned char*) target;
							v = *(unsigned int*) (idx * 0x38 + (int) gm_BuildingNameTable);
						}
					}
					else {
						v = d2_ObjektNameTable[*sv_HoveredInteriorItem * 2];
						text = *(char**) ADDR_14A552C;
					}
					sprintf(d2_HoverTextBuffer, s_68b3f8, v, text);
				}
				else {
					sv_HoveredInteriorItem = 0;
				}
			}
		}
		cur = d2_HoveredSceneObject;
	}
	if (memcmp(cur, s_6a3004, 8) == 0 && (target = *(char**) (cur + 0x204)) != 0) {
		if (d2_ScratchEntityUiFlags & 1) {
			d2_CursorStateId = 0xb;
			if (target[5]) {
				idx = *(unsigned char*) target;
				sprintf(
					d2_HoverTextBuffer,
					s_6a2ff8,
					*(unsigned int*) (idx * 0x38 + (int) gm_BuildingNameTable),
					target + 5,
					*(char**) ADDR_14A552C
				);
				cur = d2_HoveredSceneObject;
				goto done;
			}
			idx = *(unsigned char*) target;
			name = s_68b3f8;
			text = *(char**) ADDR_14A552C;
			v = *(unsigned int*) (idx * 0x38 + (int) gm_BuildingNameTable);
		}
		else {
			text = target + 5;
			if (!target[5]) {
				idx = *(unsigned char*) target;
				field = *(char**) (idx * 0x38 + (int) gm_BuildingNameTable);
				name = d2_HoverTextBuffer;
				do {
					c = *field;
					field++;
					*name = c;
					name++;
				} while (c);
				cur = d2_HoveredSceneObject;
				goto done;
			}
			idx = *(unsigned char*) target;
			name = s_6a2308;
			v = *(unsigned int*) (idx * 0x38 + (int) gm_BuildingNameTable);
		}
		sprintf(d2_HoverTextBuffer, name, v, text);
		cur = d2_HoveredSceneObject;
	}
	else {
		field = (char*) ADDR_7E46C0;
		limit = 0x20;
		do {
			if (*(char**) field == cur) {
				name = field + 0x48;
				text = d2_HoverTextBuffer;
				do {
					c = *name;
					name++;
					*text = c;
					text++;
				} while (c);
				d2_CursorStateId = (short) *(unsigned short*) (field + 0x44);
			}
			field += 0xc8;
			limit--;
		} while (limit);
	}
done:
	if (d2_OverlayAnimSlotId == -1) {
		sv_PrevHoveredSceneObject = cur;
		return;
	}
	d2_ClearAnimationSlot(d2_OverlayAnimSlotId);
	d2_OverlayAnimSlotId = -1;
	sv_PrevHoveredSceneObject = d2_HoveredSceneObject;
	sv_SceneHoverTimer = 0;
	return;
}
unsigned char _dpad_100f1e4[1756];
