#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/method_ids.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
typedef struct Req {
	unsigned short* special_object_slot;
	int callback_arg0;
	int callback_arg1;
	int effect_direction;
	int callback_done;
} Req;
/* SIZE 0x14 */

extern AM_METHOD am_Methods[];

unsigned short* gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2);
float* gm_LookupSpecialObject(int id);

/* ADDRESS: GOLDTL 0x0049be10 */
/* ADDRESS: GOLD 0x0049c3d0 */
/* ADDRESS: GOLDDETL 0x0048a850 */
/* ADDRESS: GOLDDE 0x0049c3e0 */
int ai_RunUseTrank(char* entity, int* args, int* ctx)
{
	float* d;
	unsigned short* s;
	Req r;

	s = gm_QueryEntities(*(int*) (entity + 0x178), 1, 1, args[1]);
	if (!s) {
		return 0;
	}
	d = gm_LookupSpecialObject(*s);
	if (d) {
		r.special_object_slot = s;
		r.callback_arg0 = ctx[1];
		r.callback_arg1 = ctx[2];
		if (gm_UseSpecialObject(entity, &r) == 1) {
			if (r.effect_direction == 1) {
				am_Methods[am_METHOD_USE_TRANK].saved_effects[0].value = am_Methods[ctx[4]].effects[0].value * d[3];
				am_Methods[am_METHOD_USE_TRANK].saved_effects[1].value = am_Methods[ctx[4]].effects[1].value * d[3];
				am_Methods[am_METHOD_USE_TRANK].saved_effects[2].value = am_Methods[ctx[4]].effects[2].value * d[3];
				am_Methods[am_METHOD_USE_TRANK].saved_effects[3].value = am_Methods[ctx[4]].effects[3].value * d[3];
				return 0x24;
			}
			if (r.effect_direction == -1) {
				am_Methods[am_METHOD_USE_TRANK].saved_effects[0].value =
					-(am_Methods[ctx[4]].effects[0].value * d[3] * 0.5f);
				am_Methods[am_METHOD_USE_TRANK].saved_effects[1].value =
					-(am_Methods[ctx[4]].effects[1].value * d[3] * 0.5f);
				am_Methods[am_METHOD_USE_TRANK].saved_effects[2].value =
					-(am_Methods[ctx[4]].effects[2].value * d[3] * 0.5f);
				am_Methods[am_METHOD_USE_TRANK].saved_effects[3].value =
					-(am_Methods[ctx[4]].effects[3].value * d[3] * 0.5f);
			}
			return 0x24;
		}
	}
	return 0;
}
