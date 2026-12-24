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

/* ADDRESS: GOLD 0x0049b6e0 */
/* ADDRESS: GOLDTL 0x0049b120 */
/* ADDRESS: GOLDDETL 0x00489b60 */
/* ADDRESS: GOLDDE 0x0049b6f0 */
int ai_RunUseDynastyObject(char* entity, int* itemReq, int* targetReq)
{
	float* itemProto;
	unsigned short* item;
	Req req;

	item = gm_QueryEntities(*(int*) (entity + 0x178), 1, 1, itemReq[1]);
	if (!item) {
		return 0;
	}
	itemProto = gm_LookupSpecialObject(*item);
	if (itemProto) {
		req.special_object_slot = item;
		req.callback_arg0 = targetReq[1];
		req.callback_arg1 = -1;
		if (gm_UseSpecialObject(entity, &req) == 1) {
			if (req.effect_direction == 1) {
				am_Methods[am_METHOD_USE_OBJECT_DYNASTIE].saved_effects[0].value =
					am_Methods[am_METHOD_USE_OBJECT_DYNASTIE].effects[0].value * itemProto[3];
				return 0x20;
			}
			if (req.effect_direction == -1) {
				am_Methods[am_METHOD_USE_OBJECT_DYNASTIE].saved_effects[0].value =
					-(am_Methods[am_METHOD_USE_OBJECT_DYNASTIE].effects[0].value * itemProto[3] * 0.5f);
			}
			return 0x20;
		}
	}
	return 0;
}
