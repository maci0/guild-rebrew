extern char d2_FormPageWindows[];
extern char g_778d40[];
extern int d2_CurrentWindowId;
extern char* d2_FileObjTable;
#include "Develop/client_types.h"
extern Slot_778da0 g_778da0[16];
extern char* d2_Controls; /* 0x1015ea0, GUI pool, stride 0x2f4 */
#include "Develop/Units/d2.v1/d2_gui.h"
int __cdecl d2_SetForm(int k, int i);
int __cdecl d2_AddElementToWindow(int x, int y, int id, int win);
void __cdecl d2_SetElementImage(int element, int bild);
int __cdecl d2_PositionControl(int x, int y, int a3);
void __cdecl d2_UpdateProduktionSlotTile(int a0, int a1, int* rect, int w, int n,
                          unsigned int a5);
void __cdecl ResetDisplayCounters(void);
int __cdecl d2_GetControlValue(int element);
void __cdecl d2_SetDisplayCounter(int a1, int a2);

/* ADDRESS: GOLDTL 0x00596b10 */
/* ADDRESS: GOLDDE 0x0057c5d0 */
void __cdecl d2_LayoutProduktionSlotGrid(int a0, int a1, int a2, unsigned int a3)
{
    int* r;
    int width;
    int* p;
    int n;
    int i;
    int col;
    int value;

    r = (int*) (*(int*) ((a1 + a0 * 0xaf) * 4 + (int) &d2_FormPageWindows) * 0x3cc + ((int) &d2_Controls + 0xa0));
    width = r[3];
    d2_SetForm(a0, a1);

    p = (int*) ((int) &g_778d40 + 0x10);
    do {
        if (*p == -1) {
            *p = d2_AddElementToWindow(0, 0, 0x743, *(int*) &d2_CurrentWindowId);
        }
        p += 5;
    } while ((int) p < ((int) &g_778d40 + 0x60));

    i = 0;
    p = (int*) ((int) &g_778d40 + 0x10);
    n = *(int*) &d2_FileObjTable;
    /* col carries the 0x778d4c lane address; it is the loop's induction base */
    col = (int) (p - 1);
    do {
        if (p[-2] != p[-1]) {
            d2_SetElementImage(p[0], p[-1] + 0x741);
            n = *(int*) &d2_FileObjTable;
        }
        value = p[-1];
        p[-2] = value;
        if (value >= 2) {
            p[-4] = (width - *(short*) (n + 0x261a4 + value * 0x54)) >> 1;
            p[-3] = (*(short*) (n + 0x2624e) + 0x1c) * i;
        }
        p += 5;
        i += 1;
        col += 0x14;
    } while (col < ((int) &g_778d40 + 0x5c));

    d2_SetForm(a0, a1);

    p = (int*) ((int) &g_778d40 + 0x10);
    do {
        if (p[-2] >= 2) {
            *(unsigned int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[p[0]].value_048)) = 0;
            d2_PositionControl(r[1] + p[-4], r[2] + p[-3], *p);
        } else {
            *(unsigned int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[p[0]].value_048)) = 1;
        }
        p += 5;
    } while ((int) p < ((int) &g_778d40 + 0x60));

    col = 0;
    i = 0;
    p = (int*) &g_778da0;
    /* n carries the 0x778dac lane address, the second loop's induction base */
    n = (int) (p + 3);
    do {
        col += 1;
        if (col > *(int*) (i * 0x14 + ((int) &g_778d40 + 0x8))) {
            col = 1;
            do {
                i += 1;
            } while (*(int*) (i * 0x14 + ((int) &g_778d40 + 0x8)) < 1);
        }
        p[2] = *(int*) (i * 0x14 + (int) &g_778d40) - 0x44 + col * 0x44;
        p[3] = *(int*) (i * 0x14 + ((int) &g_778d40 + 0x4));
        d2_UpdateProduktionSlotTile(a0, a1, p, a2, 3, a3);
        p += 0xe;
        n += 0x38;
    } while (n < ((int) &g_778d40 + 0x3ec));

    if (!a2) {
        return;
    }
    ResetDisplayCounters();

    p = (int*) ((int) &g_778d40 + 0x70);
    do {
        if (*p != -1) {
            value = d2_GetControlValue(*p);
            d2_SetDisplayCounter(p[-4] + 0xdf, value);
        }
        p += 0xe;
    } while ((int) p < ((int) &g_778d40 + 0x3f0));

    p = (int*) ((int) &g_778d40 + 0x9b0);
    do {
        if (*p != -1) {
            value = d2_GetControlValue(*p);
            d2_SetDisplayCounter(p[-4] + 0xdf, value);
        }
        p += 0xe;
    } while ((int) p < ((int) &g_778d40 + 0xb70));
}
