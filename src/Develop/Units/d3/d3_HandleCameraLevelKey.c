/* SIZE 0x8 */
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
typedef struct {
	void* fn;
	int arg;
} Mode59a2;

extern char io_LastKeyScancode;
/* clang-format off */
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int main_FrameHandlerStack[];

void d2_DispatchTutorialInput(int, int, int, int);
/* clang-format off */
#include "Develop/Units/d3/client_scene_transform.h"
/* clang-format on */
void d3_AnimateObjectTransform(char*, float*, float*, int, int);

/* ADDRESS: GOLDDETL 0x0057f5c0 */
void d3_HandleCameraLevelKey(void)
{
	float v[3];
	float x;

	if (io_LastKeyScancode == '1' && d3_ActiveCamera != 0 &&
		((Mode59a2*) main_FrameHandlerStack)[main_FrameLoopDepth].fn == (void*) d2_RunWorldHudLoop) {
		d2_DispatchTutorialInput(0x16, 0, 0, 0);
		x = *(float*) (d3_ActiveCamera + 0x84);
		v[0] = x;
		v[1] = 0;
		x = *(float*) (d3_ActiveCamera + 0x8c);
		v[2] = x;
		if (CompareVector3WithinTolerance(v, (float*) (d3_ActiveCamera + 0x84), 0.1f) == 0) {
			d3_AnimateObjectTransform(d3_ActiveCamera, (float*) (d3_ActiveCamera + 0x4c), v, 0x1e, 0x28);
		}
	}
}
