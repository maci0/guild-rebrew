#include <string.h>
#include "Develop/DieGildeAddOn/game/client_actions.h"
#include "Develop/rebrew_types.h"
#include "Develop/rebrew_globals.h"

#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
void cm_SendLogAction(char* name);
void cm_SendTraceEnd(char* name);
int gm_GetTypeProductValue(int id);
void cm_RequestMoveCredits(int a, int b, char c, int preis);
void cm_SendCopyEntityData(char* paket);
int amt_ExecGebaeudeBauen(char* kontext, char* ziel, char* aktion);

/* ADDRESS: GOLDDE 0x0048c080 */
int RunBuergermeister(char* objekt, char* ziel, char* aktion)
{
    char paket[0xf8];
	HE_MESSAGE_HEADER* paket_record = (HE_MESSAGE_HEADER*) paket;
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
        ((HE_MESSAGE_HEADER*) paket)->f_28 = gm_CurrentYear;
        ((HE_MESSAGE_HEADER*) paket)->f_2c.s32 = gm_GameTimeHour;
        ((HE_MESSAGE_HEADER*) paket)->f_30 = gm_GameTimeSliceDword;
        ((HE_MESSAGE_HEADER*) paket)->f_34.s16 = gm_GameTimeTailWord;
        *(int*) (paket + 0x58) = *(int*) (aktion + 4);
        cm_SendLogAction("upgr_arbeiter_unterk");
        cm_RequestMoveCredits(-1, ((OBJECT_INSTANCE*) spieler)->entity_id.s32, gm_ActiveTownIndex,
            (gm_GetTypeProductValue(*(int*) (ziel + 4)) * 0.3f));
        cm_SendCopyEntityData(paket);
        cm_SendTraceEnd("upgr_arbeiter_unterk");
        return 0x2e;
    } else {
        cm_SendLogAction("bau_arbeiter_unterk");
        if (amt_ExecGebaeudeBauen(gm_CityEntity, ziel, aktion)) {
            cm_RequestMoveCredits(-1, ((OBJECT_INSTANCE*) spieler)->entity_id.s32, gm_ActiveTownIndex,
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
