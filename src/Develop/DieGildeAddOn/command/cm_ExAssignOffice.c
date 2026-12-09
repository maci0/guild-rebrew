#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLD 0x004cb890 */
/* ADDRESS: GOLDTL 0x004cc410 */
/* ADDRESS: GOLDDE 0x004b9bf0 */
int cm_ExAssignOffice(char *a1, char *output)
{
    int status;

    status = amt_ValidateOfficeApplication((unsigned char *) (a1 + 0x10));
    if (output != 0) {
        output[0] = (status == 0) + 1;
        output[1] = 0;
        *(int *) (output + 6) = 0;
    }
    return (status == 0);
}
