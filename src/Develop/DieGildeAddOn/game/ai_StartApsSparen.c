#include "Develop/DieGildeAddOn/game/client_method_registry.h"

extern AM_METHOD am_Methods[];
extern float flt_0_0;
typedef struct B18_499cc0 {
	char c0;
	char pad1[3];
	int f4;
	int f8;
	int fc;
	int f10;
	int f14;
} B18_499cc0;

#include "Develop/DieGildeAddOn/game/client_method_selector.h"

/* ADDRESS: GOLD 0x0049a280 */
/* ADDRESS: GOLDTL 0x00499cc0 */
/* ADDRESS: GOLDDETL 0x00488700 */
/* ADDRESS: GOLDDE 0x0049a290 */
int ai_StartApsSparen(int unused, unsigned short* entity_id, int busy, B18_499cc0* out1, B18_499cc0* out2)
{
	B18_499cc0 b1;
	B18_499cc0 b2;
	AM_METHOD* method;
	int id;
	int i;

	if (busy != 0) {
		return 0;
	}
	b1.f8 = 1;
	b2.f8 = 1;
	b1.c0 = 0;
	b1.f4 = 0;
	b2.c0 = 0;
	b2.f4 = 0;
	id = ai_SelectBestMethod(0x1a, *entity_id, 0, &b1, &b2);
	if (id != 0) {
		method = &am_Methods[id];
		for (i = 0; i < 4; i++) {
			if (method->effects[i].type == 0 && method->effects[i].value < flt_0_0) {
				return 0x1a;
			}
		}
		for (i = 0; i < 4; i++) {
			if (method->other_effects[i].type == 0 && method->other_effects[i].value < flt_0_0) {
				return 0x1a;
			}
		}
		*out1 = b1;
		*out2 = b2;
		return id;
	}
	return 0x1a;
}
