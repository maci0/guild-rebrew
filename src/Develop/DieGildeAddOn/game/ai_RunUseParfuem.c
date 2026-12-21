#include "Develop/DieGildeAddOn/game/spiel.h"
typedef struct Req {
	unsigned short* special_object_slot;
	int callback_arg0;
	int callback_arg1;
	int effect_direction;
	int callback_done;
} Req;
/* SIZE 0x14 */

extern float am_MethodEffectValues[];
extern float g_10099d0[8];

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
				g_10099d0[0] = am_MethodEffectValues[animData[4] * 37 + 0] * props[3];
				g_10099d0[2] = am_MethodEffectValues[animData[4] * 37 + 2] * props[3];
				g_10099d0[4] = am_MethodEffectValues[animData[4] * 37 + 4] * props[3];
				g_10099d0[6] = am_MethodEffectValues[animData[4] * 37 + 6] * props[3];
				return 0x23;
			}
			if (req.effect_direction == -1) {
				g_10099d0[0] = -(am_MethodEffectValues[animData[4] * 37 + 0] * props[3] * 0.5f);
				g_10099d0[2] = -(am_MethodEffectValues[animData[4] * 37 + 2] * props[3] * 0.5f);
				g_10099d0[4] = -(am_MethodEffectValues[animData[4] * 37 + 4] * props[3] * 0.5f);
				g_10099d0[6] = -(am_MethodEffectValues[animData[4] * 37 + 6] * props[3] * 0.5f);
			}
			return 0x23;
		}
	}
	return 0;
}
