#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/command/command.h"


#include "Develop/DieGildeAddOn/game/he_action_record.h"
/* ADDRESS: GOLD 0x00552730 */
/* ADDRESS: GOLDTL 0x0055a820 */
/* ADDRESS: GOLDDE 0x00540b10 */
void __cdecl he_StartCountdownAction(unsigned char* e)
{
    if ((e[0x78] & 4) == 0) {
        *(pos14_7f4c00*) (e + 0x52) = *(pos14_7f4c00*) (e + 0x44);
        ((HE_ACTION_RECORD*) e)->f_84 = cm_SendSetHE(0, e);
    }
}
