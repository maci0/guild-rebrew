typedef unsigned char u8;
typedef unsigned short u16;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"

int __cdecl ahm_GetWorkshopOwner(int a1);
int __cdecl gm_CheckEntityStock(void* tbl, int a2, char a3);
int __cdecl d2_ShowModalMessageBox(void* buf, int a2);
void __cdecl io_FormatTextBuffer(void* buf, int id, ...);
int __cdecl ahm_DispatchAlchemistCommand(int a1, int a2);
int __cdecl cm_GetCommandStatus(int a1);
int __cdecl main_RunFrameLoop(int a1, int a2);
void __cdecl cm_RequestMoveCredits(int a1, int a2, char a3, int a4);

#if defined(REBREW_GOLD)
#define AHM_PLAYER_TBL_0 0x770b80
#define AHM_PLAYER_TBL_4 0x770b84
#define AHM_ERR_BUSY_STR 0x144a2e0
#define AHM_ORDER_NAME1_TBL 0x144a7a8
#define AHM_ORDER_NAME2_TBL 0x144a80c
#elif defined(REBREW_GOLDDE)
#define AHM_PLAYER_TBL_0 0x79cd40
#define AHM_PLAYER_TBL_4 0x79cd44
#define AHM_ERR_BUSY_STR 0x145a3a0
#define AHM_ORDER_NAME1_TBL 0x145a868
#define AHM_ORDER_NAME2_TBL 0x145a8cc
#else
#define AHM_PLAYER_TBL_0 0x7f4ca0
#define AHM_PLAYER_TBL_4 0x7f4ca4
#define AHM_ERR_BUSY_STR 0x14b5440
#define AHM_ORDER_NAME1_TBL 0x14b5908
#define AHM_ORDER_NAME2_TBL 0x14b596c
#endif

/* ADDRESS: GOLDTL 0x00584f00 */
/* ADDRESS: GOLDDE 0x0056abc0 */
int __cdecl d2_DispatchAlchemyOrder(int building, char* order, int cost)
{
    char buf[0x200];
    int h;
    int r;

    h = ahm_GetWorkshopOwner(building);
    if (gm_CheckEntityStock((void*) (540 * gm_LocalPlayerSlot + AHM_PLAYER_TBL_0), cost,
                     gm_ActiveTownIndex) != 0) {
        if (h != 0) {
            d2_ShowModalMessageBox((void*) *(int*) AHM_ERR_BUSY_STR, 0x100);
        } else {
            io_FormatTextBuffer(buf, 0x4044,
                         *(int*) (AHM_ORDER_NAME1_TBL + *(int*) (order + 0x10) * 4),
                         *(int*) (AHM_ORDER_NAME2_TBL + *(int*) (order + 0x14) * 4));
            if (d2_ShowModalMessageBox(buf, 1) != 0) {
                r = ahm_DispatchAlchemistCommand(building, (int) order);
                if (r != -1) {
                    int q;

                    do {
                        q = cm_GetCommandStatus(r);
                        if (q == 0) main_RunFrameLoop(q, 0x20007);
                    } while (q == 0);
                }
                if (cm_GetCommandStatus(r) == 1) {
                    ahm_ClearDrawSlot((int) order);
                    cm_RequestMoveCredits(-1, *(int*) (AHM_PLAYER_TBL_4 + 540 * gm_LocalPlayerSlot),
                                 gm_ActiveTownIndex, cost);
                    return 1;
                }
            }
        }
    }
    return 0;
}
