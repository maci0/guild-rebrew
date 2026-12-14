#include "Develop/DieGildeAddOn/game/game_data.h"
int d2_AddWindowValueGauge();
int d2_AddElementToWindow();
#include "d2_gui.h"
extern char str_1N7[5];
extern char str_s_1N7[8];
extern char str_1N5[5];
int d2_SetElementEnabled();
float gm_CalcEntityFavor(unsigned int, unsigned int, unsigned int);
int io_FormatTextBuffer();
int d2_ShowCenteredText();
int gm_MatchesTargetFilter(unsigned short, unsigned short, unsigned char*, int);

/* ADDRESS: GOLDTL 0x005c9f10 */
/* ADDRESS: GOLDDE 0x005ab9a0 */
int d2_DrawOfficeCandidateGrid(int a0, int a1, int a2, int a3, int a4, unsigned short* a5)
{
	char v1;
	unsigned short* v3;
	int v4;
	int v5;
	int v6;
	int v10;
	int v11;
	int v12;
	int* v15;
	int v17;
	char caption[256];

	if (a1 == 1 || a1 == 2 || a1 == 3) {
		*(int*) (a4 + 0x80) = 0x65;
		*(int*) (a4 + 0x10) = 0xca;
		*(int*) (a4 + 0x48) = 0xca;
		*(int*) (a4 + 0xb8) = 0x12f;
		*(int*) (a4 + 0x14) = 0;
		*(int*) (a4 + 0x4c) = 0x80;
		*(int*) (a4 + 0x84) = 0x100;
	}
	else if (a1 == 4 || a1 == 5 || a1 == 6) {
		v5 = 0xca;
		*(int*) (a4 + 0x10) = v5;
		*(int*) (a4 + 0xf0) = v5;
		*(int*) (a4 + 0x48) = 0x65;
		v5 = 0x80;
		*(int*) (a4 + 0x4c) = v5;
		*(int*) (a4 + 0x84) = v5;
		*(int*) (a4 + 0x80) = 0x12f;
		v5 = 0;
		*(int*) (a4 + 0xb8) = v5;
		*(int*) (a4 + 0x128) = 0x194;
		*(int*) (a4 + 0x14) = v5;
		v5 = 0x100;
		*(int*) (a4 + 0xf4) = v5;
		*(int*) (a4 + 300) = v5;
	}
	else if (a1 == 8) {
		*(int*) (a4 + 0x10) = 0x12f;
		*(int*) (a4 + 0xb8) = 0x12f;
		*(int*) (a4 + 0x48) = 0x65;
		*(int*) (a4 + 0x14) = 0;
		*(int*) (a4 + 0x4c) = 0;
		*(int*) (a4 + 0x80) = 0xca;
		*(int*) (a4 + 0xf0) = 0x65;
		*(int*) (a4 + 0x84) = 0x80;
		*(int*) (a4 + 0xf4) = 0x100;
	}
	else {
		v4 = 0;
		goto label_5ca044;
	}
	*(int*) (a4 + 0xbc) = 0x100;
	v4 = 1;
label_5ca044:
	v17 = 0;
	if (a3 <= 0) {
		return 0;
	}
	v15 = (int*) (a4 + 0x18);
	do {
		if (!v4) {
			return 0;
		}
		v6 = v15[-2] + 0x65;
		v10 = v15[-1] + 0x23;
		v11 = v6 - (int) *(short*) ((int) d2_FileObjTable + 0x1ebd8) / 2;
		v5 = d2_AddElementToWindow(v11, v10, 0x5da, d2_CurrentWindowId);
		v15[-5] = v5;
		v15[-4] = -1;
		if (v15[-6]) {
			v1 = *(char*) (v15[-6] + 2);
			if (v1 == 6 || v1 == 7 || v1 == 5) {
				d2_AddElementToWindow(v11 - 0x20, v10, *(unsigned int*) (v15[-6] + 0x54), d2_CurrentWindowId);
			}
			v5 = d2_AddElementToWindow(
				((v6 - (int) *(short*) ((int) d2_FileObjTable + 0x50 + *(int*) (v15[-6] + 0x18c) * 0x54) / 2) - 3),
				v10 + 1,
				*(int*) (v15[-6] + 0x18c),
				d2_CurrentWindowId
			);
			*v15 = v5;
			d2_AddElementToWindow(v11 + 3, v10 + 3, v15[1], d2_CurrentWindowId);
			if (v15[2]) {
				d2_AddElementToWindow(
					v11 + 3,
					(int) *(short*) ((int) d2_FileObjTable + 0x1ebda) + -0x13 + v10,
					v15[2],
					d2_CurrentWindowId
				);
			}
			if (v15[3]) {
				d2_AddElementToWindow(
					(int) *(short*) ((int) d2_FileObjTable + 0x1ebd8) + -0x10 + v11,
					v10 + 3,
					v15[3],
					d2_CurrentWindowId
				);
			}
			d2_AddElementToWindow(
				(int) *(short*) ((int) d2_FileObjTable + 0x1ebd8) + -0x10 + v11,
				(int) *(short*) ((int) d2_FileObjTable + 0x1ebda) + -0x13 + v10,
				v15[4],
				d2_CurrentWindowId
			);
			if (a1 != 8) {
				v3 = (unsigned short*) v15[-6];
				v1 = *(char*) ((int) v3 + 9);
				v12 = -(unsigned int) v1 & 10;
				v12 += 0x114;
				v12 += (unsigned int) *(unsigned char*) ((int) v3 + 0xd);
				io_FormatTextBuffer(caption, (int) str_s_1N7, v12, *v3);
				d2_ShowCenteredText(caption, v6, v15[-1], 0xca, 0x56);
				io_FormatTextBuffer(caption, (int) str_1N5, *(unsigned short*) v15[-6]);
				d2_ShowCenteredText(caption, v6, v15[-1] + 0xf, 0xca, 0x56);
			}
			else {
				v12 = *(int*) &((unsigned short*) v15[-6])[0xe6];
				if (v12 & 0x1000) {
					v12 = 0x26;
				}
				else if (v12 & 0x2000) {
					v12 = 0x27;
				}
				else if (v12 & 0x800) {
					v12 = 0x25;
				}
				else if (v12 & 0x400) {
					v12 = 0x24;
				}
				else {
					v12 = (v12 & 0x200) ? -1 : 0;
					v12 &= 0x23;
				}
				io_FormatTextBuffer(caption, (int) str_1N7, *(unsigned short*) v15[-6]);
				d2_ShowCenteredText(caption, v6, v15[-1], 0xca, 0x56);
				v1 = *(char*) (v15[-6] + 9);
				v10 = -(unsigned int) v1 & 0x28;
				v10 += 0x253;
				v10 += v12;
				io_FormatTextBuffer(caption, "%s", v10);
				d2_ShowCenteredText(caption, v6, v15[-1] + 0xf, 0xca, 0x56);
			}
			v3 = a5;
			if ((unsigned short*) v15[-6] != a5 && *(char*) &((unsigned short*) v15[-6])[1] != 6) {
				v5 = d2_AddWindowValueGauge(
					v6 - 0x23,
					(int) *(short*) ((int) d2_FileObjTable + 0x1ebda) + 5 + v10,
					0x40,
					0,
					100,
					0x75,
					0x442,
					d2_CurrentWindowId
				);
				v15[-4] = v5;
				if (*(char*) &((unsigned short*) v15[-6])[1] == 7) {
					d2_SetElementValue(v5, 0, 100, 0);
				}
				else {
					v5 = gm_CalcEntityFavor(*v3, *(unsigned short*) v15[-6], 1);
					d2_SetElementValue(v15[-4], 0, 100, v5);
				}
				d2_SetElementEnabled(v15[-4], 1);
#if defined(REBREW_GOLD)
				((D2_CONTROL_GOLD*) d2_Controls)[v15[-4]].value_04c = 1;
#else
				((D2_CONTROL_TL*) ((int) d2_Controls))[v15[-4]].value_05c = 1;
#endif
			}
			if (v3 != 0 && *(char*) &v3[1] == 6 && *(int*) (v15[-6] + 0x210) == *(int*) &v3[2]) {
				d2_AddElementToWindow(
					(int) *(short*) ((int) d2_FileObjTable + 0x1ebd8) + v11,
					v10,
					0x6d3,
					d2_CurrentWindowId
				);
			}
			if (a2 == 0 || gm_MatchesTargetFilter(gm_LocalPlayerSlot, *(unsigned short*) v15[-6], a2, 0) != 0) {
#if defined(REBREW_GOLD)
				((D2_CONTROL_GOLD*) d2_Controls)[v15[-5]].value_04c = 1;
				((D2_CONTROL_GOLD*) d2_Controls)[v15[-5]].flags_1c0 = 3;
				*(int*) (&((D2_CONTROL_GOLD*) d2_Controls)[v15[-5]].unknown_2e8) = v15[-6];
#else
				((D2_CONTROL_TL*) ((int) d2_Controls))[v15[-5]].value_05c = 1;
				((D2_CONTROL_TL*) ((int) d2_Controls))[v15[-5]].flags_1d0 = 3;
				*(int*) (&((D2_CONTROL_TL*) ((int) d2_Controls))[v15[-5]].associated_object) = v15[-6];
#endif
			}
		}
		else {
			d2_AddElementToWindow(
				(v6 - (int) *(short*) ((int) d2_FileObjTable + 0x1a2ac) / 2) - 3,
				v10 + 1,
				0x4fb,
				d2_CurrentWindowId
			);
			io_FormatTextBuffer(caption, "%s", v15[-3] + 0x253);
			d2_ShowCenteredText(caption, v6, v15[-1], 0xca, 0x56);
#if defined(REBREW_GOLD)
			((D2_CONTROL_GOLD*) d2_Controls)[v15[-5]].value_04c = 1;
			*(int*) (&((D2_CONTROL_GOLD*) d2_Controls)[v15[-5]].unknown_2e8) = 0;
#else
			((D2_CONTROL_TL*) ((int) d2_Controls))[v15[-5]].value_05c = 1;
			*(int*) (&((D2_CONTROL_TL*) ((int) d2_Controls))[v15[-5]].associated_object) = 0;
#endif
			d2_SetElementEnabled(v15[-5], 0);
		}
		v17 += 1;
		v15 = &v15[0xe];
	} while (v17 < a3);
	return 0;
}
