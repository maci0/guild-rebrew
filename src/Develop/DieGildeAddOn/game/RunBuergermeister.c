#include <string.h>
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"

extern int g_7f4c00;
extern int g_7f4c04;
extern int g_7f4c08;
extern short g_7f4c0c;
extern char g_773d75;
extern int g_773da8;

char* gm_FindPublicTreasury(int building_slot);
void cm_SendLogAction(char* name);
int gm_GetTypeProductValue(int k);
void cm_RequestMoveCredits(int dst_id, int src_id, char kind, int amount);
void cm_SendCopyEntityData(char* packet);
void cm_SendTraceEnd(char* name);
int amt_ExecGebaeudeBauen(int a0, char* a1, char* a2);
/* ADDRESS: GOLDTL 0x0049d640 */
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
        ((HE_MESSAGE_HEADER*) paket)->f_28 = g_7f4c00;
        ((HE_MESSAGE_HEADER*) paket)->f_2c.s32 = g_7f4c04;
        ((HE_MESSAGE_HEADER*) paket)->f_30 = g_7f4c08;
        ((HE_MESSAGE_HEADER*) paket)->f_34.s16 = g_7f4c0c;
        *(int*) (paket + 0x58) = *(int*) (aktion + 4);
        cm_SendLogAction("upgr_arbeiter_unterk");
        cm_RequestMoveCredits(-1, ((OBJECT_INSTANCE*) spieler)->entity_id.s32, g_773d75,
            (gm_GetTypeProductValue(*(int*) (ziel + 4)) * 0.3f));
        cm_SendCopyEntityData(paket);
        cm_SendTraceEnd("upgr_arbeiter_unterk");
        return 0x2e;
    } else {
        cm_SendLogAction("bau_arbeiter_unterk");
        if (amt_ExecGebaeudeBauen(g_773da8, ziel, aktion)) {
            cm_RequestMoveCredits(-1, ((OBJECT_INSTANCE*) spieler)->entity_id.s32, g_773d75,
                gm_GetTypeProductValue(*(int*) (ziel + 4)));
            cm_SendTraceEnd("bau_arbeiter_unterk");
            return 0x2e;
        } else {
            cm_SendTraceEnd("bau_arbeiter_unterk");
            return 0;
        }
    }
out0:
    return 0;
}
