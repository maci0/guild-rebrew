#include "Develop/DieGildeAddOn/game/entity_record.h"

/* SIZE 0x90 */
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
typedef struct {
	char pad0[0x4c];
	int x;
	int y;
	int z;
	char pad58[0x84 - 0x58];
	int rx;
	int ry;
	int rz;
} View;

/* SIZE 0x21c */
typedef struct {
	char pad0[0x21c];
} Rec;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_SceneTooltipFormId;
extern int d3_CameraPanActive;
extern char cut_CameraUpdateEnabled[4];
extern char io_TabKeyDown;
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d3/d3_object.h"
extern float d3_CameraPitchFraction;

#include "Develop/DieGildeAddOn/game/spiel.h"
void io_SetMouseCursorPos(int a, int b);

extern short d2_GoldViewportWidth;
extern short d2_GoldScreenHeight;

/* ADDRESS: GOLDDETL 0x005156d0 */
/* ADDRESS: GOLD 0x00527680 */
int d3_UpdateCameraController(void)
{
	ENTITY_TABLE_ENTRY* p;

	if (((View*) d3_ActiveCamera) != 0 && tb_TimerPaused == 0) {
		if (d3_SelectionBoxActive == 0 && d2_SceneTooltipFormId == -1) {
			if (io_MiddleButtonHeld == 0) {
				d3_CameraPanActive = d3_PanCameraFromInput();
			}
			if (!(main_LoopFlags & 0x8000)) {
				d3_UpdateCameraFromMouse();
			}
			if (cut_CameraUpdateEnabled[0] != 0 && io_TabKeyDown == 0) {
				d3_AdjustCameraHeight();
			}
			if (d3_CameraPanActive != 0 && main_FrameLoopDepth == main_BaseFrameLoopDepth &&
				(*(int*) &d2_VisitedBuilding) == 0 && (*(int*) &d2_InteriorBuilding) == 0) {
				p = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry(
					(char*) (((Rec*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]))
				);
				if (p != 0) {
					p->f_8c.s32 = ((View*) d3_ActiveCamera)->x;
					p->f_90 = ((View*) d3_ActiveCamera)->y;
					p->f_94.s32 = ((View*) d3_ActiveCamera)->z;
					p->f_9c = ((View*) d3_ActiveCamera)->rx;
					p->f_a0 = ((View*) d3_ActiveCamera)->ry;
					p->f_a4 = ((View*) d3_ActiveCamera)->rz;
					p->f_88.s32 = (*(int*) &d3_CameraPitchFraction);
				}
			}
			(*(int*) d3_CameraTargetRotation) = ((View*) d3_ActiveCamera)->rx;
			(*(int*) &d3_CameraTargetRotY) = ((View*) d3_ActiveCamera)->ry;
			(*(int*) &d3_CameraTargetRotZ) = ((View*) d3_ActiveCamera)->rz;
			(*(int*) d3_SavedCameraPos) = ((View*) d3_ActiveCamera)->x;
			(*(int*) &d3_SavedCameraPosY) = ((View*) d3_ActiveCamera)->y;
			(*(int*) &d3_SavedCameraPosZ) = ((View*) d3_ActiveCamera)->z;
		}
		return d3_CameraPanActive;
	}
	d3_CameraPanActive = 0;
	if (CursorOsBypass == 0) {
#if defined(REBREW_GOLD)
		int r;
		int cx;
		int b;
		r = d2_GoldViewportWidth;
		b = d2_GoldScreenHeight;
		io_MouseLeftBound = 0;
		d2_MouseTopBoundary = 0;
		d2_MouseRightBoundary = r - 8;
		d2_MouseBottomBoundary = b;
		CursorOsBypass = 1;
		cx = io_CursorXGold;
		io_SetMouseCursorPos(cx, cx);
#else
		io_MouseLeftBound = 0;
		d2_MouseTopBoundary = 0;
		d2_MouseRightBoundary = d2_ViewportWidth - 8;
		d2_MouseBottomBoundary = d2_ScreenHeight;
		CursorOsBypass = 1;
		io_SetMouseCursorPos(io_ActiveCursorX, io_ActiveCursorX);
#endif
	}
	return 0;
}
