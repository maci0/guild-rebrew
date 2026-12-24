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

/* ADDRESS: GOLD 0x0049b040 */
/* ADDRESS: GOLDTL 0x0049aa80 */
/* ADDRESS: GOLDDETL 0x004894c0 */
/* ADDRESS: GOLDDE 0x0049b050 */
int ai_RunEducationObject(char* entity, int* action)
{
	float* objData;
	unsigned short* slot;
	Req req;

	slot = gm_QueryEntities(*(int*) (entity + 0x178), 1, 1, action[1]);
	if (!slot) {
		return 0;
	}
	objData = gm_LookupSpecialObject(*slot);
	if (objData) {
		req.special_object_slot = slot;
		req.callback_arg0 = -1;
		req.callback_arg1 = -1;
		req.effect_direction = 0;
		req.callback_done = 0;
		if (gm_UseSpecialObject(entity, &req) == 1) {
			if (req.effect_direction == 1) {
				am_Methods[am_METHOD_USE_OBJECT_BILDUNG].saved_effects[0].value =
					am_Methods[am_METHOD_USE_OBJECT_BILDUNG].effects[0].value * objData[3];
				return 0x1e;
			}
			if (req.effect_direction == -1) {
				am_Methods[am_METHOD_USE_OBJECT_BILDUNG].saved_effects[0].value =
					-(am_Methods[am_METHOD_USE_OBJECT_BILDUNG].effects[0].value * objData[3]);
			}
			return 0x1e;
		}
	}
	return 0;
}
