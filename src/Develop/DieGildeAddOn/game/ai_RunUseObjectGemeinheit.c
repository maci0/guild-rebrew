#include "Develop/DieGildeAddOn/game/spiel.h"
typedef struct Req {
	unsigned short* special_object_slot;
	int callback_arg0;
	int callback_arg1;
	int effect_direction;
	int callback_done;
} Req;
/* SIZE 0x14 */

extern float g_1009888[8];
extern float g_10098a8[8];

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
				g_10098a8[0] = g_1009888[0] * d[3];
				g_10098a8[2] = g_1009888[2] * d[3];
				g_10098a8[4] = g_1009888[4] * d[3];
				g_10098a8[6] = g_1009888[6] * d[3];
				return 0x21;
			}
			if (r.effect_direction == -1) {
				g_10098a8[0] = -(g_1009888[0] * d[3] * 0.5f);
				g_10098a8[2] = -(g_1009888[2] * d[3] * 0.5f);
				g_10098a8[4] = -(g_1009888[4] * d[3] * 0.5f);
				g_10098a8[6] = -(g_1009888[6] * d[3] * 0.5f);
			}
			return 0x21;
		}
	}
	return 0;
}
