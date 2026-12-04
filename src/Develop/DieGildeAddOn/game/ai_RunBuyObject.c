#include "Develop/DieGildeAddOn/game/spiel.h"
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
// SIZE 0x18

extern unsigned char gm_ActiveTownIndex;

char* __cdecl gm_FindRecordById(int);
char* __cdecl gm_SearchTable67(int);
char* __cdecl gm_LookupEntityRecordById(int);
float __cdecl gm_GetSeasonPrice(int, unsigned char);

void __cdecl cm_RequestMoveCredits(int, int, unsigned char, int);
int __cdecl cm_SendSellObjekt(int, int, int, int, unsigned char, int);

/* ADDRESS: GOLDTL 0x004973a0 */
/* ADDRESS: GOLDDE 0x00485e40 */
int __cdecl ai_RunBuyObject(int unused, Msg* m, Msg* ev)
{
	char* r;
	OBJECT_INSTANCE* home;
	int id;
	int n;

	id = -1;
	if (ev->type == 1) {
		r = gm_FindRecordById(ev->a);
		if (r == 0) {
			return 0;
		}
		id = *(int*) (r + 2);
	} else if (ev->type == 4) {
		r = gm_SearchTable67(ev->a);
		if (r == 0) {
			return 0;
		}
		id = *(int*) (r + 1);
	} else if (ev->type == 7) {
		r = gm_LookupEntityRecordById(ev->a);
		if (r == 0) {
			return 0;
		}
		id = *(int*) (r + 4);
	}
	if (id == -1) {
		return 0;
	}
	if (m->type != 2) {
		return 0;
	}
	if (m->d == 0x39) {
		n = (int) gm_GetSeasonPrice(m->a, gm_ActiveTownIndex);
		gm_ResolveEntityById(0, (void**) (&home), 0, m->c);
		if (home == 0) {
			return 0;
		}
		cm_RequestMoveCredits(-1, home->entity_id.s32, gm_ActiveTownIndex, n);
		cm_SendSellObjekt(id, -1, m->a, m->b, gm_ActiveTownIndex, 0);
		return 0x39;
	}
	cm_SendSellObjekt(id, -1, m->a, m->b, gm_ActiveTownIndex, (int) gm_GetSeasonPrice(m->a, gm_ActiveTownIndex));
	return 0xb;
}
