/* Fades the objects of a selected animation slot in or out after a mode switch
   and stores the new current slot. */

#include "Develop/Units/d2.v1/d2_cannon_state.h"
#include "Develop/Units/d3/d3_object.h"
extern float d3_UnitAxisVectors[3];
extern int d2_DialogCloseRequested;
extern float flt_90_0;
extern float flt_100_0_d2;
extern float g_665f28;
extern float flt_neg_50_0;
extern float g_665f30;
int main_RunFrameLoop(void*, int);
void d2_UpdateKanoneDialog(char*, char*, char*);
void d3_SetNodePosition(char*, int*);
char d3_SetObjectVisible(char*, char);

#if defined(REBREW_GOLD)
#define ADDR_6B7FAC 0x6333cc
#define ADDR_665F3C 0x5eec94
#define ADDR_774654 ((int) &d2_DialogCloseRequested)
#define ADDR_665F40 0x5eec98
#define ADDR_662D40 ((int) d3_UnitAxisVectors)
#elif defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x56e3d0: addresses read from its body (D18) */
#define ADDR_6B7FAC 0x6612cc
#define ADDR_665F3C 0x618e14
#define ADDR_774654 ((int) &d2_DialogCloseRequested)
#define ADDR_665F40 0x618e18
#define ADDR_662D40 ((int) d3_UnitAxisVectors)
#else
#define ADDR_6B7FAC 0x6b7fac
#define ADDR_665F3C 0x665f3c
#define ADDR_774654 ((int) &d2_DialogCloseRequested)
#define ADDR_665F40 0x665f40
#define ADDR_662D40 ((int) d3_UnitAxisVectors)
#endif
#if defined(REBREW_GOLD)
#define ADDR_662D44 0x5ebb78
#define ADDR_662D48 ((int) d3_UnitAxisVectors + 0x8)
#define ADDR_665F28 0x5eec80
#define ADDR_665F2C 0x5eec84
#define ADDR_665F30 0x5eec88
#else
#define ADDR_662D44 0x662d44
#define ADDR_662D48 ((int) d3_UnitAxisVectors + 0x8)
#define ADDR_665F28 0x665f28
#define ADDR_665F2C 0x665f2c
#define ADDR_665F30 0x665f30
#endif
/* ADDRESS: GOLDTL 0x00588710 */
/* ADDRESS: GOLDDETL 0x0056e3d0 */
/* ADDRESS: GOLDDE 0x0057fdd0 */
void d2_SwitchKanoneMode(int obj, D2_CANNON_STATE* state, int res, int selectedIndex, int loopMask)
{
	unsigned int start = *(unsigned int*) ADDR_6B7FAC;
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
		if ((float) (*(unsigned int*) ADDR_6B7FAC - start) > *(float*) ADDR_665F3C) {
			*(int*) ADDR_774654 = 1;
		}
		else {
			f = (float) (*(unsigned int*) ADDR_6B7FAC - start) / flt_90_0;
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
			pos[0] = g_665f28 + pos[0];
			pos[1] = flt_neg_50_0 + pos[1];
			pos[2] = g_665f30 + pos[2];
			d3_SetNodePosition((char*) state->f_9c, (int*) pos);
		}
	}
	for (i = 0; i != 3; i++) {
		d3_SetObjectVisible((char*) *(int*) (((int) state) + 0x8c + i * 4), 0);
	}
	d3_SetObjectVisible((char*) *(int*) (((int) state) + 0x8c + selectedIndex * 4), 1);
	state->f_a0 = selectedIndex;
	start = *(unsigned int*) ADDR_6B7FAC;
	while (main_RunFrameLoop((void*) d2_SwitchKanoneMode, loopMask) != 0) {
		d2_UpdateKanoneDialog((char*) obj, (char*) state, (char*) res);
		if ((float) (*(unsigned int*) ADDR_6B7FAC - start) > *(float*) ADDR_665F3C) {
			*(int*) ADDR_774654 = 1;
		}
		else {
			f = (float) (*(unsigned int*) ADDR_6B7FAC - start) / flt_90_0;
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
			pos[0] = g_665f28 + pos[0];
			pos[1] = flt_neg_50_0 + pos[1];
			pos[2] = g_665f30 + pos[2];
			d3_SetNodePosition((char*) state->f_9c, (int*) pos);
		}
	}
	state->f_6c.s32 = *(int*) ADDR_6B7FAC;
}
