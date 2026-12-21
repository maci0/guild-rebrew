/* SIZE 0xe */

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

char* gm_LookupEntityRecordById(int);
/* clang-format off */
#include "Develop/Units/Error/error_message.h"
/* clang-format on */
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x00554110 */
/* ADDRESS: GOLDDE 0x00565b00 */
void he_AllocDiePlayer(char* e)
{
	char* p;

	p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32);
	if (p == 0) {
		ReportClientMessage("he_AllocDiePlayer: player not found!");
		he_FreeAction(e);
		return;
	}
	p[8] = 0;
	*(pos14_7f4c00*) (e + 0x52) = (*&gm_GameTime);
}
