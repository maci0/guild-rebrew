extern unsigned short* cut_CombatAttackerEntity;
extern char g_9b4908[];
#ifdef REBREW_GOLD
extern unsigned short* cut_CombatDefenderEntity;
extern int cut_CombatCancelledEntity;
extern int cut_CombatResolved;
extern int cut_PlunderedAmount;
extern int cut_SkipMode;
#endif
/* Combat-state neighbours addressed from cut_CombatActive and
 * cut_CombatAttackerEntity. GOLDDETL 0x4c4730 reads 0x6365f4, 0x636504,
 * 0x636500 and 0x71d924 (D18). */
#if defined(REBREW_GOLDDETL)
#define CUT_ARENA_TIMER_OFS 0x808
#define CUT_TEAM_B_DUMMIES_OFS 0x718
#define CUT_TEAM_A_DUMMIES_OFS 0x714
#define CUT_ATTACKER_FLAG_OFS 0x176c
#elif defined(REBREW_GOLD)
#define CUT_ARENA_TIMER_OFS 0x808
#define CUT_TEAM_B_DUMMIES_OFS 0x718
#define CUT_TEAM_A_DUMMIES_OFS 0x714
#define CUT_ATTACKER_FLAG_OFS 0x1764
#else
#define CUT_ARENA_TIMER_OFS 0x820
#define CUT_TEAM_B_DUMMIES_OFS 0x730
#define CUT_TEAM_A_DUMMIES_OFS 0x72c
#define CUT_ATTACKER_FLAG_OFS 0x196c
#endif
/* Guard shift selection: validates the party's two linked id lists, then
 * either animates the choice (cutscene mode) or runs the modal dialog. */

typedef struct Ent {
	unsigned short id;
	char pad2[6];
	unsigned char live;
} Ent;

/* 0xb8-byte entity query accumulator filled by gm_CalcEntityInventoryStats. */
typedef struct Query {
	int count;
	int f4;
	char pad8[0xa8];
	int total;
	int fbc;
} Query;

typedef struct COMBAT_CUTSCENE_DLG {
	char pad0[0xc];
	int rec;
	char pad10[4];
	int actor;
	char pad18[0x1c];
	int first;
	int second;
	char pad3c[0x40];
	unsigned char flags;
	char pad7d[3];
	int list_a[16];
	int list_b[16];
	int list_c[3];
	int owner;
} COMBAT_CUTSCENE_DLG;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
/* clang-format on */
int cut_GetRandSeed(void);
void cut_SetRandSeed(int);
Ent* gm_LookupEntityRecordById(int);
int gm_FindRecordById(int);
void gm_CalcEntityInventoryStats(int, Query*);
int gm_StartFilteredEntitySearch(int, int, int);
float gm_CalcCombatStrength(Ent*);
char gm_CheckCombatGearWear(char* entity);
int __ftol(void);
unsigned short gm_RandomMod(int);
float gm_ApplyEntityHealthDelta(unsigned short, int);
void cut_SetupBattleArena(COMBAT_CUTSCENE_DLG*);
void cut_RefreshCombatContextCharacters(void);
void cut_PlaceCombatTeamAtDummies(int*, int);
void d3_BlendSceneLightingPreset(int, int, float, int);
void cut_RunCombatStartDialog(COMBAT_CUTSCENE_DLG*);
void cut_RunTurnRound(unsigned char* cutscene, int id);
void d2_DestroyElement(int);
void d2_ShowCombatEndCutscene(COMBAT_CUTSCENE_DLG*);
/* clang-format off */
#include "Develop/Units/Msx/msx.h"
/* clang-format on */
void io_FormatTextBuffer(char*, int, ...);
void d2_ShowMessageBox(char*, unsigned int);
int gm_QueryEntities(int, int, int, ...);
int gm_TransferAndSellAssets(char* bld1, char* bld2, char* entity, char* otherEntity);
int cut_PlunderBuildingCarts(int* cutscene, char* building, int* attacker, int unusedDefender, float scale);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
/* ADDRESS: GOLDTL 0x004d77e0 */
/* ADDRESS: GOLDDETL 0x004c4730 */
/* ADDRESS: GOLD 0x004d63e0 */
void cut_RunCombatCutscene(COMBAT_CUTSCENE_DLG* p)
{
	int changed;
	int flag;
	int saved;
	int i;
	int e;
	int v;
	int w;
	int t;
	Ent* ep;
	Query q;
	char buf[0x800];

	flag = 0;
	saved = cut_GetRandSeed();
	changed = 0;
	for (i = 0; i < 0x10; i++) {
		if (p->list_a[i] != -1 && gm_LookupEntityRecordById(p->list_a[i]) == 0) {
			flag = 1;
			p->list_a[i] = -1;
		}
	}
	for (i = 0; i < 0x10; i++) {
		if (p->list_b[i] != -1) {
			if (gm_LookupEntityRecordById(p->list_b[i]) == 0) {
				flag = 1;
				p->list_b[i] = -1;
			}
			else {
				changed++;
			}
		}
	}
	if (p->flags & 1) {
		for (i = 0; i < 3; i++) {
			if (p->list_c[i] != -1) {
				e = gm_FindRecordById(p->list_c[i]);
				if (e == 0 || (gm_CalcEntityInventoryStats(e, &q), q.total <= 0)) {
					flag = 2;
				}
			}
		}
	}
	if (gm_StartFilteredEntitySearch(1, 1, p->owner) == 0 || flag == 2 || changed == 0) {
		return;
	}
	if (*&cut_SkipMode == 0) {
		*(int*) ((int) &cut_CombatActive + CUT_ARENA_TIMER_OFS) = 0xc8;
		*&cut_CombatActive = p->rec;
		cut_SetupBattleArena(p);
		cut_RefreshCombatContextCharacters();
		cut_PlaceCombatTeamAtDummies(p->list_b, ((int) &cut_CombatActive + CUT_TEAM_B_DUMMIES_OFS));
		cut_PlaceCombatTeamAtDummies(p->list_a, ((int) &cut_CombatActive + CUT_TEAM_A_DUMMIES_OFS));
		cut_RunGfxCutscene(p);
		if (*(int*) ((int) &cut_CombatAttackerEntity + CUT_ATTACKER_FLAG_OFS) != 0) {
			d3_BlendSceneLightingPreset(2, 0, 1.0f, 1);
		}
		else {
			d3_UpdateDaylightPhase((char*) &gm_GameTime);
		}
		*&cut_CombatCancelledEntity = 0;
		*&cut_CombatResolved = 0;
		*&cut_PlunderedAmount = 0;
		cut_RunCombatStartDialog(p);
		cut_SetRandSeed(saved);
		cut_RefreshCombatContextCharacters();
		cut_RefreshCombatContextCharacters();
		cut_RunTurnRound(p, 0);
		if (*&cut_CombatCancelledEntity == 0 && *&cut_CombatResolved == 0) {
			cut_RunTurnRound(p, 0);
		}
		if (*&cut_CombatResolved == 0) {
			for (t = (int) &g_9b4908; t < ((int) &g_9b4908 + 0x140); t += 0x14) {
				if (*(int*) t != -1) {
					d2_DestroyElement(*(int*) t);
				}
				*(int*) t = -1;
				*(int*) (t - 4) = 0;
				*(int*) (t + 4) = 0;
			}
			d2_ShowCombatEndCutscene(p);
			cut_RunCombatFlightOutro(p);
		}
		else if (*&cut_PlunderedAmount != 0 && *(char*) (*(int*) &cut_CombatDefenderEntity + 2) == 6) {
			v = 0;
			w = gm_StartFilteredEntitySearch(1, 1, *(int*) (*(int*) ((int) &cut_CombatAttackerEntity + 0x1c) + 0x10c));
			if (w != 0) {
				v = gm_QueryEntities(*(int*) (w + 0x5d), 2, 6, 0, 0x116);
			}
			if (*&cut_PlunderedAmount > 0) {
				if (v == 0) {
					io_FormatTextBuffer(buf, 0x1144, *&cut_PlunderedAmount);
				}
				else {
					io_FormatTextBuffer(buf, 0x1145, *&cut_PlunderedAmount);
				}
			}
			else {
				io_FormatTextBuffer(buf, 0x1146);
			}
			d2_ShowMessageBox(buf, 0x10);
		}
		cut_CleanupCombatScene(p);
		return;
	}
	changed = 0;
	saved = 0;
	*(int*) &cut_CombatDefenderEntity = (int) gm_LookupEntityRecordById(p->first);
	*(int*) &cut_CombatAttackerEntity = (int) gm_LookupEntityRecordById(p->second);
	for (i = 0; i < 0x10; i++) {
		if (p->list_a[i] != -1) {
			ep = gm_LookupEntityRecordById(p->list_a[i]);
			if (ep != 0 && ep->live != 0 && ep->live != 4) {
				changed = (gm_CalcCombatStrength(ep) + changed);
				gm_ApplyEntityHealthDelta(ep->id, gm_RandomMod(10) * -20);
			}
		}
	}
	for (i = 0; i < 0x10; i++) {
		if (p->list_b[i] != -1) {
			ep = gm_LookupEntityRecordById(p->list_b[i]);
			if (ep != 0 && ep->live != 0 && ep->live != 4) {
				saved = (gm_CalcCombatStrength(ep) + saved);
				gm_ApplyEntityHealthDelta(ep->id, gm_RandomMod(10) * -20);
			}
		}
	}
	v = gm_RandomMod(0x1e) + saved;
	w = gm_RandomMod(0x1e) + changed;
	if (v > w) {
		changed = *(int*) &cut_CombatDefenderEntity;
	}
	else {
		changed = *(int*) &cut_CombatAttackerEntity;
	}
	for (i = 0; i < 0x10; i++) {
		if (p->list_a[i] != -1 && (ep = gm_LookupEntityRecordById(p->list_a[i])) != 0) {
			gm_CheckCombatGearWear(ep);
		}
	}
	for (i = 0; i < 0x10; i++) {
		if (p->list_b[i] != -1 && (ep = gm_LookupEntityRecordById(p->list_a[i])) != 0) {
			gm_CheckCombatGearWear(ep);
		}
	}
	if (p->flags & 2) {
		if (changed == *(int*) &cut_CombatDefenderEntity) {
			v = gm_StartFilteredEntitySearch(1, 1, p->owner);
			w = gm_StartFilteredEntitySearch(1, 1, p->actor);
			gm_TransferAndSellAssets(w, v, *(int*) &cut_CombatDefenderEntity, *(int*) &cut_CombatAttackerEntity);
		}
		return;
	}
	if (p->flags & 4) {
		return;
	}
	if (!(p->flags & 1)) {
		return;
	}
	if (changed == *(int*) &cut_CombatDefenderEntity) {
		v = gm_StartFilteredEntitySearch(1, 1, p->owner);
		cut_PlunderBuildingCarts(p, v, *(int*) &cut_CombatDefenderEntity, *(int*) &cut_CombatAttackerEntity, 100.0f);
	}
}
