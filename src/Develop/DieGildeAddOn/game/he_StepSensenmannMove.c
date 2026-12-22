#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d3/d3_object.h"

#include <math.h>
extern int tp_ch_PathGrid;
#include "Develop/DieGildeAddOn/game/game_data.h"

int d3_SelectSceneContext(int, int);
void d3_TransformPoint(char*, char*, float*);
int gm_ResolveEntityById(char**, int, int, int);
char d3sm_3D2SuperMap(int, float*, int*, int*, float*);
void d3_SetNodePosition(char*, float*);

#ifdef REBREW_GOLD
#define SENSEN_MODEL_READY_OFF 0x10
#else
#define SENSEN_MODEL_READY_OFF 0x318
#endif

/* ADDRESS: GOLDTL 0x00558680 */
/* ADDRESS: GOLDDETL 0x0053e9e0 */
/* ADDRESS: GOLDDE 0x00550370 */
int he_StepSensenmannMove(HE_ACTION_RECORD* action)
{
	int saved;
	int level;
	int handle;
	int rec;
	int block;
	int ret;

	saved = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	block = action->f_c8.s32;
	if (block != 0) {
		rec = *(int*) (block + 0x1cc);
		if (rec != 0 && *(int*) (rec + SENSEN_MODEL_READY_OFF) != 0) {
			gm_ResolveEntityById(&handle, 0, 0, action->f_b4.s32);
			if (handle != 0) {
				rec = ((BUILDING_RECORD*) handle)->scene_object.s32;
				if (rec != 0) {
					level = *(int*) (rec + 0x1cc);
					if (level != 0 && *(int*) (level + SENSEN_MODEL_READY_OFF) != 0) {
						float pos1[4];
						float pos2[4];
						float dir[4];
						float scale;
						int speed;

						if (*(int*) (action->f_c8.s32 + 0x1d0) != 0) {
							action->f_ec = gm_GameTicks;
							d3_SelectSceneContext(saved, 1);
							return 1;
						}
						d3_TransformPoint((char*) rec, (char*) rec + 0x4c, pos1);
						block = action->f_c8.s32;
						d3_TransformPoint((char*) block, (char*) block + 0x4c, pos2);
						dir[0] = pos1[0] - pos2[0];
						dir[1] = pos1[1] - pos2[1];
						dir[1] = 0.0f;
						dir[2] = pos1[2] - pos2[2];
						{
							int row;
							int col;
							float len;

							len = sqrt((dir[0] * dir[0] + dir[2] * dir[2]));
							d3sm_3D2SuperMap(tp_ch_PathGrid, pos1, &col, &row, &scale);
							pos1[1] = scale + 80.0f;
							dir[0] = pos1[0] - pos2[0];
							dir[1] = pos1[1] - pos2[1];
							dir[2] = pos1[2] - pos2[2];
							if (len < 45.0f) {
								ret = 2;
								action->f_c4.s32 = 0;
								goto done;
							}
						}
						scale = (float) (unsigned int) gm_GameTicks - (float) (unsigned int) action->f_ec;

						{
							int row;
							int col;
							float len;

							ret = 1;
							level = tp_ch_PathGrid;
							speed = gm_GetGameSpeedSetting();
							action->f_ec = gm_GameTicks;
							scale = ((float) (unsigned int) speed * 0.25f + 0.5f) * scale;
							d3_NormalizeVector(dir);
							dir[0] = scale * dir[0];
							dir[1] = scale * dir[1];
							dir[2] = scale * dir[2];
							pos1[0] = dir[0] + pos2[0];
							pos1[1] = dir[1] + pos2[1];
							pos1[2] = dir[2] + pos2[2];
							d3sm_3D2SuperMap(level, pos1, &row, &col, &len);
							if (pos1[1] < len + 80.0f) {
								pos1[1] = scale * 0.978 + pos1[1];
								pos1[0] = scale * dir[0] * 0.1f + pos2[0];
								pos1[2] = scale * dir[2] * 0.1f + pos2[2];
							}
						}
						rec = action->f_c8.s32;
						action->f_e0 = *(int*) (rec + 0x84);
						action->f_e4 = *(int*) (rec + 0x88);
						action->f_e8 = *(int*) (rec + 0x8c);
						action->f_d0.f32 = pos1[0];
						*(float*) (((char*) action) + 0xd4) = pos1[1];
						*(float*) (((char*) action) + 0xd8) = pos1[2];
						d3_SetNodePosition((char*) rec, pos1);
					done:
						d3_SelectSceneContext(saved, 1);
						return ret;
					}
				}
			}
		}
	}
	d3_SelectSceneContext(saved, 1);
	return 0;
}
