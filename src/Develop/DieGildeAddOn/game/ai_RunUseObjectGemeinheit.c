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

/* ADDRESS: GOLDTL 0x0049b680 */
/* ADDRESS: GOLDDETL 0x0048a0c0 */
/* ADDRESS: GOLDDE 0x0049bc50 */
int ai_RunUseObjectGemeinheit(char* e, int* p, int* q)
{
	float* d;
	unsigned short* s;
	Req r;

	s = gm_QueryEntities(*(int*) (e + 0x178), 1, 1, p[1]);
	if (!s) {
		return 0;
	}
	d = gm_LookupSpecialObject(*s);
	if (d) {
		r.special_object_slot = s;
		r.callback_arg0 = q[1];
		r.callback_arg1 = q[2];
		if (gm_UseSpecialObject(e, &r) == 1) {
			if (r.effect_direction == 1) {
				am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].saved_effects[0].value =
					am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].effects[0].value * d[3];
				am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].saved_effects[1].value =
					am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].effects[1].value * d[3];
				am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].saved_effects[2].value =
					am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].effects[2].value * d[3];
				am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].saved_effects[3].value =
					am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].effects[3].value * d[3];
				return 0x21;
			}
			if (r.effect_direction == -1) {
				am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].saved_effects[0].value =
					-(am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].effects[0].value * d[3] * 0.5f);
				am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].saved_effects[1].value =
					-(am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].effects[1].value * d[3] * 0.5f);
				am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].saved_effects[2].value =
					-(am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].effects[2].value * d[3] * 0.5f);
				am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].saved_effects[3].value =
					-(am_Methods[am_METHOD_USE_OBJECT_GEMEINHEIT].effects[3].value * d[3] * 0.5f);
			}
			return 0x21;
		}
	}
	return 0;
}
