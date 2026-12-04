#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/client_placement.h"
#include "Develop/DieGildeAddOn/game/mission_ids.h"
typedef struct Cmd {
	int op;
	int id;
	char pad8[0x14];
	int level;
} Cmd;
// SIZE 0x20

typedef struct Spec {
	char pad0[0x14];
	int need;
} Spec;
// SIZE 0x18

extern char gm_InWorldHud;
extern int gm_MissionCheckTriggerFlag;
extern signed char gm_SelectedMissionIndex;

Spec* __cdecl gm_LookupMissionSpec(int op);
char* __cdecl gm_LookupEntityRecordById(int id);
int __cdecl gm_CheckStatRankThreshold(char* t, Spec* s);
int __cdecl ai_FilterRankCandidateLimit(char* t, Cmd* c, Spec* s);
int __cdecl gm_HasMinDynastyWealth(char* t, Spec* s);
int __cdecl gm_HasMinEntityGold(char* t, Spec* s);
int __cdecl gm_HasSkillThreshold(char* t, Spec* s);
int __cdecl gm_HasMissionOfficeWithinLimit(char* t, Cmd* c, Spec* s);
int __cdecl gm_HasMatureCategory2Building(char* t, Spec* s);
int __cdecl gm_HasThreeFullyEquippedBuildings(char* t, Spec* s);
int __cdecl gm_CheckCombinedAmountThreshold(char* t, Spec* s);
int __cdecl gm_CheckPrimaryAmountThreshold(int id, char* thr);
int __cdecl gm_HasMinOwnedEntityPercent(char* t, Spec* s);
int __cdecl gm_HasThreeType7Entities(char* t, Cmd* c, Spec* s);
int __cdecl gm_HasBuildingGroupMonopoly(char* t, Spec* s);
int __cdecl gm_HasAllCategoryBuildings(char* t, Cmd* c, Spec* s);
int __cdecl gm_CheckCityStatThresholds(char* t, Spec* s);
int __cdecl gm_CheckEconomyCandidateLimit(char* t, Cmd* c, Spec* s);

/* ADDRESS: GOLD 0x004b4f00 */
/* ADDRESS: GOLDTL 0x004b5070 */
/* ADDRESS: GOLDDE 0x004a3360 */
int __cdecl gm_CheckMissionCondition(Cmd* c)
{
	Spec* s;
	char* t;

	s = gm_LookupMissionSpec(c->op);
	if (gm_InWorldHud == 0 || s == 0) {
		return 0;
	}
	if (gm_MissionCheckTriggerFlag == 1 && gm_SelectedMissionIndex >= 0 && gm_SelectedMissionIndex <= 5) {
		gm_MissionCheckTriggerFlag = 0;
		return 1;
	}
	t = gm_LookupEntityRecordById(c->id);
	if (t == 0) {
		return 0;
	}
	switch (c->op) {
	case 1:
	case 6:
	case 14:
	case 22:
	case 32:
		return ai_ExceedsEntityGoldThreshold(t, s);
	case 2:
	case 7:
		return gm_CheckStatRankThreshold(t, s);
	case 3:
	case 10:
	case 24:
		return ai_FilterRankCandidateLimit(t, c, s);
	case 5:
	case 13:
	case 21:
	case 30:
		return gm_HasMinDynastyWealth(t, s);
	case gm_MISSION_HAS_MIN_ENTITY_GOLD:
		return gm_HasMinEntityGold(t, s);
	case 4:
	case 9:
	case 29:
		return gm_HasSkillThreshold(t, s);
	case 15:
	case 16:
	case 17:
	case 18:
	case 34:
	case 35:
		return gm_HasMissionOfficeWithinLimit(t, c, s);
	case 11:
	case 19:
	case 23:
	case 28:
	case 40:
		return c->level >= s->need;
	case gm_MISSION_HAS_MATURE_CATEGORY2_BUILDING:
		return gm_HasMatureCategory2Building(t, s);
	case gm_MISSION_HAS_THREE_FULLY_EQUIPPED_BUILDINGS:
		return gm_HasThreeFullyEquippedBuildings(t, s);
	case 20:
	case 25:
	case 36:
		return gm_CheckCombinedAmountThreshold(t, s);
	case 26:
	case 37:
		return gm_CheckPrimaryAmountThreshold(t, s);
	case gm_MISSION_CHECK_SECONDARY_AMOUNT_THRESHOLD:
		return gm_CheckSecondaryAmountThreshold(t, s);
	case gm_MISSION_HAS_MIN_OWNED_ENTITY_PERCENT:
		return gm_HasMinOwnedEntityPercent(t, s);
	case gm_MISSION_HAS_ENTITY_TYPES13_AND_OPTIONAL_OWNERSHIP:
		return gm_HasEntityTypes13AndOptionalOwnership(t, s);
	case gm_MISSION_HAS_THREE_ENTITY_HOLDINGS:
		return gm_HasThreeEntityHoldings(t, s);
	case gm_MISSION_HAS_THREE_TYPE7_ENTITIES:
		return gm_HasThreeType7Entities(t, c, s);
	case gm_MISSION_HAS_BUILDING_GROUP_MONOPOLY:
		return gm_HasBuildingGroupMonopoly(t, s);
	case gm_MISSION_HAS_ALL_CATEGORY_BUILDINGS:
		return gm_HasAllCategoryBuildings(t, c, s);
	case gm_MISSION_CHECK_CITY_STAT_THRESHOLDS:
		return gm_CheckCityStatThresholds(t, s);
	case gm_MISSION_CHECK_ECONOMY_CANDIDATE_LIMIT:
		return gm_CheckEconomyCandidateLimit(t, c, s);
	case gm_MISSION_HAS_MIN_BUILDING_OWNERSHIP_SHARE:
		return gm_HasMinBuildingOwnershipShare(t, s);
	case gm_MISSION_HAS_ZERO_LAW0X11_TO1C_SUM:
		return gm_HasZeroLaw0x11To1cSum(t, s);
	case gm_MISSION_HAS_NO_TYPE5_OWNER:
		return gm_HasNoType5Owner(t, s);
	}
	return 0;
}
