/* Fades the objects of a selected animation slot in or out after a mode switch
   and stores the new current slot. */

#include "Develop/Units/d2.v1/d2_cannon_state.h"
#include "Develop/Units/d3/d3_object.h"
extern float d3_UnitAxisVectors[3];
extern int d2_DialogCloseRequested;
const float flt_90_0 = 90.0f;
const float flt_100_0_d2 = 100.0f;
/* Rest position of the cannon barrel. */
const float d2_CannonBarrelBasePos[3] = {-70.0f, -50.0f, 120.0f};
extern volatile int gm_GameTicks;
int main_RunFrameLoop(void*, int);
void d2_UpdateKanoneDialog(char*, char*, char*);
void d3_SetNodePosition(char*, int*);
char d3_SetObjectVisible(char*, char);

/* ADDRESS: GOLDTL 0x00588710 */
/* ADDRESS: GOLDDETL 0x0056e3d0 */
/* ADDRESS: GOLDDE 0x0057fdd0 */
void d2_SwitchKanoneMode(int obj, D2_CANNON_STATE* state, int res, int selectedIndex, int loopMask)
{
	unsigned int start = gm_GameTicks;
	float f;
	float vec[4];
	float pos[4];
	float factor;
	int i;

	if (selectedIndex == state->f_a0 || selectedIndex > state->f_dc) {
		return;
	}
	while (main_RunFrameLoop((void*) d2_SwitchKanoneMode, loopMask) != 0) {
		d2_UpdateKanoneDialog((char*) obj, (char*) state, (char*) res);
		if ((float) ((unsigned int) gm_GameTicks - start) > flt_90_0) {
			d2_DialogCloseRequested = 1;
		}
		else {
			f = (float) ((unsigned int) gm_GameTicks - start) / flt_90_0;
			vec[0] = state->f_24;
			vec[2] = state->f_2c;
			vec[1] = 0.0f;
			d3_NormalizeVector(vec);
			factor = flt_100_0_d2;
			factor *= f;
			vec[0] *= factor;
			vec[1] *= factor;
			vec[2] *= factor;
			vec[0] = state->f_0 - vec[0];
			vec[1] = state->f_4 - vec[1];
			vec[2] = state->f_8 - vec[2];
			d3_SetNodePosition((char*) state->f_98, (int*) vec);
			pos[0] = d3_UnitAxisVectors[0];
			pos[1] = d3_UnitAxisVectors[1];
			pos[2] = d3_UnitAxisVectors[2];
			pos[0] *= (float) (flt_100_0_d2 * f);
			pos[1] *= (float) (flt_100_0_d2 * f);
			pos[2] *= (float) (flt_100_0_d2 * f);
			pos[0] = d2_CannonBarrelBasePos[0] + pos[0];
			pos[1] = d2_CannonBarrelBasePos[1] + pos[1];
			pos[2] = d2_CannonBarrelBasePos[2] + pos[2];
			d3_SetNodePosition((char*) state->f_9c, (int*) pos);
		}
	}
	for (i = 0; i != 3; i++) {
		d3_SetObjectVisible((char*) *(int*) (((int) state) + 0x8c + i * 4), 0);
	}
	d3_SetObjectVisible((char*) *(int*) (((int) state) + 0x8c + selectedIndex * 4), 1);
	state->f_a0 = selectedIndex;
	start = gm_GameTicks;
	while (main_RunFrameLoop((void*) d2_SwitchKanoneMode, loopMask) != 0) {
		d2_UpdateKanoneDialog((char*) obj, (char*) state, (char*) res);
		if ((float) ((unsigned int) gm_GameTicks - start) > flt_90_0) {
			d2_DialogCloseRequested = 1;
		}
		else {
			f = (float) ((unsigned int) gm_GameTicks - start) / flt_90_0;
			vec[0] = state->f_24;
			vec[2] = state->f_2c;
			vec[1] = 0.0f;
			f = 1.0f - f;
			d3_NormalizeVector(vec);
			factor = flt_100_0_d2;
			factor *= f;
			vec[0] *= factor;
			vec[1] *= factor;
			vec[2] *= factor;
			vec[0] = state->f_0 - vec[0];
			vec[1] = state->f_4 - vec[1];
			vec[2] = state->f_8 - vec[2];
			d3_SetNodePosition((char*) state->f_98, (int*) vec);
			pos[0] = d3_UnitAxisVectors[0];
			pos[1] = d3_UnitAxisVectors[1];
			pos[2] = d3_UnitAxisVectors[2];
			pos[0] *= (float) (flt_100_0_d2 * f);
			pos[1] *= (float) (flt_100_0_d2 * f);
			pos[2] *= (float) (flt_100_0_d2 * f);
			pos[0] = d2_CannonBarrelBasePos[0] + pos[0];
			pos[1] = d2_CannonBarrelBasePos[1] + pos[1];
			pos[2] = d2_CannonBarrelBasePos[2] + pos[2];
			d3_SetNodePosition((char*) state->f_9c, (int*) pos);
		}
	}
	state->f_6c.s32 = gm_GameTicks;
}
