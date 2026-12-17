/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"

#include <stdio.h>
/* clang-format on */

#pragma pack(push, 1)
/* SIZE 0x29 */
typedef struct {
	unsigned char office;
	char pad1[4];
	char name[0x22];
	unsigned short owner;
} Bld47de;

/* SIZE 0x24d */
typedef struct {
	unsigned char kind;
	char pad1[0x24c];
} Office47de;
#pragma pack(pop)

/* SIZE 0x21c */
typedef struct {
	char pad0[0x21c];
} Ent47de;

/* SIZE 0x1bc */
typedef struct {
	unsigned short id;
	char pad2[0x2e];
	char name[0x13c];
	Bld47de* bld;
	char pad170[0x44];
	unsigned char flags;
	char pad1b5[3];
	int budget;
} Master47de;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
/* clang-format on */
/* SIZE 0xe */

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char* ai_CurrentMeisterBuilding;
extern LightState ai_MeisterDebugState;
extern Master47de* ai_EvaluatedMeister;
extern Ent47de* ai_EvaluatedMeisterOwner;
extern int ai_EvaluatedMeisterBudget;

int gm_CanEvaluateMaster(char*);
int gm_AccumulateTyped2(void*);

void ai_RunResourceMaster(Master47de*);
void ai_CalcMeisterWache(Master47de*);
void ai_CalcMeisterDiebe(Master47de*);
void ai_CalcMeisterRaeuber(Master47de*);
void ai_CalcMeisterBank(Master47de*);
void ai_CalcMeisterLager(Master47de*);
void ai_PlanMasterProduction(Master47de*);
void ai_RunWorkshopMaster(Master47de*);
void ai_UpdateMeisterBuilding(Master47de*);
void ai_StartMeisterProduction(Master47de*);

/* ADDRESS: GOLDDETL 0x0046ce00 */
void ai_EvaluateMeister(char* ent)
{
	Master47de* m = (Master47de*) ent;
	char buf[0x100];
	unsigned char k;

	if ((*(GAME_TIMESTAMP*) &gm_GameTime).hour < 6 ||
		((*(GAME_TIMESTAMP*) &gm_GameTime).hour == 6 && (*(GAME_TIMESTAMP*) &gm_GameTime).minute < 30)) {
		return;
	}
	if (gm_CanEvaluateMaster((char*) m) == 0) {
		return;
	}
	if (!(m->flags & 1)) {
		return;
	}
	if (m == (Master47de*) ai_CurrentMeisterBuilding) {
		sprintf(
			buf,
			"Evaluation von Meister %s in %s beginnt...",
			((Master47de*) ai_CurrentMeisterBuilding)->name,
			((Master47de*) ai_CurrentMeisterBuilding)->bld->name
		);
		sprintf(buf, "Aktuelles Budget: %li", ((Master47de*) ai_CurrentMeisterBuilding)->budget);
		sprintf(
			buf,
			"Tats\xe4"
			"chlich verf\xfcgbares Budget: %li",
			gm_AccumulateTyped2(&((Ent47de*) gm_EntitySlotTable)[m->bld->owner])
		);
	}
	if (m->bld->owner == m->id) {
		m->budget = gm_AccumulateTyped2(m);
	}
	if (m->bld == ((Bld47de*) d2_VisitedBuilding) || m->bld == ((Bld47de*) d2_InteriorBuilding)) {
		ai_MeisterDebugState.owner = (char*) m->bld;
		ai_EvaluatedMeister = m;
		ai_EvaluatedMeisterOwner = &((Ent47de*) gm_EntitySlotTable)[m->bld->owner];
		ai_EvaluatedMeisterBudget = m->budget;
	}
	if (gm_GetBuildingTypeCategory(m->bld->office) == 1 || gm_GetBuildingTypeCategory(m->bld->office) == 4) {
		k = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[m->bld->office].category;
		if (k == 0xe || k == 8 || k == 0x20) {
			ai_StartMeisterProduction(m);
		}
		else if (k == 0x1d) {
			ai_PlanMasterProduction(m);
		}
		else if (k == 0x1f) {
			ai_RunWorkshopMaster(m);
		}
		else {
			ai_UpdateMeisterBuilding(m);
		}
	}
	else if (gm_GetBuildingTypeCategory(m->bld->office) == 2) {
		ai_RunResourceMaster(m);
	}
	else {
		k = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[m->bld->office].category;
		if (k == 0x13) {
			ai_CalcMeisterWache(m);
		}
		else if (k == 4) {
			ai_CalcMeisterDiebe(m);
		}
		else if (k == 0x10) {
			ai_CalcMeisterRaeuber(m);
		}
		else if (k == 5) {
			ai_CalcMeisterBank(m);
		}
		else if (k == 9) {
			ai_CalcMeisterLager(m);
		}
	}
}
