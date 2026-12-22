#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "game_data.h"
extern char* lpObjektePROT;
extern unsigned char g_slot_table[];
typedef struct {
	char x00[0x21];
	unsigned char x21;
	char x22[0x22b];
} BUILDING_LIMIT_VIEW;
BUILDING_RECORD* gm_SearchTable67(int);
unsigned short* gm_QueryEntities(int, int, int, int);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
int gm_GetSeasonTreasury(char*, unsigned char);
float gm_GetSeasonPrice(int, unsigned char);
struct unit;
struct unit* he_StartHandlungSearch(int, ...);
struct unit* he_fn_Handlung(void);

/* ADDRESS: GOLDTL 0x004974e0 */
/* ADDRESS: GOLDDETL 0x00485f60 */
/* ADDRESS: GOLDDE 0x00497af0 */
/* ADDRESS: GOLD 0x00497ae0 */
int ai_StartRaumKaufen(int unused, char* entity, int mode, char* itemReq, char* bldReq)
{
	BUILDING_RECORD* building;
	int amount;
	unsigned short* ent;
	int i;
	char* slot;
	BUILDING_LIMIT_VIEW* limit;

	if (entity[2] == 3) {
		return 0;
	}
	if (mode != 1) {
		return 0;
	}
	if (itemReq[0] != 2) {
		return 0;
	}
	if ((*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*(int*) (itemReq + 4)].kind) != 2) {
		return 0;
	}
	if (bldReq[0] != 4) {
		return 0;
	}
	building = gm_SearchTable67(*(int*) (bldReq + 4));
	if (building == 0) {
		return 0;
	}
	if (building->slot_index.u16 == 0xffff) {
		return 0;
	}
	slot = &g_slot_table[building->slot_index.u16 * 0x21c];
	amount = gm_GetSeasonTreasury(slot, gm_ActiveTownIndex);
	if (*(float*) (itemReq + 0x14) > 0.0f && *(float*) (itemReq + 0x14) < 1.0f) {
		amount = ((float) amount * *(float*) (itemReq + 0x14));
	}
	if (amount < (int) gm_GetSeasonPrice(*(int*) (itemReq + 4), gm_ActiveTownIndex)) {
		return 0;
	}
	i = 0;
	limit = &((BUILDING_LIMIT_VIEW*) lpGebaeudePROT)[building->type.u8];
	ent = gm_QueryEntities(building->object_list_head.s32, 1, 4, 2);
	while (ent != 0) {
		if (*ent != 0xfd) {
			i++;
		}
		ent = (unsigned short*) gm_NextEntityQueryMatch();
	}
	if (i >= limit->x21) {
		return 0;
	}
	ent = (unsigned short*) he_StartHandlungSearch(2, 0, 0x1f, 3, building->entity_id.s32);
	while (ent != 0) {
		i++;
		ent = (unsigned short*) he_fn_Handlung();
	}
	return i < limit->x21 ? 0xe : 0;
}
