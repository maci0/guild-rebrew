extern char* d2_Controls; /* 0x1015ea0, GUI pool, stride 0x2f4 */
extern char* gm_MarketEntity;   /* 0x773d78 */
extern int d2_CurrentWindowId; extern int d2_CurrentElementId;     /* 0x67d370 */
extern int d2_DialogButtonAction;    /* 0x100f1dc */
extern int g_14abc14;    /* 0x14abc14 */

int __cdecl d2_AddElementToWindow(int x, int y, int id, int win);
void __cdecl d2_SetLabelText(int element, char* text);
void __cdecl d2_SetControlText(int element, int a2);
void __cdecl d2_SetElementFont(int element, int a2);
char* __cdecl gm_StartFilteredEntitySearch(int a1, int a2, int a3);
char* __cdecl gm_EntityAccumulate(int entity);
void __cdecl io_FormatTextBuffer(char* buf, char* fmt, ...);
void __cdecl d2_EnterBuildingObjekt(char* text, int a2, int a3);
#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x4c];
	int value_05c;
	char pad50[0x1c0 - 0x50];
	int flags_1d0;
	char pad1c4[0x2e8 - 0x1c4];
	void *associated_object;
} D2_CONTROL_TL;
#define d2_Controls g_00f8f080
#endif
extern char str_empty[];
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x598930: addresses read from its body (D18) */
#define ADDR_777CC0 0x720260
#define ADDR_777CD0 0x720260
#else
#define ADDR_777CC0 0x777cc0
#define ADDR_777CD0 0x777cd0
#endif
/* ADDRESS: GOLDTL 0x005b6130 */
/* ADDRESS: GOLDDE 0x00598930 */
void __cdecl d2_UpdateWorkerOverlaySlots(int panelState, int ownerName)
{
    char label[512];
    int v1;
    char* v2;
    int v3;
    int v4;
    unsigned int v8;
    int* v6;
    int v7;

    v4 = 0;
    if (*(int*) ADDR_777CC0 > 0) {
        v7 = 0x5a;
        do {
            v3 = *(int*) (v4 * 4 + 0x777cc4);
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
            v3 = *(int*) (v4 * 4 + 0x777cdc);
            if (v3 != -1) {
                d2_SetLabelText(v3, label);
                if ((char*) ownerName != v2 &&
                    *(int*) (v4 * 4 + ADDR_777CD0) == -1) {
                    v3 = d2_AddElementToWindow(0, v7, 5, d2_CurrentWindowId);
                    *(int*) (v4 * 4 + ADDR_777CD0) = v3;
                    *(unsigned int*) (&((D2_CONTROL_TL*) (d2_Controls))[v3].value_05c) = 1;
                    *(char**) (&((D2_CONTROL_TL*) d2_Controls)[
                               *(int*) (v4 * 4 + ADDR_777CD0)].associated_object) = v2;
                    d2_SetElementFont(*(unsigned int*) (v4 * 4 + ADDR_777CD0),
                                 0x56);
                    *(unsigned int*) (&((D2_CONTROL_TL*) d2_Controls)[
                                      *(int*) (v4 * 4 + ADDR_777CD0)].flags_1d0) = 3;
                }
                v3 = *(int*) (v4 * 4 + ADDR_777CD0);
                if (v3 != -1) {
                    d2_SetControlText(v3, g_14abc14);
                }
            }
            v4 += 1;
            v7 += 0x78;
        } while (v4 < *(int*) ADDR_777CC0);
    }

    if (*(char*) (panelState + 0x270) == 2 && d2_DialogButtonAction == 5) {
        v6 = (int*) ADDR_777CD0;
        do {
            v4 = *v6;
            if (v4 != -1 && d2_CurrentElementId == v4) {
                d2_EnterBuildingObjekt(*(char**) (&((D2_CONTROL_TL*) d2_Controls)[
                                        v4].associated_object),
                             -1, (int) str_empty);
            }
            v6 += 1;
        } while ((int) v6 < 0x777cdc);
    }
}
