/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

void he_FreeAction(char*);
int cm_RequestAssignWorker(int player, char assignment_flag, int role_id, int worker_kind);
void gm_AddTime(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLDDETL 0x00536540 */
/* ADDRESS: GOLDDE 0x00547ee0 */
void he_AllocRndGeselle(char* o)
{
	unsigned char* e;
	BUILDING_PROTOTYPE* t;

	e = 0;
	gm_ResolveEntityById((void**) (&e), 0, 0, ((HE_ACTION_RECORD*) o)->f_b0);
	if (e == 0) {
		he_FreeAction(o);
	}
	t = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e];
	((HE_ACTION_RECORD*) o)->f_bc = cm_RequestAssignWorker(e, 0, t->role_22f, 0);
	*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, 6, 0);
}
