#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

typedef struct {
    int kind;
    char pad4[0x10];
} Lane;
extern Lane g_778d4c[4];
extern Slot_778da0 d2_StockUiSlots[16];

typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;

void* __cdecl gm_QueryEntities(int container_id, int arg_count, ...);
int __cdecl gm_GetStorageSlotCapacity(char* a1, int a2);
int __cdecl gm_GetMsgField(char* msg, char* pkt);
u16* __cdecl gm_NextEntityQueryMatch(void);
int __cdecl d2_GetControlValue(int id);
#include "Develop/Units/d2.v1/d2_gui.h"
/* ADDRESS: GOLDTL 0x00597bb0 */
int __cdecl d2_UpdateProduktionSlotGrid(char* ep)
{
    int tbl[68] = {
        2,0,0,0, 2,0,0,0, 2,0,0,0, 3,0,0,0,
        4,0,0,0, 3,2,0,0, 4,2,0,0, 4,3,0,0,
        4,4,0,0, 4,3,2,0, 4,3,3,0, 4,4,3,0,
        4,4,4,0, 4,4,3,2, 4,4,3,3, 4,4,4,3,
        4,4,4,4
    };
    u16* q;
    int b;
    int id;
    int i, j, slot, idx;

    for (i = 0; i < 4; i++) {
        b = *(u8*)(ep + 0x1c);
        g_778d4c[i].kind = tbl[i + b * 4];
    }

    q = gm_QueryEntities(*(int*)(ep + 0x14), 1, 5);
    if (q != 0) {
        do {
            idx = 0;
            id = *q;
            for (; idx < 16; idx++) {
                if (d2_StockUiSlots[idx].x0 == id) {
                    break;
                }
            }
            if (idx >= 16) {
                for (slot = 0; slot < 16; slot++) {
                    if (d2_StockUiSlots[slot].x0 == 0) {
                        break;
                    }
                }
                if (slot < 16) {
                    d2_StockUiSlots[slot].x0 = id;
                    d2_StockUiSlots[slot].x2c = 0;
                    d2_StockUiSlots[slot].x30 = 0;
                    d2_StockUiSlots[slot].x34 = 0;
                }
            } else {
                d2_StockUiSlots[idx].x30 =
                    gm_GetMsgField(ep, (char*)q);
            }
            q = gm_NextEntityQueryMatch();
        } while (q != 0);
    }

    for (j = 0; j < 16; j++) {
        q = gm_QueryEntities(*(int*)(ep + 0x14), 1, 0,
                                d2_StockUiSlots[j].x0);
        if (q != 0) {
            d2_StockUiSlots[j].x30 =
                gm_GetMsgField(ep, (char*)q);
            d2_StockUiSlots[j].x34 =
                gm_GetStorageSlotCapacity(ep, *q);
        }
    }

    b = 0;
    for (j = 0; b == 0 && j < 16; j++) {
        id = d2_StockUiSlots[j].x10;
        if (id != -1) {
            if (((D2_CONTROL_TL*) ((int) d2_Controls))[id].kind == 0x41) {
                if (d2_GetControlValue(id))
                    b = 1;
            }
        }
    }
    return b;
}
