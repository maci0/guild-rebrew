#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object_view_gold.h"
typedef D3_OBJECT_VIEW_GOLD SCENE_OBJECT_VIEW;
#else
#include "Develop/Units/d3/d3_object_view_tl.h"
typedef D3_OBJECT_VIEW_TL SCENE_OBJECT_VIEW;
#endif

#include "Develop/Units/d2.v1/client_dialog_helpers.h"

/* Select the hovered object from the cursor selection.
 * Format its action code as text
 * and send it to the tooltip channel. */

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_player.h" /* NOLINT(readability-duplicate-include): Native compilation needs gm_LocalPlayerSlot. */
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern int sv_HoveredCharacter;
extern int d2_HoveredSceneObject;
extern int d2_VisitedBuilding;
extern int d2_InteriorBuilding;
extern short* sv_SelectedBuilding;
extern int sv_HoveredObjekt;
extern int io_LeftButtonClicked;
extern int hst_DueEventReadOffset;
extern char* g_14a5310[];
extern char str_empty[];

unsigned short gm_RandomMod(int a);
HE_ACTION_RECORD* he_StartHandlungSearch(int n, ...);
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
int ch_FindCharacterByKey(int a, ...);
int gm_MapEntityToCategorySlot(int a);
int gm_MapEntityStatRange(int a);
BUILDING_RECORD* gm_SearchTable67(int a);
ENTITY_SLOT* gm_LookupEntityRecordById(int a);
float gm_GetCityStatsSummary(char* p);
float gm_GetBuildingLevelRatio(void);

struct Building_531d20 {
	unsigned char class_id;
	char pad1[0x24c];
};
/* ADDRESS: GOLDTL 0x00531d20 */
/* ADDRESS: GOLDDETL 0x0051a6a0 */
/* ADDRESS: GOLDDE 0x0052c5c0 */
void d2_UpdateHoverTooltip(void)
{
	int id;
	int idx;
	float f[10];
	char text[0x200];
	unsigned char* sel;
	struct Building_531d20* kind;
	unsigned char* ent;
	ENTITY_SLOT* idp;
	char** names;
	int rec;
	int obj;
	int i;
	int n;
	char mode;
	int action;

	if (sv_HoveredCharacter == 0) {
		if (d2_HoveredSceneObject == 0) {
			return;
		}
		if (((SCENE_OBJECT_VIEW*) d2_HoveredSceneObject)->scene_kind != 2) {
			return;
		}
		if (sv_HoveredObjekt != 0) {
			return;
		}
	}
	if (io_LeftButtonClicked == 0) {
		return;
	}
	sel = 0;
	kind = 0;
	if (d2_VisitedBuilding != 0) {
		sel = (unsigned char*) d2_VisitedBuilding;
	}
	else if (d2_InteriorBuilding != 0) {
		sel = (unsigned char*) d2_InteriorBuilding;
	}
	if (sel != 0) {
		kind = &((struct Building_531d20*) lpGebaeudePROT)[*sel];
	}
	if (sv_HoveredCharacter == 0 ||
		(((int (*)(int a, int b, int c, int d)) gm_GetEntityUiFlags)(gm_LocalPlayerSlot, 0, 0, sv_HoveredCharacter),
		 sv_HoveredCharacter == 0)) {
		rec = d2_HoveredSceneObject != 0 ? ch_FindCharacterByKey(d2_HoveredSceneObject) : 0;
	}
	else {
		rec = *(int*) (sv_HoveredCharacter + 0x184);
	}
	if (rec != 0 && (*(unsigned char*) (rec + 4) & 1) == 0) {
		return;
	}
	if (sel != 0 && !(kind->class_id == 0x16 && *sv_SelectedBuilding == 0x120) && kind->class_id != 0x0f) {
		return;
	}
	gm_RandomMod(4);
	id = -1;
	text[0] = str_empty[0];
	for (i = 1; i < 0x200; i++) {
		text[i] = 0;
	}
	obj = -1;
	if (sv_HoveredCharacter != 0) {
		mode = 1;
		if (*(unsigned char*) (sv_HoveredCharacter + 0x164) != 0) {
			i = gm_MapEntityStatRange(*(unsigned char*) (sv_HoveredCharacter + 0x164));
		}
		else if (*(unsigned char*) (sv_HoveredCharacter + 0x165) != 0) {
			i = gm_MapEntityToCategorySlot(*(unsigned char*) (sv_HoveredCharacter + 0x165));
		}
		else {
			goto set_idx_00531d20;
		}
		if (i == 0x0b || i == 0x0c) {
			mode = 0;
			idx = gm_RandomMod(4) + 1;
		}
		else {
		set_idx_00531d20:
			idx = gm_RandomMod(4) + 1;
		}
		if (mode == 0 && idx == 3) {
			idx = 4;
		}
		rec = *(int*) (sv_HoveredCharacter + 0x17c);
		if (rec != 0) {
			idx = -1;
			action = *(unsigned char*) (sv_HoveredCharacter + 0x180);
			switch (action) {
			case 0x49:
				ent = (unsigned char*) gm_SearchTable67(*(int*) (rec + 0xac));
				if (ent != 0) {
					io_FormatTextBuffer(
						text,
						0x124a + (gm_RandomMod(3) & 0xffff),
						(void*) (unsigned) *(unsigned short*) (ent + 0x27),
						ent
					);
				}
				break;
			case 0x44:
				ent = (unsigned char*) gm_SearchTable67(*(int*) (rec + 0xac));
				if (ent != 0) {
					io_FormatTextBuffer(
						text,
						0x1259 + (gm_RandomMod(3) & 0xffff),
						(void*) (unsigned) *(unsigned short*) (ent + 0x27),
						ent
					);
				}
				break;
			case 0x28:
				io_FormatTextBuffer(text, 0x124d + (gm_RandomMod(3) & 0xffff));
				break;
			case 0x3c:
				idp = gm_LookupEntityRecordById(*(int*) (rec + 0xac));
				if (idp != 0) {
					io_FormatTextBuffer(
						text,
						0x1253 + (gm_RandomMod(3) & 0xffff),
						(void*) (unsigned) idp->entity_index.u16
					);
				}
				break;
			case 0x14:
				if (*(int*) (sv_HoveredCharacter + 0x16c) != 0) {
					ent = *(unsigned char**) (sv_HoveredCharacter + 0x16c);
					if (((struct Building_531d20*) lpGebaeudePROT)[*ent].class_id == 0x20) {
						io_FormatTextBuffer(text, 0x1286 + (gm_RandomMod(3) & 0xffff));
					}
					else {
						io_FormatTextBuffer(text, 0x1256 + (gm_RandomMod(3) & 0xffff));
					}
				}
				break;
			case 0x19:
				ent = (unsigned char*) gm_SearchTable67(*(int*) (rec + 0xac));
				if (ent != 0) {
					io_FormatTextBuffer(
						text,
						0x125c + (gm_RandomMod(3) & 0xffff),
						(void*) (unsigned) *(unsigned short*) (ent + 0x27),
						ent
					);
				}
				break;
			case 0x62:
				io_FormatTextBuffer(text, 0x125f + (gm_RandomMod(3) & 0xffff));
				break;
			case 0x18:
				idp = gm_LookupEntityRecordById(*(int*) (rec + 0xc4));
				if (idp != 0) {
					io_FormatTextBuffer(
						text,
						0x1262 + (gm_RandomMod(3) & 0xffff),
						(void*) (unsigned) idp->entity_index.u16
					);
				}
				break;
			case 0x40:
				ent = (unsigned char*) gm_SearchTable67(*(int*) (rec + 0xac));
				if (ent != 0 && *(unsigned short*) (ent + 0x27) != 0xffff) {
					io_FormatTextBuffer(
						text,
						0x1265 + (gm_RandomMod(3) & 0xffff),
						(void*) (unsigned) *(unsigned short*) (ent + 0x27),
						ent
					);
				}
				break;
			case 0x43:
				io_FormatTextBuffer(text, 0x1268 + (gm_RandomMod(3) & 0xffff));
				break;
			case 0x61:
				io_FormatTextBuffer(text, 0x126b + (gm_RandomMod(3) & 0xffff));
				break;
			case 0x48:
				io_FormatTextBuffer(text, 0x126e + (gm_RandomMod(3) & 0xffff));
				break;
			case 0x64:
				ent = (unsigned char*) gm_SearchTable67(*(int*) (rec + 0xb0));
				if (ent != 0) {
					io_FormatTextBuffer(
						text,
						0x1271 + (gm_RandomMod(3) & 0xffff),
						(void*) (unsigned) *(unsigned short*) (ent + 0x27),
						ent
					);
				}
				break;
			case 0x65:
				io_FormatTextBuffer(text, 0x1274 + (gm_RandomMod(3) & 0xffff));
				break;
			case 0x1a:
				idp = gm_LookupEntityRecordById(*(int*) (rec + 0xb4));
				if (idp != 0) {
					io_FormatTextBuffer(
						text,
						0x1277 + (gm_RandomMod(3) & 0xffff),
						(void*) (unsigned) idp->entity_index.u16
					);
				}
				break;
			case 0x3f:
			case 0x75:
				ent = (unsigned char*) gm_SearchTable67(*(int*) (rec + 0xac));
				if (ent != 0) {
					io_FormatTextBuffer(
						text,
						0x1250 + (gm_RandomMod(3) & 0xffff),
						(void*) (unsigned) *(unsigned short*) (ent + 0x27),
						ent
					);
				}
				break;
			case 0x89:
				idp = gm_LookupEntityRecordById(*(int*) (rec + 0xb0));
				if (idp != 0) {
					io_FormatTextBuffer(
						text,
						0x127a + (gm_RandomMod(3) & 0xffff),
						(void*) (unsigned) idp->entity_index.u16
					);
				}
				break;
			case 0x8e:
				io_FormatTextBuffer(text, 0x127d + (gm_RandomMod(3) & 0xffff));
				break;
			case 0xa1:
				io_FormatTextBuffer(text, 0x1280 + (gm_RandomMod(3) & 0xffff));
				break;
			case 0x8c:
				if (*(int*) (sv_HoveredCharacter + 0x16c) != 0) {
					unsigned char* bp;
					ent = *(unsigned char**) (sv_HoveredCharacter + 0x16c);
					bp = lpGebaeudePROT + *ent * 0x24d;
					if (*bp == 0x1d) {
						io_FormatTextBuffer(text, 0x1283 + (gm_RandomMod(3) & 0xffff));
					}
					else if (*bp == 0x1f) {
						io_FormatTextBuffer(text, 0x1289 + (gm_RandomMod(3) & 0xffff));
					}
				}
				break;
			default:
				idx = gm_RandomMod(4) + 1;
				if (mode == 0 && idx == 3) {
					idx = 4;
				}
				break;
			}
		}
	}
	else {
		idx = gm_RandomMod(4) + 1;
	}
	if (idx >= 0 && idx <= 4) {
		obj = idx * 0xf + 0x11e9;
		id = obj;
	}
	if ((short) gm_RandomMod(2) == 0) {
		if (he_StartHandlungSearch(1, 0, 0x52) != 0) {
			idx = 5;
		}
	}
	gm_GetCityStatsSummary((char*) f);
	switch (idx) {
	case 1:
		obj = ((f[1] * 5.0) * 3.0 + id);
		obj += gm_RandomMod(3) & 0xffff;
		break;
	case 2:
		obj = ((gm_GetBuildingLevelRatio() * 5.0) * 3.0 + id);
		obj += gm_RandomMod(3) & 0xffff;
		break;
	case 3:
		obj = ((f[2] * 5.0) * 3.0 + id);
		obj += gm_RandomMod(3) & 0xffff;
		break;
	case 4:
		obj = ((f[0] * 5.0) * 3.0 + id);
		obj += gm_RandomMod(3) & 0xffff;
		break;
	case 5:
		if (hst_DueEventReadOffset != -1) {
			n = 1;
			names = (char**) (hst_DueEventReadOffset * 4 + (int) g_14a5310);
			do {
				if (**names == 0) {
					break;
				}
				n++;
				names++;
			} while (n < 5);
			obj = ((gm_RandomMod(n - 1) & 0xffff) - 5) + hst_DueEventReadOffset;
		}
		break;
	}
	if (sv_HoveredCharacter != 0) {
		if (obj != -1) {
			d2_SetHoverTooltip(*(char**) (sv_HoveredCharacter + 0x184), obj, 0);
			return;
		}
		if (text[0] != 0) {
			d2_SetHoverTooltip(*(char**) (sv_HoveredCharacter + 0x184), 0, text);
		}
		return;
	}
	if (d2_HoveredSceneObject != 0) {
		d2_SetHoverTooltip((char*) ch_FindCharacterByKey(d2_HoveredSceneObject), obj, 0);
	}
}
