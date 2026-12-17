/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int cut_UpdateActiveBombs(void);
void sb_PlayVoice(int, char*, int, int, int, int, int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
/* clang-format on */
char d3sm_RaycastScreenPoint(int, int, int, int*, int*);
char d3_GridPointToWorld(int, int, int, char*);
void d3_SpawnBombObject(char*);
void io_ClearInputButtonFlags(int);

void gm_HandleCannonAimInput(void)
{
	int a;
	int b;
	char buf[16];
	int p;

	cut_UpdateActiveBombs();
	if (io_RightShiftKeyDown != 0) {
		d2_CursorStateId = 0x21;
		if (io_LeftButtonPressed != 0) {
			sb_PlayVoice(0, "schuss_s", 1, 0x3f, 0x7f, 0, 0);
			if ((*(int*) &sv_HoveredCharacter) != 0) {
				cut_PlayHitReaction((char*) (*(int*) &sv_HoveredCharacter));
			}
			d2_SelectedPerson = 0;
		}
		if (io_RightButtonReleased != 0) {
			p = *(int*) (((char*) d3_ActiveScene) + 0xb0);
			if (d3sm_RaycastScreenPoint(p, d2_MouseX, d2_MouseY, &b, &a) != 0 &&
				d3_GridPointToWorld(p, b, a, buf) != 0) {
				d3_SpawnBombObject(buf);
			}
			io_ClearInputButtonFlags(0x10);
		}
	}
}
