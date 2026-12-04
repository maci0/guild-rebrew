#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#define MEISTER_ID(master) (((ENTITY_SLOT*) (master))->entity_id.u32)
#define MEISTER_FLAGS(master) (((ENTITY_SLOT*) (master))->f_1b4.s32)
#else
#define MEISTER_ID(master) (*(unsigned int*) ((master) + 4))
#define MEISTER_FLAGS(master) (*(int*) ((master) + 0x1b4))
#endif
#include "Develop/DieGildeAddOn/game/object_prototype.h"
// 0x100dc20 is one 0xb00-byte block (owner, light count at +0x18, lights at
// +0x300); declaring it as one struct makes the light copy reload the count
// after each store, as the reference does.

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#pragma pack(push, 1)
// SIZE 0x43
typedef struct {
	unsigned short id;
	char pad2[0x1a];
	int owner;
	char pad20[0x23];
} Slot;

// SIZE 0x41
typedef struct {
	unsigned char kind;
	char pad1[0x40];
} Kind;

// SIZE 0x24d
typedef struct {
	char pad0[0x247];
	unsigned char level;
	char pad248[5];
} Level;
#pragma pack(pop)

#include "Develop/client_types.h"

extern pos14_7f4c00 gm_GameTime;
extern unsigned short *lpObjekteINST;
extern char *lpObjektePROT;
extern int ai_TradeCartCount;
extern unsigned char *lpGebaeudePROT;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int g_100b0f4;
extern float g_100b0e0;
extern int g_100d10c;
extern float g_100d0f4;
extern LightState ai_MeisterDebugState;

char *gm_QueryEntities(int, int, int, int, int, ...);
void gm_TryAutoUpgradeBuildingSlots(char *, char *, int);
void ai_RequestAusbauUpgrade(char *, char *, int);
char *gm_NextEntityQueryMatch(void);
char *he_StartHandlungSearch(int, int, int, int, int);
char *he_fn_Handlung(void);
void ai_MeisterCollectTrans(char *);
void ai_CollectThiefGoodsResources(char *, char *, int);
void ai_MeisterTradeFernEinkauf(char *, char *);
void ai_RebalanceCityStock(char *, char *);

/* ADDRESS: GOLDDE 0x00471ed0 */
void ai_CalcMeisterLager(char *meister)
{
	int flag;
	char *warehouse;
	char *cart;
	HE_ACTION_RECORD* e;
	BUILDING_RECORD* bld;
	Slot *s;
	float f;
	int i;
	unsigned char lvl;

	if ((MEISTER_ID(meister) + (unsigned short) gm_GameTime.b) % 3 == 0) {
		if (MEISTER_FLAGS(meister) & 0x20) {
			return;
		}
		warehouse = gm_QueryEntities(*(int *) (*(char **) (meister + 0x16c) + 0x5d), 2, 6, 0, 0x116);
		if (warehouse == 0) {
			return;
		}
		gm_TryAutoUpgradeBuildingSlots(warehouse, meister, 0x14);
		ai_RequestAusbauUpgrade(warehouse, meister, 0x32);
		flag = 1;
		s = (Slot*) lpObjekteINST;
		for (i = 0; flag && i < 0x5008; s++, i++) {
			if (s->id != 0 && ((OBJECT_PROTOTYPE*) lpObjektePROT)[s->id].kind == 0x1d && s->owner == *(int *) (*(char **) (meister + 0x16c) + 1) &&
			    s->id == 0x136) {
				flag = 0;
			}
		}
		ai_TradeCartCount = 0;
		bld = *(char **) (meister + 0x16c);
		for (cart = gm_QueryEntities(((BUILDING_RECORD*) bld)->f_5d.s32, 3, 6, 4, 0x1d, 3, ((BUILDING_RECORD*) bld)->slot_index.u16); cart != 0;
		     cart = gm_NextEntityQueryMatch()) {
			if (((OBJECT_INSTANCE*) cart)->f_1c.s32 != *(int *) (*(char **) (meister + 0x16c) + 1)) {
				continue;
			}
			for (e = he_StartHandlungSearch(2, 0, 0xb, 3, *(int *) (*(char **) (meister + 0x16c) + 1)); e != 0; e = he_fn_Handlung()) {
				if (((HE_ACTION_RECORD*) e)->f_ac.s32 == ((OBJECT_INSTANCE*) cart)->entity_id.s32) {
					break;
				}
			}
			if (e == 0 && ai_TradeCartCount < 0x10) {
				ai_TradeCartList[ai_TradeCartCount++] = cart;
			}
		}
		if (ai_TradeCartCount == 0) {
			ai_MeisterCollectTrans(meister);
			return;
		}
		MEISTER_FLAGS(meister) |= 0x20;
		ai_CollectThiefGoodsResources(meister, warehouse, flag);
		bld = *(char **) (meister + 0x16c);
		lvl = ((Level*) lpGebaeudePROT)[((BUILDING_RECORD*) bld)->type.u8].level;
		if (lvl == 1) {
			f = ((BUILDING_RECORD*) bld)->f_39 * 1.5625e-05f;
		} else if (lvl == 2) {
			f = ((BUILDING_RECORD*) bld)->f_39 * 7.8125e-06f;
		} else if (lvl == 3) {
			f = ((BUILDING_RECORD*) bld)->f_39 * 3.90625e-06f;
		}
		f = f * 0.5f + 0.25f;
		if (ai_ResourceCount != 0) {
			if (ai_ProductionGoodsCount != 0) {
				if (g_100b0f4 * g_100b0e0 * f > (1.0f - f) * g_100d10c * g_100d0f4) {
					ai_MeisterTradeFernEinkauf(meister, warehouse);
				} else {
					ai_RebalanceCityStock(meister, warehouse);
				}
			} else {
				ai_MeisterTradeFernEinkauf(meister, warehouse);
			}
		} else if (ai_ProductionGoodsCount != 0) {
			ai_RebalanceCityStock(meister, warehouse);
		}
		if (ai_MeisterDebugState.owner == *(char **) (meister + 0x16c)) {
			for (i = 0; ai_MeisterDebugState.count < 4 && i < ai_ResourceCount; i++) {
				ai_MeisterDebugState.lights[ai_MeisterDebugState.count] = ai_ResourceRequests[i];
				ai_MeisterDebugState.count++;
			}
		}
	} else {
		MEISTER_FLAGS(meister) &= ~0x20;
	}
}
