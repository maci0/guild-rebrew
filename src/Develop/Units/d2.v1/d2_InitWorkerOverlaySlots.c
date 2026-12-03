extern char* d2_Controls; /* 0x1015ea0, GUI pool, stride 0x2f4 */
extern char* gm_MarketEntity;  /* 0x773d78 */
extern int g_14abc14;
extern int d2_CurrentWindowId;    /* 0x772514 */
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
int __cdecl gm_FindHeadIconIndex(char* name);
int __cdecl d2_SetForm(int k, int i);
int __cdecl d2_AddElementToWindow(int x, int y, int id, int win);
void __cdecl d2_SetElementFont(int i, int v);
void __cdecl d2_SetControlText(int element, int a2);
char* __cdecl gm_StartFilteredEntitySearch(int a1, int a2, int a3);
char* __cdecl gm_EntityAccumulate(int entity);
int __cdecl gm_CollectEntityCarts(char* a, void** out);
int __cdecl io_AppendText(char*, ...);
void __cdecl io_FormatTextBuffer(char* buf, int fmt, ...);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x5986b0: addresses read from its body (D18) */
#define ADDR_777CDC 0x72027c
#define ADDR_777CC0 0x720260
#define ADDR_777CE8 0x720288
#define ADDR_6811B0 0x62b800
#define ADDR_777CC4 0x720264
#else
#define ADDR_777CDC 0x777cdc
#define ADDR_777CC0 0x777cc0
#define ADDR_777CE8 0x777ce8
#define ADDR_6811B0 0x6811b0
#define ADDR_777CC4 0x777cc4
#endif
/* ADDRESS: GOLDTL 0x005b5eb0 */
/* ADDRESS: GOLDDE 0x005986b0 */
void __cdecl d2_InitWorkerOverlaySlots(char* windowContext, char* entityName)
{
    int workerIcons[4];
    char buf[512];
    int* p;
    int i;
    int y;
    int x;
    int v;
    char* name;

    *(int*) ADDR_777CC0 = 0;
    p = (int*) ADDR_777CDC;
    do {
        p[-3] = -1;
        p[0] = -1;
        p++;
    } while ((int) p < ADDR_777CE8);
    d2_SetForm(*(int*) (windowContext + 0x234), 1);
    io_AppendText((char*) (ADDR_6811B0));
    io_AppendText((char*) (0x1a1f));
    d2_SetForm(*(int*) (windowContext + 0x234), 3);
    v = gm_CollectEntityCarts(entityName, (void**) ADDR_777CC4);
    *(int*) ADDR_777CC0 = v;
    if (v > 3) {
        v = 3;
        *(int*) ADDR_777CC0 = 3;
    }
    if (v <= 0) {
        return;
    }
    x = 0x5a;
    y = 10;
    i = 0;
    do {
        workerIcons[0] = gm_FindHeadIconIndex("arbeiter_MANN");
        workerIcons[1] = gm_FindHeadIconIndex("handwerker_MANN");
        workerIcons[2] = gm_FindHeadIconIndex("handwerker2_MANN");
        workerIcons[3] = gm_FindHeadIconIndex("handwerker3_MANN");
        d2_AddElementToWindow(0xe, y - 2, 0x5db, d2_CurrentWindowId);
        d2_AddElementToWindow(0x10, y,
                     workerIcons[*(int*) (*(int*) (i * 4 + ADDR_777CC4) + 2) & 3] + 0x639,
                     d2_CurrentWindowId);
        d2_AddElementToWindow(0x50, x - 0x5a,
                     *(unsigned short*) (*(int*) (i * 4 + ADDR_777CC4)) + 0x4b1,
                     d2_CurrentWindowId);
        v = *(int*) (i * 4 + ADDR_777CC4);
        if (*(int*) (v + 0x24) != 0) {
            name = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (*(int*) (v + 0x24) + 0xb4));
            if (name != 0) {
                io_FormatTextBuffer(buf, 0x1a3e, name);
            }
        } else {
            name = gm_EntityAccumulate(v);
            if (*name == 'D') {
                name = gm_MarketEntity;
            }
            io_FormatTextBuffer(buf, 0x1a3e, name);
        }
        v = d2_ShowTxt(0, x - 0x12, buf, d2_CurrentWindowId);
        *(int*) (i * 4 + ADDR_777CDC) = v;
        d2_SetElementFont(v, 0x56);
        if (entityName != name) {
            v = d2_AddElementToWindow(0, x, 5, d2_CurrentWindowId);
            *(int*) (i * 4 + 0x777cd0) = v;
            *(unsigned int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[v].value_05c)) = 1;
            *(char**) (&((D2_CONTROL_TL*)d2_Controls)
                       [*(int*) (i * 4 + 0x777cd0)].associated_object) = name;
            d2_SetElementFont(*(int*) (i * 4 + 0x777cd0), 0x56);
            d2_SetControlText(*(int*) (i * 4 + 0x777cd0), g_14abc14);
            *(unsigned int*) (&((D2_CONTROL_TL*)d2_Controls)
                              [*(int*) (i * 4 + 0x777cd0)].flags_1d0) = 3;
        }
        i++;
        y += 0x6e;
        x += 0x78;
    } while (i < *(int*) ADDR_777CC0);
}
