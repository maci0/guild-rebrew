#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x08];
	int value_008;
	char pad0c[0x0c];
	int width;
	char pad1c[0x1c];
	int value_038;
	int value_03c;
	char pad40[0x18];
	int value_058;
	char pad5c[0x10];
	int value_06c;
	char pad70[0x2f0 - 0x70];
	void* associated_object;
} D2_CONTROL_TL;
#endif
extern char* g_entity_type_table;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_empty[];
extern int d2_PlayerBarFormId;
extern char d2_PlayerBarEntityFilterMode;

int d2_CreateChildWindow(int x, int y, int cx, int cy, int a5, int win);
void d2_CloseWindow(int id);
int d2_AddElementToWindow(int x, int y, int id, int win);
void d2_SetLabelText(int id, char* text);
#ifndef REBREW_GOLD
#endif
void d2_SetElementEnabled(int id, int flag);
void d2_SetForm(int screen, int flag);
void d2_AddDisplayCounter(int key, int amt);
void d3snd_PlayObjectClickSound(char* entity);
int gm_MapEntityToCategorySlot(int key);
void gm_FormatEntityTitleAndName(int id, int a, int b, char* out);
#include "Develop/DieGildeAddOn/game/he_action.h"

#if defined(REBREW_GOLD)
#define WORKER_SLOTS_BASE 0x75f280
#define WORKER_ENTITY_BASE 0x770b80
#define WORKER_ENTITY_END 0x7d60e5
#define WORKER_ACTION_ADDRESS 0xf8a668
#define WORKER_SELECTION_ADDRESS 0x7662c0
#define WORKER_PERCENT_SCALE 0x5eba38
#else
typedef struct {
	int a;
	int pad4;
	int b;
	int c;
	int d;
	int e;
	int f;
	int g;
	char pad20[8];
} WorkerRow;
extern WorkerRow d2_PlayerBarWorkerSlots[32];
#define WORKER_SLOTS_BASE ((int) d2_PlayerBarWorkerSlots)
#define WORKER_ENTITY_BASE ((int) gm_EntitySlotTable)
#define WORKER_ENTITY_END (WORKER_ENTITY_BASE + 0x65565)
#define WORKER_ACTION_ADDRESS ((int) &d2_DialogButtonAction)
#define WORKER_SELECTION_ADDRESS ((int) &d2_SelectedPerson)
#if defined(REBREW_GOLDDE)
#define WORKER_PERCENT_SCALE 0x615b38
#else
#define WORKER_PERCENT_SCALE 0x662c38
#endif
#endif
#define ADDR_7E30D0 (WORKER_SLOTS_BASE + 0x10)
/* ADDRESS: GOLDTL 0x00529890 */
/* ADDRESS: GOLDDE 0x00512aa0 */
void d2_UpdateBuildingWorkerSlots(char* building)
{
	register unsigned char* v2;
	register char* v11;
	volatile char* v12;
	register int v15;
	register int* v13;
	unsigned char v1;
	int v3;
	unsigned int v4;
	int v5;
	int v6;
	unsigned int v7;
	register unsigned int* v14;
	int out[8];
	register int v17;
	unsigned int v16;
	char v8[256];
	char v9[128];

	if (d2_PlayerBarFormId != -1) {
		v12 = (g_entity_type_table + (unsigned int) (unsigned char) *building * 0x24d);
		d2_SetForm(d2_PlayerBarFormId, 1);
		ResetDisplayCounters();
		v13 = (int*) (WORKER_SLOTS_BASE + 0x10);
		do {
			if (v13[0] != 0xffff) {
				v3 = v13[0] * 0x21c;
				if (!*(int*) (v3 + (WORKER_ENTITY_BASE + 0x184)) || !*(char*) (v3 + (WORKER_ENTITY_BASE + 0x8))) {
					if (v13[-2] != -1) {
						d2_DestroyElement(v13[-2]);
						v13[-2] = -1;
					}
					if (v13[-1] != -1) {
						d2_DestroyElement(v13[-1]);
						v13[-1] = -1;
					}
					d2_DestroyElement(v13[-4]);
					v13[-4] = -1;
					d2_DestroyElement(v13[1]);
					v13[1] = -1;
					d2_DestroyElement(v13[-3]);
					v13[-3] = -1;
					if (v13[2] != -1) {
						d2_CloseWindow(v13[2]);
					}
					v13[2] = -1;
					v13[0] = 0xffff;
				}
			}
			v13 = &v13[10];
		} while ((int) v13 < (WORKER_SLOTS_BASE + 0x510));
		v3 = 0;
		v11 = (char*) (WORKER_ENTITY_BASE + 0x184);
		do {
			if (*(char**) (v11 - 0x18) == building && *(int*) v11 && v11[-0x17c]) {
				if (!(unsigned char) d2_PlayerBarEntityFilterMode) {
					v2 = (unsigned char*) v12;
					v1 = v11[-0x1f];
					if ((v1 != v2[0x22f] && v1 != v2[0x230]) || v11[-0x20]) {
						goto label_529c64;
					}
				}
				else if ((unsigned char) d2_PlayerBarEntityFilterMode == 1) {
					v6 = (unsigned char) v11[-0x1f];
					v6 = gm_MapEntityToCategorySlot(v6);
					if (v11[-0x20] || (v6 != 10 && v6 != 0xb && v6 != 0xc)) {
						goto label_529c64;
					}
				}
				v6 = 0;
				v13 = (int*) ADDR_7E30D0;
				do {
					if (*v13 == v3) {
						if (v6 < 0x20) {
							goto label_529c64;
						}
						break;
					}
					v13 = &v13[10];
					v6 += 1;
				} while ((int) v13 < (WORKER_SLOTS_BASE + 0x510));
				v6 = 0;
				v13 = (int*) ADDR_7E30D0;
				do {
					if (*v13 == 0xffff) {
						break;
					}
					v13 = &v13[10];
					v6 += 1;
				} while ((int) v13 < (WORKER_SLOTS_BASE + 0x510));
				if (v6 > 0x20) {
					break;
				}
				gm_FormatEntityTitleAndName(v3, 1, 1, v8);
				d2_SetForm(d2_PlayerBarFormId, 1);
				v5 = v6 * 0x4e;
				v6 *= 0x28;
				v4 = d2_AddElementToWindow(6, v5, 0x5dc, d2_CurrentWindowId);
				v16 = *(unsigned int*) (v11 + 8);
				*(unsigned int*) (v6 + (WORKER_SLOTS_BASE + 0x4)) = v4;
				v16 = d2_AddElementToWindow(8, v5 + 0x11, v16, d2_CurrentWindowId);
				*(unsigned int*) (v6 + WORKER_SLOTS_BASE) = v16;
				v15 = d2_ShowTxt(0, v5 + 4, str_empty, d2_CurrentWindowId);
				*(int*) (v6 + (WORKER_SLOTS_BASE + 0x14)) = v15;
				*(unsigned int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[v15].value_06c)) = 1;
				*(unsigned int*) (&((D2_CONTROL_TL*) d2_Controls)[*(volatile int*) (v6 + (WORKER_SLOTS_BASE + 0x14))]
									   .width) = 0x5f;
				*(unsigned int*) (&((D2_CONTROL_TL*) d2_Controls)[*(volatile int*) (v6 + WORKER_SLOTS_BASE)].value_058
				) = 1;
				*(char**) (&((D2_CONTROL_TL*) d2_Controls)[*(volatile int*) (v6 + WORKER_SLOTS_BASE)].associated_object
				) = v11 - 0x184;
				if (*(int*) (v6 + (WORKER_SLOTS_BASE + 0x18)) != -1) {
					d2_CloseWindow(*(int*) (v6 + (WORKER_SLOTS_BASE + 0x18)));
					*(unsigned int*) (v6 + (WORKER_SLOTS_BASE + 0x18)) = 0xffffffff;
				}
				*(int*) (v6 + ADDR_7E30D0) = v3;
				*(unsigned int*) (v6 + (WORKER_SLOTS_BASE + 0x1c)) = 0;
				v1 = *v12;
				if (v1 == 0x10 || v1 == 0x13 || v1 == 0x04) {
					d2_SetForm(d2_PlayerBarFormId, 1);
					v16 = d2_CreateChildWindow(6, v5 + 0x3f, 0x50, 0xf, 0, d2_CurrentWindowId);
					*(unsigned int*) (v6 + (WORKER_SLOTS_BASE + 0x18)) = v16;
					d2_AddElementToWindow(4, 1, 0x5df, d2_CurrentWindowId);
					d2_DrawSkillBar(
						0x10,
						4,
						(char*) (*(volatile int*) (v6 + ADDR_7E30D0) * 0x21c + WORKER_ENTITY_BASE),
						2,
						0x4f1
					);
					d2_AddElementToWindow(0x28, 1, 0x5e0, d2_CurrentWindowId);
					d2_DrawSkillBar(
						0x34,
						4,
						(char*) (*(volatile int*) (v6 + ADDR_7E30D0) * 0x21c + WORKER_ENTITY_BASE),
						3,
						0x4f1
					);
				}
				if (v11[4] != '\0') {
					d2_SetElementValue(*(volatile unsigned int*) (v6 + WORKER_SLOTS_BASE), 1);
				}
				else {
					d2_SetElementValue(*(volatile unsigned int*) (v6 + WORKER_SLOTS_BASE), 0);
				}
			}
		label_529c64:
			v11 += 0x21c;
			v3 += 1;
		} while ((int) v11 < WORKER_ENTITY_END + 0x1f);
		v13 = (int*) ADDR_7E30D0;
		v2 = (unsigned char*) building;
		v17 = -1;
		do {
			if (*(int*) WORKER_ACTION_ADDRESS != v17) {
				v3 = *v13;
				if (v3 == 0xffff) {
					goto label_529d30;
				}
				if (d2_CurrentElementId == v13[-4]) {
					if (((D2_CONTROL_TL*) d2_Controls)[v13[-4]].value_038) {
						*(char*) (v3 * 0x21c + (WORKER_ENTITY_BASE + 0x188)) = 1;
						d3snd_PlayObjectClickSound((char*) (v3 * 0x21c + WORKER_ENTITY_BASE));
					}
					else {
						*(char*) (v3 * 0x21c + (WORKER_ENTITY_BASE + 0x188)) = 0;
					}
				}
			}
			if (*v13 == 0xffff) {
				goto label_529d30;
			}
			v3 = *v13 * 0x21c;
			if (*(int*) (*(int*) (v3 + (WORKER_ENTITY_BASE + 0x184)) + 0x2c) != *(int*) (v2 + 1) ||
				(*(unsigned char*) (v3 + (WORKER_ENTITY_BASE + 0x1ca)) & 8) ||
				*(char*) (v3 + (WORKER_ENTITY_BASE + 0x180)) == 0x14) {
			label_529d30:
				d2_SetElementEnabled(v13[-4], 0);
			}
			else {
				d2_SetElementEnabled(v13[-4], 1);
			}
			v13 = &v13[10];
		} while ((int) v13 < (WORKER_SLOTS_BASE + 0x510));
		v17 = 0x28;
		v13 = (int*) WORKER_SLOTS_BASE;
		do {
			if (v13[4] != 0xffff) {
				if (*(char*) (v13[4] * 0x21c + (WORKER_ENTITY_BASE + 0x188))) {
					d2_AddDisplayCounter(*(unsigned int*) (&((D2_CONTROL_TL*) d2_Controls)[v13[0]].value_008), 1);
					d2_SetElementValue(v13[0], 1);
				}
				else {
					d2_SetElementValue(v13[0], 0);
				}
				v15 = -1;
				if (v13[2] != -1) {
					d2_DestroyElement(v13[2]);
					v13[2] = -1;
				}
				if (v13[3] != -1) {
					d2_DestroyElement(v13[3]);
					v13[3] = -1;
				}
				d2_SetForm(d2_PlayerBarFormId, 1);
				if (v13[5] != -1) {
					v16 =
						(gm_GetEntityHealthRatio((char*) (v13[4] * 0x21c + WORKER_ENTITY_BASE)) *
						 *(double*) WORKER_PERCENT_SCALE);
					sprintf(v9, "%s %i%%", (char*) (v13[4] * 0x21c + (WORKER_ENTITY_BASE + 0x30)), v16);
					d2_SetLabelText(v13[5], v9);
					*(unsigned int*) (&((D2_CONTROL_TL*) d2_Controls)[v13[5]].width) = 0x5f;
				}
				v5 = d2_GetEntityGearIcons((char*) (v13[4] * 0x21c + WORKER_ENTITY_BASE), out);
				if (v5) {
					if (1 < v5) {
						v15 = out[1];
					}
					v6 = out[0];
					if (v6 != -1) {
						v5 = v13[2];
						if (v5 == -1) {
							if (v6 >= 0xdf && v6 <= 0x3bb) {
								v13[2] = d2_AddWindowImage(0x38, v17 - 0x18, v6, d2_CurrentWindowId, -2);
							}
							else {
								v13[2] = d2_AddElementToWindow(0x38, v17 - 0x18, v6, d2_CurrentWindowId);
							}
						}
						else {
							if (v6 == *(&((D2_CONTROL_TL*) d2_Controls)[v5].value_008)) {
								goto label_529f4c;
							}
							d2_DestroyElement(v5);
							v13[2] = -1;
							if (v6 >= 0xdf && v6 <= 0x3bb) {
								v13[2] = d2_AddWindowImage(0x38, v17 - 0x18, v6, d2_CurrentWindowId, -2);
							}
							else {
								v13[2] = d2_AddElementToWindow(0x38, v17 - 0x18, v6, d2_CurrentWindowId);
							}
						}
					}
				label_529f4c:
					if (v15 != -1) {
						v6 = v13[3];
						if (v6 == -1) {
							if (v15 >= 0xdf && v15 <= 0x3bb) {
								v13[3] = d2_AddWindowImage(0x38, v17, v15, d2_CurrentWindowId, -2);
							}
							else {
								v13[3] = d2_AddElementToWindow(0x38, v17, v15, d2_CurrentWindowId);
							}
						}
						else {
							if (v15 == *(&((D2_CONTROL_TL*) d2_Controls)[v6].value_008)) {
								goto label_529fe5;
							}
							d2_DestroyElement(v6);
							v13[3] = -1;
							if (v15 != 0) {
								v13[3] = d2_AddWindowImage(0x38, v17, v15, d2_CurrentWindowId, -2);
							}
							else {
								v13[3] = d2_AddElementToWindow(0x38, v17, 0, d2_CurrentWindowId);
							}
						}
					}
				}
			}
		label_529fe5:
			v17 += 0x4e;
			v13 = &v13[10];
		} while (v17 < 0x9e8);
		v14 = (unsigned int*) ADDR_7E30D0;
		do {
			if (*v14 != 0xffff) {
				v7 = (*(char*) (*v14 * 0x21c + (WORKER_ENTITY_BASE + 0x188)) != '\0');
				v14[4] = v7;
				*(unsigned int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[v14[-4]].value_038)) = v7;
				*(unsigned int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[v14[-4]].value_03c)) = v7;
			}
			v14 = &v14[10];
		} while ((int) v14 < (WORKER_SLOTS_BASE + 0x510));
		if (*(int*) WORKER_ACTION_ADDRESS == 0x51d) {
			v14 = (unsigned int*) ADDR_7E30D0;
			do {
				if (v14[4]) {
					((void (*)(char* obj, int a, int id, int b)) he_AssignActionSlot)(building, 0, *v14, 0);
				}
				v14 = &v14[10];
			} while ((int) v14 < (WORKER_SLOTS_BASE + 0x510));
			sv_ClearObjectSelection();
		}
		if (*(int*) WORKER_SELECTION_ADDRESS && !*(char*) (*(int*) WORKER_SELECTION_ADDRESS + 0x188)) {
			*(int*) WORKER_SELECTION_ADDRESS = 0;
		}
	}
	return;
}
