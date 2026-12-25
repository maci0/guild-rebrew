/* clang-format off */
#include <math.h>
#include "Develop/DieGildeAddOn/game/entity_candidate.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <stdlib.h>
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/he_message_0d.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include <stdio.h>
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/d3/d3_object.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
#include "Develop/DieGildeAddOn/game/client_placement.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/cannon_shot.h"
/* clang-format on */

#define ADDR_665290 ((int) gm_CannonShotParameters + 0x8)
#define ADDR_66528C ((int) gm_CannonShotParameters + 0x4)
#define ADDR_665288 ((int) gm_CannonShotParameters)
#define ADDR_772870 ((int) &gm_CannonSpreadAxisX)
#define PSC(o, v, f)                                                                                                   \
	(o)[0] = (v)[0] * (f);                                                                                             \
	(o)[1] = (v)[1] * (f);                                                                                             \
	(o)[2] = (v)[2] * (f)
#define PAD(o, a, b)                                                                                                   \
	(o)[0] = (a)[0] + (b)[0];                                                                                          \
	(o)[1] = (a)[1] + (b)[1];                                                                                          \
	(o)[2] = (a)[2] + (b)[2]
#define SC1 PSC
#define AD1 PAD
#define SC2 v_scale
#define AD2 v_add
#define SD2 v_scale
#define DD2 v_add
#define SC3 v_scale
#define AD3 v_add
#define SD3 v_scale
#define DD3 v_add
#define VEL gm_CannonShotVelocity
#define DIR gm_CannonShotDirection
#define AXIS (&gm_CannonSpreadAxisX)
#define ORG (&gm_CannonOriginX)

typedef struct {
	int basis_x;
	int entity_id_feld;
	unsigned char role_id;
	char pad9[0xf];
} Rec18;

typedef struct AI_TURN_ENTITY AI_TURN_ENTITY;

#pragma pack(push, 1)
typedef struct Recipe {
	unsigned char id;
	unsigned short goods[10];
} Recipe;

#pragma pack(pop)
/* SIZE 0x15 */
typedef struct Calc {
	int id;
	int count;
	int goods[10];
	int need[10];
	int price[10];
	float ratio[10];
	float avg;
	int best;
	int worst;
} Calc;

typedef struct Query {
	int kind;
	char pad4[0x220 - 4];
} Query;

typedef struct Rec {
	char type;
	char rest[0x40];
} Rec;

typedef struct Slot {
	int id;
	int a;
	int b;
	char* item;
} Slot;

typedef struct Counts {
	int total;
	int blocked;
	int free;
} Counts;

typedef struct Def {
	char pad0[0x10];
	int mask;
} Def;

typedef struct Query_ai_SelectRankedCandidates {
	int x0;
	int flags;
	char pad8[0x14 - 8];
	int kind;
	char pad18[0x1c - 0x18];
	unsigned short name[0x10];
	char pad3c[0x40 - 0x3c];
	int x40;
	char pad44[0x50 - 0x44];
} Query_ai_SelectRankedCandidates;

typedef struct Query_gm_FindEntityCandidate {
	int x0;
	int flags;
	char pad8[0x14 - 8];
	int kind;
	char pad18[0x1c - 0x18];
	char name[0x20];
	char pad3c[0x40 - 0x3c];
	int x40;
	char pad44[0x50 - 0x44];
} Query_gm_FindEntityCandidate;

typedef struct Query_gm_FindFilteredEntity {
	int x0;
	int flags;
	char pad8[0x14 - 8];
	int kind;
	char pad18[0x1c - 0x18];
	char name[0x20];
	char pad3c[0x40 - 0x3c];
	int x40;
	char pad44[0x50 - 0x44];
} Query_gm_FindFilteredEntity;

typedef struct Query_gm_FindSimilarEntities {
	int x0;
	int flags;
	char pad8[0x14 - 8];
	int kind;
	char pad18[0x1c - 0x18];
	char name[0x20];
	char pad3c[0x50 - 0x3c];
} Query_gm_FindSimilarEntities;

/* one bit per building category */
typedef struct {
	int low;
	int high;
} CATEGORY_MASK;

typedef struct {
	float x;
	float y;
	float z;
} Vec3_4a6550;

typedef struct {
	float x;
	float y;
	float z;
	float w;
} Vec4_4a6550;

typedef struct {
	float base_speed;
	float powered_speed;
	float f08;
} FxRow_4a6550;

extern unsigned int gm_EntityCandidateCount;
extern int g_664440[];
int amt_GetRoleTemplate(int idx, Rec18* out);
int amt_CollectOfficeSlotsByGroup(int group, int max, Rec18* out);
int amt_CollectOfficeCandidates(int k, int max, char** out);
char* gm_LookupEntityRecordById(int entity_id_feld);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
int gm_RandomMod(int n);
extern GM_RECIPE_ENTRY gm_RecipeTable[37];
float gm_GetSeasonPrice(int id, unsigned char a);
float eval_ObjektPreis2Credits(int id, int k);
int vfs_ResolvePath(char* a, int b, int c, char* out);
int gm_CalcBuildingCost(int a, int b);
void d3_GetObjectWorldPosition(char* a, int b);
void d3_ComputeObjectYawToTarget(float* out, int obj);
void cm_SendCopyEntityData(int a1);
void ReportMessage(const char*);
int d3_SelectSceneContext(int, int);
int d3_TransformPoint(char*, char*, int*);
int amt_SendOfficeCommand(unsigned char, char*, char*, int, int);
void amt_NotifyOfficeAppointed(void*, unsigned int);
void amt_NotifyOfficeLost(void*, unsigned int);
char* gm_StartFilteredEntitySearch(int, int, int);
char* gm_FindNextFilteredEntity(void);
int d3_CollectUnusedSceneObjects(char*, int*);
extern AM_METHOD am_Methods[];
int gm_CalculateGebaeudeValue(int, int);
float gm_RandomFloat01(void);
/* SIZE 0x220 */
int gm_CheckPrivilege(int k, char* e, Query* q);
extern int vfs_RootDir;
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
Def* gm_LookupSpecialObject(int id);
int gm_HasActiveSpecialObject(char* e, int id);
/* SIZE 0x50 */
extern char* ai_FeudTargetEntity;
int gm_MatchesTargetFilter(unsigned short, unsigned short, unsigned char*, int);
ENTITY_CANDIDATE* gm_StepEntityCandidateRing(void);
extern char g_7f4e06[];
extern char dbl_0_0[];
extern unsigned char* g_entity_ptr;
extern float gm_CannonShotVelocityY;
extern float gm_CannonShotVelocityZ;
extern float gm_CannonShotDirectionY;
extern float gm_CannonShotDirectionZ;
int __ftol(void);
int gm_CanFireCannonShot(char* obj, int a1, int a2, int a3, int* out1, int* out2);
int gm_SumQueryEntryValues(int, unsigned char);
extern const float gm_CannonShotParameters[5][3];
extern float flt_50_0;
extern float flt_neg_3_0;
extern float flt_neg_5_0;
int d3_SpawnPhysicsParticle(char* o, float* pos, float* dir, float speed, float b, float a);
int gm_SendCannonVolleys(
	char* building,
	char* payer,
	float* firstPayload,
	float* secondPayload,
	float* thirdPayload,
	float priority,
	int healthDelta,
	unsigned int goldCost
);

#if !defined(REBREW_GOLD)
unsigned int gm_FindEntityCandidatesInRange(
	unsigned short* actor,
	unsigned int requestedCount,
	unsigned int* queryFlags,
	float minimumScore,
	float maximumScore,
	unsigned short* outIds
);
#endif
static const float flt_7874_0 = 7874.0f;

/* SIZE 0x18 */
/* Read through the pointer only. */
ENTITY_CANDIDATE_RING ai_CandidateRing = {ai_ActionCandidates, 1};
const int ai_SlotSearchStepTable[16] = {1, 5, 7, 11, 13, 17, 19, 23, 745, 749, 751, 755, 757, 761, 763, 767};
const int ai_SmallCellSearchSteps[16] = {1, 3, 5, 7, 11, 13, 17, 19, 237, 239, 243, 245, 249, 251, 253, 255};
const int ai_SmallPrimeSteps[11] = {1, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31};
ENTITY_CANDIDATE_RING* const ai_CandidateRingPtr = &ai_CandidateRing;
int gm_CachedCannonActorId = 0;
GM_CANNON_SHOT gm_CannonShot = {0};
float gm_CannonOriginX = 0;
float gm_CannonOriginY = 0;
float gm_CannonOriginZ = 0;
float gm_CannonShotVelocity[3] = {0};
float gm_CannonShotVelocityY = 0;
float gm_CannonShotVelocityZ = 0;
float gm_CannonSpreadAxisX = 0;
float gm_CannonSpreadAxisY = 0;
float gm_CannonSpreadAxisZ = 0;
float gm_CannonShotDirection[3] = {0};
float gm_CannonShotDirectionY = 0;
float gm_CannonShotDirectionZ = 0;
int gm_CannonAmmoKind = 0;
int gm_CannonShotPower = 0;
int gm_CannonFxIndex = 0;
int gm_CannonShotCost = 0;
int gm_CannonShotDamage = 0;
unsigned int gm_EntityCandidateCount = 0;
ENTITY_CANDIDATE ai_ActionCandidates[16];

__inline static void v_scale(float* o, float* v, float f)
{
	o[0] = v[0] * f;
	o[1] = v[1] * f;
	o[2] = v[2] * f;
}

__inline static void v_add(float* o, float* a, float* b)
{
	o[0] = a[0] + b[0];
	o[1] = a[1] + b[1];
	o[2] = a[2] + b[2];
}

/* ADDRESS: GOLDTL 0x004a34d0 */
/* ADDRESS: GOLDDETL 0x00491f00 */
/* ADDRESS: GOLDDE 0x004a3a90 */
ENTITY_CANDIDATE* gm_StepEntityCandidateRing(void)
{
	unsigned int n;
	ENTITY_CANDIDATE_RING* r;
	ENTITY_CANDIDATE* cur;

	n = gm_EntityCandidateCount;
	r = ai_CandidateRingPtr;
	cur = r->cur;
	if (n == 0) {
		return ai_ActionCandidates;
	}
	r->cur = &ai_ActionCandidates[(cur - ai_ActionCandidates + r->step) % n];
	return cur;
}

/* ADDRESS: GOLDTL 0x004a3530 */
/* ADDRESS: GOLDDETL 0x00491f60 */
/* ADDRESS: GOLDDE 0x004a3af0 */
void ai_BuildActionCandidates(AI_TURN_ENTITY* subjectArg)
{
	ENTITY_SLOT* subjekt;
	char* entity_zeiger;
	int kandidaten_zahl;
	int amts_gruppe;
	int j;
	int i;
	int zaehler;
	int erfolg_flag;
	int kandidaten[10];
	Rec18 out[6];
	Rec18 r;
	int teiler;
	int* pv;
	char* q;
	unsigned int klasse;

	subjekt = (ENTITY_SLOT*) subjectArg;
	kandidaten_zahl = 0;
	gm_EntityCandidateCount = 0;
	memset(ai_ActionCandidates, 0, 0x180);
	if (0 == subjekt->f_166.u8) {
		zaehler = amt_CollectOfficeSlotsByGroup(1, 6, out);
		for (i = 0; i < zaehler; i++) {
			if (amt_GetRoleLevel(out[i].role_id) >= 3) {
				continue;
			}
			entity_zeiger = gm_LookupEntityRecordById(out[i].entity_id_feld);
			if (!entity_zeiger || entity_zeiger == ((char*) subjekt)) {
				continue;
			}
			ai_ActionCandidates[kandidaten_zahl].flags = 0x40;
			ai_ActionCandidates[kandidaten_zahl].score =
				gm_CalcEntityFavor(*(unsigned short*) entity_zeiger, subjekt->entity_index.u16, 1);
			ai_ActionCandidates[kandidaten_zahl].entity = entity_zeiger;
			kandidaten_zahl++;
		}
		zaehler = amt_CollectOfficeSlotsByGroup(2, 6, out);
		for (i = 0; i < zaehler; i++) {
			if (amt_GetRoleLevel(out[i].role_id) >= 3) {
				continue;
			}
			entity_zeiger = gm_LookupEntityRecordById(out[i].entity_id_feld);
			if (!entity_zeiger || entity_zeiger == ((char*) subjekt)) {
				continue;
			}
			ai_ActionCandidates[kandidaten_zahl].flags = 0x40;
			ai_ActionCandidates[kandidaten_zahl].score =
				gm_CalcEntityFavor(*(unsigned short*) entity_zeiger, subjekt->entity_index.u16, 1);
			ai_ActionCandidates[kandidaten_zahl].entity = entity_zeiger;
			kandidaten_zahl++;
		}
		zaehler = amt_CollectOfficeSlotsByGroup(3, 6, out);
		for (i = 0; i < zaehler; i++) {
			if (amt_GetRoleLevel(out[i].role_id) >= 3) {
				continue;
			}
			entity_zeiger = gm_LookupEntityRecordById(out[i].entity_id_feld);
			if (!entity_zeiger || entity_zeiger == ((char*) subjekt)) {
				continue;
			}
			ai_ActionCandidates[kandidaten_zahl].flags = 0x40;
			ai_ActionCandidates[kandidaten_zahl].score =
				gm_CalcEntityFavor(*(unsigned short*) entity_zeiger, subjekt->entity_index.u16, 1);
			ai_ActionCandidates[kandidaten_zahl].entity = entity_zeiger;
			kandidaten_zahl++;
		}
	}
	else {
		kandidaten[0] = 0;
		kandidaten[1] = 0;
		kandidaten[2] = 0;
		kandidaten[3] = 0;
		kandidaten[4] = 0;
		kandidaten[5] = 0;
		kandidaten[6] = 0;
		klasse = amt_GetRoleLevel(subjekt->f_166.u8);
		amt_GetRoleTemplate(subjekt->f_166.u8, &r);
		amts_gruppe = r.entity_id_feld;
		if (amts_gruppe > 0 && amts_gruppe < 4) {
			if (amts_gruppe == 1) {
				kandidaten[0] = 2;
				kandidaten[1] = 3;
			}
			else if (amts_gruppe == 2) {
				kandidaten[0] = 1;
				kandidaten[1] = 3;
			}
			else {
				kandidaten[0] = 1;
				kandidaten[1] = 2;
			}
			if (klasse == 3) {
				kandidaten[2] = 4;
				kandidaten[3] = 5;
			}
		}
		else if (amts_gruppe > 3 && amts_gruppe < 6) {
			kandidaten[0] = (amts_gruppe == 4) + 4;
			if (klasse == 6) {
				kandidaten[2] = klasse;
			}
			else if (klasse == 4) {
				kandidaten[4] = 1;
				kandidaten[5] = 2;
				kandidaten[6] = 3;
			}
		}
		else if (klasse == 7) {
			kandidaten[4] = 4;
			kandidaten[5] = 5;
		}
		zaehler = amt_CollectOfficeSlotsByGroup(amts_gruppe, 6, out);
		for (i = 0; i < zaehler && kandidaten_zahl < 32; i++) {
			entity_zeiger = gm_LookupEntityRecordById(out[i].entity_id_feld);
			if (!entity_zeiger || entity_zeiger == ((char*) subjekt)) {
				continue;
			}
			ai_ActionCandidates[kandidaten_zahl].flags = 0x10;
			ai_ActionCandidates[kandidaten_zahl].score =
				gm_CalcEntityFavor(*(unsigned short*) entity_zeiger, subjekt->entity_index.u16, 1);
			ai_ActionCandidates[kandidaten_zahl].entity = entity_zeiger;
			kandidaten_zahl++;
		}
		zaehler = amt_CollectOfficeSlotsByGroup(kandidaten[0], 6, out);
		for (i = 0; i < zaehler && kandidaten_zahl < 32; i++) {
			entity_zeiger = gm_LookupEntityRecordById(out[i].entity_id_feld);
			if (!entity_zeiger || entity_zeiger == ((char*) subjekt)) {
				continue;
			}
			ai_ActionCandidates[kandidaten_zahl].flags = 1;
			ai_ActionCandidates[kandidaten_zahl].score =
				gm_CalcEntityFavor(*(unsigned short*) entity_zeiger, subjekt->entity_index.u16, 1);
			ai_ActionCandidates[kandidaten_zahl].entity = entity_zeiger;
			kandidaten_zahl++;
		}
		zaehler = amt_CollectOfficeSlotsByGroup(kandidaten[1], 6, out);
		for (i = 0; i < zaehler && kandidaten_zahl < 32; i++) {
			entity_zeiger = gm_LookupEntityRecordById(out[i].entity_id_feld);
			if (!entity_zeiger || entity_zeiger == ((char*) subjekt)) {
				continue;
			}
			ai_ActionCandidates[kandidaten_zahl].flags = 1;
			ai_ActionCandidates[kandidaten_zahl].score =
				gm_CalcEntityFavor(*(unsigned short*) entity_zeiger, subjekt->entity_index.u16, 1);
			ai_ActionCandidates[kandidaten_zahl].entity = entity_zeiger;
			kandidaten_zahl++;
		}
		if (klasse == 3 || klasse == 6) {
			zaehler = amt_CollectOfficeSlotsByGroup(kandidaten[2], 6, out);
			for (i = 0; i < zaehler && kandidaten_zahl < 32; i++) {
				if (abs(amt_GetRoleLevel(out[i].role_id) - klasse) > 1) {
					continue;
				}
				entity_zeiger = gm_LookupEntityRecordById(out[i].entity_id_feld);
				if (!entity_zeiger || entity_zeiger == ((char*) subjekt)) {
					continue;
				}
				ai_ActionCandidates[kandidaten_zahl].flags = 0x40;
				ai_ActionCandidates[kandidaten_zahl].score =
					gm_CalcEntityFavor(*(unsigned short*) entity_zeiger, subjekt->entity_index.u16, 1);
				ai_ActionCandidates[kandidaten_zahl].entity = entity_zeiger;
				kandidaten_zahl++;
			}
			zaehler = amt_CollectOfficeSlotsByGroup(kandidaten[3], 6, out);
			for (i = 0; i < zaehler && kandidaten_zahl < 32; i++) {
				if (abs(amt_GetRoleLevel(out[i].role_id) - klasse) > 1) {
					continue;
				}
				entity_zeiger = gm_LookupEntityRecordById(out[i].entity_id_feld);
				if (!entity_zeiger || entity_zeiger == ((char*) subjekt)) {
					continue;
				}
				ai_ActionCandidates[kandidaten_zahl].flags = 0x40;
				ai_ActionCandidates[kandidaten_zahl].score =
					gm_CalcEntityFavor(*(unsigned short*) entity_zeiger, subjekt->entity_index.u16, 1);
				ai_ActionCandidates[kandidaten_zahl].entity = entity_zeiger;
				kandidaten_zahl++;
			}
		}
		if (klasse == 4 || klasse == 7) {
			zaehler = amt_CollectOfficeSlotsByGroup(kandidaten[4], 6, out);
			for (i = 0; i < zaehler && kandidaten_zahl < 32; i++) {
				if (abs(amt_GetRoleLevel(out[i].role_id) - klasse) > 1) {
					continue;
				}
				entity_zeiger = gm_LookupEntityRecordById(out[i].entity_id_feld);
				if (!entity_zeiger || entity_zeiger == ((char*) subjekt)) {
					continue;
				}
				ai_ActionCandidates[kandidaten_zahl].flags = 0x80;
				ai_ActionCandidates[kandidaten_zahl].score =
					gm_CalcEntityFavor(*(unsigned short*) entity_zeiger, subjekt->entity_index.u16, 1);
				ai_ActionCandidates[kandidaten_zahl].entity = entity_zeiger;
				kandidaten_zahl++;
			}
			zaehler = amt_CollectOfficeSlotsByGroup(kandidaten[5], 6, out);
			for (i = 0; i < zaehler && kandidaten_zahl < 32; i++) {
				if (abs(amt_GetRoleLevel(out[i].role_id) - klasse) > 1) {
					continue;
				}
				entity_zeiger = gm_LookupEntityRecordById(out[i].entity_id_feld);
				if (!entity_zeiger || entity_zeiger == ((char*) subjekt)) {
					continue;
				}
				ai_ActionCandidates[kandidaten_zahl].flags = 0x80;
				ai_ActionCandidates[kandidaten_zahl].score =
					gm_CalcEntityFavor(*(unsigned short*) entity_zeiger, subjekt->entity_index.u16, 1);
				ai_ActionCandidates[kandidaten_zahl].entity = entity_zeiger;
				kandidaten_zahl++;
			}
			zaehler = amt_CollectOfficeSlotsByGroup(kandidaten[6], 6, out);
			for (i = 0; i < zaehler && kandidaten_zahl < 32; i++) {
				if (abs(amt_GetRoleLevel(out[i].role_id) - klasse) > 1) {
					continue;
				}
				entity_zeiger = gm_LookupEntityRecordById(out[i].entity_id_feld);
				if (!entity_zeiger || entity_zeiger == ((char*) subjekt)) {
					continue;
				}
				ai_ActionCandidates[kandidaten_zahl].flags = 0x80;
				ai_ActionCandidates[kandidaten_zahl].score =
					gm_CalcEntityFavor(*(unsigned short*) entity_zeiger, subjekt->entity_index.u16, 1);
				ai_ActionCandidates[kandidaten_zahl].entity = entity_zeiger;
				kandidaten_zahl++;
			}
		}
	}
	if (subjekt->f_168) {
		int anzahl;

		anzahl = amt_CollectOfficeCandidates(subjekt->f_168, 6, (char**) &kandidaten[4]);
		for (i = 0; i < anzahl; i++) {
			if ((char*) kandidaten[4 + i] == ((char*) subjekt)) {
				continue;
			}

			for (j = 0; j < kandidaten_zahl; j++) {
				if ((char*) kandidaten[4 + i] == ai_ActionCandidates[j].entity) {
					ai_ActionCandidates[j].flags |= 2;

					break;
				}
			}
			if (j < kandidaten_zahl) {
				continue;
			}
			if (kandidaten_zahl >= 32) {
				continue;
			}
			ai_ActionCandidates[kandidaten_zahl].flags = 2;
			ai_ActionCandidates[kandidaten_zahl].score =
				gm_CalcEntityFavor(*(unsigned short*) entity_zeiger, subjekt->entity_index.u16, 1);
			ai_ActionCandidates[kandidaten_zahl].entity = (char*) kandidaten[4 + i];
			kandidaten_zahl++;
		}
	}
	if (subjekt->f_168 || subjekt->entity_state.u8 == 5) {
		for (i = 0; i < 0x300; i++) {
			int flags;

			flags = 0;
			q = (char*) &((ENTITY_SLOT*) gm_EntitySlotTable)[i];
			if (subjekt == &((ENTITY_SLOT*) gm_EntitySlotTable)[i]) {
				continue;
			}
			if (((ENTITY_SLOT*) q)->entity_index.u16 == 0xffff) {
				continue;
			}
			if ((((ENTITY_SLOT*) gm_EntitySlotTable)[i].entity_state.u8 == 6 ||
				 ((ENTITY_SLOT*) gm_EntitySlotTable)[i].entity_state.u8 == 7 ||
				 ((ENTITY_SLOT*) gm_EntitySlotTable)[i].entity_state.u8 == 5) &&
				subjekt->entity_state.u8 == 5) {
				flags = 1;
			}
			if (((ENTITY_SLOT*) gm_EntitySlotTable)[i].f_168 == subjekt->f_168) {
				flags |= 4;
			}
			if (!flags) {
				continue;
			}

			for (j = 0; j < kandidaten_zahl; j++) {
				if (q == ai_ActionCandidates[j].entity) {
					ai_ActionCandidates[j].flags |= flags;

					break;
				}
			}
			if (j < kandidaten_zahl) {
				continue;
			}
			if (kandidaten_zahl >= 32) {
				continue;
			}
			ai_ActionCandidates[kandidaten_zahl].flags = flags;
			ai_ActionCandidates[kandidaten_zahl].score =
				gm_CalcEntityFavor(*(unsigned short*) q, subjekt->entity_index.u16, 1);
			ai_ActionCandidates[kandidaten_zahl].entity = q;
			kandidaten_zahl++;
		}
	}
	erfolg_flag = (4 - gm_DifficultyLevel) * 5;
	for (i = 0; i < kandidaten_zahl; i++) {
		if (*(unsigned char*) (ai_ActionCandidates[i].entity + 2) == 6 ||
			*(unsigned char*) (ai_ActionCandidates[i].entity + 2) == 7) {
			ai_ActionCandidates[i].score += (float) erfolg_flag;
		}
	}
	gm_EntityCandidateCount = kandidaten_zahl;
	if (kandidaten_zahl > 3) {
		teiler = 0xb;
		pv = &ai_SmallPrimeSteps[10];
		while (teiler) {
			if (*pv < kandidaten_zahl) {
				break;
			}
			teiler--;
			pv--;
		}
		ai_CandidateRingPtr->cur = &ai_ActionCandidates[gm_RandomMod(kandidaten_zahl) & 0xffff];
		ai_CandidateRingPtr->step = ai_SmallPrimeSteps[gm_RandomMod(teiler) & 0xffff];
		if (ai_CandidateRingPtr->step > 1) {
			if ((int) gm_EntityCandidateCount % ai_CandidateRingPtr->step == 0) {
				ai_CandidateRingPtr->step += ((unsigned short) gm_RandomMod(2) != 0) ? 1 : -1;
				return;
			}
			return;
		}
		return;
	}
	ai_CandidateRingPtr->cur = &ai_ActionCandidates[0];
	ai_CandidateRingPtr->step = 1;
	return;
}

/* ADDRESS: GOLDDETL 0x00492af0 */
/* ADDRESS: GOLDDE 0x004a4680 */
int ai_EvalRecipePriceRatios(Calc* price_calculation)
{
	int recipe_index;
	int goods_index;
	int goods_count;
	float ratio_sum;

	for (recipe_index = 0; recipe_index < 0x25; recipe_index++) {
		if (((Recipe*) gm_RecipeTable)[recipe_index].id == price_calculation->id) {
			break;
		}
	}
	if (recipe_index >= 0x25) {
		return 0;
	}
	goods_count = 0;
	for (goods_index = 0; goods_index < 10; goods_index++) {
		if (((Recipe*) gm_RecipeTable)[recipe_index].goods[goods_index] != 0) {
			price_calculation->goods[goods_count] = ((Recipe*) gm_RecipeTable)[recipe_index].goods[goods_index];
			goods_count++;
		}
	}
	price_calculation->count = goods_count;
	if (goods_count == 0) {
		return 0;
	}
	price_calculation->best = 0;
	price_calculation->worst = 0;
	ratio_sum = 0;
	for (goods_index = 0; goods_index < price_calculation->count; goods_index++) {
		price_calculation->price[goods_index] =
			gm_GetSeasonPrice(price_calculation->goods[goods_index], (*(char*) &gm_ActiveTownIndex));
		price_calculation->need[goods_index] = eval_ObjektPreis2Credits(price_calculation->goods[goods_index], 100);
		price_calculation->ratio[goods_index] =
			(float) price_calculation->price[goods_index] / price_calculation->need[goods_index];
		ratio_sum += price_calculation->ratio[goods_index];
		if (price_calculation->ratio[goods_index] > price_calculation->ratio[price_calculation->best]) {
			price_calculation->best = goods_index;
		}
		if (price_calculation->ratio[goods_index] < price_calculation->ratio[price_calculation->worst]) {
			price_calculation->worst = goods_index;
		}
	}
	price_calculation->avg = ratio_sum / price_calculation->count;
	return 1;
}

/* ADDRESS: GOLD 0x004a47c0 */
/* ADDRESS: GOLDTL 0x004a4200 */
/* ADDRESS: GOLDDETL 0x00492c30 */
/* ADDRESS: GOLDDE 0x004a47c0 */
int amt_GetDesireByName(char* name)
{
	char buf[0x80];

	if (strcmpi(name, "APS") == 0) {
		return 0;
	}
	if (strcmpi(name, "UNVERSEHRTHEIT") == 0) {
		return 1;
	}
	if (strcmpi(name, "WOHNUNG") == 0) {
		return 2;
	}
	if (strcmpi(name, "GELD") == 0) {
		return 3;
	}
	if (strcmpi(name, "BERUF") == 0) {
		return 4;
	}
	if (strcmpi(name, "VERGNUEGEN") == 0) {
		return 5;
	}
	if (strcmpi(name, "ANSEHEN") == 0) {
		return 6;
	}
	if (strcmpi(name, "AMT") == 0) {
		return 7;
	}
	if (strcmpi(name, "BILDUNG") == 0) {
		return 8;
	}
	if (strcmpi(name, "RECHTSCHAFFENHEIT") == 0) {
		return 9;
	}
	if (strcmpi(name, "GEMEINHEIT") == 0) {
		return 10;
	}
	if (strcmpi(name, "SICHERHEIT") == 0) {
		return 11;
	}
	if (strcmpi(name, "FORTPFLANZUNG") == 0) {
		return 12;
	}
	if (strcmpi(name, "TRAEGHEIT") == 0) {
		return 13;
	}
	sprintf(buf, "amt_GetDesireByName(): Unbekanntes Bed\xfcrfnis: %s", name);
	return -1;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004a43e0 */
char* am_GetMethodName(int index)
{
	if (index != 0 && index < 0x49) {
		return (char*) (((int) am_Methods + 0x1) + index * 148);
	}
	return "Keine Methode";
}

#endif
/* ADDRESS: GOLDTL 0x004a4410 */
/* ADDRESS: GOLDDETL 0x00492e10 */
/* ADDRESS: GOLD 0x004a49a0 */
/* ADDRESS: GOLDDE 0x004a49a0 */
int ai_ComputeBaseActionScore(
	float* first_score,
	float* second_score,
	int method_index,
	void* actor,
	int unused,
	void* firstResult,
	void* secondResult
)
{
	const ENTITY_RECORD* entity = actor;
	AM_METHOD* method;
	float matching_divisor;
	float other_divisor;
	int has_relevant_effect;
	int i;

	*first_score = 0;
	*second_score = 0;
	method = &am_Methods[method_index];
	if (method->flags & entity->method_eligibility_mask) {
		matching_divisor = 40.0f;
		other_divisor = 50.0f;
		has_relevant_effect = 1;
	}
	else {
		matching_divisor = 50.0f;
		other_divisor = 100.0f;
		has_relevant_effect = 0;
	}
	for (i = 0; !has_relevant_effect && i < 4; i++) {
		if (method->effects[i].type == entity->current_drive_id && method->effects[i].value > 0.0f) {
			has_relevant_effect = 1;
		}
	}
	for (i = 0; !has_relevant_effect && i < 4; i++) {
		if (method->other_effects[i].type == entity->current_drive_id && method->other_effects[i].value > 0.0f) {
			has_relevant_effect = 1;
		}
	}
	for (i = 0; i < 4; i++) {
		*first_score +=
			method->effects[i].type == entity->current_drive_id
				? method->effects[i].value / matching_divisor * entity->drives[method->effects[i].type].score
				: method->effects[i].value / other_divisor * entity->drives[method->effects[i].type].score;
		*second_score +=
			method->other_effects[i].type == entity->current_drive_id
				? method->other_effects[i].value / matching_divisor *
					  entity->drives[method->other_effects[i].type].score
				: method->other_effects[i].value / other_divisor * entity->drives[method->other_effects[i].type].score;
	}
	return has_relevant_effect;
}

/* ADDRESS: GOLDTL 0x004a4550 */
/* ADDRESS: GOLD 0x004a4ae0 */
/* ADDRESS: GOLDDETL 0x00492f50 */
/* ADDRESS: GOLDDE 0x004a4ae0 */
int ai_CalculateMatchingMethodEffects(
	float* first_score,
	float* second_score,
	int method_index,
	void* actor,
	int unused,
	void* firstResult,
	void* secondResult
)
{
	const ENTITY_RECORD* entity = actor;
	AM_METHOD* method;
	float matching_divisor;
	int has_relevant_effect;
	int i;

	*first_score = 0;
	*second_score = 0;
	method = &am_Methods[method_index];
	if (method->flags & entity->method_eligibility_mask) {
		matching_divisor = 40.0f;
		has_relevant_effect = 1;
	}
	else {
		matching_divisor = 50.0f;
		has_relevant_effect = 0;
	}
	for (i = 0; !has_relevant_effect && i < 4; i++) {
		if (method->effects[i].type == entity->current_drive_id && method->effects[i].value > 0.0f) {
			has_relevant_effect = 1;
		}
	}
	for (i = 0; !has_relevant_effect && i < 4; i++) {
		if (method->other_effects[i].type == entity->current_drive_id && method->other_effects[i].value > 0.0f) {
			has_relevant_effect = 1;
		}
	}
	for (i = 0; i < 4; i++) {
		*first_score +=
			method->effects[i].type == entity->current_drive_id
				? method->effects[i].value / matching_divisor * entity->drives[method->effects[i].type].score
				: 0.0f;
		*second_score += method->other_effects[i].type == entity->current_drive_id
							 ? method->other_effects[i].value / matching_divisor *
								   entity->drives[method->other_effects[i].type].score
							 : 0.0f;
	}
	return has_relevant_effect;
}

/* ADDRESS: GOLDTL 0x004a4680 */
/* ADDRESS: GOLDDETL 0x00493080 */
/* ADDRESS: GOLD 0x004a4c10 */
/* ADDRESS: GOLDDE 0x004a4c10 */
int ai_ComputeActionScore(
	float* first_score,
	float* second_score,
	int method_index,
	char* actor,
	struct GM_LAW_ENTRY* law_entry
)
{
	float base;
	register int _dummy_reg_80 = 0;
	register int _dummy_reg_41 = 0;
	register int _dummy_reg_98 = 0;
	int _dummy_reg_50 = 0;
	float other_effect_divisor;
	register int _dummy_reg_17 = 0;
	float severity_adjustment;
	char* effect_cursor;
	float matching_effect_divisor;
	float contribution;
	AM_METHOD* method;
	int i;
	register int has_relevant_effect;

	severity_adjustment = 0.0f;
	if (law_entry == 0) {
		base = 1.0f;
	}
	else {
		base = (law_entry)->severity;
	}
	{
		register int bonus = gm_SumStraftatSeverity(*(int*) (actor + 4));
		severity_adjustment = base + (float) bonus;
		severity_adjustment = (*(float*) (actor + 0x10c) - 2.0f) * severity_adjustment;
	}
	*first_score = 0.0f;
	*second_score = 0.0f;
	method = &am_Methods[method_index];
	if (((unsigned char) method->flags) & (((const ENTITY_RECORD*) actor)->method_eligibility_mask)) {
		matching_effect_divisor = 40.0f;
		if (0) {
		}
		other_effect_divisor = 50.0f;
		has_relevant_effect = 1;
	}
	else {
		matching_effect_divisor = 50.0f;
		other_effect_divisor = 100.0f;
		has_relevant_effect = 0;
	}
	i = 0;
	if (!has_relevant_effect) {
		effect_cursor = (char*) &method->effects[0].value;
		for (; !has_relevant_effect && i < 4; i++, effect_cursor += 8) {
			if (*(effect_cursor - 4) == (char) ((const ENTITY_RECORD_VIEW*) actor)->current_drive_id &&
				*(float*) effect_cursor > 0.0f) {
				has_relevant_effect = 1;
			}
		}
	}
	i = 0;
	if (!has_relevant_effect) {
		effect_cursor = (char*) &method->other_effects[0].value;
		for (; !has_relevant_effect && i < 4; i++, effect_cursor += 8) {
			if (*(effect_cursor - 4) == (char) ((const ENTITY_RECORD_VIEW*) actor)->current_drive_id &&
				*(float*) effect_cursor > 0.0f) {
				has_relevant_effect = 1;
			}
		}
	}
	effect_cursor = (char*) method->effects;
	for (i = 4; i != 0; --i) {
		if (*(float*) (effect_cursor + 4) > 0.0f) {
			if (*(unsigned char*) effect_cursor == ((const ENTITY_RECORD_VIEW*) actor)->current_drive_id) {
				contribution = (((const ENTITY_RECORD*) actor)->drives[*(unsigned char*) effect_cursor].score *
								*(float*) (effect_cursor + 4)) /
							   (matching_effect_divisor + severity_adjustment);
			}
			else {
				contribution = (((const ENTITY_RECORD*) actor)->drives[*(unsigned char*) effect_cursor].score *
								*(float*) (effect_cursor + 4)) /
							   (other_effect_divisor + severity_adjustment);
			}
			*first_score += contribution;
		}
		else {
			contribution = *(float*) (effect_cursor + 4);
			if (*(unsigned char*) effect_cursor == ((const ENTITY_RECORD_VIEW*) actor)->current_drive_id) {
				contribution = contribution / matching_effect_divisor;
			}
			else {
				contribution = contribution / other_effect_divisor;
			}
			if (0) {
			}
			contribution = contribution * ((const ENTITY_RECORD*) actor)->drives[*(unsigned char*) effect_cursor].score;
			*first_score += contribution;
		}
		if (*(float*) (effect_cursor + 0x44) > 0.0f) {
			if (*(unsigned char*) (effect_cursor + 0x40) == ((const ENTITY_RECORD_VIEW*) actor)->current_drive_id) {
				contribution = (((const ENTITY_RECORD*) actor)->drives[*(unsigned char*) (effect_cursor + 0x40)].score *
								*(float*) (effect_cursor + 0x44)) /
							   (matching_effect_divisor + severity_adjustment);
			}
			else {
				contribution = (((const ENTITY_RECORD*) actor)->drives[*(unsigned char*) (effect_cursor + 0x40)].score *
								*(float*) (effect_cursor + 0x44)) /
							   (other_effect_divisor + severity_adjustment);
			}
		}
		else {
			contribution = *(float*) (effect_cursor + 0x44);
			if (!(*(unsigned char*) (effect_cursor + 0x40) != ((const ENTITY_RECORD_VIEW*) actor)->current_drive_id)) {
				contribution = contribution / matching_effect_divisor;
			}
			else {
				contribution = contribution / other_effect_divisor;
			}
			contribution *= ((const ENTITY_RECORD*) actor)->drives[*(unsigned char*) (effect_cursor + 0x40)].score;
		}
		*second_score += contribution;
		effect_cursor += 8;
	}
	return (unsigned int) has_relevant_effect;
}

/* ADDRESS: GOLDTL 0x004a48a0 */
/* ADDRESS: GOLDDETL 0x004932a0 */
/* ADDRESS: GOLDDE 0x004a4e30 */
int gm_CalcBuildingRepairCost(int building, int kind)
{
	int n;

	building = gm_CalculateGebaeudeValue(building, 100);
	n = (building * 0.005f);
	if (kind == 50) {
		n *= 4;
	}
	else if (kind == 30) {
		n *= 2;
	}
	else if (kind != 10) {
		n = 0;
	}
	return n;
}

/* Picks one entity of the list the key resolves to: the one nearest (with a
 * random weight) to the owner's or the player's reference entity, else a
 * random non-empty entry. */
/* ADDRESS: GOLDTL 0x004a48e0 */
/* ADDRESS: GOLDDETL 0x004932e0 */
/* ADDRESS: GOLDDE 0x004a4e70 */
char* gm_PickRandomOrNearestBuilding(char* u, int key)
{
	char* list[0x100];
	char text[0x40];
	float p1[4];
	float p2[4];
	float dist;
	float d[4];
	float best;
	float score;
	char* ref;
	char* found;
	int saved;
	int n;
	int i;
	int cnt;

	saved = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	if (lc_GetBauplatzPrefix(key, text) != 0) {
		memset(list, 0, sizeof(list));
		n = d3_CollectUnusedSceneObjects(text, list);
		if (n != 0) {
			if (*(char**) (u + 0x170) != 0 && *(char**) (*(char**) (u + 0x170) + 0x61) != 0 &&
				((unsigned short (*)(int)) gm_RandomMod)(3) != 0) {
				ref = *(char**) (*(char**) (u + 0x170) + 0x61);
				d3_TransformPoint(ref, ref + 0x4c, p1);
				found = 0;
				best = 1.00000002e+21f;
				for (i = 0; i < n; i++) {
					if (list[i] != 0) {
						d3_TransformPoint(list[i], list[i] + 0x4c, p2);
						d[0] = p2[0] - p1[0];
						d[1] = p2[1] - p1[1];
						d[2] = p2[2] - p1[2];
						score = (gm_RandomFloat01() * 0.5f + 0.75f) *
								(dist = sqrt(d[2] * d[2] + d[1] * d[1] + d[0] * d[0]));
						if (score < best) {
							best = score;
							found = list[i];
						}
					}
				}
				d3_SelectSceneContext(saved, 1);
				return found;
			}
			if (gm_MarketEntity != 0 && *(char**) (gm_MarketEntity + 0x61) != 0) {
				ref = *(char**) (gm_MarketEntity + 0x61);
				d3_TransformPoint(ref, ref + 0x4c, p1);
				found = 0;
				best = 1.00000002e+21f;
				for (i = 0; i < n; i++) {
					if (list[i] != 0) {
						d3_TransformPoint(list[i], list[i] + 0x4c, p2);
						d[0] = p2[0] - p1[0];
						d[1] = p2[1] - p1[1];
						d[2] = p2[2] - p1[2];
						score = (gm_RandomFloat01() * 0.5f + 0.75f) *
								(dist = sqrt(d[2] * d[2] + d[1] * d[1] + d[0] * d[0]));
						if (score < best) {
							best = score;
							found = list[i];
						}
					}
				}
				d3_SelectSceneContext(saved, 1);
				return found;
			}
			cnt = n;
			i = ((unsigned short (*)(int)) gm_RandomMod)(n);
			do {
				if (list[i] != 0) {
					d3_SelectSceneContext(saved, 1);
					return list[i];
				}
				i = (i + 1) % n;
			} while (--cnt != 0);
		}
	}
	d3_SelectSceneContext(saved, 1);
	return 0;
}

/* ADDRESS: GOLDDETL 0x004935b0 */
/* ADDRESS: GOLDDE 0x004a5140 */
int ai_PrepareBuildSite(char* action, char* e, char* mode, char* cmd, char* out, int want)
{
	Query q;
	int k;
	unsigned char* t;
	unsigned char* t2;
	int r;

	memset(&q, 0, sizeof(q));
	q.kind = 1;
	if (*cmd != 5) {
		return 0;
	}
	k = *(int*) (cmd + 4);
	t = ((unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[k]);
	if (t[0] == 2) {
		if (*(unsigned char**) (e + 0x170) != 0) {
			t2 = ((unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[**(unsigned char**) (e + 0x170)]);
			if (t2[0x247] >= t[0x247] && t2[0] == 2) {
				return 0;
			}
		}
		if (k == 4) {
			r = gm_CheckPrivilege(1, e, &q);
			if (r != 2 && r != 4) {
				return 0;
			}
		}
		else if (k == 5) {
			r = gm_CheckPrivilege(5, e, &q);
			if (r != 2 && r != 4) {
				return 0;
			}
		}
		else if (k == 6) {
			r = gm_CheckPrivilege(9, e, &q);
			if (r != 2 && r != 4) {
				return 0;
			}
		}
		else if (k == 7) {
			r = gm_CheckPrivilege(0xc, e, &q);
			if (r != 2 && r != 4) {
				return 0;
			}
		}
	}
	else if (gm_CanBuildBuildingType(k, *(unsigned short*) e) == 0) {
		return 0;
	}
	if (want == 0) {
		return 1;
	}
	r = (int) gm_PickRandomOrNearestBuilding(e, *(int*) (cmd + 4));
	if (r == 0) {
		return 0;
	}
	out[0] = 0xc;
	*(int*) (out + 4) = r;
	*(int*) (out + 8) = 1;
	return 1;
}

/* Stamps the message with the current game time. */
__inline static void amt_SetMessageTime(char* event)
{
	*(pos14_7f4c00*) (event + 0x28) = gm_GameTime;
	event[0x36] = 2;
}

/* ADDRESS: GOLDTL 0x004a4d90 */
/* ADDRESS: GOLDDETL 0x00493790 */
/* ADDRESS: GOLD 0x004a5320 */
/* ADDRESS: GOLDDE 0x004a5320 */
int amt_ExecGebaeudeBauen(int actor, char* building_spec, char* site_spec)
{
	char buildingName[260];
	char path[260];
	char resolvedPath[256];
	char event[0xf8];

	int site_object;
	int group_variant;

	if (*building_spec != 5) {
		return 0;
	}
	if (*site_spec != 12) {
		return 0;
	}
	site_object = *(unsigned int*) (site_spec + 4);
	strcpy(buildingName, "gb_");
	strcat(buildingName, ((char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(int*) (building_spec + 4)] + 1));
	strupr(buildingName + 2);
	group_variant = 0;
	while (1) {
		if (group_variant) {
			sprintf(path, "%sgebaeude/*%s_%c.ogr", d3_GroupsPath, buildingName, (char) (group_variant + '@'));
		}
		else {
			sprintf(path, "%sgebaeude/*%s.ogr", d3_GroupsPath, buildingName);
		}
		if (vfs_ResolvePath(path, vfs_RootDir, vfs_RootDir, resolvedPath)) {
			sprintf(event + 0x9c, str_fmt_s, path);
			break;
		}
		if (group_variant != 0) {
			goto no_group;
		}
		group_variant = 1;
	}
	event[4] = 13;
	((HE_MESSAGE_HEADER*) event)->f_c.s32 = ((HE_MESSAGE_HEADER*) event)->f_8.s32 = *(int*) (actor + 4);
	amt_SetMessageTime(event);
	((HE_MESSAGE_0D*) event)->f_58 = *(int*) (actor + 4);
	((HE_MESSAGE_0D*) event)->f_5c = *(int*) (building_spec + 4);
	((HE_MESSAGE_0D*) event)->f_60 = gm_CalcBuildingCost(actor, *(int*) (building_spec + 4));
	d3_GetObjectWorldPosition(event + 0x80, site_object);
	d3_ComputeObjectYawToTarget((float*) (event + 0x90), site_object);
	cm_SendCopyEntityData((int) event);
	return 1;
no_group:
	sprintf(
		buildingName,
		"amt_ExecGebaeudeBauen(): Keine Group f\xfcr %s gefunden",
		((char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(int*) (building_spec + 4)] + 1)
	);
	return 0;
}

/* ADDRESS: GOLDTL 0x004a4fb0 */
/* ADDRESS: GOLDDETL 0x004939b0 */
/* ADDRESS: GOLD 0x004a5540 */
/* ADDRESS: GOLDDE 0x004a5540 */
unsigned int ai_FindMissingBuildingUpgrade(unsigned int* outItem, unsigned int* outContainer, unsigned char* building)
{
	unsigned int result;
	unsigned char* rec;
	unsigned char* bld;
	OBJECT_INSTANCE* parentItem;
	unsigned short* compSlot;
	unsigned short* reqSlot;
	OBJECT_INSTANCE* match;
	OBJECT_PROTOTYPE* obj;
	int container;
	int usedCount;
	int hasParent;
	int idx;

	container = *(int*) (building + 0x5d);
	rec = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*building];
	parentItem = 0;
	idx = 0;
	if (idx >= (int) ((BUILDING_PROTOTYPE*) rec)->component_count) {
		goto exhausted;
	}
	reqSlot = (unsigned short*) (rec + 0xa5);
	compSlot = (unsigned short*) (rec + 0x23);
	bld = building;
	do {
		obj = &((OBJECT_PROTOTYPE*) lpObjektePROT)[*compSlot & 0x7fff];
		if (obj->kind != '!') {
			if (obj->kind != 2 && obj->kind != 6) {
			label:
				if (!gm_QueryEntities(container, 1, 0, *compSlot & 0x7fff)) {
					if (!*(unsigned short*) ((char*) reqSlot - 2) ||
						gm_QueryEntities(container, 1, 0, *(unsigned short*) ((char*) reqSlot - 2))) {
						if (!*reqSlot || gm_QueryEntities(container, 1, 0, *reqSlot)) {
							*outItem = *(unsigned short*) (rec + 0x23 + idx * 2) & 0x7fff;
							if (parentItem != 0) {
								*outContainer = parentItem->entity_id.u32;
								result = 1;
								goto done;
							}
							*outContainer = 0xffffffff;
							result = 1;
							goto done;
						}
					}
				}
			}
			else {
				hasParent = 0;
				usedCount = 0;
				parentItem = 0;
				match = gm_QueryEntities(*(int*) (bld + 0x5d), 1, 4, 2);
				while (match != 0) {
					if (match->type.u16 != 0xfd) {
						usedCount += 1;
					}
					if (match->type.u16 == (*compSlot & 0x7fff)) {
						container = match->children;
						hasParent = 1;
						parentItem = match;
						break;
					}
					match = gm_NextEntityQueryMatch();
				}
				if (usedCount < (int) ((BUILDING_PROTOTYPE*) rec)->count_021 && !hasParent) {
					match = gm_QueryEntities(*(int*) (building + 0x5d), 1, 4, 6);
					do {
						if (!match) {
							break;
						}
						if (match->type.u16 == (*compSlot & 0x7fff)) {
							container = match->children;
							hasParent = 1;
							parentItem = match;
							break;
						}
						match = gm_NextEntityQueryMatch();
					} while (1);
					if (usedCount < (int) ((BUILDING_PROTOTYPE*) rec)->count_021 && !hasParent) {
						goto label;
					}
				}
			}
			bld = building;
		}
		idx += 1;
		compSlot += 1;
		reqSlot += 2;
	} while (idx < (int) ((BUILDING_PROTOTYPE*) rec)->component_count);
exhausted:
	return 0;
done:
	return result;
}

/* ADDRESS: GOLDTL 0x004a51d0 */
/* ADDRESS: GOLDDETL 0x00493bd0 */
/* ADDRESS: GOLDDE 0x004a5760 */
void gm_CheckEntityObjectSlots(char* entity, int slotCount, Slot* slots, Counts* counts)
{
	char* it;
	Def* d;
	int i;

	for (i = 0; i < slotCount; i++) {
		slots[i].b = -1;
		slots[i].a = 0;
	}
	counts->blocked = 0;
	counts->free = 0;
	counts->total = 0;
	for (it = *(char**) (entity + 0x178); it != 0; it = *(char**) (it + 0x3f)) {
		if ((*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*(unsigned short*) it].kind) == 9) {
			continue;
		}
		counts->total++;
		for (i = 0; i < slotCount; i++) {
			if (*(unsigned short*) it == slots[i].id) {
				d = gm_LookupSpecialObject(*(unsigned short*) it);
				if (d == 0) {
					slots[i].a = -1;
					counts->blocked++;
					slots[i].item = 0;
					slots[i].b = -1;
				}
				else if (
					(d->mask & *(int*) (entity + 0x1ec)) == 0 &&
					gm_HasActiveSpecialObject(entity, *(unsigned short*) it) == 0
				) {
					counts->free++;
					slots[i].a = *(int*) (it + 0xe);
					slots[i].b = *(int*) (it + 2);
					slots[i].item = it;
				}
				else {
					slots[i].a = -1;
					counts->blocked++;
					slots[i].b = *(int*) (it + 2);
					slots[i].item = it;
				}
				break;
			}
		}
	}
	for (i = 0; i < slotCount; i++) {
		if (slots[i].b == -1) {
			d = gm_LookupSpecialObject(slots[i].id);
			if (d != 0 && (d->mask & *(int*) (entity + 0x1ec)) != 0) {
				counts->blocked++;
			}
		}
	}
}

/* ADDRESS: GOLD 0x004a58d0 */
/* ADDRESS: GOLDTL 0x004a5340 */
/* ADDRESS: GOLDDETL 0x00493d40 */
/* ADDRESS: GOLDDE 0x004a58d0 */
int ai_SelectRankedCandidates(
	unsigned short* actor,
	unsigned int requested_count,
	unsigned int* filter_flags,
	float minimum_score,
	float maximum_score,
	unsigned short* candidate_slots
)
{
	Query_ai_SelectRankedCandidates query;
	int selected_count;
	int found;
	int candidates_remaining;
	int exclusion_index;
	ENTITY_CANDIDATE* candidate;

	if (requested_count > 3) {
		return 0;
	}
	memset(&query, 0, sizeof(query));
	for (exclusion_index = 0; exclusion_index < 0x10; exclusion_index++) {
		query.name[exclusion_index] = 0xffff;
	}
	selected_count = 0;
	query.kind = 2;
	if (ai_FeudTargetEntity != 0 && !(query.flags & 0x10000000)) {
		query.x40 = 0;
		query.flags = *filter_flags;
		if (gm_MatchesTargetFilter(*actor, *((unsigned short*) ai_FeudTargetEntity), (unsigned char*) &query, 0) != 0) {
			*candidate_slots = *((unsigned short*) ai_FeudTargetEntity);
			selected_count = 1;
		}
	}
	for (; selected_count < requested_count; selected_count++) {
		query.flags = filter_flags[selected_count];
		if (selected_count != 0) {
			query.name[selected_count] = candidate_slots[selected_count - 1];
		}
		else {
			query.name[0] = *actor;
		}
		found = 0;
		candidates_remaining = *(int*) &gm_EntityCandidateCount;
		candidate = gm_StepEntityCandidateRing();
		while (candidates_remaining != 0) {
			if (candidate->entity == 0) {
				return 0;
			}
			if (!(candidate->score < minimum_score) && !(candidate->score > maximum_score) &&
				gm_MatchesTargetFilter(*actor, *(unsigned short*) candidate->entity, (unsigned char*) &query, 0) != 0) {
				candidate_slots[selected_count] = *(unsigned short*) candidate->entity;
				found = 1;
			}
			candidates_remaining--;
			candidate = gm_StepEntityCandidateRing();
			if (!found) {
				continue;
			}
			break;
		}
		if (!found) {
			return 0;
		}
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x00493ea0 */
/* ADDRESS: GOLDDE 0x004a5a30 */
int gm_FindEntityCandidate(
	unsigned short* actor,
	int queryFlags,
	unsigned int excludedCount,
	char* excludedIds,
	float minScore,
	float maxScore,
	unsigned short* outId
)
{
	Query_gm_FindEntityCandidate query;
	unsigned int len;
	int i;
	ENTITY_CANDIDATE* candidate;

	memset(&query, 0, sizeof(query));
	len = excludedCount * 2;
	if (len > 0x20) {
		len = 0x20;
	}
	memcpy(query.name, excludedIds, len);
	query.kind = 2;
	if (((unsigned short*) ai_FeudTargetEntity) != 0 && !(query.flags & 0x10000000)) {
		query.x40 = 0;
		query.flags = queryFlags;
		if (gm_MatchesTargetFilter(*actor, *((unsigned short*) ai_FeudTargetEntity), (unsigned char*) &query, 0) != 0) {
			*outId = *((unsigned short*) ai_FeudTargetEntity);
			return 1;
		}
	}
	query.x40 = 0;
	for (i = (*(int*) &gm_EntityCandidateCount);
		 candidate = gm_StepEntityCandidateRing(), i != 0 && candidate->entity != 0;
		 i--) {
		if (!(candidate->score < minScore) && !(candidate->score > maxScore) &&
			gm_MatchesTargetFilter(*actor, *(unsigned short*) candidate->entity, (unsigned char*) &query, 0) != 0) {
			*outId = *(unsigned short*) candidate->entity;
			return 1;
		}
	}
	return 0;
}

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define gm_RandomMod ((unsigned short (*)(int)) gm_RandomMod)
#endif
#if !defined(REBREW_GOLD)
#define gm_RandomMod ((unsigned short (*)(int)) gm_RandomMod)
#endif
/* ADDRESS: GOLD 0x004a5b50 */
/* ADDRESS: GOLDDE 0x004a5b50 */
unsigned int gm_FindEntityCandidatesInRange(
	unsigned short* actor,
	unsigned int requestedCount,
	unsigned int* queryFlags,
	float minimumScore,
	float maximumScore,
	unsigned short* outIds
)
{
	unsigned int query[20];
	int step;
	int pos;
	unsigned int idx;
	int tries;
	int hit;
	unsigned short id;
	float favor;
	int hasFavorRange;

	step = ai_SlotSearchStepTable[gm_RandomMod(0x10) & 0xffff];
	idx = 0;
	memset(query, 0, 0x50);
	memset((char*) query + 0x1c, 0xff, 0x20);
	*(int*) ((char*) query + 0x14) = 2;
	hasFavorRange = 0;
	if (ai_FeudTargetEntity != 0) {
		query[16] = 0;
		query[1] = *queryFlags;
		if (gm_MatchesTargetFilter(*actor, *(unsigned short*) ai_FeudTargetEntity, query, 0) != 0) {
			idx = 1;
			*outIds = *(unsigned short*) ai_FeudTargetEntity;
		}
	}
	if ((minimumScore > 0.0 || maximumScore < 100.0) && minimumScore < maximumScore) {
		hasFavorRange = 1;
	}
	while (idx < requestedCount) {
		query[1] = queryFlags[idx];
		if (idx != 0) {
			*(unsigned short*) ((char*) query + 0x1c + idx * 2) = outIds[idx - 1];
		}
		else {
			*(unsigned short*) ((char*) query + 0x1c) = *actor;
		}
		tries = 0x300;
		hit = 0;
		pos = gm_RandomMod(0x300);
		while (hit == 0) {
			if (tries == 0) {
				break;
			}
			if (gm_MatchesTargetFilter(*actor, pos, query, 0) != 0) {
				if (hasFavorRange == 0 ||
					(favor = gm_CalcEntityFavor(pos, *actor, 1), !(favor < minimumScore) && !(favor > maximumScore))) {
					hit = 1;
					outIds[idx] = pos;
				}
			}
			tries--;
			pos = (pos + step) % 0x300;
		}
		if (hit == 0) {
			return 0;
		}
		idx++;
	}
	return 1;
}
#if !defined(REBREW_GOLD)
#undef gm_RandomMod
#endif
#if defined(REBREW_GOLD)
#undef gm_RandomMod
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define gm_RandomMod ((unsigned short (*)(int)) gm_RandomMod)
#endif
#if !defined(REBREW_GOLD)
#define gm_RandomMod ((unsigned short (*)(int)) gm_RandomMod)
#endif
/* ADDRESS: GOLDTL 0x004a55c0 */
/* ADDRESS: GOLDDETL 0x00493fc0 */
unsigned int gm_FindEntityCandidatesInRange(
	unsigned short* actor,
	unsigned int requestedCount,
	unsigned int* queryFlags,
	float minimumScore,
	float maximumScore,
	unsigned short* outIds
)
{
	unsigned int query[20];
	int step;
	int pos;
	unsigned int idx;
	int tries;
	int hit;
	float favor;
	int hasFavorRange;

	step = ai_SlotSearchStepTable[gm_RandomMod(0x10) & 0xffff];
	idx = 0;
	memset(query, 0, 0x50);
	memset((char*) query + 0x1c, 0xff, 0x20);
	*(int*) ((char*) query + 0x14) = 2;
	hasFavorRange = 0;
	if (ai_FeudTargetEntity != 0) {
		query[16] = 0;
		query[1] = *queryFlags;
		if (gm_MatchesTargetFilter(*actor, *(unsigned short*) ai_FeudTargetEntity, query, 0) != 0) {
			idx = 1;
			*outIds = *(unsigned short*) ai_FeudTargetEntity;
		}
	}
	if ((minimumScore > 0.0 || maximumScore < 100.0) && minimumScore < maximumScore) {
		hasFavorRange = 1;
	}
	while (idx < requestedCount) {
		query[1] = queryFlags[idx];
		if (idx != 0) {
			*(unsigned short*) ((char*) query + 0x1c + idx * 2) = outIds[idx - 1];
		}
		else {
			*(unsigned short*) ((char*) query + 0x1c) = *actor;
		}
		tries = 0x300;
		hit = 0;
		pos = gm_RandomMod(0x300);
		while (hit == 0) {
			if (tries == 0) {
				break;
			}
			if (gm_MatchesTargetFilter(*actor, pos, query, 0) != 0) {
				if (hasFavorRange == 0 ||
					(favor = gm_CalcEntityFavor(pos, *actor, 1), !(favor < minimumScore) && !(favor > maximumScore))) {
					hit = 1;
					outIds[idx] = pos;
				}
			}
			tries--;
			pos = (pos + step) % 0x300;
		}
		if (hit == 0) {
			return 0;
		}
		idx++;
	}
	return 1;
}
#if !defined(REBREW_GOLD)
#undef gm_RandomMod
#endif
#if defined(REBREW_GOLD)
#undef gm_RandomMod
#endif

#endif
/* ADDRESS: GOLDTL 0x004a57a0 */
/* ADDRESS: GOLDDETL 0x004941a0 */
/* ADDRESS: GOLDDE 0x004a5d30 */
unsigned int gm_FindFilteredEntity(
	unsigned short* entity,
	int filterFlags,
	int excludeCount,
	char* excludeIds,
	float minFavor,
	float maxFavor,
	unsigned short* out
)
{
	int step;
	float val;
	Query_gm_FindFilteredEntity q;
	int count;
	int found;
	int i;
	unsigned int len;
	int flag;

	step = ai_SlotSearchStepTable[((unsigned short (*)(int)) gm_RandomMod)(0x10)];
	memset(&q, 0, sizeof(q));
	flag = 0;
	{
		len = excludeCount * 2;
		memcpy(q.name, excludeIds, len > 0x20 ? 0x20 : len);
		q.kind = 2;
		if (ai_FeudTargetEntity != 0) {
			q.x40 = 0;
			q.flags = filterFlags;
			if (gm_MatchesTargetFilter(*entity, *((unsigned short*) ai_FeudTargetEntity), (unsigned char*) &q, 0) !=
				0) {
				*out = *((unsigned short*) ai_FeudTargetEntity);
				return 1;
			}
		}
		q.flags = filterFlags;
		if (0.0 < minFavor || maxFavor < 100.0) {
			if (minFavor < maxFavor) {
				flag = 1;
			}
		}
		found = 0;
		count = 0x300;
		i = ((unsigned short (*)(int)) gm_RandomMod)(0x300);
		while (!found && count != 0) {
			if (gm_MatchesTargetFilter(*entity, i, (unsigned char*) &q, 0) != 0) {
				if (flag == 0 || (val = gm_CalcEntityFavor(i, *entity, 1), !(val < minFavor) && !(val > maxFavor))) {
					found = 1;
					*out = i;
				}
			}
			count--;
			i = (i + step) % 0x300;
		}
		if (!found) {
			return 0;
		}
		return 1;
	}
}

/* Collects up to max entities near e's level into out, walking the entity
 * table from a random start with a random stride: first those with a job
 * other than 0x52, then jobless ones. */
/* ADDRESS: GOLD 0x004a5ef0 */
/* ADDRESS: GOLDTL 0x004a5960 */
/* ADDRESS: GOLDDETL 0x00494360 */
/* ADDRESS: GOLDDE 0x004a5ef0 */
unsigned int gm_FindSimilarEntities(
	unsigned short* e,
	unsigned int max,
	int a2,
	float lo,
	float hi,
	unsigned short* out
)
{
	Query_gm_FindSimilarEntities q;
	int step;
	unsigned int cnt;
	int ranged;
	int tries;
	int i;
	float f;
	unsigned char t;
	unsigned char job;

	step = ai_SlotSearchStepTable[((unsigned short (*)(int)) gm_RandomMod)(0x10)];
	ranged = 0;
	memset(&q, 0, sizeof(q));
	memset(q.name, 0xff, sizeof(q.name));
	if ((lo > 0.0 || hi < 100.0) && lo < hi) {
		ranged = 1;
	}
	q.kind = 2;
	q.flags = a2;
	a2 = gm_GetEntityOfficeRank(*e, 0);
	tries = 0x300;
	cnt = 0;
	i = ((unsigned short (*)(int)) gm_RandomMod)(0x300);
	while (cnt < max && tries != 0) {
		t = ((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_state;
		if (t != 8 && t != 7 && t != 5 && t != 9 && t != 0x14) {
			job = ((ENTITY_RECORD*) gm_EntitySlotTable)[i].stat_category;
			if (job != 0 && job != 0x52 && gm_MatchesTargetFilter(*e, i, (unsigned char*) &q, 0) != 0 &&
				abs(a2 - gm_GetEntityOfficeRank(i, 0)) < 6) {
				if (!ranged || (f = gm_CalcEntityFavor(i, *e, 1), !(f < lo) && !(f > hi))) {
					out[cnt++] = i;
				}
			}
		}
		tries--;
		i = (step + i) % 0x300;
	}
	tries = 0x300;
	i = ((unsigned short (*)(int)) gm_RandomMod)(0x300);
	while (cnt < max && tries != 0) {
		t = ((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_state;
		if (t != 8 && t != 7 && t != 5 && t != 9 && t != 0x14) {
			if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].stat_category == 0 &&
				gm_MatchesTargetFilter(*e, i, (unsigned char*) &q, 0) != 0 &&
				abs(a2 - gm_GetEntityOfficeRank(i, 0)) < 6) {
				if (!ranged || (f = gm_CalcEntityFavor(i, *e, 1), !(f < lo) && !(f > hi))) {
					out[cnt++] = i;
				}
			}
		}
		tries--;
		i = (i + step) % 0x300;
	}
	return cnt;
}

/* ADDRESS: GOLDTL 0x004a5c40 */
/* ADDRESS: GOLDDETL 0x00494640 */
/* ADDRESS: GOLDDE 0x004a61d0 */
unsigned int ai_CollectEligibleEntities(
	unsigned short* source,
	unsigned int count,
	unsigned int actionKind,
	float minFavor,
	float maxFavor,
	int range,
	unsigned short* out
)
{
	unsigned int query[20];
	int step;
	int base;
	int checkFavor;
	unsigned int have;
	unsigned int tries;
	int cand;
	int hit;
	int diff;
	float favor;

	step = *(int*) ((((unsigned short (*)(unsigned short)) gm_RandomMod)(0x10) & 0xffff) * 4 +
					(int) &ai_SlotSearchStepTable);
	memset(query, 0, 0x50);
	memset((char*) query + 0x1c, 0xff, 0x20);
	*(int*) ((char*) query + 0x14) = 2;
	checkFavor = 0;
	have = 0;
	if (ai_FeudTargetEntity != 0) {
		query[1] = actionKind;
		query[16] = 0;
		if (gm_MatchesTargetFilter(*source, *(unsigned short*) ai_FeudTargetEntity, query, 0) != 0) {
			have = 1;
			*out = *(unsigned short*) ai_FeudTargetEntity;
		}
	}
	if ((minFavor > *(double*) &dbl_0_0 || maxFavor < 100.0) && minFavor < maxFavor) {
		checkFavor = 1;
	}
	base = amt_GetRoleLevel(*(unsigned char*) ((char*) source + 0x166));
	if (have < count) {
		do {
			query[1] = actionKind;
			if (have != 0) {
				*(unsigned short*) ((char*) query + 0x1c + have * 2) = out[have - 1];
			}
			else {
				*(unsigned short*) ((char*) query + 0x1c) = *source;
			}
			tries = 0x300;
			hit = 0;
			cand = ((unsigned short (*)(unsigned short)) gm_RandomMod)(0x300);
			for (; hit == 0; tries--, cand = (cand + step) % 0x300) {
				if (tries == 0) {
					break;
				}
				if (gm_MatchesTargetFilter(*source, cand, query, 0) != 0) {
					if (checkFavor != 0) {
						favor = gm_CalcEntityFavor(cand, *source, 1);
						if (favor < minFavor || favor > maxFavor) {
							continue;
						}
					}
					diff = abs(base - amt_GetRoleLevel(*(unsigned char*) (cand * 0x21c + (int) &g_7f4e06)));
					if (diff <= range) {
						hit = 1;
						out[have] = cand;
					}
				}
			}
			if (hit == 0) {
				return have;
			}
			have++;
		} while (have < count);
	}
	return have;
}

/* ADDRESS: GOLDTL 0x004a5e60 */
/* ADDRESS: GOLDDETL 0x00494860 */
/* ADDRESS: GOLD 0x004a63f0 */
/* ADDRESS: GOLDDE 0x004a63f0 */
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
)
{
	int buf[20];
	int step;
	int flag;
	int found;
	BUILDING_RECORD* ent;
	int i;
	int idx;
	float f;

	step = ai_SmallCellSearchSteps[((unsigned short (*)(int)) gm_RandomMod)(0x10)];
	flag = 0;
	buf[2] = filterLo;
	buf[5] = 0;
	buf[3] = filterHi | 0x80000000;
	buf[4] = kind;
	*resultId = -1;
	found = 0;
	if ((minimum > 0.0 || maximum < 100.0) && minimum < maximum) {
		flag = 1;
	}
	i = 0x100;
	idx = ((unsigned short (*)(int)) gm_RandomMod)(0x100);
	while (found == 0 && i != 0) {
		ent = (BUILDING_RECORD*) &g_entity_ptr[idx * 169];
		if (ent->type.c != 0 && ai_MatchesBuildingFilter(entity, buf, (int) ent) != 0) {
			if (flag != 0) {
				f = gm_CalcEntityFavor(ent->slot_index.u16, *entity, 1);
				if (f < *(float*) (buf + 17) || f > *(float*) (buf + 17)) {
					goto next;
				}
			}
			*resultId = ent->entity_id.s32;
			found = 1;
		}
	next:
		i--;
		idx = (idx + step) % 256;
	}
	if (found == 0) {
		return 0;
	}
	return 1;
}

/* ADDRESS: GOLD 0x004a6570 */
/* ADDRESS: GOLDTL 0x004a5fe0 */
/* ADDRESS: GOLDDETL 0x004949e0 */
/* ADDRESS: GOLDDE 0x004a6570 */
int ai_CollectMatchingBuildings(
	unsigned short* actor,
	int arg1,
	CATEGORY_MASK categories,
	float minFavor,
	float maxFavor,
	int maxCount,
	int* entityIds
)
{
	int flag;
	int step;
	int buf[20];
	int limit;
	int count;
	BUILDING_RECORD* bldEntry;
	int i;
	int idx;
	float favor;

	step = ai_SmallCellSearchSteps[((unsigned short (*)(int)) gm_RandomMod)(0x10)];
	flag = 0;
	buf[5] = 0;
	buf[2] = categories.low;
	buf[3] = categories.high | 0x80000000;
	buf[4] = arg1;
	if ((minFavor > 0.0 || maxFavor < 100.0) && minFavor < maxFavor) {
		flag = 1;
	}
	i = 0x100;
	idx = ((unsigned short (*)(int)) gm_RandomMod)(0x100);
	limit = maxCount & 0xff;
	count = 0;
	if (limit > 0) {
		do {
			if (i == 0) {
				break;
			}
			bldEntry = (BUILDING_RECORD*) &g_entity_ptr[idx * 169];
			if (bldEntry->type.c == 0) {
				goto next;
			}
			if (ai_MatchesBuildingFilter(actor, buf, (int) bldEntry) == 0) {
				goto next;
			}
			if (flag != 0) {
				favor = gm_CalcEntityFavor(bldEntry->slot_index.u16, *actor, 1);
				if (favor < *(float*) (buf + 0x11) || favor > *(float*) (buf + 0x11)) {
					goto next;
				}
			}
			entityIds[count] = bldEntry->entity_id.s32;
			count++;
		next:
			i--;
			idx = (idx + step) % 0x100;
		} while (count < limit);
	}
	return count;
}

/* ADDRESS: GOLD 0x004a66f0 */
/* ADDRESS: GOLDTL 0x004a6160 */
/* ADDRESS: GOLDDETL 0x00494b60 */
/* ADDRESS: GOLDDE 0x004a66f0 */
int gm_GetCannonShotEndpoints(char* a, float* pa, char* b, float* pb)
{
	struct {
		float m[4];
		float n[4];
	} v;
	int saved;

	saved = d3_CurrentContextIndex;
	if (!a || !b || !*(char**) (a + 0x61) || !*(char**) (b + 0x61) || a == b) {
		return -1;
	}
	d3_SelectSceneContext(0, 1);
	d3_TransformPoint(*(char**) (a + 0x61), *(char**) (a + 0x61) + 0x4c, pa);
	d3_ComputeObjectWorldBounds(&v.n[0], &v.m[0], *(char**) (a + 0x61));
	pa[1] += (v.m[1] - v.n[1]) * 0.8f;
	d3_TransformPoint(*(char**) (b + 0x61), *(char**) (b + 0x61) + 0x4c, pb);
	d3_SelectSceneContext(saved, 1);
	return 0;
}

/* ADDRESS: GOLDDETL 0x00494c10 */
/* ADDRESS: GOLDTL 0x004a6210 */
/* ADDRESS: GOLDDE 0x004a67a0 */
int gm_ComputeCannonShot(char* actor, char* building, int targetEnt)
{
	struct {
		int col;
		int row;
		union {
			float level;
			int cash;
		} value;
		float trajectory;
		struct {
			int cost;
			int amount;
		} res;
		float bounds[4];
		float range[2];
		float origin[4];
		float direction[4];
		float normal[4];
		float angle;
		float velocity[4];
		float other;
		CannonMassEntry entry;
		float target[4];
		int profile[8];
	} shot;

	float spread;
	int state;
	int off;

	int* p;

	gm_CachedCannonActorId = -1;
	gm_CannonShot.building_id = -1;
	p = (int*) gm_LookupSlot170ByKey(*(int*) (building + 1));
	if (p == 0) {
		return 0;
	}
	if (gm_GetCannonShotEndpoints(building, shot.origin, (char*) targetEnt, shot.target) != 0) {
		return 0;
	}
	gm_GetArtilleryLimits(building, &shot.row, &shot.col);
	shot.col = gm_RandomMod(shot.col + 1) & 0xffff;
	gm_ComputeCannonShotStats(shot.col, shot.profile);
	if (*(int*) (actor + 0x194) < shot.profile[1]) {
		return 0;
	}
	shot.value.level = gm_GetCannonPowerScale(building);
	shot.row = gm_RandomMod(shot.row + 1) & 0xffff;
	d3_CalcParticleSphereMass(flt_7874_0, *(float*) (shot.col * 0xc + ADDR_665290), shot.entry.values);
	off = shot.col * 0xc;
	d3_CalcSpeedRangeFromMass(
		*(float*) (off + ADDR_665288),
		shot.value.level * *(float*) (off + ADDR_66528C),
		(char*) shot.entry.values,
		shot.range
	);
	shot.bounds[0] = shot.range[0];
	shot.bounds[1] = shot.range[1];
	shot.bounds[2] = -0.2617994f;
	shot.bounds[3] = 0.7853982f;
	if (gm_SolveBallisticTrajectory(
			shot.origin,
			shot.target,
			shot.bounds,
			&shot.angle,
			&shot.other,
			&shot.trajectory,
			shot.velocity,
			shot.direction,
			shot.normal
		) != 0) {
		return 0;
	}
	state = ((shot.trajectory - shot.bounds[0]) * 100.0f / (shot.bounds[1] - shot.bounds[0]));
	spread = gm_CalcArtilleryVolleyCost(shot.col, state, shot.row + 1);
	if (spread > *(float*) (p + 2 + shot.row)) {
		return 0;
	}
	if (gm_CanFireCannonShot(actor, shot.col, state, shot.row + 1, &shot.res.amount, &shot.res.cost) == 0) {
		return 0;
	}
	shot.value.cash = gm_SumQueryEntryValues(*(int*) (actor + 0x178), gm_ActiveTownIndex);
	if ((int) (shot.value.cash * 0.25f) < shot.res.cost) {
		return 0;
	}
	gm_CannonOriginX = shot.origin[0];
	gm_CannonOriginY = shot.origin[1];
	gm_CannonOriginZ = shot.origin[2];
	gm_CannonShotVelocity[0] = shot.velocity[0];
	gm_CannonShotVelocityY = shot.velocity[1];
	gm_CannonShotVelocityZ = shot.velocity[2];
	gm_CannonShotDirection[0] = shot.direction[0];
	gm_CannonShotDirectionY = shot.direction[1];
	gm_CannonShotDirectionZ = shot.direction[2];
	gm_CannonSpreadAxisX = shot.normal[0];
	gm_CannonSpreadAxisY = shot.normal[1];
	gm_CannonSpreadAxisZ = shot.normal[2];
	gm_CachedCannonActorId = *(int*) (actor + 4);
	gm_CannonShot.building_id = *(int*) (building + 1);
	gm_CannonShot.damage = shot.res.amount;
	gm_CannonShot.cost = shot.res.cost;
	gm_CannonShot.trajectory = *(int*) &shot.trajectory;
	gm_CannonShot.power = state;
	gm_CannonShot.ammo_kind = shot.row + 1;
	gm_CannonShot.fx_index = shot.col;
	gm_CannonShot.entry = shot.entry;

	return 1;
}

/* ADDRESS: GOLDTL 0x004a6550 */
/* ADDRESS: GOLD 0x004a6ae0 */
/* ADDRESS: GOLDDETL 0x00494f50 */
/* ADDRESS: GOLDDE 0x004a6ae0 */
int ai_FireCannonVolley(char* actor, char* cannon)
{
	char buf1[104];
	char buf2[104];
	char buf3[104];
	float spread;
	float scale;
	float speed;
	float bits;
	float factor;
	FxRow_4a6550* entry;
	int p2;
	int p1;

	if (gm_CachedCannonActorId != *(int*) (actor + 4) || gm_CannonShot.building_id != *(int*) (cannon + 1)) {
		return 0;
	}
	gm_CalcArtillerySpread(cannon, &spread, &scale);
	factor = gm_GetCannonPowerScale(cannon);
	p2 = gm_CannonShotDamage;
	p1 = gm_CannonShotCost;
	entry = &((FxRow_4a6550*) gm_CannonShotParameters)[gm_CannonFxIndex];
	bits = entry->f08;
	speed =
		(factor * entry->powered_speed - entry->base_speed) * ((float) gm_CannonShotPower * 0.01f) + entry->base_speed;
	if (gm_CannonAmmoKind == 1) {
		Vec4_4a6550 pos;

		SC1(&pos.x, VEL, 50.0f);
		AD1(&pos.x, &pos.x, ORG);
		d3_SpawnPhysicsParticle(buf1, &pos.x, gm_CannonShotVelocity, speed, bits, flt_7874_0);
		d3_PerturbParticleVelocity((float*) buf1, spread, (float*) ADDR_772870, spread, gm_CannonShotDirection, scale);
		gm_SendCannonVolleys(
			cannon,
			actor,
			(float*) buf1,
			0,
			0,
			gm_CalcArtilleryVolleyCost(gm_CannonFxIndex, gm_CannonShotPower, 1),
			p2,
			p1
		);
		return 1;
	}
	if (gm_CannonAmmoKind == 2) {
		Vec4_4a6550 pos;
		Vec4_4a6550 pos2;

		{
			Vec4_4a6550 step;
			float* s = &step.x;
			float* v = gm_CannonShotVelocity;

			s[0] = v[0] * 40.0f;
			step.y = gm_CannonShotVelocity[1] * 40.0f;
			s[2] = v[2] * 40.0f;
			AD2(&pos.x, &step.x, ORG);
			AD2(&pos2.x, &step.x, ORG);
		}
		{
			Vec4_4a6550 delta;

			SD2(&delta.x, AXIS, 5.0f);
			DD2(&pos.x, &pos.x, &delta.x);
		}
		{
			Vec4_4a6550 delta;

			SD2(&delta.x, AXIS, -5.0f);
			DD2(&pos2.x, &pos2.x, &delta.x);
		}
		d3_SpawnPhysicsParticle(buf2, &pos.x, gm_CannonShotVelocity, speed, bits, flt_7874_0);
		d3_SpawnPhysicsParticle(buf1, &pos2.x, gm_CannonShotVelocity, speed, bits, flt_7874_0);
		d3_PerturbParticleVelocity((float*) buf2, spread, (float*) ADDR_772870, spread, gm_CannonShotDirection, scale);
		d3_PerturbParticleVelocity((float*) buf1, spread, (float*) ADDR_772870, spread, gm_CannonShotDirection, scale);
		gm_SendCannonVolleys(
			cannon,
			actor,
			(float*) buf2,
			(float*) buf1,
			0,
			gm_CalcArtilleryVolleyCost(gm_CannonFxIndex, gm_CannonShotPower, 2),
			p2,
			p1
		);
		return 1;
	}
	if (gm_CannonAmmoKind == 3) {
		Vec4_4a6550 pos;
		Vec4_4a6550 pos2;
		Vec4_4a6550 pos3;

		{
			Vec4_4a6550 step;

#if defined(REBREW_GOLD)
			float* s = &step.x;
			float* v = gm_CannonShotVelocity;

			step.x = gm_CannonShotVelocity[0] * 40.0f;
			s[1] = v[1] * 40.0f;
			s[2] = v[2] * 40.0f;
#else
			SC3(&step.x, VEL, 40.0f);
#endif
			AD3(&pos3.x, &step.x, ORG);
			AD3(&pos2.x, &step.x, ORG);
			AD3(&pos.x, &step.x, ORG);
		}
		{
			Vec4_4a6550 delta;

			SD3(&delta.x, DIR, 5.0f);
			DD3(&pos.x, &pos.x, &delta.x);
		}
		{
			Vec4_4a6550 delta;

			SD3(&delta.x, DIR, -3.0f);
			DD3(&pos3.x, &pos3.x, &delta.x);
			DD3(&pos2.x, &pos2.x, &delta.x);
		}
		{
			Vec4_4a6550 delta;

			SD3(&delta.x, AXIS, 5.0f);
			DD3(&pos3.x, &pos3.x, &delta.x);
		}
		{
			Vec4_4a6550 delta;

			SD3(&delta.x, AXIS, -5.0f);
			DD3(&pos2.x, &pos2.x, &delta.x);
		}
		d3_SpawnPhysicsParticle(buf3, &pos3.x, gm_CannonShotVelocity, speed, bits, flt_7874_0);
		d3_SpawnPhysicsParticle(buf1, &pos2.x, gm_CannonShotVelocity, speed, bits, flt_7874_0);
		d3_SpawnPhysicsParticle(buf2, &pos.x, gm_CannonShotVelocity, speed, bits, flt_7874_0);
		d3_PerturbParticleVelocity((float*) buf3, spread, (float*) ADDR_772870, spread, gm_CannonShotDirection, scale);
		d3_PerturbParticleVelocity((float*) buf1, spread, (float*) ADDR_772870, spread, gm_CannonShotDirection, scale);
		d3_PerturbParticleVelocity((float*) buf2, spread, (float*) ADDR_772870, spread, gm_CannonShotDirection, scale);
		gm_SendCannonVolleys(
			cannon,
			actor,
			(float*) buf3,
			(float*) buf1,
			(float*) buf2,
			gm_CalcArtilleryVolleyCost(gm_CannonFxIndex, gm_CannonShotPower, 3),
			p2,
			p1
		);
		return 1;
	}
	return 0;
}
