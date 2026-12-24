#include "Develop/Units/d3/d3_object.h"

#include <string.h>

extern int io_LeftButtonClicked;
extern int sv_ClickedObjekt;
extern char io_RightShiftKeyDown;
extern int d3_ActiveScene;
#include "Develop/Units/vfs/txt_text_ids.h"
extern short io_ActiveCursorX;

typedef struct {
	int id;
	int f4;
	char pad8[4];
	unsigned char fc;
	char padr[3];
	int f10;
	int f14;
	char rest[0x14];
} TACTICAL_SLOT_PKT;
/* SIZE 0x2c */

char d3sm_RaycastScreenPoint(int, int, int, int*, int*);
int gm_EntitiesDifferByOwnerPtr(char*, int);
int gm_IssueEscapeOrder(char*, char*, char*);
int cut_AssignConquerTarget(char*, char*, char*);
int he_QueueTradeWareCommand(char*, char*, char*);
int cut_AssignTargetOrder(char*, char*, char*, int, int);
TACTICAL_SLOT_PKT* gm_FindOrCreateEntitySlot(char*, char*);
int cm_SendUpdateCutsceneEntitySlot(int, TACTICAL_SLOT_PKT*);
void d2_ShowStatusBanner(char*);

#if defined(REBREW_GOLD)
#define CLICKED_OBJ_ENTITY_OFF 0x200
#else
#define CLICKED_OBJ_ENTITY_OFF 0x204
#endif

/* ADDRESS: GOLDTL 0x004d15c0 */
/* ADDRESS: GOLDDETL 0x004be8b0 */
/* ADDRESS: GOLDDE 0x004d0570 */
char cut_DispatchTacticalOrder(char* context, char* targetEntity)
{
	TACTICAL_SLOT_PKT slot_update;
	TACTICAL_SLOT_PKT* entity_slot;
	int clicked_grid_x;
	int clicked_grid_y;
	int clicked_entity_or_map;
	char order_dispatched;

	order_dispatched = 0;
	if (io_LeftButtonClicked) {
		if (sv_ClickedObjekt) {
			if (((D3_OBJECT*) sv_ClickedObjekt)->scene_kind == 2) {
				clicked_entity_or_map = *(int*) ((char*) sv_ClickedObjekt + CLICKED_OBJ_ENTITY_OFF);
				if (gm_EntitiesDifferByOwnerPtr(targetEntity, clicked_entity_or_map) != 0 ||
					io_RightShiftKeyDown != 0) {
					if (cut_AssignTargetOrder(context, targetEntity, (char*) clicked_entity_or_map, 0, 0) != -1) {
						order_dispatched = 1;
						goto end;
					}
				}
			}
			else {
				if (strcmp((char*) sv_ClickedObjekt, "sp_ESCAPE") == 0) {
					gm_IssueEscapeOrder(context, targetEntity, (char*) sv_ClickedObjekt);
					order_dispatched = 1;
					goto end;
				}
				if (strncmp((char*) sv_ClickedObjekt, "sp_CONQUER", 10) == 0) {
					cut_AssignConquerTarget(context, targetEntity, (char*) sv_ClickedObjekt);
					order_dispatched = 1;
					goto end;
				}
				if (strncmp((char*) sv_ClickedObjekt, "WARE", 4) == 0) {
					he_QueueTradeWareCommand(context, targetEntity, (char*) sv_ClickedObjekt);
					order_dispatched = 1;
					goto end;
				}
			}
		}
		else {
			clicked_entity_or_map = *(int*) (d3_ActiveScene + 0xb0);
			if (d3sm_RaycastScreenPoint(
					clicked_entity_or_map,
					io_ActiveCursorX + 0x1a,
					io_ActiveCursorY + 0x1a,
					&clicked_grid_x,
					&clicked_grid_y
				) != 0) {
				entity_slot = gm_FindOrCreateEntitySlot(context, targetEntity);
				entity_slot->fc = 0;
				slot_update = *entity_slot;
				slot_update.id = *(int*) (targetEntity + 4);
				slot_update.f4 = 1;
				slot_update.f10 = clicked_grid_x;
				slot_update.f14 = clicked_grid_y;
				cm_SendUpdateCutsceneEntitySlot(*(int*) (context + 0x10), &slot_update);
				order_dispatched = 1;
				goto end;
			}
			d2_ShowStatusBanner(txt_TextEntries[4540]);
		}
	}
end:
	return order_dispatched;
}
