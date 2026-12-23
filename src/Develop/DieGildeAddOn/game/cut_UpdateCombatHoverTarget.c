#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object_view_gold.h"
typedef D3_OBJECT_VIEW_GOLD SCENE_OBJECT_VIEW;
#else
#include "Develop/Units/d3/d3_object_view_tl.h"
typedef D3_OBJECT_VIEW_TL SCENE_OBJECT_VIEW;
#endif

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern int cut_CombatSelectedUnitCount;
extern void* cut_HoveredCombatObject;
static const float flt_10_0 = 10.0f;
#define ADDR_772EB8 ((int) &cut_CombatSelectedUnitCount)
#define ADDR_772EA0 ((int) &cut_CombatMoveMarkerObject)
#define ADDR_772E90 ((int) &cut_HoveredCombatObject)
#define ADDR_6640CC ((int) &flt_10_0)
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#define SCREEN_W d2_ViewportWidth
#define SCREEN_H d2_ScreenHeight
#define HOVER_ENTITY_OFF 0x200
#else
#define SCREEN_W d2_ViewportWidth
#define SCREEN_H d2_ScreenHeight
#define HOVER_ENTITY_OFF 0x204
#endif
int d3_FindSceneObjectAtScreenPoint(float, float, int, int);
int d3_SetObjectVisible(int, int);
int d3sm_RaycastScreenPoint(int, int, int, int*, int*);
char d3_GridPointToWorld(int, int, int, float*);
int gm_GetEntityControlMask(int, int);
int* gm_GetEquippedCombatGear(int);
#include <string.h>

/* ADDRESS: GOLDTL 0x004d06d0 */
/* ADDRESS: GOLDDETL 0x004bd9c0 */
/* ADDRESS: GOLDDE 0x004cf670 */
void cut_UpdateCombatHoverTarget(void)
{
	float buf[4];
	char* obj;
	int* rec;
	int* meta;
	unsigned int sceneObj;
	int i;
	int count;
	int x;
	int y;
	int kind;
	int same;
	unsigned short code;

	sceneObj = *(unsigned int*) (*&d3_ActiveScene + 0xb0);
	code = 0x23;
	i = 0;
	*(int*) &d2_HoveredSceneObject = 0;
	d2_CursorStateId = 0;
	if (*&io_ActiveCursorX > 0 && *&io_ActiveCursorX < SCREEN_W && *&io_ActiveCursorY > 0 &&
		*&io_ActiveCursorY < SCREEN_H && d2_CurrentElementId == -1) {
		*(int*) &d2_HoveredSceneObject =
			d3_FindSceneObjectAtScreenPoint(*&io_ActiveCursorX, *&io_ActiveCursorY, 0x40, 1);
		if (*(int*) &d2_HoveredSceneObject == 0 && *(int*) ADDR_772EB8 != 0) {
			/* NOLINTBEGIN(misc-redundant-expression): Native comparison preserves the measured match. */
			if ((d3sm_RaycastScreenPoint(sceneObj, *&io_ActiveCursorX + 0x1a, *&io_ActiveCursorY + 0x1a, &x, &y) &
				 0xff) != 0xffffffff) {
				/* NOLINTEND(misc-redundant-expression) */
				d3_GridPointToWorld(sceneObj, x, y, buf);
				buf[1] += 10.0f;
				d2_CursorStateId = 0;
			}
		}
		else {
			same = *(int*) ADDR_772EA0;
			if (same != 0) {
				d3_SetObjectVisible(same, 0);
			}
		}
	}
	if (*(int*) &d2_HoveredSceneObject == 0) {
		*(int*) ADDR_772E90 = 0;
		*(int*) &sv_HoveredCharacter = 0;
		return;
	}
	count = 0;
	for (rec = (int*) &ch_ContextCharacters; (int) rec < (int) &ch_ContextCharacters[31]; rec++) {
		i = *rec;
		if (i != 0 && *(char*) (i + 0x188) != 0) {
			if ((gm_GetEntityControlMask(*cut_ActivePlayerEntity, i) & 0x800) != 0 && io_RightShiftKeyDown == 0) {
				kind = 0;
				meta = gm_GetEquippedCombatGear(i);
				if (meta != 0) {
					if (*meta == 0x160) {
						code = 0x18;
					}
					else if (*meta == 0x174) {
						code = 0x19;
					}
					else if (*meta == 0x16e) {
						code = 0x1e;
					}
					else if (*meta == 0x154) {
						code = 0x1a;
					}
					else if (*meta == 0x158) {
						code = 0x1f;
					}
					else if (*meta == 0x15e) {
						code = 0x21;
					}
					else if (*meta == 0x156) {
						code = 0x23;
					}
					else if (*meta == 0x176) {
						code = 0x25;
					}
				}
				count += 1;
			}
		}
	}
	if (count > 1) {
		code = 0x23;
	}
	if (*(int*) &d2_HoveredSceneObject == 0 || d2_CurrentElementId != -1) {
		d2_CursorStateId = 0;
		return;
	}
	obj = (char*) *(int*) &d2_HoveredSceneObject;
	if (strcmp(obj, "sp_ESCAPE") == 0 && count != 0) {
		d2_CursorStateId = 0x1c;
	}
	else if (strncmp((char*) *(int*) &d2_HoveredSceneObject, "sp_CONQUER", 10) == 0 && count != 0) {
		d2_CursorStateId = 0x1b;
	}
	else if (strncmp((char*) *(int*) &d2_HoveredSceneObject, "WARE", 4) == 0 && count != 0) {
		d2_CursorStateId = 0xe;
	}
	else if (((SCENE_OBJECT_VIEW*) *(int*) &d2_HoveredSceneObject)->scene_kind == 2 && count != 0) {
		if ((gm_GetEntityControlMask(
				 *cut_ActivePlayerEntity,
				 *(int*) (*(int*) &d2_HoveredSceneObject + HOVER_ENTITY_OFF)
			 ) &
			 0x800) == 0 ||
			io_RightShiftKeyDown != 0) {
			d2_CursorStateId = code;
		}
	}
	else {
		d2_CursorStateId = 0;
	}
	sceneObj = *(unsigned int*) &d2_HoveredSceneObject;
	*(int*) ADDR_772E90 = sceneObj;
}
