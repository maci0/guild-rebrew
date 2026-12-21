#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/game_data.h"

void d3_SelectSceneContext(int, int);
char* he_SpawnTimedRauchEffect(char*);
char* he_SpawnTimedPunkteEffect(char*);
int gm_CompareGameTime(pos14_7f4c00* first_time, char* second_time);
#include "Develop/Units/m_alloc/m_alloc_checks.h"
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x0053e340 */
/* ADDRESS: GOLDDE 0x0054fce0 */
void he_RunTimedEffectAction(char* action)
{
	char* target;
	int saved_ctx;

	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		gm_ResolveEntityById((void**) (&target), 0, 0, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (target == 0 || ((BUILDING_RECORD*) target)->scene_object.p == 0) {
			goto kill;
		}
		saved_ctx = d3_CurrentContextIndex;
		d3_SelectSceneContext(0, 1);
		if (*(unsigned short*) (action + 0xc2) == 0x177) {
			*(char**) (action + 0xb0) = he_SpawnTimedRauchEffect(target);
		}
		else if (*(unsigned short*) (action + 0xc2) == 0x178) {
			*(char**) (action + 0xb0) = he_SpawnTimedPunkteEffect(target);
		}
		d3_SelectSceneContext(saved_ctx, 1);
		((HE_ACTION_RECORD*) action)->action_state = *(char**) (action + 0xb0) != 0 ? 1 : -1;
		break;
	case 1:
		if (gm_CompareGameTime(&gm_GameTime, action + 0xb4) == 1) {
			if (*(char**) (action + 0xb0) != 0 && m_is_tracked(*(char**) (action + 0xb0)) != 0) {
				*(int*) (*(char**) (action + 0xb0) + 0x24) = 0;
			}
			((HE_ACTION_RECORD*) action)->action_state = 2;
		}
		else if (*(char**) (action + 0xb0) == 0) {
			((HE_ACTION_RECORD*) action)->action_state = 0;
		}
		break;
	case 2:
		if (*(char**) (action + 0xb0) == 0 || (*(*(char**) (action + 0xb0) + 0x20) & 2) != 0) {
			((HE_ACTION_RECORD*) action)->action_state = -1;
		}
		break;
	case -2:
	case -1:
		gm_ResolveEntityById((void**) (&target), 0, 0, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (*(char**) (action + 0xb0) != 0 && m_is_tracked(*(char**) (action + 0xb0)) != 0) {
			saved_ctx = d3_CurrentContextIndex;
			d3_SelectSceneContext(0, 1);
			d3_FreeMeshObject(*(char**) (action + 0xb0));
			d3_SelectSceneContext(saved_ctx, 1);
		}
	kill:
		he_FreeAction(action);
		break;
	}
}
