#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
typedef struct Msg {
	unsigned char type;
	char pad[3];
	int a;
	int b;
	int c;
	int d;
	float f;
} Msg;
/* SIZE 0x18 */

BUILDING_RECORD* gm_StartFilteredEntitySearch(int arg_count, ...);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int, int);
#include "Develop/DieGildeAddOn/game/client_method_selector.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
unsigned short gm_RandomMod(int n);
int ai_PrepareSecretRoomAction0(char* e, Msg* a, Msg* b);
int ai_SetupSecretRoomMode1(char* e, Msg* a, Msg* b);
int ai_SetupSecretRoomMode2(char* e, Msg* a, Msg* b);
int ai_SetupSecretRoomMode3(char* e, Msg* a, Msg* b);

/* ADDRESS: GOLDTL 0x0048da10 */
/* ADDRESS: GOLD 0x0048e460 */
/* ADDRESS: GOLDDETL 0x0047c8e0 */
/* ADDRESS: GOLDDE 0x0048e470 */
int ai_StartSecretRoom(int kind, char* e, int busy, Msg* out1, Msg* out2)
{
	Msg a;
	Msg b;
	BUILDING_RECORD* t;
	int r;

	if (e[2] == 3 || busy != 0 || (kind != 0x41 && kind != 0)) {
		return 0;
	}
	t = gm_StartFilteredEntitySearch(2, 5, 0x1e, 4, *(unsigned short*) e);
	if (t == 0) {
		return 0;
	}
	if (gm_QueryEntities(t->object_list_head.s32, 2, 6, 0, 0x266) == 0) {
		a.type = 2;
		a.a = 0x266;
		a.b = 1;
		a.f = 0.22f;
		b.type = 4;
		b.a = t->entity_id.s32;
		b.b = 1;
		r = ai_SelectBestMethod(0x41, *(unsigned short*) e, 1, &a, &b);
		if (r != 0) {
			*out1 = a;
			*out2 = b;
		}
		return r;
	}
	if (he_HasActiveAction0x99(t->entity_id.s32) != 0) {
		return 0;
	}
	switch (gm_RandomMod(4)) {
	case 0:
		r = ai_PrepareSecretRoomAction0(e, &a, &b);
		break;
	case 1:
		r = ai_SetupSecretRoomMode1(e, &a, &b);
		break;
	case 2:
		r = ai_SetupSecretRoomMode2(e, &a, &b);
		break;
	case 3:
		r = ai_SetupSecretRoomMode3(e, &a, &b);
		break;
	default:
		return 0;
	}
	if (r == 0) {
		return 0;
	}
	*out1 = a;
	*out2 = b;
	out1->c = t->entity_id.s32;
	return 0x41;
}
