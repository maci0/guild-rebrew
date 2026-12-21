/* clang-format off */
#include "Develop/DieGildeAddOn/game/he_action_record.h"
/* clang-format on */
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);

#define MINV(a, b) ((a) < (b) ? (a) : (b))
#define MAXV(a, b) ((a) > (b) ? (a) : (b))

/* Finds the first linked object of kind 4, 149, 150 or 151 and reports its
 * progress fraction (clamped to [0, 1]) and, for some kinds, its owner. */
/* ADDRESS: GOLDTL 0x004ecf00 */
/* ADDRESS: GOLDDETL 0x004d9350 */
/* ADDRESS: GOLDDE 0x004eb180 */
int he_GetActionProgress(char* e, int* owner, float* frac, int want_idle)
{
	HE_ACTION_RECORD* p;

	for (p = he_StartHandlungSearch(1, 3, *(int*) (e + 1)); p != 0; p = he_fn_Handlung()) {
		switch (p->kind.u8) {
		case 4:
			*frac = ((float) p->f_b8 - p->f_b4.s32) / p->f_b8;
			*frac = MAXV(MINV(1.0f, *frac), 0.0f);
			return 1;
		case 149:
			*frac = ((float) p->f_bc - p->f_b8) / p->f_bc;
			*frac = MAXV(MINV(1.0f, *frac), 0.0f);
			*owner = p->f_b0;
			return 2;
		case 150:
			*frac = ((float) p->f_bc - p->f_b8) / p->f_bc;
			*frac = MAXV(MINV(1.0f, *frac), 0.0f);
			*owner = p->f_b0;
			return 3;
		case 151:
			if (want_idle == 0) {
				return 0;
			}
			*frac = 0.0f;
			*owner = 0;
			return 4;
		}
	}
	return 0;
}
