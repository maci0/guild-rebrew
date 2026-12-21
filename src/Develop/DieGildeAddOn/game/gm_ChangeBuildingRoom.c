/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d3/d3_camera.h"
/* clang-format on */
extern char str_RaumWechseln_s[];

short* gm_QueryEntities(int, int, int, int);
short* gm_NextEntityQueryMatch(void);
void d3_SetNodePosition(char*, char*);
void d3_SetObjectRotation(char*, char*);
void sb_PlayVoice(int, char*, int, int, int, int, int);

/* ADDRESS: GOLDDETL 0x0058c030 */
/* ADDRESS: GOLDDE 0x0059e0a0 */
void gm_ChangeBuildingRoom(int n, short v)
{
	short* r;
	int i;

	if (n != -1) {
		r = gm_QueryEntities(*(int*) (d2_VisitedBuilding + 0x5d), 1, 4, 2);
		if (r == 0) {
			return;
		}
		for (i = 1; i < n; i++) {
			r = gm_NextEntityQueryMatch();
			if (r == 0) {
				return;
			}
		}
		*(short*) (d2_VisitedBuilding + 0x29) = *r;
	}
	else {
		*(short*) (d2_VisitedBuilding + 0x29) = v;
	}
	d2_DialogCloseRequested = main_FrameLoopDepth - main_BaseFrameLoopDepth + 1;
	d3_SetNodePosition(d3_ActiveCamera, ((char*) d3_SavedCameraPos));
	d3_SetObjectRotation(d3_ActiveCamera, ((char*) d3_CameraTargetRotation));
	d3_CameraHorizontalIndex = 0;
	d3_CameraVerticalStep = 0;
	sb_PlayVoice(d3snd_DoorRoomSampleBank, str_RaumWechseln_s, 1, 0x3f, 0x7f, 0, 0);
}
