#include <string.h>
#include "Develop/DieGildeAddOn/game/he_message_header.h"

extern int g_770ae0;
extern int g_770ae4;
extern int g_770ae8;
extern short g_770aec;
extern char g_6f1bc5;
extern int g_6f1bf8;
extern float g_5ebb30;

char* gm_FindPublicTreasury(int building_slot);
void cm_SendLogAction(int source);
int gm_GetTypeProductValue(int k);
void cm_RequestMoveCredits(int dst_id, int src_id, char kind, int amount);
void cm_SendCopyEntityData(char* packet);
void cm_SendTraceEnd(int source);
int fcn_004a5320(int city, char* ziel, char* aktion);
/* ADDRESS: GOLD 0x0049dc00 */
/* ADDRESS: GOLDDE 0x0048c080 */
int RunBuergermeister(char* objekt, char* ziel, char* aktion)
{
    char paket[0xf8];
    char* spieler;

    spieler = gm_FindPublicTreasury(1);
    if (spieler == 0 || (unsigned char) objekt[0x166] != 0x0f) {
        goto out0;
    }
    if (*aktion == 4) {
        memset(paket, 0, sizeof(paket));
        paket[4] = 0x1e;
        ((HE_MESSAGE_HEADER*) paket)->f_8.s32 = *(int*) (objekt + 4);
        ((HE_MESSAGE_HEADER*) paket)->f_c.s32 = *(int*) (aktion + 4);
        paket[0x36] = 1;
        ((HE_MESSAGE_HEADER*) paket)->f_28 = g_770ae0;
        ((HE_MESSAGE_HEADER*) paket)->f_2c.s32 = g_770ae4;
        ((HE_MESSAGE_HEADER*) paket)->f_30 = g_770ae8;
        ((HE_MESSAGE_HEADER*) paket)->f_34.s16 = g_770aec;
        *(int*) (paket + 0x58) = *(int*) (aktion + 4);
        cm_SendLogAction((int) "upgr_arbeiter_unterk");
        cm_RequestMoveCredits(-1, *(int*) (spieler + 2), g_6f1bc5,
            (int) (gm_GetTypeProductValue(*(int*) (ziel + 4)) * g_5ebb30));
        cm_SendCopyEntityData(paket);
        cm_SendTraceEnd((int) "upgr_arbeiter_unterk");
        return 0x2e;
    } else {
        cm_SendLogAction((int) "bau_arbeiter_unterk");
        if (fcn_004a5320(g_6f1bf8, ziel, aktion)) {
            cm_RequestMoveCredits(-1, *(int*) (spieler + 2), g_6f1bc5,
                gm_GetTypeProductValue(*(int*) (ziel + 4)));
            cm_SendTraceEnd((int) "bau_arbeiter_unterk");
            return 0x2e;
        } else {
            cm_SendTraceEnd((int) "bau_arbeiter_unterk");
            return 0;
        }
    }
out0:
    return 0;
}
