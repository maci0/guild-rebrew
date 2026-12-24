/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
/* clang-format on */
typedef struct {
	int who;
	unsigned short op;
} GM_ENTITY_MESSAGE;

/* The handlers read the message through views of their own. */
typedef int (*GM_ENTITY_MESSAGE_HANDLER)();

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;
extern GM_ENTITY_MESSAGE_HANDLER gm_EntityTurnEventHandlers[69];

ENTITY_SLOT* gm_LookupEntityRecordById(int);
/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

extern int gm_LocalPrngState;

__declspec(dllimport) unsigned long __stdcall timeGetTime(void);
void cm_SendCopyEntityData(void*);

/* ADDRESS: GOLDTL 0x004bbbd0 */
/* ADDRESS: GOLDDETL 0x004a9b20 */
/* ADDRESS: GOLDDE 0x004bb6c0 */
int gm_DispatchEntityMessage(GM_ENTITY_MESSAGE* msg)
{
	ENTITY_SLOT* entity;

	if ((*(int*) &gm_GameTime) < 8) {
		return 0;
	}
	if (msg == 0) {
		return -1;
	}
	entity = gm_LookupEntityRecordById(msg->who);
	if (entity == 0 || entity->f_1b1.u8 > 0) {
		return 0x400;
	}
	if (msg->op < 0x45) {
		return gm_EntityTurnEventHandlers[msg->op](msg);
	}
	return -2;
}

/* ADDRESS: GOLD 0x004bb720 */
/* ADDRESS: GOLDTL 0x004bbc30 */
/* ADDRESS: GOLDDETL 0x004a9b80 */
/* ADDRESS: GOLDDE 0x004bb720 */
int gm_SendRandomTurnEvents(int maxExtra, int entityId)
{
	char packet[0xf8];
	int count;
	int i;

	count = gm_NextRandMod(maxExtra + 1);
	gm_LocalPrngState = timeGetTime();
	memset(packet, 0, sizeof(packet));
	packet[4] = 0x42;
	((HE_MESSAGE_HEADER*) packet)->f_8.s32 = entityId;
	((HE_MESSAGE_HEADER*) packet)->f_c.s32 = -1;
	*(pos14_7f4c00*) (packet + 0x28) = (*&gm_GameTime);
	packet[0x36] = 1;
	for (i = 0; i < count; i++) {
		*(short*) (packet + 0x5c) = gm_NextRandMod(0x45);
		*(int*) (packet + 0x58) = entityId;
		cm_SendCopyEntityData(packet);
	}
	return count;
}

/* ADDRESS: GOLDTL 0x004bbce0 */
/* ADDRESS: GOLDDETL 0x004a9c30 */
/* ADDRESS: GOLDDE 0x004bb7d0 */
unsigned int gm_NextRandMod(unsigned int n)
{
	if (n == 0) {
		return 0;
	}
	(*(unsigned int*) &gm_LocalPrngState) = (*(unsigned int*) &gm_LocalPrngState) * 0x41c64e6d + 0x3039;
	return *((unsigned short*) &(*(unsigned int*) &gm_LocalPrngState) + 1) % 0x7fffu % n;
}

int gm_HandleMsgReturnUnsupported(void);
int gm_HandleMsg00DebitWealth(int*);
int gm_HandleMsg01DebitWealth(int*);
int gm_HandleMsg02PayOfficeHolder(int*);
int gm_HandleMsg03DebitWealth(int*);
int gm_HandleMsg04DebitWealth(int*);
int gm_ApplyEntityPercentDebit(void*);
int gm_HandleEntityMsg06(void*);
int gm_ApplyType16PercentDebit(void*);
int gm_HandleMsg0aGrantBonus(void*);
int gm_HandleEntityMsg0c(void*);
int gm_HandleMsg0dGrantBonus(void*);
int gm_HandleMsg0eGrantBonus(int*);
int gm_ApplyEntityPercentCredit(void*);
int gm_ApplyOfficePercentCredit(void*);
int gm_HandleMsg11GrantBonus(int*);
int gm_HandleMsg14FineEntity(int*);
int gm_HandleMsg15BoostFavor(int*);
int gm_HandleMsg16BoostFavor(void*);
int gm_HandleEntityMsg17(void*);
int gm_HandleEntityMsg18(unsigned int*);
int gm_HandleMsg19GrantBonusAndFavor(int*);
int gm_HandleMsg1aDropFavor(int*);
int gm_HandleMsg1bDropFavor(void*);
int gm_HandleStenchFavorLoss(void*);
int gm_HandleDrainWorkerHealthMsg(int*);
int gm_HandleMsg1eDamageWorker(int*);
int gm_HandleMsg1fDrainHealth(int*);
int gm_HandleMsg20SpendActionPts(int*);
int gm_HandleMsg21ModifyHealth(int*);
int gm_SabotageHandlungItem(int*);
int gm_SabotageHandlungShipment(int*);
int gm_HandleMsg24PostHandlungNews(char*);
int gm_HandleMsg24FineWorkshop(void*);
int gm_HandleEntityMsg26(int*);
int gm_HandleMsg27PostTradeNews(int*);
int gm_HandleLostLongDistanceTransport(int*);
int gm_PostRepairBuildingMessage(int*);
int gm_HandleMsg2aSendAction31(void*);
int gm_HandleMsg2cPostWorkerNews(int*);
int gm_HandleMsg2eSendAction4a(int*);
int gm_BoostRandomBuildingLevel(int*);
int gm_HandleMsg30DamageWorker(unsigned short*);
int gm_DamageRandomBuilding(int*);
int gm_HandleMsg32DeductGood(int*);
int gm_HandleMsg33DeductBuildingGood(void*);
int gm_NotifyEntityEventTarget(void*);
int gm_HandleEntityMsg38(int*);
int gm_HandleMsg39DebitWealth(int*);
int gm_HandleMsg3aBoostSkill(int*);
int gm_HandleMsg3bReduceSkill(unsigned short*);
int gm_HandleMsgGrantPercentWealth(void*);
int gm_HandlePostSpouseSeasonMsg(int*);
unsigned int gm_HandleMsg3eGrantBonus(void*);
int gm_HandleMsg3fCheckState(int*);
int gm_HandleMsg40ConsumeSlotBit(int*);
int gm_HandleMsg41ClearSickness(int*);
int gm_HandleMsg42PostNews(int*);
#if !defined(REBREW_GOLDDETL)
int gm_HandleEntityMsg08(void*);
int gm_ApplyWealthPercentDebit(void*);
#endif
#if !defined(REBREW_GOLD)
int gm_HandleDebitPercentMsg(void*);
int gm_HandleMsg0bGrantBonus(void*);
int gm_ApplyWealthPercentCredit(void*);
#endif
#if defined(REBREW_GOLD)
int gm_HandleEntityMsg0b(void*);
int am_RunBuergermeisterUpgrade(void);
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
int gm_HandleLocalTransportTheft(void);
int gm_HandleStaffRiot(void);
int gm_HandleLeisureBuildingStockEvent(void);
int gm_HandleBuildingFireEvent(void);
int gm_HandleMsg43PostNews(void*);
int gm_HandleMsg44PostNews(void*);
#endif
#if defined(REBREW_GOLDDETL)
int he_ShutdownCoreActionHandlers(void);
#endif

/* Handlers of random turn events, by message code. */
/* ADDRESS: GOLDTL 0x006811b8 */
/* ADDRESS: GOLDDETL 0x0062b808 */
/* ADDRESS: GOLD 0x00602550 */
/* ADDRESS: GOLDDE 0x00602570 */
GM_ENTITY_MESSAGE_HANDLER gm_EntityTurnEventHandlers[69] = {
	gm_HandleMsg00DebitWealth,
	gm_HandleMsg01DebitWealth,
	gm_HandleMsg02PayOfficeHolder,
	gm_HandleMsg03DebitWealth,
	gm_HandleMsg04DebitWealth,
	gm_ApplyEntityPercentDebit,
	gm_HandleEntityMsg06,
	gm_ApplyType16PercentDebit,
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
	gm_HandleEntityMsg06,
#else
	gm_HandleEntityMsg08,
#endif
#if defined(REBREW_GOLD)
	gm_HandleEntityMsg08,
#else
	gm_HandleDebitPercentMsg,
#endif
	gm_HandleMsg0aGrantBonus,
#if defined(REBREW_GOLD)
	gm_HandleEntityMsg0b,
#else
	gm_HandleMsg0bGrantBonus,
#endif
	gm_HandleEntityMsg0c,
	gm_HandleMsg0dGrantBonus,
	gm_HandleMsg0eGrantBonus,
	gm_ApplyEntityPercentCredit,
	gm_ApplyOfficePercentCredit,
	gm_HandleMsg11GrantBonus,
#if defined(REBREW_GOLD)
	gm_ApplyWealthPercentDebit,
#else
	gm_ApplyWealthPercentCredit,
#endif
#if defined(REBREW_GOLDDETL)
	gm_ApplyWealthPercentCredit,
#else
	gm_ApplyWealthPercentDebit,
#endif
	gm_HandleMsg14FineEntity,
	gm_HandleMsg15BoostFavor,
	gm_HandleMsg16BoostFavor,
	gm_HandleEntityMsg17,
	gm_HandleEntityMsg18,
	gm_HandleMsg19GrantBonusAndFavor,
	gm_HandleMsg1aDropFavor,
	gm_HandleMsg1bDropFavor,
	gm_HandleStenchFavorLoss,
	gm_HandleDrainWorkerHealthMsg,
	gm_HandleMsg1eDamageWorker,
	gm_HandleMsg1fDrainHealth,
	gm_HandleMsg20SpendActionPts,
	gm_HandleMsg21ModifyHealth,
	gm_SabotageHandlungItem,
	gm_SabotageHandlungShipment,
	gm_HandleMsg24PostHandlungNews,
	gm_HandleMsg24FineWorkshop,
	gm_HandleEntityMsg26,
	gm_HandleMsg27PostTradeNews,
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
	gm_HandleMsgReturnUnsupported,
#else
	gm_HandleLocalTransportTheft,
#endif
	gm_HandleLostLongDistanceTransport,
	gm_PostRepairBuildingMessage,
	gm_HandleMsg2aSendAction31,
	gm_HandleMsg2cPostWorkerNews,
#if defined(REBREW_GOLD)
	am_RunBuergermeisterUpgrade,
#elif defined(REBREW_GOLDDETL)
	he_ShutdownCoreActionHandlers,
#else
	gm_HandleStaffRiot,
#endif
	gm_HandleMsg2eSendAction4a,
	gm_BoostRandomBuildingLevel,
	gm_HandleMsg30DamageWorker,
	gm_DamageRandomBuilding,
	gm_HandleMsg32DeductGood,
	gm_HandleMsg33DeductBuildingGood,
	gm_NotifyEntityEventTarget,
	gm_HandleMsgReturnUnsupported,
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
	gm_HandleMsgReturnUnsupported,
	gm_HandleMsgReturnUnsupported,
#else
	gm_HandleLeisureBuildingStockEvent,
	gm_HandleBuildingFireEvent,
#endif
	gm_HandleEntityMsg38,
	gm_HandleMsg39DebitWealth,
	gm_HandleMsg3aBoostSkill,
	gm_HandleMsg3bReduceSkill,
	gm_HandleMsgGrantPercentWealth,
	gm_HandlePostSpouseSeasonMsg,
	(GM_ENTITY_MESSAGE_HANDLER) gm_HandleMsg3eGrantBonus,
	gm_HandleMsg3fCheckState,
	gm_HandleMsg40ConsumeSlotBit,
	gm_HandleMsg41ClearSickness,
	gm_HandleMsg42PostNews,
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
	gm_HandleMsg42PostNews,
	gm_HandleMsg42PostNews,
#else
	gm_HandleMsg43PostNews,
	gm_HandleMsg44PostNews,
#endif
};
