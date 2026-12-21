#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

#include <math.h>
#pragma intrinsic(sqrt)

char* he_StartHandlungSearch(int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);

/* ADDRESS: GOLDDETL 0x0055dc00 */
/* ADDRESS: GOLDDE 0x0056f600 */
char* he_FindNearestAction0x18(ENTITY_SLOT* who, ENTITY_SLOT* self, int skip)
{
	char* best_e;
	float best;
	char* q;
	char* m;
	HE_ACTION_RECORD* e;
	BUILDING_RECORD* r;
	float p[4];
	float dv[4];
	float d;
	float t;

	best_e = 0;
	best = 1e7f;
	q = self->character_instance.p;
	if (q == 0) {
		return 0;
	}
	m = *(char**) (q + 0x34);
	t = *(float*) (m + 0x4c);
	p[0] = t;
	t = *(float*) (m + 0x50);
	p[1] = t;
	t = *(float*) (m + 0x54);
	p[2] = t;
	he_StartHandlungSearch(1, 0, 0x18);
	e = (HE_ACTION_RECORD*) he_StartHandlungSearch(1, 0, 0x18);
	while (e != 0) {
		if (e->action_state != -1 && e->action_state != -2 && skip != e->serial && e->f_c4.s32 == who->entity_id.s32) {
			gm_ResolveEntityById((void**) (&r), 0, 0, e->f_b4.s32);
			if (r != 0) {
				m = r->scene_object.p;
				t = *(float*) (m + 0x4c);
				dv[0] = t;
				t = *(float*) (m + 0x50);
				dv[1] = t;
				t = *(float*) (m + 0x54);
				dv[2] = t;
				dv[0] -= p[0];
				dv[1] -= p[1];
				dv[2] -= p[2];
				d = sqrt(dv[2] * dv[2] + dv[1] * dv[1] + dv[0] * dv[0]);
				if (best_e ==
					0) { /* NOLINT(bugprone-branch-clone): combining the two branches changes native codegen. */
					best = d;
					best_e = (char*) e;
				}
				else if (best > d) {
					best = d;
					best_e = (char*) e;
				}
			}
		}
		e = he_fn_Handlung();
	}
	return best_e;
}
