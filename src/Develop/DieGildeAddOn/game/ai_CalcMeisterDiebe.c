/* AI: a master decides to recruit thieves (Gesetze/slavery economy screen logic). */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/goods_plan.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/client_types.h"

#include <stdio.h>
#include <string.h>
typedef struct GOLDTL_Msg481 {
	int f0;                     /* 0x00 */
	unsigned char message_type; /* 0x04 */
	char pad5[3];
	int owner_entity_id;         /* 0x08 */
	int home_building_entity_id; /* 0x0c */
	char pad10[0x18];
	int game_time;                      /* 0x28 */
	int game_time_hour;                 /* 0x2c */
	int game_time_slice;                /* 0x30 */
	unsigned short game_time_tail_word; /* 0x34 */
	unsigned char f36;                  /* 0x36 */
	char pad37[1];
	int candidate_entity_ids[8]; /* 0x38 */
	int f58;                     /* 0x58 */
	int f5c;                     /* 0x5c */
	int f60;                     /* 0x60 */
	char pad64[0x1c];
	int f80; /* 0x80 */
	char pad84[0x74];
} GOLDTL_Msg481; /* SIZE 0xf8 */
#include "Develop/DieGildeAddOn/game/entity_record.h"
extern unsigned short gm_GameTimeHour;
extern int gm_GameTime;
extern int gm_GameTimeSliceDword;
extern char* lpObjektePROT;
extern unsigned char* lpGebaeudeINST;
extern unsigned char gm_CrimeGrid[];
extern LightState ai_MeisterDebugState;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int ai_MeisterAssignedEntityId;
extern char* ai_TrackedGoodPlanEntries;
extern unsigned short* gm_CityEntity;

int gm_QueryEntities(int, int, int, ...);
int gm_NextEntityQueryMatch(void);
int gm_ResolveEntityById(int, int*, int, int);
void ai_CollectGoodsResources(int, int);
void ai_PlanMeisterSupplies(int, int, int);
void ai_ArmMeisterWorkers(int, int);
void ai_MeisterCollectTrans(int);
void ai_MeisterTrade(int, int);
void ai_ManageMeisterWorkers(int);
void gm_TryAutoUpgradeBuildingSlots(int, int, int);
void ai_RequestAusbauUpgrade(int, int, int);
void ai_BuyStallGoods(int);
void ai_FlagIdleWorkersForRecovery(int);
void ai_DispatchWorkerRecovery(int);
void ai_CalcAngriff(int, int);
int gm_SearchTable67(int);
int gm_PosToStatsGrid(int, int*, int*);
int gm_CalcOwnerAndStockValue(unsigned char*, int);
int gm_AccumulateTyped2(unsigned char*);
int gm_CheckEntityType(unsigned char*);
int gm_GetBuildingTypeCategory(unsigned int);
int he_HasNoActiveAction0x62(unsigned char*);
void cm_SendCopyEntityData(GOLDTL_Msg481*);
int he_StartHandlungSearch(int, int, int, int, int);
int he_fn_Handlung(void);
unsigned short gm_RandomMod(int);
float gm_RandomFloat01(void);

#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct Master47de Master47de;

extern short gm_GameTimeTailWord;
extern char gm_SlotTableKindView[];
extern char gm_EntityNameField[];
extern char g_entity_base[];
#if defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x470360: paired native operands (D18) */
#define ADDR_7F4E05 0x79cea5
#define ADDR_85A205 0x8022a5
#else
#define ADDR_7F4E05 0x7f4e05
#define ADDR_85A205 0x85a205
#endif
/* ADDRESS: GOLDTL 0x004813b0 */
/* ADDRESS: GOLDDETL 0x00470360 */
void ai_CalcMeisterDiebe(Master47de* master)
{
	ENTITY_SLOT* meister;
	GOLDTL_Msg481 nachricht;
	char text_buf[0x400];
	float faktor;
	float max_faktor;
	int treffer;
	int i;
	int zentrum_x;
	float beste_wertung;
	int zentrum_y;
	int lager_handle;
	char* besitzer;
	unsigned char* objekt_ent;
	int summe;
	int such_treffer;
	int auswahl;
	int j;
	int ressourcen_zahl;
	unsigned char* ressourcen_zeiger;
	unsigned char* bester;
	unsigned char* objekt_handle;

	meister = (ENTITY_SLOT*) master;
	objekt_handle = 0;
	lager_handle = (int) objekt_handle;
	such_treffer = gm_QueryEntities(*(int*) (meister->home_building.s32 + 0x5d), 2, 6, 0, 0x116);
	for (;;) {
		if (such_treffer == 0) {
			break;
		}
		if (gm_ResolveEntityById(0, (int*) &objekt_ent, 0, *(int*) (such_treffer + 6)) != 0 &&
			*(
				((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[(unsigned int) ((OBJECT_INSTANCE*) objekt_ent)->type.u16])
			) == 2) {
			objekt_handle = (unsigned char*) such_treffer;
		}
		such_treffer = gm_NextEntityQueryMatch();
		if (objekt_handle == 0) {
			continue;
		}
		break;
	}
	lager_handle = (int) objekt_handle;
	if (objekt_handle == 0) {
		goto common;
	}
	ai_ProductionGoodsCount = 0;
	ai_ResourceCount = 0;
	ai_CollectGoodsResources((int) meister, (int) objekt_handle);
	ai_PlanMeisterSupplies((int) meister, (int) objekt_handle, *(int*) (meister->home_building.s32 + 0x39));
	ai_ArmMeisterWorkers((int) meister, (int) objekt_handle);
	if (ai_MeisterDebugState.owner == meister->home_building.s32 && ai_TrackedGoodPlanCount < 4) {
		j = 0;
		ressourcen_zahl = ai_ResourceCount;
		ressourcen_zeiger = (unsigned char*) ai_ResourceRequests;
		do {
			if (j >= ressourcen_zahl) {
				break;
			}
			{
				unsigned char* src = ressourcen_zeiger;
				ressourcen_zeiger = ressourcen_zeiger + 0x40;
				memcpy(&ai_TrackedGoodPlanEntries[ai_TrackedGoodPlanCount * 0x40], src, 0x40);
			}
			ai_TrackedGoodPlanCount = ai_TrackedGoodPlanCount + 1;
			j = j + 1;
		} while (ai_TrackedGoodPlanCount < 4);
	}
	ai_MeisterCollectTrans((int) meister);
	ai_MeisterTrade((int) meister, lager_handle);
common:
	ai_ManageMeisterWorkers((int) meister);
	gm_TryAutoUpgradeBuildingSlots(lager_handle, (int) meister, 10);
	ai_RequestAusbauUpgrade(lager_handle, (int) meister, 10);
	ai_BuyStallGoods((int) meister);
	if (gm_QueryEntities(*(int*) (meister->home_building.s32 + 0x5d), 2, 6, 0, 0x60) != 0) {
		ai_FlagIdleWorkersForRecovery((int) meister);
	}
	ai_DispatchWorkerRecovery((int) meister);
	if (gm_GameTimeHour <= 6 || (meister->entity_id.s32 + ((unsigned int) gm_GameTimeHour & 0xffff)) % 3 != 0) {
		meister->f_1b4.u32 = meister->f_1b4.u32 & 0xffffffdf;
		return;
	}
	if ((meister->f_1b4.u32 & 0x20) != 0) {
		return;
	}
	meister->f_1b4.u32 = meister->f_1b4.u32 | 0x20;
	summe = 0;
	treffer = 0;
	{
		int ea = ((int) gm_EntitySlotTable);
		while (ea < ((int) g_entity_base)) {
			ressourcen_zeiger = (unsigned char*) ea;
			if (ressourcen_zeiger[8] > 0 && *(unsigned short*) ressourcen_zeiger != 0xffff &&
				ressourcen_zeiger[2] != 0x0a && *(int*) (ressourcen_zeiger + 0x16c) == meister->home_building.s32 &&
				ressourcen_zeiger[0x165] != 0 && (objekt_ent = *(unsigned char**) (ressourcen_zeiger + 0x184)) != 0 &&
				*(int*) (objekt_ent + 0x2c) == *(int*) (*(int*) (ressourcen_zeiger + 0x16c) + 1)) {
				summe = summe + 1;
				if (*(int*) (ressourcen_zeiger + 0x17c) == 0) {
					treffer = treffer + 1;
				}
			}
			ea = ea + sizeof(ENTITY_RECORD);
		}
	}
	if (meister->home_building.s32 == ai_MeisterDebugState.owner) {
		ai_MeisterHelperCount = treffer;
		if (meister->ai_target_entity_id != -1) {
			ai_MeisterAssignedEntityId = gm_SearchTable67(meister->ai_target_entity_id);
		}
	}
	j = summe >> 1;
	if (j >= summe - j) {
		j = summe - j;
	}
	if (treffer < j) {
		besitzer = (char*) (((unsigned char*) meister) + 0x30);
		sprintf(text_buf, "ai_CalcMeisterDiebe(): Meister %s hat gerade keine Leute...", besitzer);
		return;
	}
	{
		unsigned char type = ((unsigned char*) ((
			int
		) gm_SlotTableKindView))[(unsigned int) (*(unsigned short*) (meister->home_building.s32 + 0x27)) * 0x21c];
		if (type == 6 || type == 7) {
			auswahl = gm_RandomMod(2) & 0xffff;
			if (auswahl != 0 && meister->ai_target_entity_id != -1 && (gm_RandomMod(2) & 0xffff) != 0) {
				goto L176c;
			}
		}
		else {
			if (gm_RandomFloat01() > 0.85 && treffer >= 3 && gm_GameTime >= 7 - gm_DifficultyLevel) {
				goto L1e70;
			}
			auswahl = gm_RandomMod(3) & 0xffff;
		}
	}
	if (auswahl == 1) {
		if (gm_RandomFloat01() < 0.95) {
			goto L2267;
		}
		besitzer = (char*) (((unsigned char*) meister) + 0x30);
		sprintf(text_buf, "ai_CalcMeisterDiebe(): Meister %s m\366chte entf\374hren", besitzer);
		max_faktor = 0;
		zentrum_y = 8;
		zentrum_x = 8;
		{
			int pa;
			int qa;
			int b;
			for (pa = (int) gm_CrimeGrid + 2; pa < (int) gm_CrimeGrid + 0xc2; pa = pa + 0x18) {
				qa = pa;
				for (b = 8; b != 0; b--) {
					float f = (float) *(unsigned short*) (qa - 2) * 0.125f + (float) *(unsigned short*) qa;
					if (!(max_faktor > f)) {
						max_faktor = f;
					}
					qa = qa + 0xc0;
				}
			}
		}
		goto L1e81;
	}
	if (auswahl == 0) {
		goto L176c;
	}
	if (auswahl == 3) {
		goto L1e70;
	}
	if (auswahl > 1) {
		goto L2267;
	}
	return;

L176c:
	besitzer = (char*) (((unsigned char*) meister) + 0x30);
	sprintf(text_buf, "ai_CalcMeisterDiebe(): Meister %s m\366chte einbrechen", besitzer);
	if (meister->ai_target_entity_id != -1) {
		bester = ressourcen_zeiger = (unsigned char*) gm_SearchTable67(meister->ai_target_entity_id);
		/* NOLINTBEGIN(bugprone-branch-clone): native clears target on null or same-town. */
		if (ressourcen_zeiger == 0) {
			meister->ai_target_entity_id = -1;
		}
		else if (
			*(unsigned short*) (ressourcen_zeiger + 0x27) == *(unsigned short*) (meister->home_building.s32 + 0x27)
		) {
			meister->ai_target_entity_id = -1;
		}
		/* NOLINTEND(bugprone-branch-clone) */
	}
	if (meister->ai_target_entity_id == -1) {
		max_faktor = 0;
		zentrum_x = 8;
		zentrum_y = 8;
		{
			int pa;
			int qa;
			int b;
			for (pa = (int) gm_CrimeGrid + 2; pa < (int) gm_CrimeGrid + 0xc2; pa = pa + 0x18) {
				qa = pa;
				for (b = 8; b != 0; b--) {
					float f = (float) *(unsigned short*) (qa - 2) * 0.125f + (float) *(unsigned short*) qa;
					if (!(f < max_faktor)) {
						max_faktor = f;
					}
					qa = qa + 0xc0;
				}
			}
		}
		if (max_faktor == 0.0f) {
			max_faktor = 1.0f;
		}
		bester = 0;
		i = 0x100;
		ressourcen_zeiger = lpGebaeudeINST;
		for (;;) {
			if (*ressourcen_zeiger != 0) {
				unsigned char* bld =
					(unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned int) *ressourcen_zeiger];
				unsigned short hid = *(unsigned short*) (ressourcen_zeiger + 0x27);
				unsigned short hsel = *(unsigned short*) (meister->home_building.s32 + 0x27);
				if (hid != hsel && hid != 0xffff && (ressourcen_zeiger[0x5a] & 1) == 0 && hid != *gm_CityEntity &&
					gm_CheckEntityType(ressourcen_zeiger) == 0 && *bld != '!' &&
					he_HasNoActiveAction0x62(ressourcen_zeiger) != 0) {
					int node = *(int*) (ressourcen_zeiger + 0x61);
					if (node == 0 || gm_PosToStatsGrid(node + 0x4c, &zentrum_x, &zentrum_y) == 0) {
						faktor = 0;
					}
					else {
						int off = (zentrum_y + zentrum_x * 8) * 0x18;
						faktor = 1.0f - ((float) *(unsigned short*) (gm_CrimeGrid + off) * 0.125f +
										 (float) *(unsigned short*) (gm_CrimeGrid + off + 2)) /
											max_faktor;
					}
					j = gm_GetBuildingProtLevel(ressourcen_zeiger);
					faktor = (8.0f - (float) j) * faktor * 0.5;
					faktor = (float) (gm_RandomMod(100) & 0xffff) * faktor * 0.01;
					if (bester != 0) {
						int a2 = gm_CalcOwnerAndStockValue(ressourcen_zeiger, lager_handle != 0);
						float fa = (float) a2 * faktor;
						int b2 = gm_CalcOwnerAndStockValue(bester, lager_handle != 0);
						if (!(fa > (float) b2 * beste_wertung)) {
							goto L1a0c2;
						}
						beste_wertung = faktor;
					}
					else {
						beste_wertung = faktor;
					}
					bester = ressourcen_zeiger;
				}
			}
		L1a0c2:
			ressourcen_zeiger = ressourcen_zeiger + 0xa9;
			if (--i == 0) {
				break;
			}
		}
		if (bester == 0) {
			meister->ai_target_entity_id = -1;
			goto L2267;
		}
		meister->ai_target_entity_id = *(int*) (bester + 1);
	}
	if (bester == 0) {
		goto L2267;
	}
	such_treffer = gm_QueryEntities(*(int*) (meister->home_building.s32 + 0x5d), 1, 0, 0xca);
	for (;;) {
		if (such_treffer == 0) {
			goto Lcae;
		}
		if (*(int*) (such_treffer + 0x2a) == *(int*) (bester + 1)) {
			if (*(unsigned char*) (such_treffer + 0x37) >= 0x5f) {
				break;
			}
			faktor = (float) *(unsigned char*) (such_treffer + 0x37);
			auswahl = gm_RandomMod(0x14) & 0xffff;
			if (faktor < (float) auswahl + (float) *(unsigned char*) (such_treffer + 0x36) * 2.0f) {
				goto Lcae;
			}
			break;
		}
		such_treffer = gm_NextEntityQueryMatch();
	}
	such_treffer = he_StartHandlungSearch(2, 0, 0x40, 3, *(int*) (meister->home_building.s32 + 1));
	for (;;) {
		if (such_treffer == 0) {
			break;
		}
		if (*(int*) (such_treffer + 0xac) == *(int*) (bester + 1)) {
			goto Lc7e;
		}
		such_treffer = he_fn_Handlung();
	}
	such_treffer = he_StartHandlungSearch(2, 0, 0x3f, 3, *(int*) (meister->home_building.s32 + 1));
	for (;;) {
		if (such_treffer == 0) {
			break;
		}
		if (*(int*) (bester + 1) == *(int*) (such_treffer + 0xac)) {
			goto Lc7e;
		}
		such_treffer = he_fn_Handlung();
	}
	besitzer = (char*) (((unsigned char*) meister) + 0x30);
	sprintf(text_buf, "ai_CalcMeisterDiebe(): Meister %s bricht bei '%s' ein", besitzer, (char*) (bester + 5));
	memset(&nachricht, 0, sizeof nachricht);
	{
		BUILDING_RECORD* h = (BUILDING_RECORD*) meister->home_building.s32;
		nachricht.message_type = 0x3f;
		nachricht.owner_entity_id = *(int*) ((unsigned int) h->slot_index.u16 * 0x21c + ((int) gm_EntityIdField));
		nachricht.home_building_entity_id = h->entity_id.s32;
		nachricht.game_time = gm_GameTime;
		nachricht.game_time_hour = *(int*) &gm_GameTimeHour;
		nachricht.game_time_slice = gm_GameTimeSliceDword;
		nachricht.game_time_tail_word = *(unsigned short*) ((int) &gm_GameTimeTailWord);
		nachricht.f36 = 1;
		nachricht.f58 = *(int*) (bester + 1);
		nachricht.f5c = h->entity_id.s32;
	}
	ressourcen_zahl = treffer;
	if (ressourcen_zahl >= 8) {
		ressourcen_zahl = 8;
	}
	i = 0;
	if (ressourcen_zahl > 0) {
		unsigned char* p = (unsigned char*) ADDR_7F4E05;
		while ((int) p < ADDR_85A205) {
			if (*(unsigned short*) (p - 0x165) != 0xffff && *(int*) (p + 7) == meister->home_building.s32 && *p != 0 &&
				*(int*) (p + 0x17) == 0 && *(int*) (p + 0x1f) != 0 &&
				*(int*) (*(int*) (p + 0x1f) + 0x2c) == *(int*) (*(int*) (p + 7) + 1)) {
				nachricht.candidate_entity_ids[i] = *(int*) (p - 0x161);
				i = i + 1;
			}
			p = p + 0x21c;
			if (i >= ressourcen_zahl) {
				break;
			}
		}
	}
	if (i < 8) {
		for (; i < 8; i++) {
			nachricht.candidate_entity_ids[i] = -1;
		}
	}
	if (nachricht.candidate_entity_ids[0] != -1) {
		cm_SendCopyEntityData(&nachricht);
	}
	meister->ai_target_entity_id = -1;
	return;

Lc7e:
	besitzer = (char*) (((unsigned char*) meister) + 0x30);
	sprintf(
		text_buf,
		"ai_CalcMeisterDiebe(): Meister %s hat aber noch eine Spionage bei '%s' nicht beendet",
		besitzer,
		(char*) (bester + 5)
	);
	return;

Lcae:
	such_treffer = he_StartHandlungSearch(2, 0, 0x40, 3, *(int*) (meister->home_building.s32 + 1));
	for (;;) {
		if (such_treffer == 0) {
			break;
		}
		if (*(int*) (such_treffer + 0xac) == *(int*) (bester + 1)) {
			goto Le3e;
		}
		such_treffer = he_fn_Handlung();
	}
	such_treffer = he_StartHandlungSearch(2, 0, 0x3f, 3, *(int*) (meister->home_building.s32 + 1));
	for (;;) {
		if (such_treffer == 0) {
			break;
		}
		if (*(int*) (such_treffer + 0xac) == *(int*) (bester + 1)) {
			goto Le3e;
		}
		such_treffer = he_fn_Handlung();
	}
	besitzer = (char*) (((unsigned char*) meister) + 0x30);
	sprintf(text_buf, "ai_CalcMeisterDiebe(): Meister %s spioniert bei '%s'", besitzer, (char*) (bester + 5));
	memset(&nachricht, 0, sizeof nachricht);
	{
		BUILDING_RECORD* h = (BUILDING_RECORD*) meister->home_building.s32;
		nachricht.message_type = 0x40;
		nachricht.owner_entity_id = *(int*) ((unsigned int) h->slot_index.u16 * 0x21c + ((int) gm_EntityIdField));
		nachricht.home_building_entity_id = h->entity_id.s32;
		nachricht.game_time = gm_GameTime;
		nachricht.game_time_hour = *(int*) &gm_GameTimeHour;
		nachricht.game_time_slice = gm_GameTimeSliceDword;
		nachricht.game_time_tail_word = *(unsigned short*) ((int) &gm_GameTimeTailWord);
		nachricht.f36 = 1;
		nachricht.f58 = *(int*) (bester + 1);
		nachricht.f5c = h->entity_id.s32;
	}
	ressourcen_zahl = treffer;
	if (ressourcen_zahl >= 8) {
		ressourcen_zahl = 8;
	}
	i = 0;
	if (ressourcen_zahl > 0) {
		unsigned char* p = (unsigned char*) ADDR_7F4E05;
		while ((int) p < ADDR_85A205) {
			if (*(unsigned short*) (p - 0x165) != 0xffff && *(int*) (p + 7) == meister->home_building.s32 && *p != 0 &&
				*(int*) (p + 0x17) == 0 && *(int*) (p + 0x1f) != 0 &&
				*(int*) (*(int*) (p + 0x1f) + 0x2c) == *(int*) (*(int*) (p + 7) + 1)) {
				nachricht.candidate_entity_ids[i] = *(int*) (p - 0x161);
				i = i + 1;
			}
			p = p + 0x21c;
			if (i >= ressourcen_zahl) {
				break;
			}
		}
	}
	if (i < 8) {
		for (; i < 8; i++) {
			nachricht.candidate_entity_ids[i] = -1;
		}
	}
	cm_SendCopyEntityData(&nachricht);
	return;

Le3e:
	besitzer = (char*) (((unsigned char*) meister) + 0x30);
	sprintf(
		text_buf,
		"ai_CalcMeisterDiebe(): Meister %s hat schon eine Spionage bei '%s' laufen",
		besitzer,
		(char*) (bester + 5)
	);
	return;

L1e70:
	ai_CalcAngriff((int) meister, (int) objekt_handle);
	goto L2267;

L1e81:
	if (max_faktor == 0.0f) {
		max_faktor = 1.0f;
	}
	bester = 0;
	i = 0x100;
	ressourcen_zeiger = lpGebaeudeINST;
	for (;;) {
		if (*ressourcen_zeiger != 0) {
			int cat = gm_GetBuildingTypeCategory(*ressourcen_zeiger);
			unsigned short hid = *(unsigned short*) (ressourcen_zeiger + 0x27);
			unsigned short hsel = *(unsigned short*) (meister->home_building.s32 + 0x27);
			if (hid != hsel && hid != 0xffff && (ressourcen_zeiger[0x5a] & 1) == 0 && cat != 3 && cat != 5 &&
				cat != 0) {
				unsigned char* candidate = (unsigned char*) ((int) gm_EntitySlotTable) + (unsigned int) hid * 0x21c;
				BUILDING_RECORD* q = (BUILDING_RECORD*) *(int*) ((unsigned char*) ((int) gm_EntitySlotTable) +
																 (unsigned int) hid * 0x21c + 0x16c);
				if ((q == 0 || q->slot_index.u16 != hsel) &&
					((unsigned char*) ((int) gm_EntitySlotTable))[(unsigned int) hid * 0x21c + 2] <= 7) {
					int node = *(int*) (ressourcen_zeiger + 0x61);
					if (node == 0 || gm_PosToStatsGrid(node + 0x4c, &zentrum_x, &zentrum_y) == 0) {
						faktor = 0;
					}
					else {
						int off = (zentrum_y + zentrum_x * 8) * 0x18;
						faktor = 1.0f - ((float) *(unsigned short*) (gm_CrimeGrid + off) * 0.125f +
										 (float) *(unsigned short*) (gm_CrimeGrid + off + 2)) /
											max_faktor;
					}
					faktor = (float) (gm_RandomMod(100) & 0xffff) * faktor * 0.01;
					if (bester != 0) {
						int a2 = gm_AccumulateTyped2(
							(unsigned char*) ((int) gm_EntitySlotTable) +
							(unsigned int) *(unsigned short*) (ressourcen_zeiger + 0x27) * 0x21c
						);
						float fa = (float) a2 * faktor;
						int b2 = gm_AccumulateTyped2(
							(unsigned char*) ((int) gm_EntitySlotTable) +
							(unsigned int) *(unsigned short*) (bester + 0x27) * 0x21c
						);
						if (!(fa > (float) b2 * beste_wertung)) {
							goto L1a0c;
						}
						beste_wertung = faktor;
					}
					else {
						beste_wertung = faktor;
					}
					bester = ressourcen_zeiger;
				}
			}
		}
	L1a0c:
		ressourcen_zeiger = ressourcen_zeiger + 0xa9;
		if (--i == 0) {
			break;
		}
	}
	if (gm_QueryEntities(*(int*) (meister->home_building.s32 + 0x5d), 1, 0, 0x65) == 0 || bester == 0 ||
		*(int*) (meister->home_building.s32 + 0x65) != -1) {
		goto L2267;
	}
	if (he_StartHandlungSearch(2, 0, 0x3c, 3, *(int*) (meister->home_building.s32 + 1)) != 0) {
		return;
	}
	besitzer = (char*) (((unsigned char*) meister) + 0x30);
	sprintf(
		text_buf,
		"ai_CalcMeisterDiebe(): Meister %s entf\374hrt %s aus '%s'",
		besitzer,
		(char*) (bester + 5),
		(char*) ((unsigned int) *(unsigned short*) (bester + 0x27) * 0x21c + ((int) gm_EntityNameField))
	);
	memset(&nachricht, 0, sizeof nachricht);
	{
		BUILDING_RECORD* h = (BUILDING_RECORD*) meister->home_building.s32;
		nachricht.message_type = 0x3c;
		nachricht.owner_entity_id = *(int*) ((unsigned int) h->slot_index.u16 * 0x21c + ((int) gm_EntityIdField));
		nachricht.home_building_entity_id = h->entity_id.s32;
		nachricht.game_time = gm_GameTime;
		nachricht.game_time_hour = *(int*) &gm_GameTimeHour;
		nachricht.game_time_slice = gm_GameTimeSliceDword;
		nachricht.game_time_tail_word = *(unsigned short*) ((int) &gm_GameTimeTailWord);
		nachricht.f36 = 1;
		nachricht.f58 = *(int*) ((unsigned int) *(unsigned short*) (bester + 0x27) * 0x21c + ((int) gm_EntityIdField));
		nachricht.f5c = *(int*) (bester + 1);
		nachricht.f60 = h->entity_id.s32;
	}
	ressourcen_zahl = MIN(treffer, gm_RandomMod(3) + 1);
	i = 0;
	if (ressourcen_zahl > 0) {
		unsigned char* p = (unsigned char*) ADDR_7F4E05;
		while ((int) p < ADDR_85A205) {
			if (*(unsigned short*) (p - 0x165) != 0xffff && *(int*) (p + 7) == meister->home_building.s32 && *p != 0 &&
				*(int*) (p + 0x17) == 0 && *(int*) (p + 0x1f) != 0 &&
				*(int*) (*(int*) (p + 0x1f) + 0x2c) == *(int*) (*(int*) (p + 7) + 1)) {
				nachricht.candidate_entity_ids[i] = *(int*) (p - 0x161);
				i = i + 1;
			}
			p = p + 0x21c;
			if (i >= ressourcen_zahl) {
				break;
			}
		}
	}
	if (i < 8) {
		for (; i < 8; i++) {
			nachricht.candidate_entity_ids[i] = -1;
		}
	}
	if (nachricht.candidate_entity_ids[0] != -1) {
		cm_SendCopyEntityData(&nachricht);
	}
	meister->ai_target_entity_id = -1;
	return;

L2267:
	besitzer = (char*) (((unsigned char*) meister) + 0x30);
	sprintf(text_buf, "ai_CalcMeisterDiebe(): Meister %s m\366chte Taschen dieben", besitzer);
	memset(&nachricht, 0, sizeof nachricht);
	{
		BUILDING_RECORD* h = (BUILDING_RECORD*) meister->home_building.s32;
		unsigned int id = h->slot_index.u16;
		nachricht.message_type = 0x61;
		nachricht.owner_entity_id = *(int*) ((unsigned int) h->slot_index.u16 * 0x21c + ((int) gm_EntityIdField));
		nachricht.home_building_entity_id = h->entity_id.s32;
		nachricht.game_time = gm_GameTime;
		nachricht.game_time_hour = *(int*) &gm_GameTimeHour;
		nachricht.game_time_slice = gm_GameTimeSliceDword;
		nachricht.game_time_tail_word = *(unsigned short*) ((int) &gm_GameTimeTailWord);
		nachricht.f36 = 1;
		nachricht.f80 = *(int*) ((unsigned int) h->slot_index.u16 * 0x21c + ((int) gm_EntityIdField));
	}
	ressourcen_zahl = treffer;
	if (ressourcen_zahl >= 8) {
		ressourcen_zahl = 8;
	}
	i = 0;
	if (ressourcen_zahl > 0) {
		unsigned char* p = (unsigned char*) ADDR_7F4E05;
		while ((int) p < ADDR_85A205) {
			if (*(unsigned short*) (p - 0x165) != 0xffff && *(int*) (p + 7) == meister->home_building.s32 && *p != 0 &&
				*(int*) (p + 0x17) == 0 && *(int*) (p + 0x1f) != 0 &&
				*(int*) (*(int*) (p + 0x1f) + 0x2c) == *(int*) (*(int*) (p + 7) + 1)) {
				nachricht.candidate_entity_ids[i] = *(int*) (p - 0x161);
				i = i + 1;
			}
			p = p + 0x21c;
			if (i >= ressourcen_zahl) {
				break;
			}
		}
	}
	if (i < 8) {
		for (; i < 8; i++) {
			nachricht.candidate_entity_ids[i] = -1;
		}
	}
	if (nachricht.candidate_entity_ids[0] != -1) {
		cm_SendCopyEntityData(&nachricht);
	}
	return;
}
