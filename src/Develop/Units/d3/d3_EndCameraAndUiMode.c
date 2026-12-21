/* SIZE 0x90 */
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
typedef struct {
	char pad0[0x4c];
	float pos[3];
	char pad58[0x84 - 0x58];
	float rot[3];
} View;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */
extern int d2_CameraUiFrameLoopDepth;
extern char* d2_ActiveCameraSceneObject;
extern int d2_SelectedItem;

/* clang-format off */
#include "Develop/Units/d3/client_scene_transform.h"
/* clang-format on */
void d3_FreeObjectAnimation(View* v);
void d3_SetNodePosition(View* v, float* p);
void d3_SetObjectRotation(View* v, float* r);

/* ADDRESS: GOLDDETL 0x0051b7e0 */
/* ADDRESS: GOLDDE 0x0052d7a0 */
void d3_EndCameraAndUiMode(void)
{
	int done;
	char* e;

	done = 0;
	if (d3_ActiveCameraAnimation != 0) {
		if (CompareVector3WithinTolerance(d3_CameraTargetPos, d3_SavedCameraPos, 0.1f)) {
			d3_FreeObjectAnimation(((View*) d3_ActiveCamera));
			d3_ActiveCameraAnimation = 0;
			d3_CameraAnimating = 0;
			done = 1;
			d3_SetNodePosition(((View*) d3_ActiveCamera), d3_SavedCameraPos);
			d3_SetObjectRotation(((View*) d3_ActiveCamera), d3_CameraTargetRotation);
		}
		else {
			d3_FreeObjectAnimation(((View*) d3_ActiveCamera));
			d3_ActiveCameraAnimation = 0;
			d3_CameraAnimating = 0;
		}
	}
	if (main_FrameLoopDepth > main_BaseFrameLoopDepth && done == 0) {
		if (d2_CameraUiFrameLoopDepth >= main_FrameLoopDepth - d2_DialogCloseRequested) {
			d3_AnimateCameraToStoredTransform();
			d2_CameraUiFrameLoopDepth = main_FrameLoopDepth - d2_DialogCloseRequested;
			if (d2_ActiveCameraSceneObject != 0) {
				e = *(char**) (d2_ActiveCameraSceneObject + 0x1d4);
				if (e != 0 && *(void**) (e + 0x18c) != 0) {
					(*(void (**)(char*, int, char*, int))(e + 0x18c))(d2_ActiveCameraSceneObject, 3, e + 0x190, 0);
				}
				d2_ActiveCameraSceneObject = 0;
			}
			if (d2_SelectedItem != 0) {
				sv_ResetSelectionState();
			}
		}
	}
	else if (
		(!CompareVector3WithinTolerance(((View*) d3_ActiveCamera)->rot, d3_CameraTargetRotation, 0.1f) ||
		 !CompareVector3WithinTolerance(((View*) d3_ActiveCamera)->pos, d3_SavedCameraPos, 0.1f)) &&
		done == 0
	) {
		d3_AnimateCameraToStoredTransform();
		if (d2_ActiveCameraSceneObject != 0) {
			e = *(char**) (d2_ActiveCameraSceneObject + 0x1d4);
			if (e != 0 && *(void**) (e + 0x18c) != 0) {
				(*(void (**)(char*, int, char*, int))(e + 0x18c))(d2_ActiveCameraSceneObject, 3, e + 0x190, 0);
			}
			d2_ActiveCameraSceneObject = 0;
		}
	}
	if (d2_SelectedItem != 0) {
		sv_ResetSelectionState();
	}
}
