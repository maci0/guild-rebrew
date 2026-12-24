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

/* ADDRESS: GOLD 0x0049c180 */
/* ADDRESS: GOLDTL 0x0049bbc0 */
/* ADDRESS: GOLDDETL 0x0048a600 */
/* ADDRESS: GOLDDE 0x0049c190 */
int ai_RunUseParfuem(char* actor, int* itemArgs, int* animData)
{
	float* props;
	unsigned short* slot;
	Req req;

	slot = gm_QueryEntities(*(int*) (actor + 0x178), 1, 1, itemArgs[1]);
	if (!slot) {
		return 0;
	}
	props = gm_LookupSpecialObject(*slot);
	if (props) {
		req.special_object_slot = slot;
		req.callback_arg0 = animData[1];
		req.callback_arg1 = animData[2];
		if (gm_UseSpecialObject(actor, &req) == 1) {
			if (req.effect_direction == 1) {
				am_Methods[am_METHOD_USE_PARFUEM].saved_effects[0].value =
					am_Methods[animData[4]].effects[0].value * props[3];
				am_Methods[am_METHOD_USE_PARFUEM].saved_effects[1].value =
					am_Methods[animData[4]].effects[1].value * props[3];
				am_Methods[am_METHOD_USE_PARFUEM].saved_effects[2].value =
					am_Methods[animData[4]].effects[2].value * props[3];
				am_Methods[am_METHOD_USE_PARFUEM].saved_effects[3].value =
					am_Methods[animData[4]].effects[3].value * props[3];
				return 0x23;
			}
			if (req.effect_direction == -1) {
				am_Methods[am_METHOD_USE_PARFUEM].saved_effects[0].value =
					-(am_Methods[animData[4]].effects[0].value * props[3] * 0.5f);
				am_Methods[am_METHOD_USE_PARFUEM].saved_effects[1].value =
					-(am_Methods[animData[4]].effects[1].value * props[3] * 0.5f);
				am_Methods[am_METHOD_USE_PARFUEM].saved_effects[2].value =
					-(am_Methods[animData[4]].effects[2].value * props[3] * 0.5f);
				am_Methods[am_METHOD_USE_PARFUEM].saved_effects[3].value =
					-(am_Methods[animData[4]].effects[3].value * props[3] * 0.5f);
			}
			return 0x23;
		}
	}
	return 0;
}
