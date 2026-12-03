/* Fades the objects of a selected animation slot in or out after a mode switch
   and stores the new current slot. */

int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_UpdateKanoneDialog(char*, char*, char*);
void __cdecl d3_NormalizeVector(float*);
void __cdecl d3_SetNodePosition(char*, int*);
char __cdecl d3_SetObjectVisible(char*, char);

#if defined(REBREW_GOLD)
#define ADDR_6B7FAC 0x6333cc
#define ADDR_665F3C 0x5eec94
#define ADDR_774654 0x6f22a0
#define ADDR_665F40 0x5eec98
#define ADDR_662D40 0x5ebb74
#elif defined(REBREW_GOLDDE) /* German twin GOLDDE 0x56e3d0: addresses read from its body (D18) */
#define ADDR_6B7FAC 0x6612cc
#define ADDR_665F3C 0x618e14
#define ADDR_774654 0x71d770
#define ADDR_665F40 0x618e18
#define ADDR_662D40 0x615c40
#else
#define ADDR_6B7FAC 0x6b7fac
#define ADDR_665F3C 0x665f3c
#define ADDR_774654 0x774654
#define ADDR_665F40 0x665f40
#define ADDR_662D40 0x662d40
#endif
#if defined(REBREW_GOLD)
#define ADDR_662D44 0x5ebb78
#define ADDR_662D48 0x5ebb7c
#define ADDR_665F28 0x5eec80
#define ADDR_665F2C 0x5eec84
#define ADDR_665F30 0x5eec88
#else
#define ADDR_662D44 0x662d44
#define ADDR_662D48 0x662d48
#define ADDR_665F28 0x665f28
#define ADDR_665F2C 0x665f2c
#define ADDR_665F30 0x665f30
#endif
/* ADDRESS: GOLDTL 0x00588710 */
/* ADDRESS: GOLDDE 0x0056e3d0 */
void __cdecl d2_SwitchKanoneMode(int obj, int state, int res, int selectedIndex, int loopMask)
{
	unsigned int start = *(unsigned int*) ADDR_6B7FAC;
	float f;
	float vec[4];
	float pos[4];
	float t0, t1;
	float factor;
	int i;

	if (selectedIndex == *(int*) (state + 0xa0) || selectedIndex > *(int*) (state + 0xdc)) {
		return;
	}
	while (main_RunFrameLoop((void*) d2_SwitchKanoneMode, loopMask) != 0) {
		d2_UpdateKanoneDialog((char*) obj, (char*) state, (char*) res);
		if ((float) (*(unsigned int*) ADDR_6B7FAC - start) >
		    *(float*) ADDR_665F3C) {
			*(int*) ADDR_774654 = 1;
		} else {
			f = (float) (*(unsigned int*) ADDR_6B7FAC - start) /
			    *(float*) ADDR_665F3C;
			vec[0] = *(float*) (state + 0x24);
			vec[2] = *(float*) (state + 0x2c);
			vec[1] = 0.0f;
			d3_NormalizeVector(vec);
			factor = *(float*) ADDR_665F40;
			factor *= f;
			vec[0] *= factor; vec[1] *= factor; vec[2] *= factor;
			vec[0] = *(float*) state - vec[0];
			vec[1] = *(float*) (state + 4) - vec[1];
			vec[2] = *(float*) (state + 8) - vec[2];
			d3_SetNodePosition((char*) *(int*) (state + 0x98), (int*) vec);
			t0 = *(float*) ADDR_662D40; t1 = *(float*) ADDR_662D44; pos[2] = *(float*) ADDR_662D48;
			factor = *(float*) ADDR_665F40;
			factor *= f;
			pos[0] = factor * t0; t1 *= factor; pos[2] *= factor;
			pos[0] = *(float*) ADDR_665F28 + pos[0];
			pos[1] = *(float*) ADDR_665F2C + t1;
			pos[2] = *(float*) ADDR_665F30 + pos[2];
			d3_SetNodePosition((char*) *(int*) (state + 0x9c), (int*) pos);
		}
	}
	for (i = 0; i != 3; i++) {
		d3_SetObjectVisible((char*) *(int*) (state + 0x8c + i * 4), 0);
	}
	d3_SetObjectVisible((char*) *(int*) (state + 0x8c + selectedIndex * 4), 1);
	*(int*) (state + 0xa0) = selectedIndex;
	start = *(unsigned int*) ADDR_6B7FAC;
	while (main_RunFrameLoop((void*) d2_SwitchKanoneMode, loopMask) != 0) {
		d2_UpdateKanoneDialog((char*) obj, (char*) state, (char*) res);
		if ((float) (*(unsigned int*) ADDR_6B7FAC - start) >
		    *(float*) ADDR_665F3C) {
			*(int*) ADDR_774654 = 1;
		} else {
			vec[0] = *(float*) (state + 0x24);
			vec[2] = *(float*) (state + 0x2c);
			vec[1] = 0.0f;
			f = 1.0f -
			    (float) (*(unsigned int*) ADDR_6B7FAC - start) /
			        *(float*) ADDR_665F3C;
			d3_NormalizeVector(vec);
			factor = *(float*) ADDR_665F40;
			factor *= f;
			vec[0] *= factor; vec[1] *= factor; vec[2] *= factor;
			vec[0] = *(float*) state - vec[0];
			vec[1] = *(float*) (state + 4) - vec[1];
			vec[2] = *(float*) (state + 8) - vec[2];
			d3_SetNodePosition((char*) *(int*) (state + 0x98), (int*) vec);
			t0 = *(float*) ADDR_662D40; t1 = *(float*) ADDR_662D44; pos[2] = *(float*) ADDR_662D48;
			factor = *(float*) ADDR_665F40;
			factor *= f;
			pos[0] = factor * t0; t1 *= factor; pos[2] *= factor;
			pos[0] = *(float*) ADDR_665F28 + pos[0];
			pos[1] = *(float*) ADDR_665F2C + t1;
			pos[2] = *(float*) ADDR_665F30 + pos[2];
			d3_SetNodePosition((char*) *(int*) (state + 0x9c), (int*) pos);
		}
	}
	*(int*) (state + 0x6c) = *(int*) ADDR_6B7FAC;
}
