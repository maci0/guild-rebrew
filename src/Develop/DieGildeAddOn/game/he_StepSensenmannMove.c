#include <math.h>

#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
extern int tp_ch_PathGrid;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern volatile int gm_GameTicks;
extern float g_662920;
extern float g_665ea0;
extern double g_665ea8;

int __cdecl d3_SelectSceneContext(int, int);
void __cdecl d3_TransformPoint(char*, char*, float*);
int __cdecl gm_ResolveEntityById(char**, int, int, int);
char __cdecl d3sm_3D2SuperMap(int, float*, int*, int*, float*);
void __cdecl d3_NormalizeVector(float*);
void __cdecl d3_SetNodePosition(char*, float*);
int __cdecl gm_GetGameSpeedSetting(void);

#ifdef REBREW_GOLD
#define SENSEN_MODEL_READY_OFF 0x10
#else
#define SENSEN_MODEL_READY_OFF 0x318
#endif

/* ADDRESS: GOLDTL 0x00558680 */
/* ADDRESS: GOLDDE 0x0053e9e0 */
int __cdecl he_StepSensenmannMove(HE_ACTION_RECORD* action)
{
	float pos1[4];
	float pos2[4];
	float dir[4];
	char flag[4];
	int keys[4];
	float len;
	float scale;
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
				rec = ((BUILDING_RECORD*) handle)->f_61.s32;
				if (rec != 0) {
					level = *(int*) (rec + 0x1cc);
					if (level != 0 && *(int*) (level + SENSEN_MODEL_READY_OFF) != 0) {
						if (*(int*) (action->f_c8.s32 + 0x1d0) != 0) {
							action->f_ec = gm_GameTicks;
							d3_SelectSceneContext(saved, 1);
							return 1;
						}
						d3_TransformPoint((char*) rec, (char*) rec + 0x4c, pos1);
						block = action->f_c8.s32;
						d3_TransformPoint((char*) block, (char*) block + 0x4c, pos2);
						dir[0] = pos1[0] - pos2[0];
						dir[1] = 0.0f;
						dir[2] = pos1[2] - pos2[2];
						len = sqrt((dir[0] * dir[0] + dir[2] * dir[2]));
						d3sm_3D2SuperMap(tp_ch_PathGrid, pos1, keys, (int*) flag, &scale);
						pos1[1] = scale + 80.0f;
						dir[0] = pos1[0] - pos2[0];
						dir[1] = pos1[1] - pos2[1];
						dir[2] = pos1[2] - pos2[2];
						if (len < 45.0f) {
							ret = 2;
							action->f_c4.s32 = 0;
							goto done;
						}
						keys[0] = action->f_ec;
						keys[1] = 0;
						scale = (float) (unsigned int) gm_GameTicks - (float) keys[0];
						level = tp_ch_PathGrid;
						ret = 1;
						keys[2] = gm_GetGameSpeedSetting();
						action->f_ec = gm_GameTicks;
						scale = ((float) (unsigned int) keys[2] * 0.25f + 0.5f) * scale;
						d3_NormalizeVector(dir);
						dir[0] = scale * dir[0];
						dir[1] = scale * dir[1];
						dir[2] = scale * dir[2];
						pos1[0] = dir[0] + pos2[0];
						pos1[1] = dir[1] + pos2[1];
						pos1[2] = dir[2] + pos2[2];
						d3sm_3D2SuperMap(level, pos1, (int*) flag, keys, &len);
						if (pos1[1] < len + 80.0f) {
							pos1[1] = scale * 0.978 + pos1[1];
							pos1[0] = scale * dir[0] * 0.1f + pos2[0];
							pos1[2] = scale * dir[2] * 0.1f + pos2[2];
						}
						rec = action->f_c8.s32;
						action->f_e0 = *(int*) (rec + 0x84);
						action->f_e4 = *(int*) (rec + 0x88);
						action->f_e8 = *(int*) (rec + 0x8c);
						action->f_d0.f32 = pos1[0];
						*(float*) (((char *) action) + 0xd4) = pos1[1];
						*(float*) (((char *) action) + 0xd8) = pos1[2];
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
