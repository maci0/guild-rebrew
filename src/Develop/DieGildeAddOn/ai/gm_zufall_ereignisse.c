/* clang-format off */

#if !defined(REBREW_GOLD)
#define dbl_2_0 dbl_2_0_in_header
#endif
#define timeGetTime timeGetTime_in_header
#include <string.h>
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/command/command.h"

#if !defined(REBREW_GOLD)
#undef dbl_2_0
#endif
#undef timeGetTime
/* clang-format on */

#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct F8 {
	int mask;
	int b;
} F8;

typedef struct {
	char pad_000[0x4];
	int f4;
} GM_MSG1A_ENTITY;

typedef struct {
	char name[0x2f4];
} Dyn;

typedef struct Cmd {
	int handle;
	unsigned short text;
} Cmd;

typedef struct Ent {
	unsigned short id;
	short pad2;
	int handle;
} Ent;

typedef struct Obj {
	char pad0[0xac];
	int home;
	int work;
	int shop;
} Obj;

typedef struct Player {
	char name[0x2f4];
} Player;

typedef struct Req {
	int id;
	unsigned short x4;
} Req;

typedef struct Packet {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x18];
	int x28;
	int x2c;
	int x30;
	short x34;
	unsigned char x36;
	char pad37[0x21];
	int x58;
	char pad5c[0x9c];
} Packet;

typedef struct Kind {
	char pad0[0x231];
	unsigned char slots_a;
	unsigned char slots_b;
	char pad233[0x24d - 0x233];
} Kind;

typedef struct {
	char x0[2];
	char kind;
	char pad3[0x169];
	char* owner;
	char pad170[0xac];
} Ent_gm_BoostRandomBuildingLevel;

typedef struct GM_MSG33_REQUEST {
	int id;
	unsigned short f4;
} GM_MSG33_REQUEST;

#pragma pack(push, 1)
typedef struct Rec {
	char type;
	char pad1[0x40];
} Rec;

#pragma pack(pop)
struct PACKED_DATE_MSG {
	int a;
	int b;
	int c;
};

typedef struct {
	int who;
	unsigned short op;
} GM_ENTITY_MESSAGE;

/* The handlers read the message through views of their own. */
typedef int (*GM_ENTITY_MESSAGE_HANDLER)();

ENTITY_SLOT* gm_LookupEntityRecordById(int id);
unsigned short gm_RandomMod(int n);
void io_FormatTextBuffer(char*, int, ...);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
void he_PostEntityMessage(int, int, char*, int, int, int);
extern char gm_SlotTableKindView[];
int amt_FindOfficeSlotsByKind(int, int, void*);
void* gm_StartFilteredEntitySearch(int, int, int);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
int gm_HasActiveSpecialObject(void*, int);
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
unsigned int gm_FindEntityCandidatesInRange(
	unsigned short* actor,
	unsigned int requestedCount,
	unsigned int* queryFlags,
	float minimumScore,
	float maximumScore,
	unsigned short* outIds
);
void cm_RequestCopyEntityData(int, int, int, int);
unsigned char* gm_AddObjekt(void);
void gm_ModifyHealth(int, int);
int gm_ConvertUnitsToAmount(int a, char b);
char* he_StartHandlungSearch(int, int, int);
char* he_fn_Handlung(void);
char* gm_FindRecordById(int);
int gm_CheckEntityType(char*);
int __ftol(void);
void cm_AppendPacketFieldDelta(int, int, int, char*);
void cm_RequestChangeAttribute(void);
extern pos14_7f4c00 gm_GameTime;
float eval_ObjektPreis2Credits(int, char);
void* gm_QueryEntities(int, int, ...);
void* gm_NextEntityQueryMatch(void);

#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
float gm_CalcEntityFavor(unsigned int firstId, unsigned int secondId, unsigned int flags);
void cm_SendCopyEntityData(Packet*);
char* gm_FindBuildingPrimarySlot(unsigned char*);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, int);
extern unsigned char g_773d75;
int gm_DeductRandomBuildingGood(unsigned short*, int*, float);
void gm_PackGameTime(pos14_7f4c00*, void*);
int gm_ApplyRandomEntityDefect(int*);
int gm_ConsumeRandomEntitySlotBit(char*);
int gm_ClearRandomSicknessBit(char*);
__declspec(dllimport) unsigned long __stdcall timeGetTime(void);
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
int gm_HandleEntityMsg26(int*);
int gm_HandleMsg27PostTradeNews(int*);
int gm_HandleLostLongDistanceTransport(int*);
int gm_PostRepairBuildingMessage(int*);
int gm_HandleMsg2cPostWorkerNews(int*);
int gm_HandleMsg2eSendAction4a(int*);
int gm_BoostRandomBuildingLevel(int*);
int gm_HandleMsg30DamageWorker(unsigned short*);
int gm_DamageRandomBuilding(int*);
int gm_HandleMsg32DeductGood(int*);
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
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
int gm_HandleLocalTransportTheft(void);
int gm_HandleStaffRiot(void);
int gm_HandleLeisureBuildingStockEvent(void);
int gm_HandleBuildingFireEvent(void);
int gm_HandleMsg43PostNews(void*);
int gm_HandleMsg44PostNews(void*);
#endif
int gm_HandleEntityMsg08(void* request);

#if defined(REBREW_GOLD)
void gm_HandleUnusedUpdate(void);
#endif
int gm_HandleMsg24FineWorkshop(Cmd* cmd);
int gm_HandleMsg2aSendAction31(Req* r);
int gm_HandleMsg33DeductBuildingGood(GM_MSG33_REQUEST* request);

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
int gm_LocalPrngState = 0;

/* ADDRESS: GOLD 0x004b6480 */
/* ADDRESS: GOLDTL 0x004b6650 */
/* ADDRESS: GOLDDETL 0x004a48e0 */
/* ADDRESS: GOLDDE 0x004b6480 */
int gm_HandleMsg00DebitWealth(int* a)
{
	char buf[0x100];
	double d;
	ENTITY_SLOT* t;
	int n;

	t = gm_LookupEntityRecordById(a[0]);
	if (t == 0) {
		return 1;
	}
	d = gm_RandomMod(3) + 1.0;
	n = (gm_CalcPersonWealth(t->entity_index.u16) * d * 0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) (a + 1) + 0x12e7, n);
	cm_RequestTransferCurrencyNoKill(a[0], -1, (*(char*) &gm_ActiveTownIndex), n);
	he_PostEntityMessage(
		t->entity_id.s32,
		t->entity_id.s32,
		buf,
		strlen(buf) > 0x100 ? strlen(buf) > 0x100 : 0,
		0x603,
		0
	);
	return 0;
}

/* ADDRESS: GOLDTL 0x004b6740 */
/* ADDRESS: GOLDDETL 0x004a49d0 */
/* ADDRESS: GOLDDE 0x004b6570 */
/* ADDRESS: GOLD 0x004b6570 */
int gm_HandleMsg01DebitWealth(int* noticeRequest)
{
	char buf[0x100];
	ENTITY_SLOT* ent;
	int v;
	int w;
	double d;

	ent = gm_LookupEntityRecordById(*noticeRequest);
	if (ent == 0) {
		return 1;
	}
	if (ent->f_166.u8 == 0xe) {
		return 0x400;
	}
	v = ((int (*)(int)) gm_RandomMod)(3) & 0xffff;
	d = (double) v + 2.0;
	w = gm_CalcPersonWealth(ent->entity_index.s16);
	v = (((double) w * d) * 0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) noticeRequest + 4) + 0x12e7, v);
	cm_RequestTransferCurrencyNoKill(*noticeRequest, -1, gm_ActiveTownIndex, v);
	he_PostEntityMessage(ent->entity_id.s32, ent->entity_id.s32, buf, 0x100 < strlen(buf), 0x603, 0);
	return 0;
}

/* ADDRESS: GOLDTL 0x004b6830 */
/* ADDRESS: GOLDDETL 0x004a4ac0 */
/* ADDRESS: GOLDDE 0x004b6660 */
/* ADDRESS: GOLD 0x004b6660 */
int gm_HandleMsg02PayOfficeHolder(int* request)
{
	unsigned char msg[0x90];
	char buf[0x100];
	ENTITY_SLOT* ent;
	unsigned char* rec;
	unsigned char* s;
	ENTITY_SLOT* hit;
	int i;
	int j;
	int n;
	int r;
	int w;
	int v;
	double d;

	ent = gm_LookupEntityRecordById(*request);
	if (ent == 0) {
		return 1;
	}
	if (ent->f_166.u8 == 0) {
		return 0x400;
	}
	r = amt_GetOfficeGroup(ent->f_166.u8);
	if (r == 0 || r >= 7) {
		return 0x400;
	}
	n = amt_FindOfficeSlotsByKind(r, 6, msg);
	if (n == 0) {
		return 0x400;
	}
	i = 0;
	hit = 0;
	for (; i < n; i++) {
		if (hit != 0) {
			goto found;
		}
		rec = msg + 0xc + i * 0x18;
		if (*(rec + 4) != 3 || *(int*) rec == 0) {
			continue;
		}
		for (j = 0, s = (unsigned char*) &gm_SlotTableKindView; (int) s < ((int) &gm_SlotTableKindView + 0x65400);
			 s += 0x21c, j++) {
			if (*(s + 0x166) != msg[8 + i * 0x18]) {
				continue;
			}
			if (*s != 3 && *s != 4) {
				continue;
			}
			hit = (ENTITY_SLOT*) (gm_EntitySlotTable + j * 0x21c);
			break;
		}
		if (hit != 0) {
			goto found;
		}
	}
	return 0x400;
found:
	v = ((int (*)(int)) gm_RandomMod)(4) & 0xffff;
	d = (double) v + 2.0;
	w = gm_CalcPersonWealth(hit->entity_index.s16);
	v = (((double) w * d) * 0.01);
	io_FormatTextBuffer(
		buf,
		*(unsigned short*) ((char*) request + 4) + 0x12e7,
		hit->entity_index.u16,
		ent->entity_index.u16,
		*(msg + 8 + i * 0x18) + 0x253,
		v
	);
	cm_RequestTransferCurrencyNoKill(*request, hit->entity_id.s32, gm_ActiveTownIndex, v);
	he_PostEntityMessage(*((int*) ent + 1), *((int*) ent + 1), buf, 0x100 < strlen(buf), 0x603, 0);
	return 0;
}

/* ADDRESS: GOLDTL 0x004b6a00 */
/* ADDRESS: GOLDDETL 0x004a4c90 */
/* ADDRESS: GOLDDE 0x004b6830 */
/* ADDRESS: GOLD 0x004b6830 */
int gm_HandleMsg03DebitWealth(int* request)
{
	ENTITY_SLOT* f;
	char buf[0x100];
	double d;
	double t;
	int r;
	int n;

	f = gm_LookupEntityRecordById(request[0]);
	if (f == 0) {
		return 1;
	}
	if (f->f_166.u8 == 0xe) {
		return 0x400;
	}
	r = gm_RandomMod(3);
	d = (double) r + 1.0;
	t = (double) gm_CalcPersonWealth(f->entity_index.u16) * d;
	n = (t * 0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, n);
	cm_RequestTransferCurrencyNoKill(request[0], -1, *(unsigned char*) &gm_ActiveTownIndex, n);
	he_PostEntityMessage(f->entity_id.s32, f->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}

/* ADDRESS: GOLDTL 0x004b6af0 */
/* ADDRESS: GOLDDETL 0x004a4d80 */
/* ADDRESS: GOLDDE 0x004b6920 */
/* ADDRESS: GOLD 0x004b6920 */
int gm_HandleMsg04DebitWealth(int* request)
{
	double d;
	int* ent;
	int v;
	char buf[0x100];

	ent = (int*) gm_LookupEntityRecordById(*request);
	if (!ent) {
		return 1;
	}
	if (gm_MapEntityStatRange(((ENTITY_SLOT*) ent)->occupation_code.u8) == 7) {
		return 0x400;
	}
	v = 0xffff & (gm_RandomMod) (4);
	d = (double) v + 1.0;
	v = ((double) gm_CalcPersonWealth(((ENTITY_SLOT*) ent)->entity_index.s16) * d * 0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, v);
	cm_RequestTransferCurrencyNoKill(*request, -1, gm_ActiveTownIndex, v);
	he_PostEntityMessage(1 [ent], ent[1], buf, 0x100 < strlen(buf), 0x603, 0);
	return 0;
}

/* ADDRESS: GOLDDETL 0x004a4e80 */
/* ADDRESS: GOLDDE 0x004b6a20 */
int gm_ApplyEntityPercentDebit(void* request)
{
	int n;
	double pct;
	char buf[0x100];
	ENTITY_SLOT* entity;
	int amount;
	unsigned int len;

	entity = gm_LookupEntityRecordById(*(int*) request);
	if (entity == 0) {
		return 1;
	}
	n = ((int (*)(int)) gm_RandomMod)(4) & 0xffff;
	pct = (double) n + 2.0;
	n = gm_CalcPersonWealth(entity->entity_index.s16);
	amount = (((double) n * pct) * 0.01);
	io_FormatTextBuffer(
		buf,
		*(unsigned short*) ((char*) request + 4) + 0x12e7,
		(((int (*)(int)) gm_RandomMod)(6) & 0xffff) + 3,
		amount
	);
	cm_RequestTransferCurrencyNoKill(*(int*) request, -1, gm_ActiveTownIndex, amount);
	len = strlen(buf);
	he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, 0x100 < len, 0x603, 0);
	return 0;
}

/* Coefficients follow native operands; helper organization is inferred. */
__inline static int RandomMoneyTransfer(void* request, double increment, double scale)
{
	int n;
	double d;
	char buf[0x100];
	ENTITY_SLOT* entity;
	int amount;
	unsigned int len;

	entity = gm_LookupEntityRecordById(*(int*) request);
	if (entity == 0) {
		return 1;
	}
	n = ((int (*)(int)) gm_RandomMod)(3) & 0xffff;
	d = (double) n + increment;
	n = gm_CalcPersonWealth(entity->entity_index.s16);
	amount = (((double) n * d) * scale);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, amount);
	cm_RequestTransferCurrencyNoKill(*(int*) request, -1, gm_ActiveTownIndex, amount);
	len = strlen(buf);
	he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, 0x100 < len, 0x603, 0);
	return 0;
}

/* ADDRESS: GOLDDETL 0x004a4f70 */
/* ADDRESS: GOLDDE 0x004b6b10 */
int gm_HandleEntityMsg06(void* request)
{
	return RandomMoneyTransfer(request, 1.0, 0.01);
}

/* ADDRESS: GOLD 0x004b6bf0 */
/* ADDRESS: GOLDTL 0x004b6dc0 */
/* ADDRESS: GOLDDETL 0x004a5050 */
/* ADDRESS: GOLDDE 0x004b6bf0 */
int gm_ApplyType16PercentDebit(void* request)
{
	int arr[0xc];
	char buf[0x400];
	int n;
	double d;
	ENTITY_SLOT* p;
	BUILDING_RECORD* e;
	int i;
	int r;
	unsigned int len;

	i = 0;
	p = gm_LookupEntityRecordById(*(int*) request);
	if (p == 0) {
		return 1;
	}
	e = gm_StartFilteredEntitySearch(1, 5, 0x16);
	if (e != 0) {
		while (e != 0) {
			if (i >= 0xc) {
				break;
			}
			arr[i] = e->entity_id.s32;
			i++;
			e = gm_FindNextFilteredEntity();
		}
	}
	if (i == 0) {
		return 0x400;
	}
	{
		gm_StartFilteredEntitySearch(1, 1, arr[((int (*)(int)) gm_RandomMod)(i) & 0xffff]);
		n = ((int (*)(int)) gm_RandomMod)(5) & 0xffff;
		d = (double) n + 2.0;
		n = gm_CalcPersonWealth(p->entity_index.s16);
		r = (((double) n * d) * 0.01);
		io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, r);
		cm_RequestTransferCurrencyNoKill(*(int*) request, -1, gm_ActiveTownIndex, r);
		len = strlen(buf);
		he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, 0x100 < len, 0x603, 0);
		return 0;
	}
	return 0x400;
}

/* ADDRESS: GOLDDE 0x004b6d30 */
int gm_HandleEntityMsg08(void* request)
{
#ifdef REBREW_GOLD
	return RandomMoneyTransfer(request, 2.0, 0.01);
#else
	return RandomMoneyTransfer(request, 1.0, 0.01);
#endif
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x004a5190 */
int gm_HandleDebitPercentMsg(void* noticeRequest)
{
	int n;
	double d;
	char buf[0x100];
	ENTITY_SLOT* p;
	int r;
	unsigned int len;

	p = gm_LookupEntityRecordById(*(int*) noticeRequest);
	if (p == 0) {
		return 1;
	}
	n = ((int (*)(int)) gm_RandomMod)(3) & 0xffff;
	d = (double) n + 2.0;
	n = gm_CalcPersonWealth(p->entity_index.s16);
	r = (((double) n * d) * 0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) noticeRequest + 4) + 0x12e7, r);
	cm_RequestTransferCurrencyNoKill(*(int*) noticeRequest, -1, gm_ActiveTownIndex, r);
	len = strlen(buf);
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, 0x100 < len, 0x603, 0);
	return 0;
}

#endif
/* ADDRESS: GOLDDETL 0x004a5270 */
/* ADDRESS: GOLDDE 0x004b6e10 */
int gm_HandleMsg0aGrantBonus(void* request)
{
	char buf[0x100];
	double d;
	int roll;
	ENTITY_SLOT* p;
	int n;

	p = gm_LookupEntityRecordById(*(int*) request);
	if (p == 0) {
		return 1;
	}
	roll = gm_RandomMod(2);
	d = (double) roll + 1.0;
	n = (((double) gm_CalcPersonWealth(p->entity_index.u16) * d) * 0.0125);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, n);
	cm_RequestTransferCurrencyNoKill(*(int*) request, -1, (*(char*) &gm_ActiveTownIndex), n);
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLDDE 0x004b6ef0 */
int gm_HandleEntityMsg0b(void* request)
{
	return RandomMoneyTransfer(request, 2.0, 1.0 / 120.0);
}

#endif

#if !defined(REBREW_GOLD)
static const double dbl_2_0 = 2.0;

/* ADDRESS: GOLDDETL 0x004a5350 */
int gm_HandleMsg0bGrantBonus(void* request)
{
	char buf[0x100];
	double d;
	int v;
	ENTITY_SLOT* p;
	int n;

	p = gm_LookupEntityRecordById(*(int*) request);
	if (p == 0) {
		return 1;
	}
	v = gm_RandomMod(3);
	d = (double) v + *&dbl_2_0;
	n = (((double) gm_CalcPersonWealth(p->entity_index.u16) * d) * (1.0 / 120.0));
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, n);
	cm_RequestTransferCurrencyNoKill(*(int*) request, -1, *(char*) &gm_ActiveTownIndex, n);
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}

#endif
#if defined(REBREW_GOLD)
#define gm_EntityMessageNoop gm_HandleUnusedUpdate
#endif
#if defined(REBREW_GOLD)
#define gm_HandleUnusedUpdate ((void (*)(void*)) gm_HandleUnusedUpdate)
#endif
#if !defined(REBREW_GOLD)
#define gm_EntityMessageNoop ((void (*)(void*)) gm_EntityMessageNoop)
#endif
#if defined(REBREW_GOLD)
#define gm_HandleUnusedUpdate ((void (*)(void*)) gm_HandleUnusedUpdate)
#endif
/* ADDRESS: GOLDDETL 0x004a5430 */
/* ADDRESS: GOLDDE 0x004b6fd0 */
int gm_HandleEntityMsg0c(void* request)
{
	char buf[0x100];
	double d;
	int v;
	ENTITY_SLOT* p;
	int n;

	p = gm_LookupEntityRecordById(*(int*) request);
	if (p == 0) {
		return 1;
	}
	if (p->f_166.c == 0xe) {
		return 0x400;
	}
	if (gm_HasActiveSpecialObject(p, 0x290) != 0) {
		gm_EntityMessageNoop(p);
		return 0x400;
	}
	v = gm_RandomMod(3);
	d = (double) v + 1.0;
	n = (((double) gm_CalcPersonWealth(p->entity_index.u16) * d) * 0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, n);
	cm_RequestTransferCurrencyNoKill(-1, *(int*) request, (*(char*) &gm_ActiveTownIndex), n);
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}
#if defined(REBREW_GOLD)
#undef gm_HandleUnusedUpdate
#endif
#if !defined(REBREW_GOLD)
#undef gm_EntityMessageNoop
#endif
#if defined(REBREW_GOLD)
#undef gm_HandleUnusedUpdate
#endif
#if defined(REBREW_GOLD)
#undef gm_EntityMessageNoop
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004b70f0 */
/* ADDRESS: GOLDDE 0x004b70f0 */
void gm_HandleUnusedUpdate(void)
{
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004b73a0 */
/* ADDRESS: GOLDDETL 0x004a5550 */
void gm_EntityMessageNoop(void)
{
}

#endif
/* ADDRESS: GOLDDETL 0x004a5560 */
/* ADDRESS: GOLDDE 0x004b7100 */
int gm_HandleMsg0dGrantBonus(void* request)
{
	char buf[0x100];
	double d;
	int v;
	ENTITY_SLOT* entity;
	int n;

	entity = gm_LookupEntityRecordById(*(int*) request);
	if (entity == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(entity, 0x290) != 0) {
		return 0x400;
	}
	v = gm_RandomMod(3);
	d = (double) v + 2.0;
	n = (((double) gm_CalcPersonWealth(entity->entity_index.u16) * d) * 0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, n);
	cm_RequestTransferCurrencyNoKill(-1, *(int*) request, (*(char*) &gm_ActiveTownIndex), n);
	he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}

/* ADDRESS: GOLD 0x004b7200 */
/* ADDRESS: GOLDTL 0x004b74b0 */
/* ADDRESS: GOLDDETL 0x004a5660 */
/* ADDRESS: GOLDDE 0x004b7200 */
int gm_HandleMsg0eGrantBonus(int* request)
{
	char buf[0x100];
	ENTITY_SLOT* entity;
	int amount;

	entity = gm_LookupEntityRecordById(request[0]);
	if (entity == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(entity, 0x290) != 0) {
		return 0x400;
	}
	amount =
		((((unsigned short (*)(unsigned short)) gm_RandomMod)(2) + 1.0) *
		 gm_CalcPersonWealth(entity->entity_index.u16) * 0.01);
	if (amount > gm_CalcPersonWealth(entity->entity_index.u16)) {
		return 0;
	}
	io_FormatTextBuffer(buf, *(unsigned short*) (request + 1) + 0x12e7, amount);
	cm_RequestTransferCurrencyNoKill(-1, request[0], gm_ActiveTownIndex, amount);
	he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}

/* ADDRESS: GOLDDETL 0x004a5770 */
/* ADDRESS: GOLDDE 0x004b7310 */
int gm_ApplyEntityPercentCredit(void* record)
{
	char buf[0x100];
	double pct;
	int roll;
	ENTITY_SLOT* entity;
	int amount;

	entity = gm_LookupEntityRecordById(*(int*) record);
	if (entity == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(entity, 0x290) != 0) {
		return 0x400;
	}
	if (gm_MapEntityStatRange(entity->occupation_code.u8) == 7) {
		return 0x400;
	}
	roll = gm_RandomMod(4);
	pct = (double) roll + 1.0;
	amount = (((double) gm_CalcPersonWealth(entity->entity_index.u16) * pct) * 0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) record + 4) + 0x12e7, amount);
	cm_RequestTransferCurrencyNoKill(-1, *(int*) record, (*(char*) &gm_ActiveTownIndex), amount);
	he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}

/* ADDRESS: GOLDDETL 0x004a5890 */
/* ADDRESS: GOLDDE 0x004b7430 */
int gm_ApplyOfficePercentCredit(void* request)
{
	char buf[0x100];
	double d;
	int v;
	ENTITY_SLOT* entity;
	int amount;

	entity = gm_LookupEntityRecordById(*(int*) request);
	if (entity == 0) {
		return 1;
	}
	if (entity->f_166.c == 0 && entity->grade.c == 0) {
		return 0x400;
	}
	if (gm_HasActiveSpecialObject(entity, 0x290) != 0) {
		return 0x400;
	}
	v = gm_RandomMod(4);
	d = (double) v + 1.0;
	amount = (((double) gm_CalcPersonWealth(entity->entity_index.u16) * d) * 0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, amount);
	cm_RequestTransferCurrencyNoKill(-1, *(int*) request, (*(char*) &gm_ActiveTownIndex), amount);
	he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}

/* Builds a chat line for the owner of the record named by a0. */
/* ADDRESS: GOLDTL 0x004b7800 */
/* ADDRESS: GOLDDETL 0x004a59b0 */
/* ADDRESS: GOLDDE 0x004b7550 */
int gm_HandleMsg11GrantBonus(int* request)
{
	char buf[512];
	char* h;
	char* e;
	int x;
	int y;
	int r;
	int w;
	double d;
	F8 f;

	h = gm_LookupEntityRecordById(*request);
	if (h == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(h, 0x290) != 0) {
		return 0x400;
	}
	f.mask = 0x400000;
	f.b = 0;
	if (((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
			 ai_FindEntityInFavorRange)(h, 6, f, 0, 100.0f, &x) == 0) {
		return 0x400;
	}
	if (gm_ResolveEntityById((void**) &y, 0, 0, x) == 0) {
		return 0x400;
	}
	d = (double) (gm_RandomMod(3) & 0xffff) + 1.0;
	r = ((double) gm_CalcPersonWealth(((ENTITY_SLOT*) h)->entity_index.u16) * d * 0.01);
	w = *(unsigned short*) ((char*) request + 4);
	((int (*)(char*, int, int, int)) io_FormatTextBuffer)(buf, w + 0x12e7, y, r);
	cm_RequestTransferCurrencyNoKill(-1, *request, gm_ActiveTownIndex, r);
	e = (char*) ((ENTITY_SLOT*) h)->entity_id.s32;
	he_PostEntityMessage((int) e, (int) e, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}

#if !defined(REBREW_GOLD)
/* Same constants as gm_ApplyWealthPercentDebit: the two handlers have identical bodies, and the German client folds
   them into one (GOLDDETL 0x4a5b10, O14), so the German addresses are those of the Debit twin. */
/* ADDRESS: GOLDDETL 0x004a5b10 */
int gm_ApplyWealthPercentCredit(void* request)
{
	char buf[0x400];
	double d;
	int roll;
	ENTITY_SLOT* p;
	int n;

	p = gm_LookupEntityRecordById(*(int*) request);
	if (p == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(p, 0x290) != 0) {
		return 0x400;
	}
	roll = gm_RandomMod(2);
	d = (double) roll + 1.0;
	n = (((double) gm_CalcPersonWealth(p->entity_index.u16) * d) * 0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, n);
	cm_RequestTransferCurrencyNoKill(-1, *(int*) request, *(char*) &gm_ActiveTownIndex, n);
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}

#endif

#if !defined(REBREW_GOLDDETL)
/* GOLDDETL 0x004a5b10 is the folded German body of both handlers; bound to gm_ApplyWealthPercentCredit (O14, decisions.md D17). */
/* ADDRESS: GOLDDE 0x004b76b0 */
int gm_ApplyWealthPercentDebit(void* noticeRequest)
{
	char buf[0x400];
	double d;
	int v;
	ENTITY_SLOT* entity;
	int n;

	entity = gm_LookupEntityRecordById(*(int*) noticeRequest);
	if (entity == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(entity, 0x290) != 0) {
		return 0x400;
	}
	v = gm_RandomMod(2);
	d = (double) v + 1.0;
	n = (((double) gm_CalcPersonWealth(entity->entity_index.u16) * d) * 0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) noticeRequest + 4) + 0x12e7, n);
	cm_RequestTransferCurrencyNoKill(-1, *(int*) noticeRequest, *(char*) &gm_ActiveTownIndex, n);
	he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}

#endif
/* ADDRESS: GOLD 0x004b77b0 */
/* ADDRESS: GOLDTL 0x004b7b60 */
/* ADDRESS: GOLDDETL 0x004a5c10 */
/* ADDRESS: GOLDDE 0x004b77b0 */
int gm_HandleMsg14FineEntity(int* request)
{
	char buf[0x400];
	ENTITY_SLOT* entity;
	int fineAmount;

	entity = gm_LookupEntityRecordById(request[0]);
	if (entity == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(entity, 0x290) != 0) {
		return 0x400;
	}
	fineAmount =
		((((unsigned short (*)(unsigned short)) gm_RandomMod)(3) + 1.0) *
		 gm_CalcPersonWealth(entity->entity_index.u16) * 0.01);
	io_FormatTextBuffer(
		buf,
		*(unsigned short*) (request + 1) + 0x12e7,
		((unsigned short (*)(unsigned short)) gm_RandomMod)(0xf) + 2,
		fineAmount
	);
	cm_RequestTransferCurrencyNoKill(-1, request[0], gm_ActiveTownIndex, fineAmount);
	he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}

/* ADDRESS: GOLD 0x004b78c0 */
/* ADDRESS: GOLDTL 0x004b7c70 */
/* ADDRESS: GOLDDETL 0x004a5d20 */
/* ADDRESS: GOLDDE 0x004b78c0 */
int gm_HandleMsg15BoostFavor(int* request)
{
	int frame[2];
	char text[0x400];
	int* ent;
	ENTITY_SLOT* slot;
	int id;
	int code;

	ent = (int*) gm_LookupEntityRecordById(*request);
	if (ent == 0) {
		return 1;
	}
	frame[1] = 0x600c00;
	if (gm_FindEntityCandidatesInRange(ent, 1, &frame[1], 0.0f, 100.0f, &frame[0]) == 0) {
		return 0x400;
	}
	slot = (ENTITY_SLOT*) ((int) &gm_EntitySlotTable + (frame[0] & 0xffff) * 0x21c);
	code = (((int (*)(int)) gm_RandomMod)(4) & 0xffff) * 2 + 4;
	cm_RequestCopyEntityData(ent[1], slot->entity_id.s32, code, 1);
	id = slot->entity_index.u16;
	io_FormatTextBuffer(text, *(unsigned short*) ((char*) request + 4) + 0x12e7, id, id);
	he_PostEntityMessage(ent[1], ent[1], text, 0x100 < strlen(text), 0x603, 0);
	return 0;
}

/* ADDRESS: GOLDDETL 0x004a5e20 */
/* ADDRESS: GOLDDE 0x004b79c0 */
int gm_HandleMsg16BoostFavor(void* request)
{
	char buf[0x400];
	int d2;
	unsigned short w1;
	ENTITY_SLOT* p;
	ENTITY_SLOT* e;
	int n;

	p = gm_LookupEntityRecordById(*(int*) request);
	if (p == 0) {
		return 1;
	}
	d2 = 0x600c00;
	if (gm_FindEntityCandidatesInRange(p, 1, &d2, 33.0f, 100.0f, &w1) == 0) {
		return 0x400;
	}
	e = (void*) ((int) gm_EntitySlotTable + 540 * w1);
	n = 2 * gm_RandomMod(5) + 6;
	cm_RequestCopyEntityData(p->entity_id.s32, e->entity_id.s32, n, 1);
	io_FormatTextBuffer(
		buf,
		*(unsigned short*) ((char*) request + 4) + 0x12e7,
		e->entity_index.u16,
		e->entity_index.u16
	);
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}

/* ADDRESS: GOLDDETL 0x004a5f20 */
/* ADDRESS: GOLDDE 0x004b7ac0 */
int gm_HandleEntityMsg17(void* request)
{
	char buf[0x400];
	int d2;
	unsigned short w1;
	ENTITY_SLOT* p;
	ENTITY_SLOT* e;
	int n;

	p = gm_LookupEntityRecordById(*(int*) request);
	if (p == 0) {
		return 1;
	}
	d2 = 0x600c01;
	if (gm_FindEntityCandidatesInRange(p, 1, &d2, 33.0f, 100.0f, &w1) == 0) {
		return 0x400;
	}
	e = (void*) ((int) ((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[w1]));
	n = 2 * gm_RandomMod(7) + 6;
	cm_RequestCopyEntityData(p->entity_id.s32, e->entity_id.s32, n, 1);
	io_FormatTextBuffer(
		buf,
		*(unsigned short*) ((char*) request + 4) + 0x12e7,
		e->entity_index.u16,
		e->entity_index.u16
	);
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}

/* Collects the entity ids in the given building's filter chain, drops repeats, emits the rest and
 * announces the building's road segment. */
/* ADDRESS: GOLDTL 0x004b7f70 */
/* ADDRESS: GOLD 0x004b7bc0 */
/* ADDRESS: GOLDDETL 0x004a6020 */
/* ADDRESS: GOLDDE 0x004b7bc0 */
int gm_HandleEntityMsg18(unsigned int* request)
{
	ENTITY_SLOT* ent;
	int r;
	int ids[16];
	char buf[0x400];
	int cnt;
	int i;
	int m;
	int id;
	int n;
	int v;
	double d;

	cnt = 0;
	ent = gm_LookupEntityRecordById(*request);
	if (ent == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(ent, 0x290) != 0) {
		return 0x400;
	}
	n = (int) gm_StartFilteredEntitySearch(1, 5, 7);
	if (n != 0) {
		do {
			if (cnt >= 0x10) {
				break;
			}
			if (*(unsigned short*) ((char*) n + 0x27) != 0xffff) {
				ids[cnt] = *(int*) ((*(unsigned short*) ((char*) n + 0x27) & 0xffff) * 0x21c + (int) &gm_EntityIdField);
				cnt += 1;
			}
			n = (int) gm_FindNextFilteredEntity();
		} while (n != 0);
	}
	if (cnt == 0) {
		return 0x400;
	}
	for (i = 0; i < cnt - 1; i++) {
		for (m = i + 1; m < cnt; m++) {
			if (ids[i] == ids[m]) {
				ids[m] = -1;
			}
		}
	}
	for (i = 0; i < cnt; i++) {
		id = ids[i];
		if (id != -1) {
			r = gm_RandomMod(4) * 2 + 6;
			cm_RequestCopyEntityData(ent->entity_id.s32, id, r, 1);
		}
	}
	v = gm_RandomMod(4);
	d = (double) v + 2.0;
	n = (((double) gm_CalcPersonWealth(ent->entity_index.u16) * d) * 0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, n);
	he_PostEntityMessage(ent->entity_id.s32, ent->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	cm_RequestTransferCurrencyNoKill(-1, *(int*) request, gm_ActiveTownIndex, n);
	return 0;
}

/* ADDRESS: GOLDTL 0x004b8130 */
/* ADDRESS: GOLD 0x004b7d80 */
/* ADDRESS: GOLDDETL 0x004a61e0 */
/* ADDRESS: GOLDDE 0x004b7d80 */
int gm_HandleMsg19GrantBonusAndFavor(int* request)
{
	char buf[0x400];
	ENTITY_SLOT* rec;
	int i;
	int key;

	int mode;
	int v;
	int t;
	double d;
	int r;

	rec = (ENTITY_SLOT*) gm_LookupEntityRecordById(request[0]);
	if (rec == 0) {
		return 1;
	}
	if (rec->grade.u8 < 0x1e || rec->grade.u8 > 0x21) {
		return 0x400;
	}
	key = gm_MapEntityStatRange(rec->occupation_code.u8);
	if (key == 0) {
		return 0x400;
	}
	if (gm_HasActiveSpecialObject((unsigned short*) rec, 0x290) != 0) {
		return 0x400;
	}
	for (i = (int) &gm_SlotTableKindView; i < ((int) &gm_SlotTableKindView + 0x65400); i += 0x21c) {
		if (*(char*) i == 6 || *(char*) i == 7) {
			continue;
		}
		if (key != gm_MapEntityStatRange(*(unsigned char*) (i + 0x162))) {
			continue;
		}
		cm_RequestCopyEntityData(
			rec->entity_id.s32,
			*(int*) (i + 2),
			(((int (*)(int)) gm_RandomMod)(8) & 0xffff) + 1,
			1
		);
	}
	t = ((int (*)(int)) gm_RandomMod)(4) & 0xffff;
	d = (double) t + 1.0;
	v = gm_CalcPersonWealth(rec->entity_index.u16);
	r = (0.01 * ((double) v * d));
	cm_RequestTransferCurrencyNoKill(-1, request[0], gm_ActiveTownIndex, r);
	if (rec->grade.u8 == 0x1e) {
		mode = 0;
	}
	else if (rec->grade.u8 == 0x1f) {
		mode = 1;
	}
	else if (rec->grade.u8 == 0x20) {
		mode = 2;
	}
	else if (rec->grade.u8 == 0x21) {
		mode = 3;
	}
	else {
		return 0x400;
	}
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, mode + 0x2a3, r);
	he_PostEntityMessage(rec->entity_id.s32, rec->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}

/* ADDRESS: GOLDTL 0x004b82f0 */
/* ADDRESS: GOLD 0x004b7f40 */
/* ADDRESS: GOLDDETL 0x004a63a0 */
/* ADDRESS: GOLDDE 0x004b7f40 */
int gm_HandleMsg1aDropFavor(int* obj)
{
	int a;
	int b;
	char buf[0x400];
	GM_MSG1A_ENTITY* h;
	ENTITY_SLOT* t;
	char* s;
	int type;
	int r;
	int neg;
	int clamp;

	h = (GM_MSG1A_ENTITY*) gm_LookupEntityRecordById(obj[0]);
	if (h == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject((char*) h, 0x290) != 0) {
		return 0x400;
	}
	b = 0x600c00;
	if (((int (*)(char*, int, int*, int, float, int*))
			 gm_FindEntityCandidatesInRange)((char*) h, 1, &b, 0, 100.0f, &a) == 0) {
		return 0x400;
	}
	type = a & 0xffff;
	t = (ENTITY_SLOT*) ((int) &gm_EntitySlotTable + type * 0x21c);
	r = ((int (*)(unsigned short)) gm_RandomMod)(5) & 0xffff;
	neg = r * 2 + 6;
	cm_RequestCopyEntityData(h->f4, t->entity_id.s32, -neg, 1);
	s = buf;
	io_FormatTextBuffer(
		s,
		*(unsigned short*) ((char*) obj + 4) + 0x12e7,
		t->entity_index.u16,
		t->entity_index.u16,
		t->entity_index.u16
	);
	clamp = strlen(s) > 0x100;
	he_PostEntityMessage(h->f4, h->f4, s, clamp, 0x603, 0);
	return 0;
}

/* ADDRESS: GOLD 0x004b8060 */
/* ADDRESS: GOLDTL 0x004b8410 */
/* ADDRESS: GOLDDETL 0x004a64c0 */
/* ADDRESS: GOLDDE 0x004b8060 */
int gm_HandleMsg1bDropFavor(void* request)
{
	char buf[0x400];
	int mask;
	unsigned short index;
	ENTITY_SLOT* entity;
	ENTITY_SLOT* target;
	int delta;

	entity = gm_LookupEntityRecordById(*(int*) request);
	if (entity == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(entity, 0x290) != 0) {
		return 0x400;
	}
	mask = 0x600c00;
	if (gm_FindEntityCandidatesInRange(entity, 1, &mask, 0.0f, 100.0f, &index) == 0) {
		return 0x400;
	}
	target = (void*) (gm_EntitySlotTable + 540 * index);
	if (target == 0) {
		return 0x400;
	}
	delta = 2 * gm_RandomMod(0xf) + 10;
	cm_RequestCopyEntityData(entity->entity_id.s32, target->entity_id.s32, -delta, 1);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, target->entity_index.u16);
	he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}

/* ADDRESS: GOLD 0x004b81a0 */
/* ADDRESS: GOLDTL 0x004b8550 */
/* ADDRESS: GOLDDETL 0x004a6600 */
/* ADDRESS: GOLDDE 0x004b81a0 */
int gm_HandleStenchFavorLoss(void* a1)
{
	char buf[0x400];
	int d2;
	unsigned short w1;
	ENTITY_SLOT* actor;
	ENTITY_SLOT* target;
	int n;

	actor = gm_LookupEntityRecordById(*(int*) a1);
	if (actor == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(actor, 0x290) != 0) {
		return 0x400;
	}
	d2 = 0x600c00;
	if (gm_FindEntityCandidatesInRange(actor, 1, &d2, 0.0f, 100.0f, &w1) == 0) {
		return 0x400;
	}
	target = (void*) (((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[w1]));
	n = 2 * gm_RandomMod(8) + 4;
	cm_RequestCopyEntityData(actor->entity_id.s32, target->entity_id.s32, -n, 1);
	io_FormatTextBuffer(
		buf,
		*(unsigned short*) ((char*) a1 + 4) + 0x12e7,
		target->entity_index.u16,
		target->entity_index.u16
	);
	he_PostEntityMessage(actor->entity_id.s32, actor->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}

/* ADDRESS: GOLD 0x004b82c0 */
/* ADDRESS: GOLDTL 0x004b8670 */
/* ADDRESS: GOLDDETL 0x004a6720 */
/* ADDRESS: GOLDDE 0x004b82c0 */
int gm_HandleDrainWorkerHealthMsg(int* input)
{
	char* ents[8];
	char buf[0x200];
	ENTITY_SLOT* e;
	unsigned char* it;
	char* chosen;
	char* sel;
	ENTITY_SLOT* rec;
	int n;
	int m;
	int k;
	int i;
	int a;
	int b;

	n = 0;
	sel = 0;
	e = (ENTITY_SLOT*) gm_LookupEntityRecordById(input[0]);
	if (e == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(e, 0x290) != 0) {
		return 0x400;
	}
	for (it = gm_StartFilteredEntitySearch(1, 3, e->entity_index.u16); it != 0 && n < 8;
		 it = gm_FindNextFilteredEntity()) {
		k = gm_GetBuildingTypeCategory(it[0]);
		if (k == 1 || k == 2) {
			ents[n++] = (char*) it;
		}
	}
	if (n == 0) {
		return 0x400;
	}
	m = 0;
	chosen = ents[((unsigned short (*)(unsigned short)) gm_RandomMod)(n)];
	for (i = 0; i < 768; i++) {
		if (m >= 6) {
			break;
		}
		rec = ((ENTITY_SLOT*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]);
		if (rec->entity_state.u8 != 0xffff && rec->home_building.p == chosen && rec->role_id.c != 0) {
			ents[m++] = (char*) rec;
		}
	}
	if (m != 0) {
		sel = ents[((unsigned short (*)(unsigned short)) gm_RandomMod)(m)];
	}
	if (chosen == 0 || sel == 0) {
		return 0x400;
	}
	if (((unsigned short (*)(unsigned short)) gm_RandomMod)(2) != 0) {
		io_FormatTextBuffer(
			buf,
			*(unsigned short*) (input + 1) + 0x12e7,
			chosen,
			(sel[9] != 0 ? 0x230 : 0x20d) + *(unsigned char*) (sel + 0x165),
			*(unsigned short*) sel
		);
		he_PostEntityMessage(e->entity_id.s32, e->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
		a = (*(float*) (sel + 0x1c) * 0.3);
		b = (*(float*) (sel + 0x1c) * 0.1);
		gm_ApplyEntityHealthDelta(
			*(unsigned short*) sel,
			-(((unsigned short (*)(unsigned short)) gm_RandomMod)(a) + b)
		);
	}
	return 0;
}

/* ADDRESS: GOLD 0x004b84b0 */
/* ADDRESS: GOLDTL 0x004b8860 */
/* ADDRESS: GOLDDETL 0x004a6910 */
/* ADDRESS: GOLDDE 0x004b84b0 */
int gm_HandleMsg1eDamageWorker(int* request)
{
	char* ents[8];
	char buf[0x200];
	ENTITY_SLOT* e;
	unsigned char* it;
	char* chosen;
	char* sel;
	char* rec;
	int n;
	int m;
	int k;
	int i;
	int selectedIndex;
	int otherIndex;

	n = 0;
	sel = 0;
	e = (ENTITY_SLOT*) gm_LookupEntityRecordById(request[0]);
	if (e == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(e, 0x290) != 0) {
		return 0x400;
	}
	for (it = gm_StartFilteredEntitySearch(1, 3, e->entity_index.u16); it != 0 && n < 8;
		 it = (unsigned char*) gm_FindNextFilteredEntity()) {
		k = gm_GetBuildingTypeCategory(it[0]);
		if (k == 1 || k == 2) {
			ents[n++] = (char*) it;
		}
	}
	if (n == 0) {
		return 0x400;
	}
	m = 0;
	chosen = ents[((unsigned short (*)(unsigned short)) gm_RandomMod)(n)];
	for (i = 0; i < 768; i++) {
		if (m >= 6) {
			break;
		}
		rec = ((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]);
		if (*&((ENTITY_RECORD_VIEW*) rec)->entity_type != 0xffff && ((ENTITY_SLOT*) rec)->home_building.p == chosen &&
			(*(char*) &((ENTITY_RECORD_VIEW*) rec)->active) != 0) {
			ents[m++] = rec;
		}
	}
	if (m > 2) {
		selectedIndex = ((unsigned short (*)(unsigned short)) gm_RandomMod)(m);
		sel = ents[selectedIndex];
		otherIndex = ((unsigned short (*)(unsigned short)) gm_RandomMod)(m);
		while (otherIndex == selectedIndex) {
			otherIndex = ((unsigned short (*)(unsigned short)) gm_RandomMod)(m);
		}
	}
	if (chosen == 0 || sel == 0) {
		return 0x400;
	}
	if (((unsigned short (*)(unsigned short)) gm_RandomMod)(2) != 0) {
		io_FormatTextBuffer(
			buf,
			*(unsigned short*) (request + 1) + 0x12e7,
			chosen,
			(sel[9] != 0 ? 0x230 : 0x20d) + *(unsigned char*) (sel + 0x165),
			*(unsigned short*) sel,
			*(unsigned short*) sel
		);
		he_PostEntityMessage(e->entity_id.s32, e->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
		gm_ApplyEntityHealthDelta(*(unsigned short*) sel, -(*(float*) (sel + 0x1c) + 1.0f));
	}
	return 0;
}

/* ADDRESS: GOLD 0x004b86c0 */
/* ADDRESS: GOLDTL 0x004b8a70 */
/* ADDRESS: GOLDDETL 0x004a6b20 */
/* ADDRESS: GOLDDE 0x004b86c0 */
int gm_HandleMsg1fDrainHealth(int* request)
{
	char* ents[8];
	char buf[0x200];
	ENTITY_SLOT* e;
	unsigned char* it;
	char* chosen;
	ENTITY_SLOT* rec;
	int n;
	int k;
	int i;
	int found;
	int a;
	int b;

	n = 0;
	e = (ENTITY_SLOT*) gm_LookupEntityRecordById(request[0]);
	if (e == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(e, 0x290) != 0) {
		return 0x400;
	}
	for (it = gm_StartFilteredEntitySearch(1, 3, e->entity_index.u16); it != 0 && n < 8;
		 it = gm_FindNextFilteredEntity()) {
		k = gm_GetBuildingTypeCategory(it[0]);
		if (k == 1 || k == 2) {
			ents[n++] = (char*) it;
		}
	}
	if (n == 0) {
		return 0x400;
	}
	found = -1;
	chosen = ents[((unsigned short (*)(unsigned short)) gm_RandomMod)(n)];
	for (i = 0; i < 768; i++) {
		rec = ((ENTITY_SLOT*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]);
		if (rec->entity_state.u8 != 0xffff && rec->home_building.p == chosen && rec->role_id.c != 0) {
			found = i;
		}
	}
	if (found == -1 || chosen == 0) {
		return 0x400;
	}
	if (((unsigned short (*)(unsigned short)) gm_RandomMod)(2) != 0) {
		io_FormatTextBuffer(buf, *(unsigned short*) (request + 1) + 0x12e7, chosen);
		he_PostEntityMessage(e->entity_id.s32, e->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
		a = (e->scale.f32 * 0.25);
		b = (e->scale.f32 * 0.05);
		gm_ApplyEntityHealthDelta(e->entity_index.u16, -(((unsigned short (*)(unsigned short)) gm_RandomMod)(a) + b));
	}
	return 0;
}

/* ADDRESS: GOLD 0x004b8870 */
/* ADDRESS: GOLDTL 0x004b8c20 */
/* ADDRESS: GOLDDETL 0x004a6cd0 */
/* ADDRESS: GOLDDE 0x004b8870 */
int gm_HandleMsg20SpendActionPts(int* request)
{
	char buf[0x200];
	ENTITY_SLOT* e;
	int n;

	n = ((unsigned short (*)(unsigned short)) gm_RandomMod)(3) + 2;
	e = gm_LookupEntityRecordById(request[0]);
	if (e == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(e, 0x290) != 0) {
		return 0x400;
	}
	if (e->f_194.s32 < n) {
		return 0x400;
	}
	io_FormatTextBuffer(buf, *(unsigned short*) (request + 1) + 0x12e7, n);
	he_PostEntityMessage(e->entity_id.s32, e->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	gm_ModifyHealth(e->entity_id.s32, -n);
	return 0;
}

/* ADDRESS: GOLDTL 0x004b8d00 */
/* ADDRESS: GOLDDETL 0x004a6db0 */
/* ADDRESS: GOLDDE 0x004b8950 */
/* ADDRESS: GOLD 0x004b8950 */
int gm_HandleMsg21ModifyHealth(int* request)
{
	char buf[0x200];
	ENTITY_SLOT* p;
	int n;

	p = gm_LookupEntityRecordById(*request);
	if (p == 0) {
		return 1;
	}
	io_FormatTextBuffer(
		buf,
		0x12e7 + *(unsigned short*) ((char*) request + 4),
		gm_ConvertUnitsToAmount(1, gm_ActiveTownIndex),
		n = gm_RandomMod(3) + 3
	);
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	gm_ModifyHealth(p->entity_id.s32, n);
	return 0;
}

/* ADDRESS: GOLDDETL 0x004a6e70 */
/* ADDRESS: GOLD 0x004b8a10 */
/* ADDRESS: GOLDDE 0x004b8a10 */
int gm_SabotageHandlungItem(int* msg)
{
	char val;
	char* b;
	char* a;
	char* recs[8];
	char* ents[8];
	char buf[0x200];
	ENTITY_SLOT* p;
	char* e;
	char* r;
	int n;
	int k;

	n = 0;
	p = (ENTITY_SLOT*) gm_LookupEntityRecordById(*msg);
	if (p == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject((char*) p, 0x290) != 0) {
		return 0x400;
	}
	for (e = he_StartHandlungSearch(1, 0, 0xf); e != 0 && n < 8; e = he_fn_Handlung()) {
		r = gm_FindRecordById(*(int*) (e + 0xac));
		if (r != 0 && *(int*) (r + 0xa) == p->entity_index.u16) {
			gm_ResolveEntityById((void**) (&a), 0, 0, *(int*) (e + 0xb4));
			gm_ResolveEntityById((void**) (&b), 0, 0, *(int*) (e + 0xb0));
			if ((a != 0 && gm_CheckEntityType(a) != 0) || (b != 0 && gm_CheckEntityType(b) != 0)) {
				if ((b != 0 && a != 0 && *b == 0x47) || *a == 0x47) {
					ents[n] = e;
					recs[n] = r;
					n++;
				}
			}
		}
	}
	if (n == 0) {
		return 0x400;
	}
	k = gm_RandomMod(n);
	e = ents[k];
	r = recs[k];
	gm_ResolveEntityById((void**) (&b), 0, 0, *(int*) (e + 0xb0));
	gm_ResolveEntityById((void**) (&a), 0, 0, *(int*) (e + 0xb4));
	val = (*(unsigned char*) (r + 0x12) * ((gm_RandomMod(0x23) + 0x3c) * 0.01f));
	cm_BeginPacketFieldDelta(r, *(int*) (r + 2));
	cm_AppendPacketFieldDelta(1, 1, 0x12, &val);
	cm_RequestChangeAttribute();
	if (*b == 0x47) {
		io_FormatTextBuffer(
			buf,
			*(unsigned short*) ((char*) msg + 4) + 0x12e7,
			((Dyn*) gm_TownTable)[((BUILDING_RECORD*) b)->f_65.s32].name,
			((Dyn*) gm_TownTable)[0].name
		);
	}
	else {
		io_FormatTextBuffer(
			buf,
			*(unsigned short*) ((char*) msg + 4) + 0x12e7,
			((Dyn*) gm_TownTable)[0].name,
			((Dyn*) gm_TownTable)[((BUILDING_RECORD*) a)->f_65.s32].name
		);
	}
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}

/* ADDRESS: GOLDTL 0x004b9030 */
/* ADDRESS: GOLD 0x004b8c80 */
/* ADDRESS: GOLDDETL 0x004a70e0 */
/* ADDRESS: GOLDDE 0x004b8c80 */
int gm_SabotageHandlungShipment(int* msg)
{
	char* a;
	char* b;
	int total;
	ENTITY_SLOT* victim;
	char* recs[8];
	char* ents[8];
	char buf[0x200];
	char* task;
	char* item;
	OBJECT_INSTANCE* cargo;

	int n;
	int k;

	n = 0;
	victim = (ENTITY_SLOT*) gm_LookupEntityRecordById(*msg);
	if (victim == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject((char*) victim, 0x290) != 0) {
		return 0x400;
	}
	for (task = he_StartHandlungSearch(1, 0, 0xf); task != 0 && n < 8; task = he_fn_Handlung()) {
		item = (char*) gm_FindRecordById(*(int*) (task + 0xac));
		if (item != 0 && *(int*) (item + 0xa) == victim->entity_index.u16) {
			gm_ResolveEntityById((void**) (&a), 0, 0, *(int*) (task + 0xb4));
			gm_ResolveEntityById((void**) (&b), 0, 0, *(int*) (task + 0xb0));
			if ((a != 0 && gm_CheckEntityType(a) != 0) || (b != 0 && gm_CheckEntityType(b) != 0)) {
				if ((b != 0 && a != 0 && *b == 0x47) || *a == 0x47) {
					ents[n] = task;
					recs[n] = item;
					n++;
				}
			}
		}
	}
	if (n == 0) {
		return 0x400;
	}
	k = gm_RandomMod(n);
	task = ents[k];
	item = recs[k];
	total = eval_ObjektPreis2Credits(*(unsigned short*) item, item[0x12]);

	cargo = gm_QueryEntities(*(int*) (item + 0x14), 2, 5, 6);
	while (cargo != 0) {
		total = (eval_ObjektPreis2Credits(cargo->type.u16, item[0x12]) * cargo->quantity + total);

		cargo = gm_NextEntityQueryMatch();
	}
	*(pos14_7f4c00*) (task + 0x52) = gm_GameTime;
	cm_SendRemoveLinkedObject(-1, -1, *(int*) (item + 2));
	((void (*)(int, void*)) cm_SendSetHE)(-1, task);
	gm_ResolveEntityById((void**) (&b), 0, 0, *(int*) (task + 0xb0));
	gm_ResolveEntityById((void**) (&a), 0, 0, *(int*) (task + 0xb4));
	if (b != 0 && a != 0) {
		if (*b == 0x47) {
			io_FormatTextBuffer(
				buf,
				*(unsigned short*) (msg + 1) + 0x12e7,
				((Dyn*) gm_TownTable)[((BUILDING_RECORD*) b)->f_65.s32].name,
				((Dyn*) gm_TownTable)[0].name,
				total
			);
		}
		else {
			io_FormatTextBuffer(
				buf,
				*(unsigned short*) (msg + 1) + 0x12e7,
				((Dyn*) gm_TownTable)[0].name,
				((Dyn*) gm_TownTable)[((BUILDING_RECORD*) a)->f_65.s32].name,
				total
			);
		}
		he_PostEntityMessage(victim->entity_id.s32, victim->entity_id.s32, buf, strlen(buf) > 0x100, 0x5ef, 0);
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004b9320 */
/* ADDRESS: GOLD 0x004b8f70 */
/* ADDRESS: GOLDDETL 0x004a73d0 */
/* ADDRESS: GOLDDE 0x004b8f70 */
int gm_HandleMsg24PostHandlungNews(char* request)
{
	ENTITY_SLOT* e;
	HE_ACTION_RECORD* it;
	char* obj;
	char* o1;
	char* o2;

	char buf[0x800];
	int ids[8];
	char* cand[8];
	int resolved_first_participant;
	int resolved_second_participant;
	int resolvedObject;
	int n;
	int r;
	int k;
	int len;

	n = 0;
	e = gm_LookupEntityRecordById(*(int*) request);
	if (e == 0) {
		return 1;
	}

	it = he_StartHandlungSearch(1, 0, 0xf);
	while (it != 0) {
		if (n >= 8) {
			break;
		}
		gm_ResolveEntityById(0, &resolvedObject, 0, it->f_ac.s32);
		obj = (char*) resolvedObject;
		if (obj != 0 && *(int*) (obj + 0xa) == e->entity_index.u16) {
			gm_ResolveEntityById(&resolved_second_participant, 0, 0, it->f_b4.s32);
			gm_ResolveEntityById(&resolved_first_participant, 0, 0, it->f_b0);
			if ((resolved_second_participant != 0 && gm_CheckEntityType((char*) resolved_second_participant) != 0) ||
				(resolved_first_participant != 0 && gm_CheckEntityType((char*) resolved_first_participant) != 0)) {
				if ((*(char*) resolved_first_participant == 0x47) || *(char*) resolved_second_participant == 0x47) {
					cand[n] = (char*) it;
					ids[n] = resolvedObject;
					n++;
				}
			}
		}
		it = he_fn_Handlung();
	}
	if (n == 0) {
		return 0x400;
	}
	r = (int) gm_RandomMod(n) & 0xffff;
	obj = cand[r];
	resolvedObject = ids[r];
	gm_ResolveEntityById(&resolved_first_participant, 0, 0, *(int*) (obj + 0xb0));
	gm_ResolveEntityById(&resolved_second_participant, 0, 0, *(int*) (obj + 0xb4));
	o1 = (char*) resolved_first_participant;
	o2 = (char*) resolved_second_participant;
	if (*o1 == 0x47) {
		k = *(int*) (o1 + 0x65);
		io_FormatTextBuffer(
			buf,
			*(unsigned short*) (request + 4) + 0x12e7,
			gm_TownTable + ((k << 6) - k) * 3 * 4,
			gm_TownTable,
			gm_TownTable
		);
	}
	else {
		k = *(int*) (o2 + 0x65);
		io_FormatTextBuffer(
			buf,
			*(unsigned short*) (request + 4) + 0x12e7,
			gm_TownTable,
			gm_TownTable + ((k << 6) - k) * 3 * 4,
			gm_TownTable + ((k << 6) - k) * 3 * 4
		);
	}
	len = strlen(buf);
	he_PostEntityMessage(e->entity_id.s32, e->entity_id.s32, buf, (unsigned int) len > 0x100 ? 1 : 0, 0x5ef, 0);
	return 0;
}

/* ADDRESS: GOLDDETL 0x004a75e0 */
/* ADDRESS: GOLD 0x004b9180 */
/* ADDRESS: GOLDDE 0x004b9180 */
int gm_HandleMsg24FineWorkshop(Cmd* cmd)
{
	char* shop;
	char* work;
	char* house;
	float f;
	Obj* objs[8];
	char* houses[8];
	char text[0x200];
	Ent* e;
	Obj* o;
	int amount;
	int n;
	int k;

	n = 0;
	e = gm_LookupEntityRecordById(cmd->handle);
	if (e == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(e, 0x290) != 0) {
		return 0x400;
	}
	for (o = he_StartHandlungSearch(1, 0, 0xf); o != 0; o = he_fn_Handlung()) {
		if (n >= 8) {
			break;
		}
		gm_ResolveEntityById(0, (void**) (&house), 0, o->home);
		if (house != 0 && *(int*) (house + 0xa) == e->id) {
			gm_ResolveEntityById((void**) (&work), 0, 0, o->shop);
			gm_ResolveEntityById((void**) (&shop), 0, 0, o->work);
			if ((work != 0 && gm_CheckEntityType(work) != 0) || (shop != 0 && gm_CheckEntityType(shop) != 0)) {
				if ((shop != 0 && work != 0 && *shop == 'G') || *work == 'G') {
					objs[n] = o;
					houses[n] = house;
					n++;
				}
			}
		}
	}
	if (n == 0) {
		return 0x400;
	}
	f = ((gm_RandomMod(2) & 0xffff) + 1.0f) * 0.01f;
	amount = (gm_CalcPersonWealth(e->id) * f);
	cm_RequestTransferCurrencyNoKill(-1, cmd->handle, gm_ActiveTownIndex, amount);
	k = gm_RandomMod(n) & 0xffff;
	o = objs[k];
	house = houses[k];
	gm_ResolveEntityById((void**) (&shop), 0, 0, o->work);
	gm_ResolveEntityById((void**) (&work), 0, 0, o->shop);
	if (shop != 0 && work != 0) {
		if (*shop == 'G') {
			io_FormatTextBuffer(text, cmd->text + 0x12e7, ((Player*) gm_TownTable)[0].name);
		}
		else {
			io_FormatTextBuffer(
				text,
				cmd->text + 0x12e7,
				((Player*) gm_TownTable)[((BUILDING_RECORD*) work)->f_65.s32].name,
				amount
			);
		}
		he_PostEntityMessage(e->handle, e->handle, text, 0x100 < strlen(text), 0x5ef, 0);
	}
	return 0;
}

/* ADDRESS: GOLD 0x004b9420 */
/* ADDRESS: GOLDTL 0x004b97d0 */
/* ADDRESS: GOLDDETL 0x004a7880 */
/* ADDRESS: GOLDDE 0x004b9420 */
int gm_HandleEntityMsg26(int* request)
{
	char* x2;
	char* x1;
	char* y;
	char* ys[8];
	char* ss[8];
	char buf[0x200];
	ENTITY_SLOT* e;
	char* s;
	int n;
	int cnt;
	int r;

	n = 0;
	e = (ENTITY_SLOT*) gm_LookupEntityRecordById(request[0]);
	if (e == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(e, 0x290) != 0) {
		return 0x400;
	}
	for (s = he_StartHandlungSearch(1, 0, 0xf); s != 0 && n < 8; s = he_fn_Handlung()) {
		gm_ResolveEntityById(0, (void**) (&y), 0, *(int*) (s + 0xac));
		if (y != 0 && *(int*) (y + 0xa) == e->entity_index.u16) {
			gm_ResolveEntityById((void**) (&x1), 0, 0, *(int*) (s + 0xb4));
			gm_ResolveEntityById((void**) (&x2), 0, 0, *(int*) (s + 0xb0));
			if ((x1 != 0 && gm_CheckEntityType(x1) != 0) || (x2 != 0 && gm_CheckEntityType(x2) != 0)) {
				if ((x2 != 0 && x1 != 0 && *x2 != 'G') || *x1 != 'G') {
					ss[n] = s;
					ys[n] = y;
					n++;
				}
			}
		}
	}
	if (n == 0) {
		return 0x400;
	}
	cnt = ((unsigned short (*)(unsigned short)) gm_RandomMod)(3) + 2;
	r = ((unsigned short (*)(unsigned short)) gm_RandomMod)(n);
	s = ss[r];
	y = ys[r];
	gm_ResolveEntityById((void**) (&x2), 0, 0, *(int*) (s + 0xb0));
	gm_ResolveEntityById((void**) (&x1), 0, 0, *(int*) (s + 0xb4));
	if (x2 != 0 && x1 != 0) {
		io_FormatTextBuffer(buf, *(unsigned short*) (request + 1) + 0x12e7, x2, x1, cnt);
		he_PostEntityMessage(e->entity_id.s32, e->entity_id.s32, buf, strlen(buf) > 0x100, 0x5ef, 0);
	}
	return 0;
}

/* ADDRESS: GOLD 0x004b9630 */
/* ADDRESS: GOLDTL 0x004b99e0 */
/* ADDRESS: GOLDDETL 0x004a7a90 */
/* ADDRESS: GOLDDE 0x004b9630 */
int gm_HandleMsg27PostTradeNews(int* request)
{
	char* x2;
	char* x1;
	char* y;
	char* ys[8];
	char* ss[8];
	char buf[0x200];
	ENTITY_SLOT* entity;
	char* action;
	int count;
	int days;
	int index;

	count = 0;
	entity = (ENTITY_SLOT*) gm_LookupEntityRecordById(request[0]);
	if (entity == 0) {
		return 1;
	}
	for (action = he_StartHandlungSearch(1, 0, 0xf); action != 0 && count < 8; action = he_fn_Handlung()) {
		gm_ResolveEntityById(0, (void**) (&y), 0, *(int*) (action + 0xac));
		if (y != 0 && *(int*) (y + 0xa) == entity->entity_index.u16) {
			gm_ResolveEntityById((void**) (&x1), 0, 0, *(int*) (action + 0xb4));
			gm_ResolveEntityById((void**) (&x2), 0, 0, *(int*) (action + 0xb0));
			if ((x1 != 0 && gm_CheckEntityType(x1) != 0) || (x2 != 0 && gm_CheckEntityType(x2) != 0)) {
				if (*x2 != 'G' || *x1 != 'G') {
					ss[count] = action;
					ys[count] = y;
					count++;
				}
			}
		}
	}
	if (count == 0) {
		return 0x400;
	}
	days = ((unsigned short (*)(unsigned short)) gm_RandomMod)(3) + 2;
	index = ((unsigned short (*)(unsigned short)) gm_RandomMod)(count);
	action = ss[index];
	y = ys[index];
	gm_ResolveEntityById((void**) (&x2), 0, 0, *(int*) (action + 0xb0));
	gm_ResolveEntityById((void**) (&x1), 0, 0, *(int*) (action + 0xb4));
	if (x2 != 0 && x1 != 0) {
		io_FormatTextBuffer(buf, *(unsigned short*) (request + 1) + 0x12e7, x2, x1, days);
		he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, strlen(buf) > 0x100, 0x5ef, 0);
	}
	return 0;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004b9bc0 */
int gm_HandleLocalTransportTheft(void)
{
	return 1024;
}

#endif
/* ADDRESS: GOLDTL 0x004b9bd0 */
/* ADDRESS: GOLDDETL 0x004a7c80 */
/* ADDRESS: GOLDDE 0x004b9820 */
/* ADDRESS: GOLD 0x004b9810 */
int gm_HandleLostLongDistanceTransport(int* a1)
{
	BUILDING_RECORD* x1;
	char* x2;
	char* y;
	pos14_7f4c00 d;
	char* ys[8];
	char* ss[8];
	char buf[0x200];
	unsigned short* e;
	char* s;
	int count;
	int index;

	count = 0;
	e = gm_LookupEntityRecordById(a1[0]);
	if (e == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(e, 0x290)) {
		return 0x400;
	}
	for (s = he_StartHandlungSearch(1, 0, 0xf); s != 0 && count < 8; s = he_fn_Handlung()) {
		gm_ResolveEntityById(0, (void**) (&y), 0, *(int*) (s + 0xac));
		if (y != 0 && *(int*) (y + 0xa) == *e) {
			gm_ResolveEntityById((void**) (&x1), 0, 0, *(int*) (s + 0xb4));
			gm_ResolveEntityById((void**) (&x2), 0, 0, *(int*) (s + 0xb0));
			if ((x1 != 0 && gm_CheckEntityType((char*) x1) != 0) || (x2 != 0 && gm_CheckEntityType(x2) != 0)) {
				if ((x1 != 0 && x2 != 0 && *x2 == 'G') || x1->type.c == 'G') {
					ss[count] = s;
					ys[count] = y;
					count++;
				}
			}
		}
	}
	if (count == 0) {
		return 0x400;
	}
	d = (*&gm_GameTime);
	d.a++;
	index = ((unsigned short (*)(unsigned short)) gm_RandomMod)(count);
	s = ss[index];
	y = ys[index];
	gm_ResolveEntityById((void**) (&x2), 0, 0, *(int*) (s + 0xb0));
	gm_ResolveEntityById((void**) (&x1), 0, 0, *(int*) (s + 0xb4));
	if (x2 != 0 && x1 != 0) {
		if (*x2 == 'G') {
			io_FormatTextBuffer(
				buf,
				*(unsigned short*) (a1 + 1) + 0x12e7,
				gm_TownTable + ((BUILDING_RECORD*) x2)->f_65.s32 * 756,
				gm_TownTable,
				&d,
				gm_TownTable
			);
		}
		else {
			io_FormatTextBuffer(
				buf,
				*(unsigned short*) (a1 + 1) + 0x12e7,
				gm_TownTable,
				gm_TownTable + x1->f_65.s32 * 756,
				&d,
				gm_TownTable + x1->f_65.s32 * 756
			);
		}
		he_PostEntityMessage(
			((ENTITY_SLOT*) e)->entity_id.s32,
			((ENTITY_SLOT*) e)->entity_id.s32,
			buf,
			strlen(buf) > 0x100,
			0x5ef,
			0
		);
	}
	return 0;
}

/* ADDRESS: GOLD 0x004b9aa0 */
/* ADDRESS: GOLDTL 0x004b9e60 */
/* ADDRESS: GOLDDETL 0x004a7f10 */
/* ADDRESS: GOLDDE 0x004b9ab0 */
int gm_PostRepairBuildingMessage(int* a1)
{
	char* x2;
	BUILDING_RECORD* x1;
	char* y;
	char* ys[8];
	char* ss[8];
	char buf[0x200];
	ENTITY_SLOT* e;
	char* s;
	int n;
	int cnt;
	int choice;

	n = 0;
	e = (ENTITY_SLOT*) gm_LookupEntityRecordById(a1[0]);
	if (e == 0) {
		return 1;
	}
	for (s = he_StartHandlungSearch(1, 0, 0xf); s != 0 && n < 8; s = he_fn_Handlung()) {
		gm_ResolveEntityById(0, (void**) (&y), 0, *(int*) (s + 0xac));
		if (y != 0 && *(int*) (y + 0xa) == e->entity_index.u16) {
			gm_ResolveEntityById((void**) (&x1), 0, 0, *(int*) (s + 0xb4));
			gm_ResolveEntityById((void**) (&x2), 0, 0, *(int*) (s + 0xb0));
			if ((x1 != 0 && gm_CheckEntityType((char*) x1) != 0) || (x2 != 0 && gm_CheckEntityType(x2) != 0)) {
				if (*x2 == 'G' || x1->type.c == 'G') {
					ss[n] = s;
					ys[n] = y;
					n++;
				}
			}
		}
	}
	if (n == 0) {
		return 0x400;
	}
	cnt = ((unsigned short (*)(unsigned short)) gm_RandomMod)(3) + 2;
	choice = ((unsigned short (*)(unsigned short)) gm_RandomMod)(n);
	s = ss[choice];
	y = ys[choice];
	gm_ResolveEntityById((void**) (&x2), 0, 0, *(int*) (s + 0xb0));
	gm_ResolveEntityById((void**) (&x1), 0, 0, *(int*) (s + 0xb4));
	if (*x2 == 'G') {
		io_FormatTextBuffer(
			buf,
			*(unsigned short*) (a1 + 1) + 0x12e7,
			gm_TownTable + ((BUILDING_RECORD*) x2)->f_65.s32 * 756,
			gm_TownTable,
			cnt,
			gm_TownTable
		);
	}
	else {
		io_FormatTextBuffer(
			buf,
			*(unsigned short*) (a1 + 1) + 0x12e7,
			gm_TownTable,
			gm_TownTable + x1->f_65.s32 * 756,
			cnt,
			gm_TownTable + x1->f_65.s32 * 756
		);
	}
	he_PostEntityMessage(e->entity_id.s32, e->entity_id.s32, buf, strlen(buf) > 0x100, 0x5ef, 0);
	return 0;
}

/* ADDRESS: GOLD 0x004b9cc0 */
/* ADDRESS: GOLDTL 0x004ba080 */
/* ADDRESS: GOLDDETL 0x004a8130 */
/* ADDRESS: GOLDDE 0x004b9cd0 */
int gm_HandleMsg2aSendAction31(Req* r)
{
	ENTITY_SLOT* o;
	float dist;
	char* list[8];
	char buf[0x200];
	int buildingCount;
	int playerCount;
	int i;
	char* e;
	char* building;
	char* player;

	buildingCount = 0;
	player = 0;
	o = (ENTITY_SLOT*) gm_LookupEntityRecordById(r->id);
	if (o == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(o, 0x290) != 0) {
		return 0x400;
	}
	e = gm_StartFilteredEntitySearch(1, 3, o->entity_index.u16);
	if (e == 0) {
		return 0x400;
	}
	do {
		if (buildingCount >= 8) {
			break;
		}
		if (gm_GetBuildingTypeCategory(((BUILDING_RECORD*) e)->type.u8) == 1) {
			list[buildingCount] = e;
			buildingCount++;
		}
		e = gm_FindNextFilteredEntity();
	} while (e != 0);
	if (buildingCount == 0) {
		return 0x400;
	}
	playerCount = 0;
	building = list[gm_RandomMod(buildingCount)];
	for (i = 0; i < 768; i++) {
		if (playerCount >= 6) {
			break;
		}
		if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_state == 0 &&
			((ENTITY_RECORD*) gm_EntitySlotTable)[i].home_building_ptr == building &&
			((ENTITY_RECORD*) gm_EntitySlotTable)[i].role_flags[0] != 0) {
			list[playerCount] = (char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[i];
			playerCount++;
		}
	}
	if (playerCount > 2) {
		player = list[gm_RandomMod(playerCount)];
	}
	if (building == 0 || player == 0) {
		return 0x400;
	}
	dist = gm_CalcEntityFavor(o->entity_index.u16, *(unsigned short*) player, 1);
	if (!((float) gm_RandomMod(50) > dist)) {
		return 0x400;
	}
	io_FormatTextBuffer(
		buf,
		r->x4 + 0x12e7,
		(player[9] ? 0x230 : 0x20d) + *(unsigned char*) (player + 0x165),
		*(unsigned short*) player,
		building
	);
	he_PostEntityMessage(o->entity_id.s32, o->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	{
		Packet msg;

		memset(&msg, 0, sizeof(msg));
		msg.x8 = o->entity_id.s32;
		msg.xc = *(int*) (building + 1);
		msg.x28 = (*(int*) &gm_GameTime);
		msg.x2c = (*(int*) &gm_GameTimeHour);
		msg.x30 = gm_GameTimeSliceDword;
		msg.type = 0x31;
		msg.x36 = 1;
		msg.x34 = gm_GameTimeTailWord;
		msg.x58 = *(int*) (player + 4);
		cm_SendCopyEntityData(&msg);
	}
	return 0;
}

/* ADDRESS: GOLD 0x004b9f20 */
/* ADDRESS: GOLDTL 0x004ba2e0 */
/* ADDRESS: GOLDDETL 0x004a8390 */
/* ADDRESS: GOLDDE 0x004b9f30 */
int gm_HandleMsg2cPostWorkerNews(int* input)
{
	char* ents[8];
	char buf[0x200];
	ENTITY_SLOT* e;
	unsigned char* it;
	char* chosen;
	char* sel;
	char* rec;
	int n;
	int m;
	int k;
	int i;
	int x;

	n = 0;
	sel = 0;
	e = (ENTITY_SLOT*) gm_LookupEntityRecordById(input[0]);
	if (e == 0) {
		return 1;
	}
	for (it = gm_StartFilteredEntitySearch(1, 3, e->entity_index.u16); it != 0 && n < 8;
		 it = gm_FindNextFilteredEntity()) {
		k = gm_GetBuildingTypeCategory(it[0]);
		if (k == 1 || k == 2) {
			ents[n++] = (char*) it;
		}
	}
	if (n == 0) {
		return 0x400;
	}
	m = 0;
	chosen = ents[((unsigned short (*)(unsigned short)) gm_RandomMod)(n)];
	for (i = 0; i < 768; i++) {
		if (m >= 6) {
			break;
		}
		rec = ((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]);
		if (rec[2] == 0 && ((ENTITY_SLOT*) rec)->home_building.p == chosen && rec[0x165] != 0) {
			ents[m++] = rec;
		}
	}
	if (m > 1) {
		sel = ents[((unsigned short (*)(unsigned short)) gm_RandomMod)(m)];
	}
	if (chosen == 0 || sel == 0) {
		return 0x400;
	}
	x = (sel[9] != 0 ? 0x230 : 0x20d) + *(unsigned char*) (sel + 0x165);
	io_FormatTextBuffer(
		buf,
		*(unsigned short*) (input + 1) + 0x12e7,
		x,
		*(unsigned short*) sel,
		*(unsigned short*) sel,
		x
	);
	he_PostEntityMessage(e->entity_id.s32, e->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004ba470 */
int gm_HandleStaffRiot(void)
{
	return 0;
}

#endif
/* ADDRESS: GOLD 0x004ba0b0 */
/* ADDRESS: GOLDTL 0x004ba480 */
/* ADDRESS: GOLDDETL 0x004a8520 */
/* ADDRESS: GOLDDE 0x004ba0c0 */
int gm_HandleMsg2eSendAction4a(int* request)
{
	unsigned short* e;
	Kind* kind;
	int lim;
	unsigned char* ents[8];
	char message[0xf8];
	unsigned char* it;
	unsigned char* chosen;
	char* rec;
	char* p;
	int n;
	int k;
	int i;
	int cnt;
	int v;

	n = 0;
	e = gm_LookupEntityRecordById(request[0]);
	if (e == 0) {
		return 1;
	}
	for (it = gm_StartFilteredEntitySearch(1, 3, *e); it != 0 && n < 8; it = gm_FindNextFilteredEntity()) {
		k = gm_GetBuildingTypeCategory(it[0]);
		if (k == 1 || k == 2) {
			ents[n++] = it;
		}
	}
	if (n == 0) {
		goto fail;
	}
	cnt = 0;
	lim = ((unsigned short (*)(unsigned short)) gm_RandomMod)(0x14) + 0x19;
	chosen = ents[((unsigned short (*)(unsigned short)) gm_RandomMod)(n)];
	kind = &((Kind*) lpGebaeudePROT)[chosen[0]];
	for (i = 0; i < 768; i++) {
		rec = gm_EntitySlotTable + i * 540;
		if (rec[2] == 0 && ((ENTITY_SLOT*) rec)->home_building.up == chosen) {
			if (gm_CalcEntityFavor(*e, i, 1) < lim) {
				goto fail;
			}
			cnt++;
			if (cnt >= kind->slots_b + kind->slots_a) {
				goto fail;
			}
		}
	}
	if (cnt >= 2) {
		p = gm_FindBuildingPrimarySlot(chosen);
		memset(message, 0, sizeof(message));
		v = *(int*) (chosen + 1);
		message[4] = 0x4a;
		((HE_MESSAGE_HEADER*) message)->f_c.s32 = v;
		message[0x36] = 1;
		*(int*) (message + 0x5c) = v;
		((HE_MESSAGE_HEADER*) message)->f_8.s32 = *(int*) (gm_EntitySlotTable + gm_LocalPlayerSlot * 540 + 4);
		*(pos14_7f4c00*) (message + 0x28) = (*&gm_GameTime);
		*(short*) (message + 0x64) = *(unsigned short*) (request + 1) + 0x12e7;
		*(int*) (message + 0x58) = ((ENTITY_SLOT*) e)->entity_id.s32;
		*(int*) (message + 0x60) = ((OBJECT_INSTANCE*) p)->entity_id.s32;
		cm_SendCopyEntityData(message);
		return 0;
	}
fail:
	return 0x400;
}

/* ADDRESS: GOLD 0x004ba2c0 */
/* ADDRESS: GOLDTL 0x004ba690 */
/* ADDRESS: GOLDDETL 0x004a8730 */
/* ADDRESS: GOLDDE 0x004ba2d0 */
int gm_BoostRandomBuildingLevel(int* request)
{
	char* ents[8];
	char buf[0x100];
	ENTITY_SLOT* e;
	unsigned char* it;
	char* chosen;
	ENTITY_SLOT* rec;
	int n;
	int i;
	int amount;

	n = 0;
	rec = 0;
	e = (ENTITY_SLOT*) gm_LookupEntityRecordById(request[0]);
	if (e == 0) {
		return 1;
	}
	for (it = gm_StartFilteredEntitySearch(1, 3, e->entity_index.u16); it != 0 && n < 8;
		 it = gm_FindNextFilteredEntity()) {
		if (gm_GetBuildingTypeCategory(it[0]) == 1) {
			ents[n++] = (char*) it;
		}
	}
	if (n == 0) {
		return 0x400;
	}
	chosen = ents[((unsigned short (*)(unsigned short)) gm_RandomMod)(n)];
	for (i = 0; i < 768; i++) {
		if ((*(char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type) == 1 &&
			(*(char**) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].ptr_16c) == chosen) {
			rec = (ENTITY_SLOT*) ((Ent_gm_BoostRandomBuildingLevel*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]);
			break;
		}
	}
	if (chosen == 0 || rec == 0) {
		return 0x400;
	}
	amount = 0xfc - rec->slot_name.u8[1];
	if (amount <= 0) {
		return 0x400;
	}
	cm_RequestModifyEntityLevel(
		rec->entity_id.s32,
		1,
		(char) (amount < ((unsigned short (*)(unsigned short)) gm_RandomMod)(10) + 5
					? amount
					: ((unsigned short (*)(unsigned short)) gm_RandomMod)(10) + 5)
	);
	io_FormatTextBuffer(buf, *(unsigned short*) (request + 1) + 0x12e7, 0x16b8, rec->entity_index.u16, chosen);
	he_PostEntityMessage(e->entity_id.s32, e->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}

/* ADDRESS: GOLDTL 0x004ba830 */
/* ADDRESS: GOLDDETL 0x004a88d0 */
/* ADDRESS: GOLDDE 0x004ba470 */
/* ADDRESS: GOLD 0x004ba460 */
int gm_HandleMsg30DamageWorker(unsigned short* request)
{
	char buf[0x100];
	int list[8];
	ENTITY_SLOT* rec;
	ENTITY_SLOT* slot;
	char* p;
	char* e;
	int pick;
	int count;
	int i;
	int n;
	int t;
	int v;

	count = 0;
	slot = 0;
	rec = gm_LookupEntityRecordById(*(int*) request);
	if (rec == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject((char*) rec, 0x290) == 0) {
		e = (char*) gm_StartFilteredEntitySearch(1, 3, rec->entity_index.u16);
		if (e != 0) {
			do {
				if (count >= 8) {
					break;
				}
				if (gm_GetBuildingTypeCategory((unsigned char) *e) == 1) {
					list[count] = (int) e;
					count++;
				}
				e = gm_FindNextFilteredEntity();
			} while (e != 0);
			if (count != 0) {
				pick = list[((int (*)(int)) gm_RandomMod)(count) & 0xffff];
				i = 0;
				for (p = (char*) ((int) &gm_EntitySlotTable + 0x16c); (int) p < ((int) &gm_EntitySlotTable + 0x6556c);
					 p += 0x21c, i++) {
					if (*(unsigned char*) (p - 0x16a) == 1 && *(int*) p == pick) {
						slot = (ENTITY_SLOT*) ((int) &gm_EntitySlotTable + i * 0x21c);
						break;
					}
				}
				if (pick != 0 && slot != 0) {
					n = slot->slot_name.u8[1];
					if (n > 0) {
						t = (((int (*)(int)) gm_RandomMod)(10) & 0xffff) + 5;
						if (n < t) {
							v = n;
						}
						else {
							v = (((int (*)(int)) gm_RandomMod)(10) & 0xffff) + 5;
						}
						cm_RequestModifyEntityLevel(slot->entity_id.s32, 1, -(int) (signed char) v);
						io_FormatTextBuffer(
							buf,
							*(unsigned short*) ((char*) request + 4) + 0x12e7,
							slot->entity_index.u16,
							pick,
							slot->entity_index.u16,
							0x16b8
						);
						he_PostEntityMessage(
							rec->entity_id.s32,
							rec->entity_id.s32,
							buf,
							0x100 < strlen(buf),
							0x603,
							0
						);
						return 0;
					}
				}
			}
		}
	}
	return 0x400;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004ba620 */
/* ADDRESS: GOLDDE 0x004ba630 */
int gm_DamageRandomBuilding(int* noticeRequest)
{
	char buf[0x100];
	char* ents[16];
	ENTITY_SLOT* entity;
	char* chosen;
	char* found;
	unsigned char* it;
	unsigned char* rp;
	int n;
	int k;
	int i;
	int end;
	int step;
	int stride;
	int cat;

	n = 0;
	found = 0;
	k = 0;
	entity = (ENTITY_SLOT*) gm_LookupEntityRecordById(noticeRequest[0]);
	if (entity == 0) {
		return 1;
	}

	for (it = gm_StartFilteredEntitySearch(1, 3, entity->entity_index.u16); it != 0; it = gm_FindNextFilteredEntity()) {
		if (n >= 8) {
			break;
		}
		cat = gm_GetBuildingTypeCategory(it[0]);
		if (cat == 1 || cat == 2) {
			ents[n++] = (char*) it;
		}
	}
	if (n != 0) {
		chosen = ents[gm_RandomMod(n)];
		if (gm_RandomMod(2) != 0) {
			i = 0;
			end = 0x180;
			step = 1;
			if (gm_RandomMod(2) != 0) {
				end = 0;
				i = 0x180;
				step = -1;
			}
		}
		else {
			i = 0x180;
			end = 0x300;
			step = 1;
			if (gm_RandomMod(2) != 0) {
				end = 0;
				i = 0x180;
				step = -1;
			}
		}

		for (stride = i; stride < end; stride += step) {
			rp = &((ENTITY_RECORD*) gm_EntitySlotTable)[stride].entity_state;
			if (rp[0] == 6 || rp[0] == 7 || rp[0] >= 0xa) {
				continue;
			}
			if (*(unsigned short*) (rp - 2) == 0xffff) {
				continue;
			}
			ents[k++] = (char*) (rp - 2);
			if (k == 0x10) {
				break;
			}
		}
		if (k != 0) {
			found = ents[gm_RandomMod(k)];
		}
		if (chosen == 0 || found == 0) {
			return 0x400;
		}
		cm_SendSellObjekt(*(int*) (chosen + 1), -1, gm_RandomMod(2) + 0x134, 1, g_773d75, 0);
		io_FormatTextBuffer(buf, *(unsigned short*) (noticeRequest + 1) + 0x12e7, *(unsigned short*) found);
		he_MessageBoxQuickjump(
			entity->entity_id.s32,
			entity->entity_id.s32,
			buf,
			strlen(buf) > 0x100,
			0x603,
			*(int*) (chosen + 1),
			-1,
			0,
			0
		);
		return 0;
	}
	return 0x400;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004ba9f0 */
/* ADDRESS: GOLDDETL 0x004a8a90 */
int gm_DamageRandomBuilding(int* noticeRequest)
{
	char buf[0x100];
	char* ents[16];
	ENTITY_SLOT* entity;
	char* chosen;
	char* found;
	unsigned char* it;
	unsigned char* rp;
	int n;
	int k;
	int i;
	int end;
	int step;
	int stride;
	int cat;

	n = 0;
	found = 0;
	k = 0;
	entity = (ENTITY_SLOT*) gm_LookupEntityRecordById(noticeRequest[0]);
	if (entity == 0) {
		return 1;
	}

	for (it = gm_StartFilteredEntitySearch(1, 3, entity->entity_index.u16); it != 0; it = gm_FindNextFilteredEntity()) {
		if (n >= 8) {
			break;
		}
		cat = gm_GetBuildingTypeCategory(it[0]);
		if (cat == 1 || cat == 2) {
			ents[n++] = (char*) it;
		}
	}
	if (n != 0) {
		chosen = ents[gm_RandomMod(n)];
		if (gm_RandomMod(2) != 0) {
			i = 0;
			end = 0x180;
			step = 1;
			if (gm_RandomMod(2) != 0) {
				end = 0;
				i = 0x180;
				step = -1;
			}
		}
		else {
			i = 0x180;
			end = 0x300;
			step = 1;
			if (gm_RandomMod(2) != 0) {
				end = 0;
				i = 0x180;
				step = -1;
			}
		}

		for (stride = i; stride < end; stride += step) {
			rp = &((ENTITY_RECORD*) gm_EntitySlotTable)[stride].entity_state;
			if (rp[0] == 6 || rp[0] == 7 || rp[0] >= 0xa) {
				continue;
			}
			if (*(unsigned short*) (rp - 2) == 0xffff) {
				continue;
			}
			ents[k++] = (char*) (rp - 2);
			if (k == 0x10) {
				break;
			}
		}
		if (k != 0) {
			found = ents[gm_RandomMod(k)];
		}
		if (chosen == 0 || found == 0) {
			return 0x400;
		}
		cm_SendSellObjekt(*(int*) (chosen + 1), -1, gm_RandomMod(2) + 0x134, 1, g_773d75, 0);
		io_FormatTextBuffer(buf, *(unsigned short*) (noticeRequest + 1) + 0x12e7, *(unsigned short*) found);
		he_MessageBoxQuickjump(
			entity->entity_id.s32,
			entity->entity_id.s32,
			buf,
			strlen(buf) > 0x100,
			0x603,
			*(int*) (chosen + 1),
			-1,
			0,
			0
		);
		return 0;
	}
	return 0x400;
}

#endif
/* ADDRESS: GOLDTL 0x004bac00 */
/* ADDRESS: GOLDDETL 0x004a8ca0 */
/* ADDRESS: GOLDDE 0x004ba840 */
int gm_DeductRandomBuildingGood(unsigned short* entity, int* outId, float factor)
{
	char* arr[12];
	unsigned char* it;
	char* c;
	OBJECT_INSTANCE* q;
	char* s;
	int n;
	int m;
	int k;
	int i;
	int v;

	n = 0;
	for (it = gm_StartFilteredEntitySearch(1, 3, *entity); it != 0 && n < 8; it = gm_FindNextFilteredEntity()) {
		k = gm_GetBuildingTypeCategory(it[0]);
		if (k == 1 || k == 2) {
			arr[n++] = (char*) it;
		}
	}
	if (n == 0) {
		goto fail;
	}
	m = 0;
	c = arr[((unsigned short (*)(unsigned short)) gm_RandomMod)(n)];
	*outId = *(int*) (c + 1);
	q = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (c + 0x5d), 2, 6, 0, 0x2a);
	if (q == 0) {
		goto fail;
	}
	for (s = gm_QueryEntities(q->children, 1, 5); s != 0 && m < 12; s = gm_NextEntityQueryMatch()) {
		arr[m++] = s;
	}
	if (m != 0) {
		for (i = 0; i < m; i++) {
			s = arr[i];
			k = *(int*) (s + 0xe);
			if (k > 1) {
				v = (k * factor);
				if (v < 1) {
					v = 1;
				}
				cm_SendSellObjekt(-1, q->entity_id.s32, *(unsigned short*) s, v, gm_ActiveTownIndex, 0);
			}
		}
		return 1;
	}
fail:
	return 0;
}

/* ADDRESS: GOLD 0x004ba960 */
/* ADDRESS: GOLDTL 0x004bad30 */
/* ADDRESS: GOLDDETL 0x004a8dd0 */
/* ADDRESS: GOLDDE 0x004ba970 */
int gm_HandleMsg32DeductGood(int* request)
{
	float ratio;
	int id;
	char buf[0x200];
	ENTITY_SLOT* entity;
	char* building;

	ratio = ((((unsigned short (*)(unsigned short)) gm_RandomMod)(0xd) + 13.0) * 0.01);
	entity = gm_LookupEntityRecordById(request[0]);
	if (entity == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(entity, 0x290) != 0) {
		goto fail;
	}
	if (gm_DeductRandomBuildingGood((unsigned short*) entity, &id, ratio) == 0) {
		goto fail;
	}
	building = gm_StartFilteredEntitySearch(1, 1, id);
	if (building != 0) {
		io_FormatTextBuffer(buf, *(unsigned short*) (request + 1) + 0x12e7, building, (int) (ratio * 100.0f));
		he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
		return 0;
	}
fail:
	return 0x400;
}

/* ADDRESS: GOLDTL 0x004bae40 */
/* ADDRESS: GOLDDETL 0x004a8ee0 */
/* ADDRESS: GOLDDE 0x004baa80 */
/* ADDRESS: GOLD 0x004baa70 */
int gm_HandleMsg33DeductBuildingGood(GM_MSG33_REQUEST* request)
{
	int n;
	float f0;
	int v;
	char buf[0x200];
	ENTITY_SLOT* q;
	BUILDING_RECORD* h;
	unsigned int len;
	double d;

	n = ((int (*)(int)) gm_RandomMod)(0xf) & 0xffff;
	d = (double) n + 5.0;
	f0 = (d * 0.01);
	q = gm_LookupEntityRecordById(request->id);
	if (q == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(q, 0x290) == 0) {
		if (gm_DeductRandomBuildingGood(q, &v, f0) != 0) {
			h = gm_StartFilteredEntitySearch(1, 1, v);
			if (h != 0) {
				io_FormatTextBuffer(buf, request->f4 + 0x12e7, h, (int) (f0 * 1e+02f));
				len = strlen(buf);
				he_MessageBoxQuickjump(
					q->entity_id.s32,
					q->entity_id.s32,
					buf,
					0x100 < len,
					0x603,
					h->entity_id.s32,
					-1,
					0,
					0
				);
				return 0;
			}
		}
	}
	return 0x400;
}

/* ADDRESS: GOLD 0x004bab90 */
/* ADDRESS: GOLDTL 0x004baf60 */
/* ADDRESS: GOLDDETL 0x004a9000 */
/* ADDRESS: GOLDDE 0x004baba0 */
int gm_NotifyEntityEventTarget(void* request)
{
	float scale;
	int target_id;
	char buf[0x200];
	int roll;
	ENTITY_SLOT* entity;
	BUILDING_RECORD* target;
	int scaled_val;
	unsigned int len;

	roll = ((int (*)(int)) gm_RandomMod)(0x14) & 0xffff;
	scale = (((double) roll + 5.0) * 0.01);
	entity = gm_LookupEntityRecordById(*(int*) request);
	if (entity == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(entity, 0x290) == 0) {
		if (gm_DeductRandomBuildingGood(entity, &target_id, scale) != 0) {
			target = gm_StartFilteredEntitySearch(1, 1, target_id);
			if (target != 0) {
				float cur_scale;

				cur_scale = scale;
				scaled_val = (cur_scale * 100.0f);
				io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, scaled_val, target);
				len = strlen(buf);
				he_MessageBoxQuickjump(
					entity->entity_id.s32,
					entity->entity_id.s32,
					buf,
					0x100 < len,
					0x603,
					target->entity_id.s32,
					-1,
					0,
					0
				);
				return 0;
			}
		}
	}
	return 0x400;
}

/* ADDRESS: GOLDTL 0x004bb080 */
/* ADDRESS: GOLDDETL 0x004a7c70 */
/* ADDRESS: GOLD 0x004bacb0 */
/* ADDRESS: GOLDDE 0x004b9810 */
int gm_HandleMsgReturnUnsupported(void)
{
	return 0x400;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004bb090 */
int gm_HandleLeisureBuildingStockEvent(void)
{
	return 0x400;
}

/* ADDRESS: GOLDTL 0x004bb0a0 */
int gm_HandleBuildingFireEvent(void)
{
	return 0x400;
}

#endif
/* ADDRESS: GOLDTL 0x004bb0b0 */
/* ADDRESS: GOLDDETL 0x004a9120 */
/* ADDRESS: GOLD 0x004bacc0 */
/* ADDRESS: GOLDDE 0x004bacc0 */
int gm_HandleEntityMsg38(int* request)
{
	unsigned short* found[6];
	char buf[0x100];
	ENTITY_SLOT* p;
	unsigned short* e;
	int n;

	n = 0;
	p = gm_LookupEntityRecordById(*request);
	if (p == 0) {
		return 1;
	}
	if (gm_RandomMod(0x100) < p->slot_name.u8[2]) {
		return 0x400;
	}
	if (gm_HasActiveSpecialObject(p, 0x290) != 0) {
		return 0x400;
	}
	e = gm_QueryEntities(p->linked_list_head, 1, 5);
	while (e != 0 && n < 6) {
		if ((*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*e].kind) != 9) {
			found[n] = e;
			n++;
		}
		e = gm_NextEntityQueryMatch();
	}
	if (n == 0) {
		return 0x400;
	}
	e = found[gm_RandomMod(n)];
	cm_SendSellObjekt(-1, p->entity_id.s32, *e, 1, gm_ActiveTownIndex, 0);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, *e * 2 + 0x9a8);
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, 0x100 < strlen(buf), 0x603, 0);
	return 0;
}

/* Entity command: sends the timed command text built from the entity record and
 * the current frame timing back to the sender slot. Native function spans
 * 0x004bb210..0x004bb312 (259 bytes); rows 0x004bb210 (47) and 0x004bb23f (212)
 * are one function split at the head's branch target. */
/* ADDRESS: GOLDTL 0x004bb210 */
/* ADDRESS: GOLD 0x004bae20 */
/* ADDRESS: GOLDDETL 0x004a9280 */
/* ADDRESS: GOLDDE 0x004bae20 */
int gm_HandleMsg39DebitWealth(int* request)
{
	int v;
	double d;
	char buf[0x800];
	ENTITY_SLOT* ent;

	ent = gm_LookupEntityRecordById(request[0]);
	if (ent == 0) {
		return 1;
	}
	if ((unsigned short) ((int (*)(int)) gm_RandomMod)(0x100) > (unsigned short) *((unsigned char*) ent + 0x82)) {
		return 0x400;
	}
	v = ((int (*)(int)) gm_RandomMod)(3) & 0xffff;
	d = (double) v + 1.0;
	v = (((double) gm_CalcPersonWealth(ent->entity_index.s16) * d) * 0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, v);
	he_PostEntityMessage(ent->entity_id.s32, ent->entity_id.s32, buf, 0x100 < strlen(buf), 0x603, 0);
	cm_RequestTransferCurrencyNoKill(request[0], -1, gm_ActiveTownIndex, v);
	return 0;
}

/* ADDRESS: GOLD 0x004baf30 */
/* ADDRESS: GOLDTL 0x004bb320 */
/* ADDRESS: GOLDDETL 0x004a9390 */
/* ADDRESS: GOLDDE 0x004baf30 */
int gm_HandleMsg3aBoostSkill(int* request)
{
	char buf[0x100];
	unsigned char* entity;
	int skill;
	int room;

	skill = ((unsigned short (*)(unsigned short)) gm_RandomMod)(5);
	entity = gm_LookupEntityRecordById(request[0]);
	if (entity == 0) {
		return 1;
	}
	room = 0xfc - entity[skill + 0x80];
	if (room <= 0) {
		return 0x400;
	}
	cm_RequestModifyEntityLevel(
		((ENTITY_SLOT*) entity)->entity_id.s32,
		skill,
		(char) MIN(room, ((unsigned short (*)(unsigned short)) gm_RandomMod)(0x11) + 8)
	);
	io_FormatTextBuffer(buf, *(unsigned short*) (request + 1) + 0x12e7, skill + 0x16b7);
	he_PostEntityMessage(
		((ENTITY_SLOT*) entity)->entity_id.s32,
		((ENTITY_SLOT*) entity)->entity_id.s32,
		buf,
		strlen(buf) > 0x100,
		0x603,
		0
	);
	return 0;
}

/* ADDRESS: GOLD 0x004bb030 */
/* ADDRESS: GOLDTL 0x004bb420 */
/* ADDRESS: GOLDDETL 0x004a9490 */
/* ADDRESS: GOLDDE 0x004bb030 */
int gm_HandleMsg3bReduceSkill(unsigned short* param)
{
	char buf[0x100];
	int id;
	ENTITY_SLOT* rec;
	int v;
	int n;

	id = gm_RandomMod(5) & 0xffff;
	rec = gm_LookupEntityRecordById(*(int*) param);
	if (rec == 0) {
		return 1;
	}
	v = *(unsigned char*) (((char*) rec) + id + 0x80);
	if (gm_HasActiveSpecialObject((char*) rec, 0x290) != 0) {
		return 0x400;
	}
	if (v <= 0) {
		return 0x400;
	}
	if (v < (gm_RandomMod(0xc) & 0xffff) + 6) {
		n = v;
	}
	else {
		n = (gm_RandomMod(0xc) & 0xffff) + 6;
	}
	cm_RequestModifyEntityLevel(rec->entity_id.s32, id, -((char) n));
	io_FormatTextBuffer(buf, param[2] + 0x12e7, id + 0x16b7);
	he_PostEntityMessage(rec->entity_id.s32, rec->entity_id.s32, buf, (strlen(buf) > 0x100), 0x603, 0);
	return 0;
}

/* ADDRESS: GOLD 0x004bb150 */
/* ADDRESS: GOLDTL 0x004bb540 */
/* ADDRESS: GOLDDETL 0x004a95b0 */
/* ADDRESS: GOLDDE 0x004bb150 */
int gm_HandleMsgGrantPercentWealth(void* record)
{
	int n;
	double d;
	char buf[0x100];
	ENTITY_SLOT* p;
	int r;
	unsigned int len;

	p = gm_LookupEntityRecordById(*(int*) record);
	if (p == 0) {
		return 1;
	}
	if (p->affliction_flags.s32 == 0) {
		return 0x400;
	}
	n = ((int (*)(int)) gm_RandomMod)(4) & 0xffff;
	d = (double) n + 1.0;
	n = gm_CalcPersonWealth(p->entity_index.s16);
	r = (((double) n * d) * 0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) record + 4) + 0x12e7, r);
	len = strlen(buf);
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, 0x100 < len, 0x603, 0);
	cm_RequestTransferCurrencyNoKill(-1, *(int*) record, gm_ActiveTownIndex, r);
	return 0;
}

/* SIZE 0xc */
/* ADDRESS: GOLD 0x004bb250 */
/* ADDRESS: GOLDTL 0x004bb640 */
/* ADDRESS: GOLDDETL 0x004a96b0 */
/* ADDRESS: GOLDDE 0x004bb250 */
int gm_HandlePostSpouseSeasonMsg(int* a1)
{
	pos14_7f4c00 st;
	struct PACKED_DATE_MSG d;
	char buf[0x100];
	ENTITY_SLOT* entity;

	entity = gm_LookupEntityRecordById(a1[0]);
	if (entity == 0) {
		return 1;
	}
	if (entity->affliction_flags.s32 == 0) {
		return 0x400;
	}
	st = (*&gm_GameTime);
	gm_PackGameTime(&st, &d);
	io_FormatTextBuffer(buf, *(unsigned short*) (a1 + 1) + 0x12e7, gm_GetSeasonFromDate(&d) + 0x4c);
	he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}

/* ADDRESS: GOLDTL 0x004bb720 */
/* ADDRESS: GOLDDETL 0x004a9790 */
/* ADDRESS: GOLDDE 0x004bb330 */
/* ADDRESS: GOLD 0x004bb330 */
unsigned int gm_HandleMsg3eGrantBonus(void* request)
{
	char buf[1024];
	ENTITY_SLOT* entity;
	int h;
	unsigned int len;

	h = gm_ConvertUnitsToAmount((((int (*)(int)) gm_RandomMod)(5) & 0xffff) + 1, gm_ActiveTownIndex);
	entity = gm_LookupEntityRecordById(*(int*) request);
	if (entity == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(entity, 0x290) != 0) {
		return 0x400;
	}
	if (gm_ApplyRandomEntityDefect((int*) entity) == 0) {
		return 0x400;
	}
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, h);
	len = strlen(buf);
	he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, 0x100 < len, 0x603, 0);
	cm_RequestTransferCurrencyNoKill(-1, *(int*) request, gm_ActiveTownIndex, h);
	return 0;
}

/* ADDRESS: GOLD 0x004bb430 */
/* ADDRESS: GOLDTL 0x004bb820 */
/* ADDRESS: GOLDDETL 0x004a9890 */
/* ADDRESS: GOLDDE 0x004bb430 */
int gm_HandleMsg3fCheckState(int* request)
{
	char buf[0x400];
	unsigned short* entity;

	entity = gm_LookupEntityRecordById(request[0]);
	if (entity == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(entity, 0x290) != 0) {
		return 0x400;
	}
	if (gm_ApplyRandomAffliction(entity) == 0) {
		return 0x400;
	}
	io_FormatTextBuffer(buf, *(unsigned short*) (request + 1) + 0x12e7);
	he_PostEntityMessage(
		((ENTITY_SLOT*) entity)->entity_id.s32,
		((ENTITY_SLOT*) entity)->entity_id.s32,
		buf,
		strlen(buf) > 0x100,
		0x603,
		0
	);
	return 0;
}

/* ADDRESS: GOLD 0x004bb4f0 */
/* ADDRESS: GOLDTL 0x004bb8e0 */
/* ADDRESS: GOLDDETL 0x004a9950 */
/* ADDRESS: GOLDDE 0x004bb4f0 */
int gm_HandleMsg40ConsumeSlotBit(int* request)
{
	char buf[0x400];
	ENTITY_SLOT* p;
	size_t len;

	p = gm_LookupEntityRecordById(*request);
	if (p == 0) {
		return 1;
	}
	if (gm_ConsumeRandomEntitySlotBit((char*) p) == 0) {
		return 0x400;
	}
	io_FormatTextBuffer(buf, 0x12e7 + *(unsigned short*) ((char*) request + 4));
	len = strlen(buf);
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, len > 0x100, 0x603, 0);
	return 0;
}

/* ADDRESS: GOLD 0x004bb590 */
/* ADDRESS: GOLDTL 0x004bb980 */
/* ADDRESS: GOLDDETL 0x004a99f0 */
/* ADDRESS: GOLDDE 0x004bb590 */
int gm_HandleMsg41ClearSickness(int* request)
{
	char buf[0x400];
	ENTITY_SLOT* entity;

	entity = gm_LookupEntityRecordById(*request);
	if (entity == 0) {
		return 1;
	}
	if (gm_ClearRandomSicknessBit((char*) entity) == 0) {
		return 0x400;
	}
	io_FormatTextBuffer(buf, 0x12e7 + *(unsigned short*) ((char*) request + 4));
	he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, 0x100 < strlen(buf), 0x603, 0);
	return 0;
}

/* ADDRESS: GOLD 0x004bb630 */
/* ADDRESS: GOLDTL 0x004bba20 */
/* ADDRESS: GOLDDE 0x004bb630 */
int gm_HandleMsg42PostNews(int* request)
{
	char buf[0x200];
	ENTITY_SLOT* entity;
	int len;
	int big;

	entity = gm_LookupEntityRecordById(*request);
	if (entity == 0) {
		return 1;
	}
	io_FormatTextBuffer(buf, 0x12e7 + *(unsigned short*) ((char*) request + 4));
	len = strlen(buf);
	big = (unsigned int) len > 0x100u;
	he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, big, 0x603, 0);
	return 0;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
int gm_HandleMsg43PostNews(void* record)
{
	char buf[0x200];
	ENTITY_SLOT* p;
	unsigned len;

	p = gm_LookupEntityRecordById(*(int*) record);
	if (p == 0) {
		return 1;
	}
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) record + 4) + 0x12e7);
	len = strlen(buf);
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, len > 0x100, 0x603, 0);
	return 0;
}

int gm_HandleMsg44PostNews(void* request)
{
	char buf[0x200];
	ENTITY_SLOT* entity;
	unsigned len;

	entity = gm_LookupEntityRecordById(*(int*) request);
	if (entity == 0) {
		return 1;
	}
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7);
	len = strlen(buf);
	he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, len > 0x100, 0x603, 0);
	return 0;
}

#endif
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
