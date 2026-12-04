#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern int tp_d2_ActiveHudSlot;
extern int g_6a4768;
extern D2_ACTION_POPUP_SLOT g_77e8c0[16];
#include "Develop/Units/d2.v1/d2_gui.h"

void __cdecl d2_SetForm(int, int);
void __cdecl d2_DestroyForm(int h);
void __cdecl d2_PositionControl(int x, int y, int slot);

/* ADDRESS: GOLDTL 0x00545780 */
/* ADDRESS: GOLDDE 0x0052be30 */
void __cdecl d2_CloseActionPopup(char* obj)
{
    int i;

    if (*(int*) (obj + 0x74) == 0) {
        return;
    }
    if (*(int*) (*(int*) (obj + 0x74) + 4) != -1) {
        d2_SetForm(g_77e8a0, 0);
        d2_DestroyElement(*(int*) (*(int*) (obj + 0x74) + 4));
        *(int*) (*(int*) (obj + 0x74) + 4) = -1;
    } else {
        __asm { int 3 }
    }
    if (*(int*) (*(int*) (obj + 0x74) + 8) != -1) {
        d2_DestroyForm(*(int*) (*(int*) (obj + 0x74) + 8));
        *(int*) (*(int*) (obj + 0x74) + 8) = -1;
    }
    if (tp_d2_ActiveHudSlot == *(int*) (obj + 0x74)) {
        tp_d2_ActiveHudSlot = 0;
    }
    *(int*) (obj + 0x74) = 0;
    for (i = 0; i < 16; i++) {
        if (g_77e8c0[i].h == -1) {
            break;
        }
    }
    if (i < 16) {
        for (; i < 16; i++) {
            if (i < 15) {
                if (g_77e8c0[i + 1].h != -1) {
                    g_77e8c0[i].h = g_77e8c0[i + 1].h;
                    g_77e8c0[i].p = g_77e8c0[i + 1].p;
                    g_77e8c0[i].x8 = g_77e8c0[i + 1].x8;
                    *(D2_ACTION_POPUP_SLOT**) (g_77e8c0[i].p + 0x74) = &g_77e8c0[i];
                    g_77e8c0[i + 1].h = -1;
                    g_77e8c0[i + 1].p = 0;
                    g_77e8c0[i + 1].x8 = -1;
                    if (g_77e8c0[i].h == -1 && g_77e8c0[i].p != 0) {
                        __asm { int 3 }
                    }
                }
            }
            if (g_77e8c0[i].h != -1) {
                d2_PositionControl(
                    ((D2_CONTROL_TL*) d2_Controls)[g_77e8c0[i].h].x - 0x20,
                    ((D2_CONTROL_TL*) d2_Controls)[g_77e8c0[i].h].y,
                    g_77e8c0[i].h);
            }
        }
    }
    for (i = 0; i < 16; i++) {
        if (g_77e8c0[i].h != -1) {
            g_6a4768 = i;
        }
    }
}
