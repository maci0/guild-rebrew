#include "Develop/DieGildeAddOn/game/game_data.h"
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern char* gm_MarketEntity;
extern int g_14abc14;

typedef struct {
	int count;
	int workers[3];
	int overlays[3];
	int labels[3];
} WorkerOverlayState777;
extern WorkerOverlayState777 g_777cc0;

int d2_AddElementToWindow(int x, int y, int id, int win);
void d2_SetLabelText(int element, char* text);
void d2_SetControlText(int element, int a2);
void d2_SetElementFont(int element, int a2);
char* gm_StartFilteredEntitySearch(int a1, int a2, int a3);
char* gm_EntityAccumulate(int entity);
void io_FormatTextBuffer(char* buf, char* fmt, ...);
void d2_EnterBuildingObjekt(char* text, int a2, int a3);
#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x5c];
	int value_05c;
	char pad60[0x1d0 - 0x60];
	int flags_1d0;
	char pad1d4[0x2f0 - 0x1d4];
	void *associated_object;
} D2_CONTROL_TL;
#endif
extern char str_empty[];
/* ADDRESS: GOLDTL 0x005b6130 */
/* ADDRESS: GOLDDE 0x00598930 */
void d2_UpdateWorkerOverlaySlots(int panelState, int ownerName)
{
	char label[512];
	int v1;
	char* v2;
	int v3;
	unsigned int v4;
	unsigned int v8;
	int* v6;

	v4 = 0;
	if ((int) v4 < g_777cc0.count) {
		unsigned int v7;
		v7 = 0x5a;
		do {
			v3 = g_777cc0.workers[v4];
			v1 = *(int*) (v3 + 0x24);
			if (v1) {
				v2 = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (v1 + 0xb4));
				if (v2) {
					v8 = 0x1a3e;
					io_FormatTextBuffer(label, (char*) v8, v2);
				}
			} else {
				v2 = gm_EntityAccumulate(v3);
				if (*v2 == 'D') {
					v2 = gm_MarketEntity;
				}
				v8 = 0x1a3f;
				io_FormatTextBuffer(label, (char*) v8, v2);
			}
			v3 = g_777cc0.labels[v4];
			if (v3 != -1) {
				d2_SetLabelText(v3, label);
				if ((char*) ownerName != v2 && g_777cc0.overlays[v4] == -1) {
					v3 = d2_AddElementToWindow(0, v7, 5, d2_CurrentWindowId);
					g_777cc0.overlays[v4] = v3;
					((D2_CONTROL_TL*) d2_Controls)[v3].value_05c = 1;
					((D2_CONTROL_TL*) d2_Controls)[g_777cc0.overlays[v4]].associated_object = v2;
					d2_SetElementFont(g_777cc0.overlays[v4], 0x56);
					((D2_CONTROL_TL*) d2_Controls)[g_777cc0.overlays[v4]].flags_1d0 = 3;
				}
				v3 = g_777cc0.overlays[v4];
				if (v3 != -1) {
					d2_SetControlText(v3, g_14abc14);
				}
			}
			v4 += 1;
			v7 += 0x78;
		} while ((int) v4 < g_777cc0.count);
	}

	if (*(char*) (panelState + 0x270) == 2 && d2_DialogButtonAction == 5) {
		v6 = g_777cc0.overlays;
		do {
			v4 = *v6;
			if (v4 != -1 && d2_CurrentElementId == v4) {
				d2_EnterBuildingObjekt(((D2_CONTROL_TL*) d2_Controls)[v4].associated_object, -1, (int) str_empty);
			}
			v6 += 1;
		} while ((int) v6 < (int) g_777cc0.labels);
	}
}
