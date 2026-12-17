#if defined(REBREW_GOLD)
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
char* gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2);
unsigned short* gm_NextEntityQueryMatch(void);
int gm_FormatEntityTitleAndName(int a1, int a2, int a3, char* a4);
int io_FormatTextBuffer(char* buf, int a, int b);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x518760: addresses read from its body (D18) */
#define ADDR_679060 0x623dd8
#define HOVER_ENTER_BUILDING_HINT_ADDR 0x144a48c
#define ADDR_14A5530 0x144a490
#define ADDR_7E46C0 0x78c800
#elif defined(REBREW_GOLD)
#define ADDR_679060 0x5f8318
#define HOVER_ENTER_BUILDING_HINT_ADDR 0x143a3cc
#define ADDR_14A5530 0x143a3d0
#define ADDR_7E46C0 0x760640
#else
#define ADDR_679060 0x679060
#define HOVER_ENTER_BUILDING_HINT_ADDR 0x14a552c
#define ADDR_14A5530 0x14a5530
#define ADDR_7E46C0 0x7e46c0
#endif
typedef struct SV_STATUS_TEXT_CACHE {
	char* obj;
	char pad04[0x40];
	short state;
	char pad46[2];
	char text[0x80];
} SV_STATUS_TEXT_CACHE;
void sv_UpdateSceneHover(void)
{
	char key[0x60];
	char* target;
	char* name;
	char* field;
	char* text;
	unsigned short* rec;
	unsigned int v;
	int n;
	char c;
	unsigned short w;
	unsigned int idx;
	int eleven;
	int cursorX;
	int cursorY;

	d2_HoveredSceneObject = 0;
	w = (unsigned short) d2_CursorStateId;
	if (w >= 1 && w <= 8) {
		return;
	}
	sv_HoverCursorX = cursorX = io_ActiveCursorX;
	sv_HoverCursorY = cursorY = io_ActiveCursorY;
	if (cursorX > d3_ViewportLeft_2 && cursorX < d3_ViewportRight_2 && cursorY > d3_ViewportTop_2 &&
		cursorY < d3_ViewportBottom_2 && d2_HoveredWindow == -1 && sv_ActiveSceneDialogId == -1) {
		if ((d2_HoveredSceneObject = d3_FindSceneObjectAtScreenPoint(cursorX, cursorY, 0x20, 1)) == 0) {
			d2_HoveredSceneObject = d3_FindSceneObjectAtScreenPoint(io_ActiveCursorX, io_ActiveCursorY, 0x40, 1);
		}
	}
	if (!d2_HoveredSceneObject) {
		if (d2_CurrentElementId == -1 || !(((D2_CONTROL_GOLD*) d2_Controls)[d2_CurrentElementId].flags_1c0 & 0x40)) {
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
	if ((unsigned char) sv_HoverHighlightEnabled) {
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
	sv_HoveredBuilding = target;
	sv_HoveredCharacter = 0;
	sv_HoveredInteriorItem = 0;
	c = d2_HoveredSceneObject[0x4b];
	n = 8;
	eleven = 0xb;
	switch (c) {
	case 1:
		sv_HoveredObjekt = *(char**) (d2_HoveredSceneObject + 0x200);
		target = d2_InteriorBuilding;
		if (target) {
			d2_ScratchEntityUiFlags =
				gm_GetEntityUiFlags(gm_LocalPlayerSlot, target, (unsigned short*) sv_HoveredObjekt, 0);
		}
		else {
			d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, 0, (unsigned short*) sv_HoveredObjekt, 0);
		}
		if (sv_HoveredObjekt) {
			v = *(unsigned short*) sv_HoveredObjekt;
			name = g_item_def_table + (v << 6) + v;
			if ((*name == 6 || *name == 2) && (d2_ScratchEntityUiFlags & 0x4000)) {
				sprintf(
					d2_HoverTextBuffer,
					s_68b3f8,
					d2_ObjektNameTable[v * 2],
					*(char**) HOVER_ENTER_BUILDING_HINT_ADDR
				);
				d2_CursorStateId = (short) eleven;
			}
			else {
				sprintf(d2_HoverTextBuffer, (char*) ADDR_679060, d2_ObjektNameTable[v * 2]);
				d2_CursorStateId = 0x16;
			}
		}
		sv_HoverBuildingSubstate = d2_ScratchEntityUiFlags;
		break;
	case 2:
		sv_HoveredBuilding = *(char**) (d2_HoveredSceneObject + 0x200);
		d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, sv_HoveredBuilding, 0, 0);
		if (sv_HoveredBuilding && !(sv_HoveredBuilding[0x5a] & 1)) {
			if (sv_HoveredBuilding[5]) {
				idx = *(unsigned char*) sv_HoveredBuilding;
				sprintf(
					d2_HoverTextBuffer,
					s_6a2308,
					*(unsigned int*) (gm_BuildingNameTable + idx * 0x38),
					sv_HoveredBuilding + 5
				);
			}
			else {
				idx = *(unsigned char*) sv_HoveredBuilding;
				field = *(char**) (gm_BuildingNameTable + idx * 0x38);
				name = d2_HoverTextBuffer;
				do {
					c = *field;
					field++;
					*name = c;
					name++;
				} while (c);
			}
		}
		sv_HoverCategoryFlag = d2_ScratchEntityUiFlags;
		break;
	case 3:
		sv_HoveredCharacter = *(char**) (d2_HoveredSceneObject + 0x200);
		d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, 0, 0, (int) sv_HoveredCharacter);
		if (sv_HoveredCharacter &&
			(gm_FormatEntityTitleAndName(*(unsigned short*) sv_HoveredCharacter, 1, 4, d2_HoverTextBuffer),
			 *(char*) ((int) sv_HoveredCharacter + 0x165) == 0x1c) &&
			((*(unsigned char*) (sv_HoveredCharacter + 0x1b4) & 1) &&
			 ((d2_ScratchEntityUiFlags & 0x800) && d3_CurrentContextIndex))) {
			w = *(unsigned short*) sv_HoveredCharacter;
			io_FormatTextBuffer(d2_HoverTextBuffer, 0x414c, w);
			d2_CursorStateId = 0x2e;
		}
		sv_HoverCharacterSubstate = d2_ScratchEntityUiFlags;
		break;
	default:
		d2_HoverTextBuffer[0] = 0;
		break;
	}
	if (d2_SelectedBuilding && sv_HoveredBuilding == d2_SelectedBuilding && (sv_HoverCategoryFlag & 1) &&
		!(sv_HoveredBuilding[0x5a] & 1)) {
		d2_CursorStateId = (short) eleven;
	}
	target = d2_InteriorBuilding;
	if (target || (target = d2_VisitedBuilding)) {
		if (d2_HoveredSceneObject) {
			if (!strncmp(d2_HoveredSceneObject, s_6a300c, 0xd)) {
				strcpy(key, d2_HoveredSceneObject + 0x10);
				if (d2_InteriorBuilding) {
					text = gm_QueryEntities(*(unsigned int*) (target + 0x5d), 1, 4, 6);
				}
				else {
					text = gm_QueryEntities(*(unsigned int*) (target + 0x5d), 1, 4, 2);
				}
				while (text) {
					name = g_item_def_table + (*(unsigned short*) text << 6) + *(unsigned short*) text;
					if (!strcmpi(key, name + 1)) {
						break;
					}
					text = gm_NextEntityQueryMatch();
				}
				if (text) {
					sv_HoveredInteriorItem = (unsigned short*) text;
				}
				else if (d2_InteriorBuilding) {
					sv_HoveredInteriorItem =
						(unsigned short*) gm_QueryEntities(*(unsigned int*) (target + 0x5d), 1, 0, 0xfd);
				}
				if (sv_HoveredInteriorItem) {
					d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, target, sv_HoveredInteriorItem, 0);
					if (d2_ScratchEntityUiFlags & 1) {
						d2_CursorStateId = (short) eleven;
						if (*sv_HoveredInteriorItem == 0xfd) {
							if (sv_SelectedBuilding) {
								sprintf(
									d2_HoverTextBuffer,
									s_68b3f8,
									d2_ObjektNameTable[*(unsigned short*) sv_SelectedBuilding * 2],
									*(char**) ADDR_14A5530
								);
							}
							else {
								idx = *(unsigned char*) target;
								sprintf(
									d2_HoverTextBuffer,
									s_68b3f8,
									*(unsigned int*) (idx * 0x38 + (int) gm_BuildingNameTable),
									*(char**) ADDR_14A5530
								);
							}
						}
						else {
							sprintf(
								d2_HoverTextBuffer,
								s_68b3f8,
								d2_ObjektNameTable[*sv_HoveredInteriorItem * 2],
								*(char**) HOVER_ENTER_BUILDING_HINT_ADDR
							);
						}
					}
					else {
						sv_HoveredInteriorItem = 0;
					}
				}
			}
		}
	}
	if (strcmp(d2_HoveredSceneObject, "tp_TUER") == 0 && (target = *(char**) (d2_HoveredSceneObject + 0x200)) != 0) {
		if (d2_ScratchEntityUiFlags & 1) {
			d2_CursorStateId = (short) eleven;
			if (target[5]) {
				idx = *(unsigned char*) target;
				sprintf(
					d2_HoverTextBuffer,
					s_6a2ff8,
					*(unsigned int*) (idx * 0x38 + (int) gm_BuildingNameTable),
					target + 5,
					*(char**) HOVER_ENTER_BUILDING_HINT_ADDR
				);
				goto done;
			}
			idx = *(unsigned char*) target;
			sprintf(
				d2_HoverTextBuffer,
				s_68b3f8,
				*(unsigned int*) (idx * 0x38 + (int) gm_BuildingNameTable),
				*(char**) HOVER_ENTER_BUILDING_HINT_ADDR
			);
		}
		else {
			if (target[5]) {
				idx = *(unsigned char*) target;
				sprintf(
					d2_HoverTextBuffer,
					s_6a2308,
					*(unsigned int*) (idx * 0x38 + (int) gm_BuildingNameTable),
					target + 5
				);
			}
			else {
				idx = *(unsigned char*) target;
				field = *(char**) (idx * 0x38 + (int) gm_BuildingNameTable);
				name = d2_HoverTextBuffer;
				do {
					c = *field;
					field++;
					*name = c;
					name++;
				} while (c);
			}
		}
	}
	else {
		for (n = 0; n < 0x20; n++) {
			if (((SV_STATUS_TEXT_CACHE*) ADDR_7E46C0)[n].obj == d2_HoveredSceneObject) {
				strcpy(d2_HoverTextBuffer, ((SV_STATUS_TEXT_CACHE*) ADDR_7E46C0)[n].text);
				d2_CursorStateId = ((SV_STATUS_TEXT_CACHE*) ADDR_7E46C0)[n].state;
			}
		}
	}
done:
	if (d2_OverlayAnimSlotId != -1) {
		d2_ClearAnimationSlot(d2_OverlayAnimSlotId);
		d2_OverlayAnimSlotId = -1;
		sv_SceneHoverTimer = 0;
	}
	sv_PrevHoveredSceneObject = d2_HoveredSceneObject;
	return;
}
unsigned char _dpad_100f1e4[1756];
#else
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
char* gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2);
unsigned short* gm_NextEntityQueryMatch(void);
int gm_FormatEntityTitleAndName(int a1, int a2, int a3, char* a4);
int io_FormatTextBuffer(char* buf, int a, int b);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x518760: addresses read from its body (D18) */
#define ADDR_679060 0x623dd8
#define HOVER_ENTER_BUILDING_HINT_ADDR 0x144a48c
#define ADDR_14A5530 0x144a490
#define ADDR_7E46C0 0x78c800
#elif defined(REBREW_GOLD)
#define ADDR_679060 0x5f8318
#define HOVER_ENTER_BUILDING_HINT_ADDR 0x143a3cc
#define ADDR_14A5530 0x143a3d0
#define ADDR_7E46C0 0x760640
#else
#define ADDR_679060 0x679060
#define HOVER_ENTER_BUILDING_HINT_ADDR 0x14a552c
#define ADDR_14A5530 0x14a5530
#define ADDR_7E46C0 0x7e46c0
#endif
typedef struct SV_STATUS_TEXT_CACHE {
	char* obj;
	char pad04[0x40];
	short state;
	char pad46[2];
	char text[0x80];
} SV_STATUS_TEXT_CACHE;
/* ADDRESS: GOLDTL 0x0052fde0 */
/* ADDRESS: GOLDDETL 0x00518760 */
void sv_UpdateSceneHover(void)
{
	char key[0x60];
	char* target;
	char* name;
	char* field;
	char* text;
	unsigned short* rec;
	unsigned int v;
	int n;
	char c;
	unsigned short w;
	unsigned int idx;
	int eleven;
	int cursorX;
	int cursorY;
	SV_STATUS_TEXT_CACHE* ent;

	d2_HoveredSceneObject = 0;
	w = (unsigned short) d2_CursorStateId;
	if (w >= 1 && w <= 8) {
		return;
	}
	sv_HoverCursorX = cursorX = io_ActiveCursorX;
	sv_HoverCursorY = cursorY = io_ActiveCursorY;
	if (cursorX > d3_ViewportLeft_2 && cursorX < d3_ViewportRight_2 && cursorY > d3_ViewportTop_2 &&
		cursorY < d3_ViewportBottom_2 && d2_HoveredWindow == -1 && sv_ActiveSceneDialogId == -1) {
		if ((d2_HoveredSceneObject = d3_FindSceneObjectAtScreenPoint(cursorX, cursorY, 0x20, 1)) == 0) {
			d2_HoveredSceneObject = d3_FindSceneObjectAtScreenPoint(io_ActiveCursorX, io_ActiveCursorY, 0x40, 1);
		}
	}
	if (!d2_HoveredSceneObject) {
		if (d2_CurrentElementId == -1 || !(((D2_CONTROL_TL*) d2_Controls)[d2_CurrentElementId].flags_1d0 & 0x40)) {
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
	if ((unsigned char) sv_HoverHighlightEnabled) {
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
	sv_HoveredBuilding = target;
	sv_HoveredCharacter = 0;
	sv_HoveredInteriorItem = 0;
	c = d2_HoveredSceneObject[0x4b];
	n = 8;
	eleven = 0xb;
	switch (c) {
	case 1:
		sv_HoveredObjekt = *(char**) (d2_HoveredSceneObject + 0x204);
		target = d2_InteriorBuilding;
		if (target) {
			d2_ScratchEntityUiFlags =
				gm_GetEntityUiFlags(gm_LocalPlayerSlot, target, (unsigned short*) sv_HoveredObjekt, 0);
		}
		else {
			d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, 0, (unsigned short*) sv_HoveredObjekt, 0);
		}
		if (sv_HoveredObjekt) {
			v = *(unsigned short*) sv_HoveredObjekt;
			name = g_item_def_table + (v << 6) + v;
			if ((*name == 6 || *name == 2) && (d2_ScratchEntityUiFlags & 0x4000)) {
				sprintf(
					d2_HoverTextBuffer,
					s_68b3f8,
					d2_ObjektNameTable[v * 2],
					*(char**) HOVER_ENTER_BUILDING_HINT_ADDR
				);
				d2_CursorStateId = (short) eleven;
			}
			else {
				sprintf(d2_HoverTextBuffer, (char*) ADDR_679060, d2_ObjektNameTable[v * 2]);
				d2_CursorStateId = 0x16;
			}
		}
		sv_HoverBuildingSubstate = d2_ScratchEntityUiFlags;
		break;
	case 2:
		sv_HoveredBuilding = *(char**) (d2_HoveredSceneObject + 0x204);
		d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, sv_HoveredBuilding, 0, 0);
		if (sv_HoveredBuilding && !(sv_HoveredBuilding[0x5a] & 1)) {
			if (sv_HoveredBuilding[5]) {
				idx = *(unsigned char*) sv_HoveredBuilding;
				sprintf(
					d2_HoverTextBuffer,
					s_6a2308,
					*(unsigned int*) (gm_BuildingNameTable + idx * 0x38),
					sv_HoveredBuilding + 5
				);
			}
			else {
				idx = *(unsigned char*) sv_HoveredBuilding;
				field = *(char**) (gm_BuildingNameTable + idx * 0x38);
				name = d2_HoverTextBuffer;
				do {
					c = *field;
					field++;
					*name = c;
					name++;
				} while (c);
			}
		}
		sv_HoverCategoryFlag = d2_ScratchEntityUiFlags;
		break;
	case 3:
		sv_HoveredCharacter = *(char**) (d2_HoveredSceneObject + 0x204);
		d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, 0, 0, (int) sv_HoveredCharacter);
		if (sv_HoveredCharacter &&
			(gm_FormatEntityTitleAndName(*(unsigned short*) sv_HoveredCharacter, 1, 4, d2_HoverTextBuffer),
			 *(char*) ((int) sv_HoveredCharacter + 0x165) == 0x1c) &&
			((*(unsigned char*) (sv_HoveredCharacter + 0x1b4) & 1) &&
			 ((d2_ScratchEntityUiFlags & 0x800) && d3_CurrentContextIndex))) {
			w = *(unsigned short*) sv_HoveredCharacter;
			io_FormatTextBuffer(d2_HoverTextBuffer, 0x414c, w);
			d2_CursorStateId = 0x2e;
		}
		sv_HoverCharacterSubstate = d2_ScratchEntityUiFlags;
		break;
	default:
		d2_HoverTextBuffer[0] = 0;
		break;
	}
	if (d2_SelectedBuilding && sv_HoveredBuilding == d2_SelectedBuilding && (sv_HoverCategoryFlag & 1) &&
		!(sv_HoveredBuilding[0x5a] & 1)) {
		d2_CursorStateId = (short) eleven;
	}
	target = d2_InteriorBuilding;
	if (target || (target = d2_VisitedBuilding)) {
		if (d2_HoveredSceneObject) {
			if (!strncmp(d2_HoveredSceneObject, s_6a300c, 0xd)) {
				strcpy(key, d2_HoveredSceneObject + 0x10);
				if (d2_InteriorBuilding) {
					text = gm_QueryEntities(*(unsigned int*) (target + 0x5d), 1, 4, 6);
				}
				else {
					text = gm_QueryEntities(*(unsigned int*) (target + 0x5d), 1, 4, 2);
				}
				while (text) {
					name = g_item_def_table + (*(unsigned short*) text << 6) + *(unsigned short*) text;
					if (!strcmpi(key, name + 1)) {
						break;
					}
					text = gm_NextEntityQueryMatch();
				}
				if (text) {
					sv_HoveredInteriorItem = (unsigned short*) text;
				}
				else if (d2_InteriorBuilding) {
					sv_HoveredInteriorItem =
						(unsigned short*) gm_QueryEntities(*(unsigned int*) (target + 0x5d), 1, 0, 0xfd);
				}
				if (sv_HoveredInteriorItem) {
					d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, target, sv_HoveredInteriorItem, 0);
					if (d2_ScratchEntityUiFlags & 1) {
						d2_CursorStateId = (short) eleven;
						if (*sv_HoveredInteriorItem == 0xfd) {
							if (sv_SelectedBuilding) {
								sprintf(
									d2_HoverTextBuffer,
									s_68b3f8,
									d2_ObjektNameTable[*(unsigned short*) sv_SelectedBuilding * 2],
									*(char**) ADDR_14A5530
								);
							}
							else {
								idx = *(unsigned char*) target;
								sprintf(
									d2_HoverTextBuffer,
									s_68b3f8,
									*(unsigned int*) (idx * 0x38 + (int) gm_BuildingNameTable),
									*(char**) ADDR_14A5530
								);
							}
						}
						else {
							sprintf(
								d2_HoverTextBuffer,
								s_68b3f8,
								d2_ObjektNameTable[*sv_HoveredInteriorItem * 2],
								*(char**) HOVER_ENTER_BUILDING_HINT_ADDR
							);
						}
					}
					else {
						sv_HoveredInteriorItem = 0;
					}
				}
			}
		}
	}
	if (strcmp(d2_HoveredSceneObject, "tp_TUER") == 0 && (target = *(char**) (d2_HoveredSceneObject + 0x204)) != 0) {
		if (d2_ScratchEntityUiFlags & 1) {
			d2_CursorStateId = (short) eleven;
			if (target[5]) {
				idx = *(unsigned char*) target;
				sprintf(
					d2_HoverTextBuffer,
					s_6a2ff8,
					*(unsigned int*) (idx * 0x38 + (int) gm_BuildingNameTable),
					target + 5,
					*(char**) HOVER_ENTER_BUILDING_HINT_ADDR
				);
				goto done;
			}
			idx = *(unsigned char*) target;
			sprintf(
				d2_HoverTextBuffer,
				s_68b3f8,
				*(unsigned int*) (idx * 0x38 + (int) gm_BuildingNameTable),
				*(char**) HOVER_ENTER_BUILDING_HINT_ADDR
			);
		}
		else {
			if (target[5]) {
				idx = *(unsigned char*) target;
				sprintf(
					d2_HoverTextBuffer,
					s_6a2308,
					*(unsigned int*) (idx * 0x38 + (int) gm_BuildingNameTable),
					target + 5
				);
			}
			else {
				idx = *(unsigned char*) target;
				field = *(char**) (idx * 0x38 + (int) gm_BuildingNameTable);
				name = d2_HoverTextBuffer;
				do {
					c = *field;
					field++;
					*name = c;
					name++;
				} while (c);
			}
		}
	}
	else {
		n = 0x20;
		for (n = 0; n < 0x20; n++) {
			if (((SV_STATUS_TEXT_CACHE*) ADDR_7E46C0)[n].obj == d2_HoveredSceneObject) {
				strcpy(d2_HoverTextBuffer, ((SV_STATUS_TEXT_CACHE*) ADDR_7E46C0)[n].text);
				d2_CursorStateId = ((SV_STATUS_TEXT_CACHE*) ADDR_7E46C0)[n].state;
			}
		}
	}
done:
	if (d2_OverlayAnimSlotId != -1) {
		d2_ClearAnimationSlot(d2_OverlayAnimSlotId);
		d2_OverlayAnimSlotId = -1;
		sv_SceneHoverTimer = 0;
	}
	sv_PrevHoveredSceneObject = d2_HoveredSceneObject;
	return;
}
unsigned char _dpad_100f1e4[1756];
#endif
