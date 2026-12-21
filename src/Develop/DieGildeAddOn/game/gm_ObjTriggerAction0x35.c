/* SIZE 0xe */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/he_action_record.h"
/* clang-format on */
typedef struct {
	char b[14];
} Stamp;

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */

char* he_StartHandlungSearch(int, int, int);
char* he_fn_Handlung(void);
void he_NotifyAction0x35Blocked(char*, char*);
void cm_SendSetHE(int, char*);

/* ADDRESS: GOLDDETL 0x005bf450 */
/* ADDRESS: GOLDDE 0x005d1830 */
int gm_ObjTriggerAction0x35(char* e)
{
	char* p;

	for (p = he_StartHandlungSearch(1, 0, 0x35); p != 0; p = he_fn_Handlung()) {
		if (*(int*) (e + 4) == ((HE_ACTION_RECORD*) p)->f_bc) {
			he_NotifyAction0x35Blocked(
				e,
				((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) p)->house])
			);
			*(Stamp*) (p + 0x52) = (*(Stamp*) &gm_GameTime);
			cm_SendSetHE(-1, p);
		}
	}
	return 1;
}
