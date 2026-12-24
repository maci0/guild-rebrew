#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/method_ids.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
typedef struct Req {
	unsigned short* s;
	int id;
	int arg;
	int dir;
	int pad;
} Req;
/* SIZE 0x14 */

extern AM_METHOD am_Methods[];

char* gm_QueryEntities(int container_id, int arg_count, int filter_kind, ...);
float* gm_LookupSpecialObject(int id);
char* gm_StartFilteredEntitySearch(int arg_count, ...);
int cm_SendSellObjekt(int targetId, int buildingId, int itemId, int amount, unsigned char marketId, int flags);
void cm_RequestChangeBits(int id, int offset, int size, int setMask, int clearMask);

/* ADDRESS: GOLD 0x0048f980 */
/* ADDRESS: GOLDTL 0x0048ef30 */
/* ADDRESS: GOLDDETL 0x0047de00 */
/* ADDRESS: GOLDDE 0x0048f990 */
int ai_RunAlchemistryItems(char* e, char* p, char* q)
{
	float* d;
	OBJECT_INSTANCE* s;
	char* t;
	Req request;

	if (*p == 2) {
		if (*(int*) (p + 0x10) == 1) {
			cm_SendSellObjekt(*(int*) (e + 4), -1, *(int*) (p + 4), 1, gm_ActiveTownIndex, 0);
			cm_RequestChangeBits(*(int*) (e + 4), 0x1cc, 4, 0x40000000, 0);
			return 0x48;
		}
		if (*(int*) (p + 0x10) != 2 || *q != 4) {
			return 0;
		}
		t = gm_StartFilteredEntitySearch(2, 1, *(int*) (q + 0xc), 5, 0x1e);
		if (t == 0) {
			return 0;
		}
		s = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (t + 0x5d), 2, 6, 0, 0x2a);
		if (s == 0) {
			return 0;
		}
		t = gm_QueryEntities(s->children, 2, 6, 0, *(int*) (p + 4));
		if (t == 0 || *(int*) (t + 0xe) <= 1) {
			return 0;
		}
		cm_SendSellObjekt(*(int*) (e + 4), s->entity_id.s32, *(int*) (p + 4), 1, gm_ActiveTownIndex, 0);
		return 0x48;
	}
	if (*p != 1) {
		return 0;
	}
	s = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (e + 0x178), 1, 1, *(int*) (p + 4));
	if (!s) {
		return 0;
	}
	d = gm_LookupSpecialObject(s->type.u16);
	if (d) {
		request.s = (unsigned short*) s;
		request.id = *(int*) (q + 4);
		request.arg = *(int*) (q + 8);
		request.dir = 0;
		request.pad = 0;
		if (gm_UseSpecialObject(e, &request) == 1) {
			if (request.dir == 1) {
				am_Methods[am_METHOD_USE_ALCHEMISTRY_ITEMS].saved_effects[0].value =
					am_Methods[am_METHOD_USE_ALCHEMISTRY_ITEMS].effects[0].value * d[3];
				return 0x1c;
			}
			if (request.dir == -1) {
				am_Methods[am_METHOD_USE_ALCHEMISTRY_ITEMS].saved_effects[0].value =
					am_Methods[am_METHOD_USE_ALCHEMISTRY_ITEMS].effects[0].value * d[3] * -0.5f;
			}
			return 0x1c;
		}
	}
	return 0;
}
