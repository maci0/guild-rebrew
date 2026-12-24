/* Preserve the native compiler declaration order. */
/* clang-format off */
#include <string.h>
#include "rebrew_types.h"
#include "rebrew_globals.h"
#include "../../Units/Error/error.h"
#include "../../Units/m_alloc/m_alloc.h"
#include "alchemistry_logic.h"
#include "entity.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/net/nt_connection.h"

/* The servers link these constants by name; the clients hold them as literals. */
#if !defined(REBREW_SERVER)
#define g_const_neg_1_0 (-1.0f)
#define gm_CharacterStatScale 252.0f
#endif
extern char* txt_TextEntries[];
#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"
#if !defined(REBREW_SERVER)
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "Develop/DieGildeAddOn/game/alchemy_command_tags.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/Units/vfs/vfs.h"
#endif
/* clang-format on */

extern unsigned int vfs_fwrite(void* buf, int size, int count, char* stream);
#if defined(REBREW_SERVER)
int gm_RandomMod(int range);
#else
unsigned short gm_RandomMod(unsigned short n);
#endif
void gm_AddObjekt(int p1, int p2, int p3);
int gm_LookupEntityRecordById(int);
void gm_KillSpieler(unsigned int index, int param);
void* gm_NextEntityQueryMatch(void);

/* 32 records at a 244-byte stride.  ahm_InitRandomEntity addresses them by raw
 * address (0x1002a1d0, 0x1002a200 and the in-use byte at 0x1002a2c2, each
 * plus idx * 244); the bytes are the reference's. */

float g_alchemy_one = 1.0f;

float g_alchemy_half = 0.5f;
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
#define AHM_BUILDING_PROTOTYPES g_entity_type_table
#else
#define AHM_BUILDING_PROTOTYPES ((char*) lpGebaeudePROT)
#endif
extern unsigned char ahm_AvatarTable[];
/* Offset of the first avatar record: the German server's table has no leading zero dword. */
#if defined(REBREW_SERVERDE)
#define AVATAR_BASE 0
#else
#define AVATAR_BASE 4
#endif

int* gm_LookupWeaponSpec(int);

#if !defined(REBREW_SERVER)
extern ALCHEMY_PLAYER_PROTOTYPE* ahm_PlayerPrototypes;
extern ALCHEMY_RECIPE_PROTOTYPE* ahm_RecipePrototypes;
__declspec(dllimport) unsigned long __stdcall timeGetTime(void);
unsigned int vfs_ReadData(char* buf, unsigned int size, unsigned int count, void* f);
extern char s_6b5c60[];
void ahm_ShufflePlayerPrototypes(void);
int ahm_FindObjektByObName(char* name);
int gm_FindObjektPrototypeByName(char* name);
char* ahm_GetWorkshopOwner(char* building);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);

/* SIZE 0x24 */
typedef struct {
	int unk_00;
	int unk_04;
	int building_id;
	ALCHEMY_PLAYER_PROTOTYPE player_prototype;
	int screen_y;
	int screen_x;
	int score_bonus_attr1_bits;
} AHM_ALLOC_ALCHEMIST_MSG;

int cm_SendAllocAlchemist(AHM_ALLOC_ALCHEMIST_MSG* message);

/* SIZE 0x18 */
typedef struct {
	int tag;
	int entity_id;
	int arg;
	int unk_0c;
	union {
		int s32;
		float f32;
	} value;
	int unk_14;
} AHM_COMMAND_MSG;

int cm_RequestAhmCommand(AHM_COMMAND_MSG* message);
#endif
int ahm_CountActiveSlots(char* entity);

/* SIZE 0x8 */
typedef struct {
	int key;
	int val;
} PAIR;

/* SIZE 0x14 */
typedef struct {
	char hdr[8];
	int key;
	char pad[4];
	int val;
} SRC;

/* SIZE 0x3c */
typedef struct {
	char hdr[0xc];
	PAIR entries[6];
} TGT;

unsigned short* gm_QueryEntities(int, int, ...);

/* Clamps a floating-point alchemy value to valid bounds.
 * Prevents stat overflow/underflow during recipe processing.
 * g_const_0_0 (0x100256cc) and g_const_1_0f (0x100256a0) hold
 * 0.0f and 1.0f, so this is a clamp into [0.0, 1.0].
 *
 * The in-range test is one short-circuit `&&`, not a nested if, and the two
 * clamp arms select a value into a local that a single trailing store writes.
 * That shape alone gives the target's bytes; no volatile, flag local or
 * merge blocker is needed.
 *
 * Why the nested-if spellings could not get there. The target keeps three
 * blocks: the in-range one stores then sets eax, while both clamp blocks set
 * eax before the store. A nested if makes all three tails identical, so the
 * cross-jump pass merges the clamp arms into a 74-byte body. Splitting the
 * value selection from the store is what makes the clamp tails differ from
 * the in-range tail, which blocks the merge for free and simultaneously
 * fixes the eax scheduling.
 *
 * Dead ends from earlier passes, all on nested-if variants: routing the
 * constants through a float local, per-arm float temps, a `static const int`
 * return blocker (83 bytes and the right block order, but the return then
 * loads from memory instead of an immediate), volatile on the constant, the
 * destination or the local, goto chains for block layout, and a
 * /G3../G6 /Ox /Gy /Gf /Op /Za flag sweep. None beat 64/83. */

/* Resets an alchemy entity to its initial state by zeroing
 * out its operational fields via memset. */

/* ADDRESS: GOLDDETL 0x0046cdb0 */
/* ADDRESS: SERVERDE 0x1000b030 */
/* ADDRESS: GOLDDE 0x0047e940 */
void ahm_ResetEntityState(void* a)
{
	if (*(unsigned char*) ((char*) a + 2) == 1 || *(unsigned char*) ((char*) a + 2) == 2) {
		if (*(unsigned char*) ((char*) a + 0x164) != 0) {
			memset((char*) a + 0x1b4, 0, 0x10);
			*(int*) ((char*) a + 0x1c0) = -1;
			*(int*) ((char*) a + 0x1b4) |= 1;
		}
	}
}

/* Checks the flag state of an alchemy entity's linked record.  Returns
 * non-zero when the entity type table marks it as an alchemy building
 * (0x1e) and the record carries an allocated data pointer. */

/* ADDRESS: GOLDDETL 0x004d8ca0 */
/* ADDRESS: SERVERDE 0x1000b080 */
/* ADDRESS: GOLDDE 0x004eaad0 */
int ahm_CheckFlag(void* a)
{
	char* rec;

	if (*(int*) ((char*) a + 0x1cc) & 4) {
		rec = *(char**) ((char*) a + 0x16c);
		if (rec != 0) {
#if defined(REBREW_SERVER) && !defined(REBREW_SERVERDE)
			if (*(unsigned char*) (AHM_BUILDING_PROTOTYPES + *(unsigned char*) rec + *(unsigned char*) rec * 0x24c) ==
				0x1e) {
				return *(int*) (rec + 0x65) != 0;
			}
#else
			return (*(unsigned char*) (AHM_BUILDING_PROTOTYPES + *(unsigned char*) rec +
									   *(unsigned char*) rec * 0x24c) == 0x1e)
					   ? (*(int*) (rec + 0x65) != 0)
					   : 0;
#endif
		}
	}
	return 0;
}
/* Preserve subsequent client diagnostic line numbers. */
#line 140

/* Recipe helpers.  No server function calls them, so /OPT:REF discards them in
 * the servers; their absolute fixups still count toward LINK's .reloc
 * reservation. */

/* ADDRESS: GOLDTL 0x004ec8a0 */
/* ADDRESS: GOLD 0x004eab20 */
/* ADDRESS: GOLDDETL 0x004d8cf0 */
/* ADDRESS: GOLDDE 0x004eab20 */
float ahm_GetEssenceValue(char* entity, int which)
{
	if (ahm_CheckFlag(entity)) {
		if (which == 0) {
			return (*(unsigned char**) (*(char**) (entity + 0x16c) + 0x65))[8] * (1.0f / 252.0f);
		}
		if (which == 1) {
			return (*(unsigned char**) (*(char**) (entity + 0x16c) + 0x65))[9] * (1.0f / 252.0f);
		}
		if (which == 2) {
			return (*(unsigned char**) (*(char**) (entity + 0x16c) + 0x65))[0xa] * (1.0f / 252.0f);
		}
		if (which == 3) {
			return (*(unsigned char**) (*(char**) (entity + 0x16c) + 0x65))[0xb] * (1.0f / 252.0f);
		}
	}
	return g_const_neg_1_0;
}

/* ADDRESS: GOLDTL 0x004ec950 */
/* ADDRESS: GOLD 0x004eabd0 */
/* ADDRESS: GOLDDETL 0x004d8da0 */
/* ADDRESS: GOLDDE 0x004eabd0 */
int* ahm_FindRecipeSlot(char* entity, int key)
{
	return ahm_FindRecipeSlotImpl(entity, key);
}

/* ADDRESS: GOLDTL 0x004ec960 */
/* ADDRESS: GOLDDETL 0x004d8db0 */
/* ADDRESS: GOLDDE 0x004eabe0 */
int* ahm_FindRecipeSlotImpl(char* entity, int key)
{
	char* slots;
	int i;

	if (ahm_CheckFlag(entity)) {
		i = 0;
		slots = *(char**) (*(char**) (entity + 0x16c) + 0x65);
		for (; i < 6; i++) {
			if (*(int*) (slots + 0xc + i * 8) == key) {
				return (int*) (slots + 0xc + i * 8);
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004ec9a0 */
/* ADDRESS: GOLD 0x004eac20 */
/* ADDRESS: GOLDDETL 0x004d8df0 */
/* ADDRESS: GOLDDE 0x004eac20 */
int ahm_HasRecipeSlotCapacity(char* entity)
{
	int used;

	if (ahm_CheckFlag(entity) == 0) {
		return 0;
	}
	used = ahm_CountActiveSlots(entity);
	return (int) (ahm_GetEssenceValue(entity, 2) * 6.0f) > used;
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004ec9e0 */
/* ADDRESS: GOLD 0x004eac60 */
/* ADDRESS: GOLDDETL 0x004d8e30 */
/* ADDRESS: GOLDDE 0x004eac60 */
void ahm_DealPlayerPrototypes(void)
{
	int i;

	if (ahm_PlayerPrototypeCount == 0) {
		return;
	}
	for (i = 0; i < 3; i++) {
		ahm_DrawSlots[i].player_prototype = ahm_PlayerPrototypes[ahm_PlayerPrototypeDrawIdx % ahm_PlayerPrototypeCount];
		ahm_PlayerPrototypeDrawIdx++;
		ahm_DrawSlots[i].is_active = 1;
		ahm_DrawSlots[i].screen_x = ahm_DrawSlotXCursor;
		ahm_DrawSlots[i].screen_y = ahm_DrawSlotYCursor;
		ahm_DrawSlotXCursor = (ahm_DrawSlotXStep + ahm_DrawSlotXCursor) % 25;
		ahm_DrawSlotYCursor = (ahm_DrawSlotYStep + ahm_DrawSlotYCursor) % 25;
	}
	if (ahm_PlayerPrototypeDrawIdx >= ahm_PlayerPrototypeCount) {
		ahm_ResetAlchemyState(1);
	}
}

/* ADDRESS: GOLDTL 0x004ecaa0 */
/* ADDRESS: GOLD 0x004ead20 */
/* ADDRESS: GOLDDETL 0x004d8ef0 */
/* ADDRESS: GOLDDE 0x004ead20 */
void ahm_ResetAlchemyState(int reseed)
{
	if (reseed) {
		*(unsigned short*) &ahm_AlchemyRngSeed = (timeGetTime() % 0x7fff + 1);
	}
	srand((unsigned short) ahm_AlchemyRngSeed);
	ahm_ShufflePlayerPrototypes();
	if (reseed) {
		ahm_DrawSlotYCursor = gm_RandomMod(0x19);
		ahm_DrawSlotYStep = ahm_DrawStepCandidates[gm_RandomMod(8)];
		ahm_DrawSlotXCursor = gm_RandomMod(0x19);
		ahm_DrawSlotXStep = ahm_DrawStepCandidates[gm_RandomMod(8)];
		ahm_PlayerPrototypeDrawIdx = 0;
	}
}

/* ADDRESS: GOLDTL 0x004ecb40 */
/* ADDRESS: GOLD 0x004eadc0 */
/* ADDRESS: GOLDDETL 0x004d8f90 */
/* ADDRESS: GOLDDE 0x004eadc0 */
void ahm_ShufflePlayerPrototypes(void)
{
	int n;
	int i;
	int a;
	int b;
	ALCHEMY_PLAYER_PROTOTYPE tmp;

	n = ahm_PlayerPrototypeCount * 2;
	for (i = 0; i < n; i++) {
		a = gm_RandomMod(ahm_PlayerPrototypeCount);
		b = gm_RandomMod(ahm_PlayerPrototypeCount);
		if (a != b) {
			tmp = ahm_PlayerPrototypes[a];
			ahm_PlayerPrototypes[a] = ahm_PlayerPrototypes[b];
			ahm_PlayerPrototypes[b] = tmp;
		}
	}
}

/* ADDRESS: GOLDTL 0x004ecbe0 */
/* ADDRESS: GOLD 0x004eae60 */
/* ADDRESS: GOLDDETL 0x004d9030 */
/* ADDRESS: GOLDDE 0x004eae60 */
ALCHEMY_RECIPE_PROTOTYPE* ahm_FindRecipePrototypeByKey(int recipe_object_id)
{
	int prototype_index;

	for (prototype_index = 0; prototype_index < ahm_RecipePrototypeCount; prototype_index++) {
		if (ahm_RecipePrototypes[prototype_index].recipe_object_id == recipe_object_id) {
			return &ahm_RecipePrototypes[prototype_index];
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004ecc20 */
/* ADDRESS: GOLD 0x004eaea0 */
/* ADDRESS: GOLDDETL 0x004d9070 */
/* ADDRESS: GOLDDE 0x004eaea0 */
ALCHEMY_RECIPE_PROTOTYPE* ahm_PickRandomUnknownRecipe(char* player)
{
	int step;
	int idx;
	int n;

	if (ahm_HasRecipeSlotCapacity(player)) {
		step = gm_RandomMod(ahm_RecipePrototypeCount) + 1;
		while (step % ahm_RecipePrototypeCount == 0) {
			step++;
		}
		idx = gm_RandomMod(ahm_RecipePrototypeCount);
		n = ahm_RecipePrototypeCount;
		while (n != 0) {
			if (!ahm_FindRecipeSlot(player, ahm_RecipePrototypes[idx].recipe_object_id)) {
				return &ahm_RecipePrototypes[idx];
			}
			n--;
			idx = (idx + step) % ahm_RecipePrototypeCount;
		}
	}
	return 0;
}
#endif

/* ADDRESS: GOLDTL 0x004eccd0 */
/* ADDRESS: GOLD 0x004eaf50 */
/* ADDRESS: GOLDDETL 0x004d9120 */
/* ADDRESS: GOLDDE 0x004eaf50 */
int ahm_CalcResearchDuration(char* entity, char* recipe)
{
	int t;

	t = 0x3840 - (int) ((1.0f - *(float*) (recipe + 4)) * -14400.0f);
	return t - (int) (ahm_GetEssenceValue(entity, 0) * t * 0.5f);
}

/* ADDRESS: GOLDTL 0x004ecd20 */
/* ADDRESS: GOLD 0x004eafa0 */
/* ADDRESS: GOLDDETL 0x004d9170 */
/* ADDRESS: GOLDDE 0x004eafa0 */
int ahm_CalcUnlockDuration(char* entity, char* recipe)
{
	return (int) (ahm_CalcResearchDuration(entity, recipe) * 0.1f);
}

/* ADDRESS: GOLDTL 0x004ecd50 */
/* ADDRESS: GOLD 0x004eafd0 */
/* ADDRESS: GOLDDETL 0x004d91a0 */
/* ADDRESS: GOLDDE 0x004eafd0 */
float ahm_CalcResearchStep(char* actor, ALCHEMY_RECIPE_PROTOTYPE* recipe, int* maxDuration)
{
	float x;
	int* obj;
	int requested;
	int adjusted;
	int amount;

	x = ahm_GetEssenceValue(actor, 2);
	obj = ahm_FindRecipeSlot(actor, recipe->recipe_object_id);
	if (obj == 0) {
		return g_const_0_0;
	}
	if (*((float*) obj + 1) >= 1.0f) {
		return g_const_0_0;
	}
	requested = *maxDuration;
	if (requested <= 0) {
		return g_const_0_0;
	}
	adjusted =
		((float) ahm_CalcResearchDuration(actor, (char*) recipe) * (1.0f - x * 0.5f) * (1.0f - *((float*) obj + 1)));
	if (adjusted <= 0) {
		return g_const_0_0;
	}
	if (requested < adjusted) {
		amount = requested;
	}
	else {
		amount = adjusted;
	}
	*maxDuration = amount;
	return ((float) amount / (float) adjusted) * (1.0f - *((float*) obj + 1));
}

/* ADDRESS: GOLDTL 0x004ece30 */
/* ADDRESS: GOLD 0x004eb0b0 */
/* ADDRESS: GOLDDETL 0x004d9280 */
/* ADDRESS: GOLDDE 0x004eb0b0 */
float ahm_ConsumeEssenceCapacity(char* entity, int which, int* cap)
{
	float q;
	float d;
	int n;
	int m;

	q = ahm_GetEssenceValue(entity, which);
	if (q < g_const_0_0 || q >= 1.0f) {
		return g_const_0_0;
	}
	d = 1.0f - q;
	n = (int) (14400.0f * d);
	m = *cap < n ? *cap : n;
	*cap = m;
	return d * ((float) m / n);
}

/* ADDRESS: GOLDTL 0x004eceb0 */
/* ADDRESS: GOLD 0x004eb130 */
/* ADDRESS: GOLDDETL 0x004d9300 */
/* ADDRESS: GOLDDE 0x004eb130 */
float ahm_CalcRecipeProductivityBonus(char* entity, int key)
{
	float* slot;

	slot = (float*) ahm_FindRecipeSlotImpl(entity, key);
	if (!ahm_CheckFlag(entity)) {
		return 1.0f;
	}
	if (slot == 0) {
		return 1.0f;
	}
	return ahm_GetEssenceValue(entity, 1) * slot[1] + 1.0f;
}

#if !defined(REBREW_SERVER)
#define MINV(a, b) ((a) < (b) ? (a) : (b))
#define MAXV(a, b) ((a) > (b) ? (a) : (b))

/* Finds the first linked object of kind 4, 149, 150 or 151 and reports its
 * progress fraction (clamped to [0, 1]) and, for some kinds, its owner. */
/* ADDRESS: GOLDTL 0x004ecf00 */
/* ADDRESS: GOLD 0x004eb180 */
/* ADDRESS: GOLDDETL 0x004d9350 */
/* ADDRESS: GOLDDE 0x004eb180 */
int he_GetActionProgress(char* e, int* owner, float* frac, int want_idle)
{
	HE_ACTION_RECORD* p;

	for (p = he_StartHandlungSearch(1, 3, *(int*) (e + 1)); p != 0; p = he_fn_Handlung()) {
		switch (p->kind.u8) {
		case 4:
			*frac = ((float) p->f_b8 - p->f_b4.s32) / p->f_b8;
			*frac = MAXV(MINV(1.0f, *frac), 0.0f);
			return 1;
		case 149:
			*frac = ((float) p->f_bc - p->f_b8) / p->f_bc;
			*frac = MAXV(MINV(1.0f, *frac), 0.0f);
			*owner = p->f_b0;
			return 2;
		case 150:
			*frac = ((float) p->f_bc - p->f_b8) / p->f_bc;
			*frac = MAXV(MINV(1.0f, *frac), 0.0f);
			*owner = p->f_b0;
			return 3;
		case 151:
			if (want_idle == 0) {
				return 0;
			}
			*frac = 0.0f;
			*owner = 0;
			return 4;
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004ed190 */
/* ADDRESS: GOLD 0x004eb410 */
/* ADDRESS: GOLDDETL 0x004d95e0 */
/* ADDRESS: GOLDDE 0x004eb410 */
void he_CancelErforschenActions(char* object)
{
	HE_ACTION_RECORD* p;

	for (p = he_StartHandlungSearch(1, 3, *(int*) (object + 1)); p != 0; p = he_fn_Handlung()) {
		if (p->kind.u8 >= 0x95 && p->kind.u8 <= 0x97) {
			*(pos14_7f4c00*) &p->f_52 = gm_GameTime;
			cm_SendSetHE(-2, (unsigned char*) p);
		}
	}
}

/* ADDRESS: GOLDTL 0x004ed200 */
/* ADDRESS: GOLD 0x004eb480 */
/* ADDRESS: GOLDDETL 0x004d9650 */
/* ADDRESS: GOLDDE 0x004eb480 */
int ahm_ReloadAlchemyPrototypes(int loadFromIni)
{
	if (loadFromIni != 0) {
		if (ahm_LoadAlchemyDataIni() != 0) {
			ahm_ResetAlchemyState(1);
			return ahm_fio_SaveAlchemyData();
		}
		return 0;
	}
	if (ahm_LoadAlchemyData() != 0) {
		ahm_ResetAlchemyState(1);
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x004ed240 */
/* ADDRESS: GOLD 0x004eb4c0 */
/* ADDRESS: GOLDDETL 0x004d9690 */
/* ADDRESS: GOLDDE 0x004eb4c0 */
int ahm_LoadAlchemyDataIni(void)
{
	char path[0x104];
	char app[0x100];
	char out[0x100];
	char* p;

	int i;
	int v;
	double f;

	GetModuleFileNameA((HMODULE) main_Instance, path, 0x104);
	p = strrchr(path, 0x5c);
	p[1] = 0;
	strcat(path, "alchemy_data.ini");
	GetPrivateProfileStringA("MAIN_PLAYER_SPECS", "NUM_OF_PLAYER_PROTOTYPES", s_6b5c60, out, 0x100, path);
	ahm_PlayerPrototypeCount = atoi(out);
	if (ahm_PlayerPrototypeCount <= 0) {
		goto drop_first;
	}
	if (ahm_PlayerPrototypes) {
		m_FreeTracked(ahm_PlayerPrototypes);
		ahm_PlayerPrototypes = 0;
	}
	ahm_PlayerPrototypes = m_alloc(ahm_PlayerPrototypeCount * 0xc, "ahm_AllocPlayerPrototypes");
	if (ahm_PlayerPrototypes == 0) {
		goto drop_second;
	}

	for (i = 0; i < ahm_PlayerPrototypeCount; i++) {
		sprintf(app, "PLR_%li", i);
		GetPrivateProfileStringA(app, "ATTR0", "42", out, 0x100, path);
		v = atoi(out);
		v = v <= 0 ? 0 : v;
		ahm_PlayerPrototypes[i].essence_0 = (v >= 0xfc ? 0xfc : v);
		GetPrivateProfileStringA(app, "ATTR1", "42", out, 0x100, path);
		v = atoi(out);
		v = v <= 0 ? 0 : v;
		ahm_PlayerPrototypes[i].essence_1 = (v >= 0xfc ? 0xfc : v);
		GetPrivateProfileStringA(app, "ATTR2", "42", out, 0x100, path);
		v = atoi(out);
		v = v <= 0 ? 0 : v;
		ahm_PlayerPrototypes[i].essence_2 = (v >= 0xfc ? 0xfc : v);
		GetPrivateProfileStringA(app, "ATTR3", "42", out, 0x100, path);
		v = atoi(out);
		v = v <= 0 ? 0 : v;
		ahm_PlayerPrototypes[i].essence_3 = (v >= 0xfc ? 0xfc : v);
		GetPrivateProfileStringA(app, "ATTR4", "20", out, 0x100, path);
		v = atoi(out);
		v = min(max(v, 0x12), 0x1e);

		ahm_PlayerPrototypes[i].alchemist_kind = v;
		GetPrivateProfileStringA(app, "ATTR5", "ob_NULL", out, 0x100, path);
		ahm_PlayerPrototypes[i].recipe_object_id = ahm_FindObjektByObName(out);
	}

	GetPrivateProfileStringA("MAIN_RECIPES_SPECS", "NUM_OF_RECIPES_PROTOTYPES", s_6b5c60, out, 0x100, path);
	ahm_RecipePrototypeCount = atoi(out);
	if (ahm_RecipePrototypeCount <= 0) {
		goto drop_first;
	}
	if (ahm_RecipePrototypes) {
		m_FreeTracked(ahm_RecipePrototypes);
		ahm_RecipePrototypes = 0;
	}
	ahm_RecipePrototypes = m_alloc(ahm_RecipePrototypeCount * 0xc, "ahm_AllocRecipePrototypes");
	if (ahm_RecipePrototypes == 0) {
		goto drop_first;
	}

	i = 0;
	if (ahm_RecipePrototypeCount > 0) {
		do {
			sprintf(app, "RCP_%li", i);
			GetPrivateProfileStringA(app, "ATTR0", "50", out, 0x100, path);
			f = min(max(atof(out) * 0.01, 0.0), 1.0);
			*(float*) &ahm_RecipePrototypes[i].score_bonus_attr0_bits = f;
			GetPrivateProfileStringA(app, "ATTR1", "25", out, 0x100, path);
			f = min(max(atof(out) * 0.01, 0.0), 1.0);
			*(float*) &ahm_RecipePrototypes[i].score_bonus_attr1_bits = f;
			GetPrivateProfileStringA(app, "RCPID", "ob_NULL", out, 0x100, path);
			ahm_RecipePrototypes[i].recipe_object_id = ahm_FindObjektByObName(out);

		} while (++i < ahm_RecipePrototypeCount);
	}
	return 1;
drop_first:
	if (ahm_PlayerPrototypes) {
		m_FreeTracked(ahm_PlayerPrototypes);
		ahm_PlayerPrototypes = 0;
	}
drop_second:
	if (ahm_RecipePrototypes) {
		m_FreeTracked(ahm_RecipePrototypes);
		ahm_RecipePrototypes = 0;
	}
	ahm_RecipePrototypeCount = 0;
	ahm_PlayerPrototypeCount = 0;
	return 0;
}

/* Loads the alchemy card deck tables. The file starts with a magic dword,
 * then the prototype row count and rows, then the recipe row count and
 * rows. Any short read frees both tables again. */
/* ADDRESS: GOLDTL 0x004ed800 */
/* ADDRESS: GOLD 0x004eba80 */
/* ADDRESS: GOLDDETL 0x004d9c50 */
/* ADDRESS: GOLDDE 0x004eba80 */
int ahm_LoadAlchemyData(void)
{
	void* f;
	unsigned int magic;
	int i;
	int off;

	f = vfs_Tfopen("/gamedata/ai/alchemy.dfn", "rb", vfs_RootDir);
	if (f == 0) {
		goto done;
	}
	if (vfs_ReadData((char*) &magic, 4, 1, f) <= 0) {
		goto fail;
	}
	if (magic != 0x61486d52) {
		goto fail;
	}
	if (vfs_ReadData((char*) &ahm_PlayerPrototypeCount, 4, 1, f) <= 0) {
		goto fail;
	}
	if (ahm_PlayerPrototypeCount < 1 || ahm_PlayerPrototypeCount > 100) {
		goto fail;
	}
	if (ahm_PlayerPrototypes != 0) {
		m_FreeTracked(ahm_PlayerPrototypes);
		ahm_PlayerPrototypes = 0;
	}
	ahm_PlayerPrototypes =
		(ALCHEMY_PLAYER_PROTOTYPE*) m_alloc(ahm_PlayerPrototypeCount * 12, "ahm_AllocPlayerPrototypes");
	if (ahm_PlayerPrototypes == 0) {
		goto fail;
	}
	for (i = 0; i < ahm_PlayerPrototypeCount; i++) {
		off = i * 12;
		if (vfs_ReadData((char*) ahm_PlayerPrototypes + off, 1, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_ReadData((char*) ahm_PlayerPrototypes + off + 1, 1, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_ReadData((char*) ahm_PlayerPrototypes + off + 2, 1, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_ReadData((char*) ahm_PlayerPrototypes + off + 3, 1, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_ReadData((char*) ahm_PlayerPrototypes + off + 4, 1, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_ReadData((char*) ahm_PlayerPrototypes + off + 8, 4, 1, f) <= 0) {
			goto fail;
		}
	}
	if (vfs_ReadData((char*) &ahm_RecipePrototypeCount, 4, 1, f) <= 0) {
		goto fail;
	}
	if (ahm_RecipePrototypeCount < 1 || ahm_RecipePrototypeCount > 100) {
		goto fail;
	}
	if (ahm_RecipePrototypes != 0) {
		m_FreeTracked(ahm_RecipePrototypes);
		ahm_RecipePrototypes = 0;
	}
	ahm_RecipePrototypes =
		(ALCHEMY_RECIPE_PROTOTYPE*) m_alloc(ahm_RecipePrototypeCount * 12, "ahm_AllocRecipePrototypes");
	if (ahm_RecipePrototypes == 0) {
		goto fail;
	}
	for (i = 0; i < ahm_RecipePrototypeCount; i++) {
		off = i * 12;
		if (vfs_ReadData((char*) ahm_RecipePrototypes + off, 4, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_ReadData((char*) ahm_RecipePrototypes + off + 4, 4, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_ReadData((char*) ahm_RecipePrototypes + off + 8, 4, 1, f) <= 0) {
			goto fail;
		}
	}
	CloseVfsStream(f);
	return 1;

fail:
	CloseVfsStream(f);
done:
	if (ahm_PlayerPrototypes != 0) {
		m_FreeTracked(ahm_PlayerPrototypes);
		ahm_PlayerPrototypes = 0;
	}
	if (ahm_RecipePrototypes != 0) {
		m_FreeTracked(ahm_RecipePrototypes);
		ahm_RecipePrototypes = 0;
	}
	ahm_RecipePrototypeCount = 0;
	ahm_PlayerPrototypeCount = 0;
	return 0;
}

/* ADDRESS: GOLDTL 0x004edae0 */
/* ADDRESS: GOLD 0x004ebd60 */
/* ADDRESS: GOLDDETL 0x004d9f30 */
/* ADDRESS: GOLDDE 0x004ebd60 */
int ahm_fio_SaveAlchemyData(void)
{
	void* f;
	unsigned int magic;
	int i;

	magic = 0x61486d52;
	f = vfs_Tfopen("/gamedata/ai/alchemy.dfn", "wb", vfs_RootDir);
	if (f == 0) {
		goto no_file;
	}
	if (vfs_fwrite((char*) &magic, 4, 1, f) <= 0) {
		goto fail;
	}
	if (vfs_fwrite(&ahm_PlayerPrototypeCount, 4, 1, f) <= 0) {
		goto fail;
	}
	for (i = 0; i < ahm_PlayerPrototypeCount; i++) {

		if (vfs_fwrite(&ahm_PlayerPrototypes[i].essence_0, 1, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(&ahm_PlayerPrototypes[i].essence_1, 1, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(&ahm_PlayerPrototypes[i].essence_2, 1, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(&ahm_PlayerPrototypes[i].essence_3, 1, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(&ahm_PlayerPrototypes[i].alchemist_kind, 1, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(&ahm_PlayerPrototypes[i].recipe_object_id, 4, 1, f) <= 0) {
			goto fail;
		}
	}
	if (vfs_fwrite(&ahm_RecipePrototypeCount, 4, 1, f) <= 0) {
		goto fail;
	}
	for (i = 0; i < ahm_RecipePrototypeCount; i++) {

		if (vfs_fwrite(&ahm_RecipePrototypes[i].recipe_object_id, 4, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(&ahm_RecipePrototypes[i].score_bonus_attr0_bits, 4, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(&ahm_RecipePrototypes[i].score_bonus_attr1_bits, 4, 1, f) <= 0) {
			goto fail;
		}
	}
	CloseVfsStream(f);
	return 1;
fail:
	CloseVfsStream(f);
no_file:
	return 0;
}

/* ADDRESS: GOLDTL 0x004edcd0 */
/* ADDRESS: GOLD 0x004ebf50 */
/* ADDRESS: GOLDDETL 0x004da120 */
/* ADDRESS: GOLDDE 0x004ebf50 */
int ahm_FindObjektByObName(char* name)
{
	name += 3;
	return gm_FindObjektPrototypeByName(name);
}

/* ADDRESS: GOLDTL 0x004edce0 */
/* ADDRESS: GOLD 0x004ebf60 */
/* ADDRESS: GOLDDETL 0x004da130 */
/* ADDRESS: GOLDDE 0x004ebf60 */
void ahm_FreeAlchemyPrototypes(void)
{
	if (ahm_PlayerPrototypes != 0) {
		m_FreeTracked(ahm_PlayerPrototypes);
		ahm_PlayerPrototypes = 0;
	}
	if (ahm_RecipePrototypes != 0) {
		m_FreeTracked(ahm_RecipePrototypes);
		ahm_RecipePrototypes = 0;
	}
	ahm_RecipePrototypeCount = 0;
	ahm_PlayerPrototypeCount = 0;
}

/* ADDRESS: GOLDTL 0x004edd30 */
/* ADDRESS: GOLD 0x004ebfb0 */
/* ADDRESS: GOLDDETL 0x004da180 */
/* ADDRESS: GOLDDE 0x004ebfb0 */
int ls_SaveAlchemyDrawSlots(void* file)
{
	int i;

	if (vfs_fwrite(&ahm_DrawSlotYCursor, 4, 1, file) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&ahm_DrawSlotYStep, 4, 1, file) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&ahm_DrawSlotXCursor, 4, 1, file) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&ahm_DrawSlotXStep, 4, 1, file) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&ahm_PlayerPrototypeDrawIdx, 4, 1, file) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&ahm_AlchemyRngSeed, 2, 1, file) <= 0) {
		return 0;
	}
	for (i = 0; i < 3; i++) {
		if (vfs_fwrite(&ahm_DrawSlots[i].is_active, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ahm_DrawSlots[i].screen_y, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ahm_DrawSlots[i].screen_x, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ahm_DrawSlots[i].player_prototype.essence_0, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ahm_DrawSlots[i].player_prototype.essence_1, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ahm_DrawSlots[i].player_prototype.essence_2, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ahm_DrawSlots[i].player_prototype.essence_3, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ahm_DrawSlots[i].player_prototype.alchemist_kind, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ahm_DrawSlots[i].player_prototype.recipe_object_id, 4, 1, file) <= 0) {
			return 0;
		}
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x004edec0 */
/* ADDRESS: GOLD 0x004ec140 */
/* ADDRESS: GOLDDETL 0x004da310 */
/* ADDRESS: GOLDDE 0x004ec140 */
int ls_LoadAlchemyDrawSlots(void* file)
{
	int drawSlotIndex;

	if (!ls_ReadVfsDataChecked(&ahm_DrawSlotYCursor, 4, 1, file)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&ahm_DrawSlotYStep, 4, 1, file)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&ahm_DrawSlotXCursor, 4, 1, file)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&ahm_DrawSlotXStep, 4, 1, file)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&ahm_PlayerPrototypeDrawIdx, 4, 1, file)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&ahm_AlchemyRngSeed, 2, 1, file)) {
		return 0;
	}
	for (drawSlotIndex = 0; drawSlotIndex < 3; drawSlotIndex++) {
		if (!ls_ReadVfsDataChecked(&ahm_DrawSlots[drawSlotIndex].is_active, 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&ahm_DrawSlots[drawSlotIndex].screen_y, 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&ahm_DrawSlots[drawSlotIndex].screen_x, 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&ahm_DrawSlots[drawSlotIndex].player_prototype.essence_0, 1, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&ahm_DrawSlots[drawSlotIndex].player_prototype.essence_1, 1, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&ahm_DrawSlots[drawSlotIndex].player_prototype.essence_2, 1, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&ahm_DrawSlots[drawSlotIndex].player_prototype.essence_3, 1, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&ahm_DrawSlots[drawSlotIndex].player_prototype.alchemist_kind, 1, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&ahm_DrawSlots[drawSlotIndex].player_prototype.recipe_object_id, 4, 1, file)) {
			return 0;
		}
	}
	ahm_ResetAlchemyState(0);
	return 1;
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004ee050 */
int ahm_GetDrawSlotCount(void)
{
	return 3;
}
#endif

/* ADDRESS: GOLDTL 0x004ee060 */
/* ADDRESS: GOLD 0x004ec2d0 */
/* ADDRESS: GOLDDETL 0x004da4a0 */
/* ADDRESS: GOLDDE 0x004ec2d0 */
ALCHEMY_DRAW_SLOT* ahm_GetDrawSlot(int i)
{
	if (i < 0 || i >= 3) {
		return 0;
	}
	return &ahm_DrawSlots[i];
}

/* ADDRESS: GOLDTL 0x004ee080 */
/* ADDRESS: GOLD 0x004ec2f0 */
/* ADDRESS: GOLDDETL 0x004da4c0 */
/* ADDRESS: GOLDDE 0x004ec2f0 */
void ahm_ClearDrawSlot(ALCHEMY_DRAW_SLOT* slot)
{
	int i;

	for (i = 0; i < 3; i++) {
		if (&ahm_DrawSlots[i] == slot) {
			ahm_DrawSlots[i].is_active = 0;
			return;
		}
	}
}

/* ADDRESS: GOLDTL 0x004ee0b0 */
/* ADDRESS: GOLD 0x004ec320 */
/* ADDRESS: GOLDDETL 0x004da4f0 */
/* ADDRESS: GOLDDE 0x004ec320 */
int ahm_CalcRecipeScore(ALCHEMY_DRAW_SLOT* draw_slot)
{
	ALCHEMY_RECIPE_PROTOTYPE* recipe_prototype;
	float essence_square_sum;
	float normalized_essence;
	float recipe_bonus_score;

	recipe_bonus_score = 0.0f;
	recipe_prototype = ahm_FindRecipePrototypeByKey(draw_slot->player_prototype.recipe_object_id);
	normalized_essence = (float) (unsigned char) draw_slot->player_prototype.essence_0 * 0.003968254f;
	essence_square_sum = normalized_essence * normalized_essence;
	normalized_essence = (float) (unsigned char) draw_slot->player_prototype.essence_1 * 0.003968254f;
	essence_square_sum = essence_square_sum + normalized_essence * normalized_essence;
	normalized_essence = (float) (unsigned char) draw_slot->player_prototype.essence_2 * 0.003968254f;
	essence_square_sum = essence_square_sum + normalized_essence * normalized_essence;
	normalized_essence = (float) (unsigned char) draw_slot->player_prototype.essence_3 * 0.003968254f;
	essence_square_sum = essence_square_sum + normalized_essence * normalized_essence;
	if (recipe_prototype != 0) {
		recipe_bonus_score =
			*(float*) &recipe_prototype->score_bonus_attr1_bits + *(float*) &recipe_prototype->score_bonus_attr0_bits;
	}
	recipe_bonus_score = recipe_bonus_score * 500.0f;
	return (int) (recipe_bonus_score + essence_square_sum * 500.0f) << 5;
}

/* ADDRESS: GOLDTL 0x004ee160 */
/* ADDRESS: GOLD 0x004ec3d0 */
/* ADDRESS: GOLDDETL 0x004da5a0 */
/* ADDRESS: GOLDDE 0x004ec3d0 */
int ahm_CalcWorkshopOutputScore(char* building)
{
	char* workshop_owner;
	char* workshop_state;
	ALCHEMY_RECIPE_PROTOTYPE* recipe_prototype;
	float essence_square_sum;
	float recipe_bonus_sum;
	float normalized_essence_value;
	int slot_index;

	essence_square_sum = 0;
	recipe_bonus_sum = 0;
	workshop_owner = ahm_GetWorkshopOwner(building);
	if (workshop_owner == 0) {
		return -1;
	}
	workshop_state = *(char**) (building + 0x65);
	normalized_essence_value = ahm_GetEssenceValue(workshop_owner, 0);
	essence_square_sum = normalized_essence_value * normalized_essence_value;
	normalized_essence_value = ahm_GetEssenceValue(workshop_owner, 1);
	essence_square_sum = normalized_essence_value * normalized_essence_value + essence_square_sum;
	normalized_essence_value = ahm_GetEssenceValue(workshop_owner, 2);
	essence_square_sum = normalized_essence_value * normalized_essence_value + essence_square_sum;
	normalized_essence_value = ahm_GetEssenceValue(workshop_owner, 3);
	essence_square_sum = normalized_essence_value * normalized_essence_value + essence_square_sum;
	for (slot_index = 0; slot_index < 6; slot_index++) {
		recipe_prototype = ahm_FindRecipePrototypeByKey(*(int*) (workshop_state + 0xc + slot_index * 8));
		if (recipe_prototype != 0) {
			recipe_bonus_sum += *(float*) &recipe_prototype->score_bonus_attr0_bits +
								*(float*) (workshop_state + 0x10 + slot_index * 8);
		}
	}
	recipe_bonus_sum *= 500.0f;
	essence_square_sum *= 500.0f;
	return (int) (recipe_bonus_sum + essence_square_sum) << 5;
}

/* ADDRESS: GOLDTL 0x004ee220 */
/* ADDRESS: GOLD 0x004ec490 */
/* ADDRESS: GOLDDETL 0x004da660 */
/* ADDRESS: GOLDDE 0x004ec490 */
int ahm_DispatchAlchemistCommand(char* building, ALCHEMY_DRAW_SLOT* order)
{
	AHM_ALLOC_ALCHEMIST_MSG m;
	ALCHEMY_RECIPE_PROTOTYPE* recipe;

	recipe = ahm_FindRecipePrototypeByKey(order->player_prototype.recipe_object_id);
	if (recipe == 0) {
		return -1;
	}
	m.building_id = *(int*) (building + 1);
	m.player_prototype = order->player_prototype;
	m.screen_y = order->screen_y;
	m.screen_x = order->screen_x;
	m.score_bonus_attr1_bits = recipe->score_bonus_attr1_bits;
	return cm_SendAllocAlchemist(&m);
}
#endif

/* Preserve the native compiler declaration order. */
/* clang-format off */
#include "../../Units/Error/error.h"
#include "../../Units/m_alloc/m_alloc.h"

#include <string.h>
#include "rebrew_types.h"
#include "rebrew_globals.h"
#include "entity.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */

/* Keep the native declaration context for MSVC. Clang uses entity.h. */
#ifndef __clang__
int gm_ResolveEntityById(void** dynamic, int zero1, int zero2, int id);
#endif

extern void gm_RemoveObjectByType(int*, int);
void init_SpawnBuildingCharacter(int, int, int, int, int);
void ch_AssignHeadIcon(unsigned short*);
/* Defined in alchemistry_logic2.c; same literal, same VA. */

/* Allocates a new alchemy entity: resolves the parent building record,
 * finds a free slot in the static entity table (0x100358a0, stride 0x21c),
 * initializes the slot from the command payload, fills the alchemy grid
 * (0x100a9820 / 0x1014d8e0) with random values, and allocates/refreshes the
 * building's alchemy data block (record->0x65). Returns the slot index or
 * 0xffff on failure.
 *
 * Matches the reference (1002 bytes).  The inline comments at each block say
 * which spelling is load-bearing. */
/* ADDRESS: GOLD 0x004ec500 */
/* ADDRESS: SERVERDE 0x1000b0d0 */
/* ADDRESS: GOLDTL 0x004ee290 */
/* ADDRESS: GOLDDETL 0x004da6d0 */
/* ADDRESS: GOLDDE 0x004ec500 */
unsigned int ahm_ExAllocAlchemist(int cmd_payload)
{
	void* dynamic;
	int building_type;
	char* slot;
	int slot_index;
	int rand_value;
	int* query_result;
	int found_record;
	short item_type;
	int building_id;
	int alch_data_ptr;
	int alch_props;
	int one;
	int minus_one;
	int i;
#if defined(REBREW_SERVER)
	unsigned short kind;
#else
	unsigned char kind;
#endif

	building_id = *(int*) (cmd_payload + 8);
	gm_ResolveEntityById(&dynamic, 0, 0, building_id);
	if (dynamic == 0) {
#if defined(REBREW_SERVER)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\alchemistry_logic.c",
			0x449,
			"ahm_ExAllocAlchemist: cant find target geb...",
			1
		);
#endif
		return 0xffff;
	}

	building_type = (unsigned char) *(char*) dynamic;
	if (*((char*) (AHM_BUILDING_PROTOTYPES + building_type + building_type * 0x24c)) != 0x1e) {
#if defined(REBREW_SERVER) && !defined(REBREW_SERVERDE)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\alchemistry_logic.c",
			0x451,
			"ahm_ExAllocAlchemist: wrong type of target geb...",
			1
		);
		goto ret_false;
#else
		return 0xffff;
#endif
	}

	for (slot_index = 0; slot_index < 0x300; slot_index++) {
		if (*(unsigned short*) (g_slot_table + slot_index * 0x21c) == 0xffff) {
			break;
		}
	}
	if (slot_index == 0x300) {
		for (slot_index = 0; slot_index < 0x300; slot_index++) {
			if (*(char*) (g_slot_table + slot_index * 0x21c + 2) == 0xf) {
				break;
			}
		}
		if (slot_index == 0x300) {
#if defined(REBREW_SERVER) && !defined(REBREW_SERVERDE)
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOn\\game\\alchemistry_logic.c",
				0x45d,
				"ahm_ExAllocAlchemist: array overflow...",
				1
			);
		ret_false:
#endif
			return 0xffff;
		}
	}

	if (*(char*) (g_slot_table + slot_index * 0x21c + 2) == 0xf) {
		gm_ActiveCharacterCount = gm_ActiveCharacterCount - 1;
	}

	memset((void*) (g_slot_table + slot_index * 0x21c), 0, 0x21c);
	/* The 0xffff and +4 stores go through the symbol.  Through `slot`, c2
	 * drops the 0xffff store as overwritten by the slot-index store below
	 * (the named gm_ActiveCharacterCount read between them cannot alias it).  The
	 * +4 store cannot be proved disjoint from it, which lifts its priority
	 * just below the `or eax,-1`: `or eax,-1; mov word ptr [esi],0xffff` at
	 * 0x1000bee6.  The +0x5c fill is a loop, not memset: the destination
	 * stays its own register, `lea edx,[edx+..]; mov edi,edx` as at
	 * 0x1000bef4 (shapes 197). */
	slot = (char*) (g_slot_table + slot_index * 0x21c);
	minus_one = -1;
	*(unsigned short*) (g_slot_table + slot_index * 0x21c) = 0xffff;
	*(int*) (g_slot_table + slot_index * 0x21c + 4) = minus_one;
	for (i = 0; i < 8; i++) {
		((int*) (g_slot_table + slot_index * 0x21c + 0x5c))[i] = minus_one;
	}

	/* Both counters are read into a local ahead of their stores and written
	 * back after, which emits the reference's ecx traffic instead of a
	 * load-inc-store pair.  The slot-index store goes through `slot`: there
	 * it has no may-alias edges to the later slot stores, so its priority
	 * drops below the `mov dl,1`, as at 0x1000bf09.  Through the symbol it
	 * outranks the `1` and issues first. */
	{
#if defined(REBREW_SERVER)
		int live = gm_ActiveCharacterCount + 1;
#else
		int live;
#endif
		int seq;
		one = 1;
#if defined(REBREW_SERVER)
		*(unsigned short*) slot = (unsigned short) slot_index;
		gm_ActiveCharacterCount = live;
		*(int*) (slot + 0x170) = (int) dynamic;
		*(int*) (slot + 0x16c) = (int) dynamic;
		seq = gm_NextObjectId;
		*(char*) (slot + 2) = 0;
		*(int*) (slot + 4) = seq;
		gm_NextObjectId = seq + 1;
#else
		*(int*) (slot + 0x170) = (int) dynamic;
		*(int*) (slot + 0x16c) = (int) dynamic;
		gm_ActiveCharacterCount++;
		*(unsigned short*) slot = (unsigned short) slot_index;
		*(int*) (slot + 4) = gm_NextObjectId;
		*(char*) (slot + 2) = 0;
#endif
	}

	*(int*) (slot + 0x1f0) = 0;
	*(int*) (slot + 0x210) = -1;
	*(char*) (slot + 0x215) = 0;
	*(char*) (slot + 0x216) = 0;
	*(char*) (slot + 0x217) = 0;
	*(char*) (slot + ENTITY_METHOD_ELIGIBILITY_OFFSET) = (char) one;
#if !defined(REBREW_SERVER)
	gm_NextObjectId++;
#endif
	*(int*) (slot + 0x1e4) = 0x3f800000;
	/* The +8 store goes before the cmd_payload read: that read may alias the
	 * slot stores, so it stays after them (`movzx cx` at 0x1000bf6e).  The
	 * store of 0 between `kind` and its use is dead and c2 deletes it, but it
	 * is a may-alias store, so `kind` is not forwarded into the use and stays
	 * a colouring candidate.  It is coloured before the constant 1 and takes
	 * ecx, which leaves the 1 `dl` (allocator Finding 72), and the pointer
	 * load then issues right after the object-id writeback, as at 0x1000bf38.
	 * Forwarded, the pointer load is a scratch pick: the 1 takes `cl` and
	 * every later scratch register rotates by one. */
	*(char*) (slot + 8) = 0x64;
	kind = *(unsigned char*) (cmd_payload + 0x10);
	*(unsigned short*) (slot + 0xa) = 0;
	*(unsigned short*) (slot + 0xa) = kind;
	*(char*) (slot + 0x164) = 0x52;
	*(char*) (slot + 0x166) = 0;
	*(char*) (slot + 0x165) = 0;
	*(char*) (slot + 0x1f4) = 0;
	*(int*) (slot + 0x190) = 4;
	*(int*) (slot + 0x194) = 0;
	*(char*) (slot + 0xd) = (char) one;
	*(int*) (slot + 0x18c) = -1;
	*(int*) (slot + 0x20c) = -1;
	*(unsigned short*) (slot + 0x50) = 0x7fff;

	/* A `for` gives the reference's bottom-tested loop at 0x1000bfb5. */
	for (i = 0; i < 5; i++) {
		*(char*) (slot + 0x80 + i) = (char) (gm_RandomMod(0x40) + 0x54);
	}
	*(char*) (slot + 9) = 0;

	/* The two name strings are only in the client references: the server body
	 * jumps straight from the +9 store to the +0x1c store, and its reference
	 * is 80 bytes shorter.  Neither 4-byte pointer table has a data row yet;
	 * 0x14b5908 holds the names, 0x14b596c the descriptions, both indexed by
	 * the command's building ids. */
#if !defined(REBREW_SERVER)
	{
		char* src;
		char* dst;
		char c;

#if defined(REBREW_GOLDDETL)
		src = *(char**) (((int) txt_TextEntries + 0x105e8) + *(int*) (cmd_payload + 0x18) * 4);
#else
		src = *(char**) (((int) txt_TextEntries + 0x105e8) + *(int*) (cmd_payload + 0x18) * 4);
#endif
		dst = slot + 0x30;
		do {
			c = *src++;
			*dst++ = c;
		} while (c != 0);
#if defined(REBREW_GOLDDETL)
		src = *(char**) (((int) txt_TextEntries + 0x1064c) + *(int*) (cmd_payload + 0x1c) * 4);
#else
		src = *(char**) (((int) txt_TextEntries + 0x1064c) + *(int*) (cmd_payload + 0x1c) * 4);
#endif
		dst = slot + 0x40;
		do {
			c = *src++;
			*dst++ = c;
		} while (c != 0);
	}
#endif

	*(int*) (slot + 0x1c) = 0x447a0000;
	{
		/* The multiply is in the initializer and the slot+0x20 store follows
		 * it, matching the reference's `fmul [0x100256c8]` at 0x1000bfdf
		 * ahead of `mov [esi+0x20],0x41400000` at 0x1000bfe5.  Leaving the
		 * multiply in the store expression below lets msvc6 schedule the
		 * constant store first. */
		float fv = gm_RandomQuadratic() * 7.0f;
		*(int*) (slot + 0x20) = 0x41400000;
		*(float*) (slot + 0x14) = (fv + 30.0f) - 2.0f;
	}

	{
		float f_tmp = *(float*) (slot + 0x1c);
		rand_value = (int) (0.2f * f_tmp);
	}
	rand_value = (unsigned short) gm_RandomMod(rand_value);

	/* Compound updates of one float local: `v +=` then `v -=` emit the
	 * reference's popping `faddp`/`fsubp` after a separate `fild`.  A
	 * single expression uses `fiadd`, or a non-popping `fadd` plus a trailing
	 * `fstp st(0)` when the conversion is a named local.  Reading slot+0x1c
	 * through the `fp` local loads the field first (`fld [esi+0x1c]; fmul
	 * [const]`); spelled inline, msvc6 loads the constant first.  The
	 * slot+0x18 copy sits between the two updates, where the reference
	 * stores it (0x1000c02b); there a float product in `v -=` gives
	 * `fsubr st,st(1)` plus a trailing `fstp st(0)`, and the `(double)`
	 * factor gives the reference's `fsubp`. */
	{
		float v = (float) rand_value;
		float* fp = (float*) (slot + 0x1c);
		v += *fp * 0.33f;
		*(float*) (slot + 0x18) = *(float*) (slot + 0x1c);
		v -= (double) (*fp * 0.1f);
		*(float*) (slot + 0x10) = v;
	}

	/* A counted loop over the 0x300 matrix rows, as the reference has it:
	 * msvc6 strength-reduces `rand_value * 0x300` into edi and keeps
	 * rand_value in its stack slot, giving the reference's lea chains and
	 * registers.  A hand-written 0x300-stride pointer counter swapped the edi
	 * and ebp roles. */
	for (rand_value = 0; rand_value < 0x300; rand_value++) {
		*(char*) (g_relationship_matrix_primary + rand_value * 0x300 + *(unsigned short*) slot) =
			(char) (gm_RandomMod(0x40) - 0x20);
		*(char*) (g_relationship_matrix_secondary + rand_value * 0x300 + *(unsigned short*) slot) = 0;
		*(char*) (g_relationship_matrix_primary + *(unsigned short*) slot * 0x300 + rand_value) =
			(char) (gm_RandomMod(0x40) - 0x20);
		*(char*) (g_relationship_matrix_secondary + *(unsigned short*) slot * 0x300 + rand_value) = 0;
	}

#if !defined(REBREW_SERVER)
	/* The client re-registers the slot with the building it belongs to and then
	 * releases the query record; the server reference has neither the query nor
	 * the two calls, and its body is 80 bytes shorter. */
	query_result = (int*) gm_QueryEntities(*(int*) ((char*) dynamic + 0x5d), 1, 0, 0x24b);
	init_SpawnBuildingCharacter(
		*(int*) (slot + 4),
		*(int*) ((char*) dynamic + 1),
		query_result != 0 ? *(int*) ((char*) query_result + 2) : -1,
		0,
		0
	);
	ch_AssignHeadIcon((unsigned short*) slot);
#endif

	if (*(int*) ((char*) dynamic + 0x65) == 0) {
		*(int*) ((char*) dynamic + 0x65) = (int) m_alloc(0x3c, "ahm_AllocAhmInfo");
	}

	alch_data_ptr = *(int*) ((char*) dynamic + 0x65);
	memset((void*) alch_data_ptr, 0, 0x3c);

	/* The slot-id store goes ahead of the alch_props byte read, matching the
	 * reference's `mov [ecx],edx` at 0x1000c0eb before `mov al,[edi+0xf]`.
	 * Reversing the two puts the whole alch-data block one slot out of phase.
	 * The reload of dynamic+0x65 between the store and the float is what the
	 * reference does; dropping it costs 233 bytes. */
	alch_data_ptr = *(int*) ((char*) dynamic + 0x65);
	*(int*) alch_data_ptr = *(int*) (slot + 4);
	alch_props = (unsigned char) *(char*) (cmd_payload + 0xf);
	alch_data_ptr = *(int*) ((char*) dynamic + 0x65);
	*(float*) (alch_data_ptr + 4) = ((float) alch_props * 0.003968254197388887f + 1.0f) * 0.5f;

	alch_data_ptr = *(int*) ((char*) dynamic + 0x65);
	*(char*) (alch_data_ptr + 8) = *(char*) (cmd_payload + 0xc);
	alch_data_ptr = *(int*) ((char*) dynamic + 0x65);
	*(char*) (alch_data_ptr + 9) = *(char*) (cmd_payload + 0xd);
	alch_data_ptr = *(int*) ((char*) dynamic + 0x65);
	*(char*) (alch_data_ptr + 0xa) = *(char*) (cmd_payload + 0xe);
	alch_data_ptr = *(int*) ((char*) dynamic + 0x65);
	*(char*) (alch_data_ptr + 0xb) = *(char*) (cmd_payload + 0xf);
	alch_data_ptr = *(int*) ((char*) dynamic + 0x65);
	*(int*) (alch_data_ptr + 0xc) = *(int*) (cmd_payload + 0x14);

	query_result = (int*) gm_QueryEntities(*(int*) ((char*) dynamic + 0x5d), 2, 6, 0, 0xff);
	found_record = (int) query_result;

	if (found_record != 0) {
		while (*(int*) (found_record + 0x14) != 0) {
			item_type = *(short*) *(int*) (found_record + 0x14);
			gm_RemoveObjectByType((int*) (found_record + 0x14), (int) (unsigned short) item_type);
		}
	}

	alch_data_ptr = *(int*) ((char*) dynamic + 0x65);
	*(int*) (alch_data_ptr + 0x10) = *(int*) (cmd_payload + 0x20);

	if (found_record != 0) {
		gm_AddObjekt(*(int*) (found_record + 2), *(int*) (cmd_payload + 0x14), 2);
	}

	gm_ObjectsAvailble((int) (unsigned char) gm_ActiveTownIndex);
	*(int*) (slot + 0x1cc) = *(int*) (slot + 0x1cc) | 4;

	return *(unsigned short*) slot;
}

#if !defined(REBREW_SERVER)
/* The clamp is the min/max macro expansion: its compare order lays out the
 * 0.0f and 1.0f arms as in the reference. */
/* ADDRESS: GOLDTL 0x004ee6d0 */
/* ADDRESS: GOLD 0x004ec940 */
/* ADDRESS: GOLDDETL 0x004dab10 */
/* ADDRESS: GOLDDE 0x004ec940 */
int ahm_RequestApplyColorComponent(ENTITY_SLOT* obj, int arg, float factor)
{
	AHM_COMMAND_MSG m;

	if (ahm_CheckFlag(obj) == 0) {
		return -1;
	}
	memset(&m, 0, sizeof(m));
	m.tag = ahm_APPLY_COLOR_COMPONENT;
	m.entity_id = obj->entity_id.s32;
	m.arg = arg;
	m.value.f32 = MINV(MAXV(factor, 0.0f), 1.0f);
	return cm_RequestAhmCommand(&m);
}
#endif

/* ADDRESS: GOLDDETL 0x004dabd0 */
/* ADDRESS: SERVERDE 0x1000b4a0 */
/* ADDRESS: GOLDDE 0x004eca00 */
int ahm_ApplyColorComponent(char* color_cmd, char* target)
{
	float val;
	switch (*(int*) (color_cmd + 8)) {
	case 0:
		val = *(float*) (color_cmd + 0x10);
		*(unsigned char*) (target + 8) = (unsigned char) (int) (val * gm_CharacterStatScale);
		return 1;
	case 1:
		val = *(float*) (color_cmd + 0x10);
		*(unsigned char*) (target + 9) = (unsigned char) (int) (val * gm_CharacterStatScale);
		return 1;
	case 2:
		val = *(float*) (color_cmd + 0x10);
		*(unsigned char*) (target + 0xa) = (unsigned char) (int) (val * gm_CharacterStatScale);
		return 1;
	case 3:
		val = *(float*) (color_cmd + 0x10);
		*(unsigned char*) (target + 0xb) = (unsigned char) (int) (val * gm_CharacterStatScale);
		return 1;
	default:
		return 0;
	}
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004ee830 */
/* ADDRESS: GOLD 0x004ecaa0 */
/* ADDRESS: GOLDDETL 0x004dac70 */
/* ADDRESS: GOLDDE 0x004ecaa0 */
int ahm_UnlockSlotRecipe(char* p, int id)
{
	AHM_COMMAND_MSG m;
	ALCHEMY_RECIPE_PROTOTYPE* recipe;

	if (!ahm_CheckFlag(p)) {
		return -1;
	}
	if (!ahm_HasRecipeSlotCapacity(p)) {
		return -1;
	}
	recipe = ahm_FindRecipePrototypeByKey(id);
	if (recipe == 0) {
		return -1;
	}
	memset(&m, 0, sizeof(m));
	m.tag = ahm_ALLOCATE_ENTITY_SLOT;
	m.entity_id = ((ENTITY_SLOT*) p)->entity_id.s32;
	m.arg = recipe->recipe_object_id;
	m.value.s32 = recipe->score_bonus_attr1_bits;
	return cm_RequestAhmCommand(&m);
}
#endif

/* Allocates an entity slot in the alchemy system. Finds a
 * free slot in the entity table and initializes it with the
 * given parameters. */

#if defined(REBREW_SERVER) /* the clients link their own twin of this function */
/* ADDRESS: SERVERDE 0x1000b540 */
int ahm_AllocateEntitySlot(int obj, int tgt, int src)
{
	int i;
	unsigned short* query;

	for (i = 0; i < 6; i++) {
		if (*(int*) (tgt + 0xc + i * 8) == 0) {
			query = gm_QueryEntities(*(int*) (src + 0x5d), 2, 6, 0, 0xff);
			*(int*) (obj + 0x14) = gm_NextObjectId;
			*(int*) (tgt + 0xc + i * 8) = *(int*) (obj + 8);
			*(int*) (tgt + 0x10 + i * 8) = *(int*) (obj + 0x10);
			if (query != 0) {
				gm_AddObjekt(*(int*) ((char*) query + 2), *(int*) (obj + 8), 2);
			}
			gm_ObjectsAvailble(gm_ActiveTownIndex);
			return 1;
		}
	}
	return 0;
}
#endif
#if !defined(REBREW_SERVER)

/* ADDRESS: GOLDTL 0x004ee8c0 */
/* ADDRESS: GOLD 0x004ecb30 */
/* ADDRESS: GOLDDETL 0x004dad00 */
/* ADDRESS: GOLDDE 0x004ecb30 */
int ahm_AllocateEntitySlot(char* obj, char* tgt, char* src)
{
	int i;
	char* query;

	for (i = 0; i < 6; i++) {
		if (*(int*) (tgt + 0xc + i * 8) == 0) {
			query = (char*) gm_QueryEntities(*(int*) (src + 0x5d), 2, 6, 0, 0xff);
			if (nt_ClientSocket != -1) {
				gm_NextEntityId = *(int*) (obj + 0x14);
			}
			*(int*) (tgt + 0xc + i * 8) = *(int*) (obj + 8);
			*(int*) (tgt + 0x10 + i * 8) = *(int*) (obj + 0x10);
			if (query != 0) {
				gm_AddObjekt(*(int*) (query + 2), *(int*) (obj + 8), 2);
			}
			gm_ObjectsAvailble(gm_ActiveTownIndex);
			return 1;
		}
	}
	return 0;
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004ee950 */
int ahm_RequestSlotClearMatch(char* entity, int recipeId)
{
	AHM_COMMAND_MSG m;

	if (!ahm_CheckFlag(entity)) {
		return -1;
	}
	if (!ahm_FindRecipeSlot(entity, recipeId)) {
		return -1;
	}
	memset(&m, 0, sizeof(m));
	m.tag = ahm_SLOT_CLEAR_MATCH;
	m.entity_id = *(int*) (entity + 4);
	m.arg = recipeId;
	return cm_RequestAhmCommand(&m);
}
#endif
#endif

/* ADDRESS: GOLDDETL 0x004dad90 */
/* ADDRESS: SERVERDE 0x1000b5d0 */
/* ADDRESS: GOLDDE 0x004ecbc0 */
int ahm_SlotClearMatch(char* data, char* target, char* src)
{
	int i;
	char* slot_ptr;
	int key;
	int ent;
	key = *(int*) (data + 8);
	i = 0;
	slot_ptr = target + 0xc;
	while (i < 6) {
		if (*(int*) slot_ptr == key) {
			goto found;
		}
		i++;
		slot_ptr += 8;
	}
	return 0;
found:
	ent = (int) gm_QueryEntities(*(int*) (src + 0x5d), 2, 6, 0, 0xff);
	if (ent) {
		gm_RemoveObjectByType((int*) (ent + 0x14), *(unsigned int*) (data + 8));
	}
	*(int*) (target + i * 8 + 0xc) = 0;
	*(int*) (target + i * 8 + 0x10) = 0;
	return 1;
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004eea30 */
/* ADDRESS: GOLD 0x004ecc30 */
/* ADDRESS: GOLDDETL 0x004dae00 */
/* ADDRESS: GOLDDE 0x004ecc30 */
int ahm_RequestSetMatchingSlotValue(ENTITY_SLOT* obj, int id, float fraction)
{
	AHM_COMMAND_MSG m;
	int positive;

	if (ahm_CheckFlag(obj) == 0) {
		return -1;
	}
	if (ahm_FindRecipeSlot((char*) obj, id) == 0) {
		return -1;
	}
	memset(&m, 0, sizeof(m));
	m.tag = ahm_SET_MATCHING_SLOT_VALUE;
	m.entity_id = obj->entity_id.s32;
	m.arg = id;
	if ((positive = fraction > 0.0f) && fraction < 1.0f) {
		m.value.f32 = fraction;
	}
	else if (!positive) {
		m.value.f32 = 0.0f;
	}
	else {
		m.value.f32 = 1.0f;
	}
	return cm_RequestAhmCommand(&m);
}

/* ADDRESS: GOLDTL 0x004eeb10 */
/* ADDRESS: GOLD 0x004ecd10 */
/* ADDRESS: GOLDDETL 0x004daee0 */
/* ADDRESS: GOLDDE 0x004ecd10 */
int ahm_SetMatchingSlotValue(int* incoming_value, char* matching_slots)
{
	int slot_index;

	for (slot_index = 0; slot_index < 6; slot_index++) {
		if (*(int*) (matching_slots + 0xc + slot_index * 8) == incoming_value[2]) {
			*(int*) (matching_slots + 0x10 + slot_index * 8) = incoming_value[4];
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004eeb50 */
/* ADDRESS: GOLD 0x004ecd50 */
/* ADDRESS: GOLDDETL 0x004daf20 */
/* ADDRESS: GOLDDE 0x004ecd50 */
int ahm_SendSetFloatValue(ENTITY_SLOT* object, int value)
{
	AHM_COMMAND_MSG m;

	if (ahm_CheckFlag(object) == 0) {
		return -1;
	}
	memset(&m, 0, sizeof(m));
	m.tag = ahm_ACCUMULATE_CLAMPED_VALUE;
	m.entity_id = object->entity_id.s32;
	m.value.s32 = value;
	return cm_RequestAhmCommand(&m);
}

/* ADDRESS: GOLDTL 0x004eebb0 */
/* ADDRESS: GOLD 0x004ecdb0 */
/* ADDRESS: GOLDDETL 0x004daf80 */
/* ADDRESS: GOLDDE 0x004ecdb0 */
int ahm_AccumulateClampedValue(void* a, void* b)
{
	float clamped_sum;

	clamped_sum = *(float*) ((char*) a + 0x10) + *(float*) ((char*) b + 4);
	clamped_sum = (clamped_sum > 0.0f ? clamped_sum : 0.0f) < 1.0f ? (clamped_sum > 0.0f ? clamped_sum : 0.0f) : 1.0f;
	*(float*) ((char*) b + 4) = clamped_sum;
	return 1;
}

/* ADDRESS: GOLDTL 0x004eec10 */
/* ADDRESS: GOLD 0x004ece10 */
/* ADDRESS: GOLDDETL 0x004dafe0 */
/* ADDRESS: GOLDDE 0x004ece10 */
int ahm_SendFireCommand(char* obj)
{
	AHM_COMMAND_MSG m;

	if (ahm_CheckFlag(obj) == 0) {
		return -1;
	}
	memset(&m, 0, sizeof(m));
	m.tag = ahm_FIRE;
	m.entity_id = *(int*) (obj + 4);
	return cm_RequestAhmCommand(&m);
}

/* ADDRESS: GOLDTL 0x004eec60 */
/* ADDRESS: GOLD 0x004ece60 */
/* ADDRESS: GOLDDETL 0x004db030 */
/* ADDRESS: GOLDDE 0x004ece60 */
int ahm_HandleFireCommand(int cmd, int* ids, char* parent)
{
	ENTITY_SLOT* entity;
	unsigned short* query;
	unsigned int* slot;
	int count;

	entity = (ENTITY_SLOT*) gm_LookupEntityRecordById(*ids);
	if (entity != 0) {
		query = gm_QueryEntities(((BUILDING_RECORD*) parent)->object_list_head.s32, 2, 6, 0, 0xff);
		entity->current_building.s32 = 0;
		entity->home_building.s32 = 0;
		slot = (unsigned int*) (ids + 3);
		count = 6;
		do {
			if (*slot != 0) {
				if (query != 0) {
					gm_RemoveObjectByType((int*) ((char*) query + 0x14), *slot);
				}
				slot[0] = 0;
				slot[1] = 0;
			}
			slot += 2;
			count--;
		} while (count != 0);
		memset(ids, 0, 0xf * 4);
		gm_KillSpieler(entity->entity_index.u16, 1);
		return 1;
	}
	return 0;
}
#endif

/* cm_ExSimSpecialAction calls the next three.  Its client copy is unused, so the
 * client links drop them; the clients run the three bodies above. */

/* Searches for a value and sets it in the target. Used for
 * alchemy recipe ingredient matching and assignment. */

/* ADDRESS: SERVERDE 0x1000b640 */
int ahm_SearchAndSet(SRC* src, TGT* tgt)
{
	int i;
	for (i = 0; i < 6; i++) {
		if (tgt->entries[i].key == src->key) {
			tgt->entries[i].val = src->val;
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: SERVERDE 0x1000b680 */
int ahm_ClampFloatValue(float* arg1, float* arg2)
{
	float sum;
	float clamp;

	sum = arg1[4] + arg2[1];
#if defined(REBREW_SERVERDE)
	if (sum > g_const_0_0 && !(sum < 1.0f)) {
		goto clamp_one;
	}
	if (!(sum > g_const_0_0)) {
		clamp = g_const_0_0;
		/* MSVC folds the two stores after scheduling the return value. */
		if ((unsigned int) arg2 & 3) {
			*(float*) ((char*) arg2 + sizeof(float)) = clamp;
		}
		else {
			arg2[1] = clamp;
		}
		return 1;
	}
	clamp = sum;
	if (0) {
	clamp_one:
		clamp = 1.0f;
	}
	arg2[1] = clamp;
	return 1;
#endif
	if (sum > g_const_0_0 && sum < 1.0f) {
		arg2[1] = sum;
		return 1;
	}
	if (sum <= g_const_0_0) {
		clamp = g_const_0_0;
	}
	else {
		clamp = 1.0f;
	}
	arg2[1] = clamp;
	return 1;
}

/* Fires (activates) an alchemy entity and cleans up the
 * processing state. Finalizes the recipe output and resets
 * the alchemist for the next batch. */

/* ADDRESS: SERVERDE 0x1000b6e0 */
int ahm_FireEntityAndCleanup(int cmd, int* entity_id_ptr, int parent_record)
{
	unsigned short* entity;
	void* query_result;
	unsigned int* slot_iter;
	int count;

	(void) cmd;
	entity = (unsigned short*) gm_LookupEntityRecordById(*entity_id_ptr);
	if (entity != (unsigned short*) 0) {
		query_result = gm_QueryEntities(*(int*) (parent_record + 0x5d), 2, 6, 0, 0xff);
		*(int*) (entity + 0xb8) = 0;
		*(int*) (entity + 0xb6) = 0;
		slot_iter = (unsigned int*) (entity_id_ptr + 3);
		count = 6;
		do {
			if (*slot_iter != 0) {
				if (query_result != (void*) 0) {
					gm_RemoveObjectByType((int*) ((int) query_result + 0x14), *slot_iter);
				}
				*slot_iter = 0;
				slot_iter[1] = 0;
			}
			slot_iter = slot_iter + 2;
			count = count - 1;
		} while (count != 0);
		for (count = 0xf; count != 0; count--) {
			*entity_id_ptr = 0;
			entity_id_ptr = entity_id_ptr + 1;
		}
		gm_KillSpieler(*entity, 1);
		return 1;
	}
	return 0;
}

#include "../loadsave/loadsave.h"

/* Keep diagnostic line values fixed when formatting this reconstruction. */

/* Allocates and initializes the alchemy info structure for
 * a building. Sets up recipe slots and ingredient storage. */

#if defined(REBREW_SERVER) /* the client body has no log calls */
/* Client-only (TL 0x4eed10, discarded): writes the alchemist record of a building that ahm_AllocAhmInfo
 * sets up, or an empty record with id -1. */
int ahm_fio_SaveAhmInfo(void* file, char* obj)
{

	char buf[0x3c];
	char* data;
	int i;

	data = *(char**) (obj + 0x65);
	memset(buf, 0, 0x3c);
	*(int*) buf = -1;
	if (data == 0) {
		data = buf;
	}
	if (vfs_fwrite(data, 4, 1, file) <= 0) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\alchemistry_logic.c",
			833,
			"ahm_fio_SaveAhmInfo(): Can't save field 0x00",
			1
		);
		return 0;
	}
	if (vfs_fwrite(data + 4, 4, 1, file) <= 0) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\alchemistry_logic.c",
			838,
			"ahm_fio_SaveAhmInfo(): Can't save field 0x04",
			1
		);
		return 0;
	}
	if (vfs_fwrite(data + 8, 1, 1, file) <= 0) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\alchemistry_logic.c",
			843,
			"ahm_fio_SaveAhmInfo(): Can't save field 0x08",
			1
		);
		return 0;
	}
	if (vfs_fwrite(data + 9, 1, 1, file) <= 0) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\alchemistry_logic.c",
			848,
			"ahm_fio_SaveAhmInfo(): Can't save field 0x09",
			1
		);
		return 0;
	}
	if (vfs_fwrite(data + 0xa, 1, 1, file) <= 0) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\alchemistry_logic.c",
			853,
			"ahm_fio_SaveAhmInfo(): Can't save field 0x0a",
			1
		);
		return 0;
	}
	if (vfs_fwrite(data + 0xb, 1, 1, file) <= 0) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\alchemistry_logic.c",
			858,
			"ahm_fio_SaveAhmInfo(): Can't save field 0x0b",
			1
		);
		return 0;
	}
	for (i = 0; i < 6; i++) {
		if (vfs_fwrite(data + 0xc + i * 8, 4, 1, file) <= 0) {
			/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOn\\game\\alchemistry_logic.c",
				864,
				"ahm_fio_SaveAhmInfo(): Can't save slot id",
				1
			);
			return 0;
		}
		if (vfs_fwrite(data + 0x10 + i * 8, 4, 1, file) <= 0) {
			/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOn\\game\\alchemistry_logic.c",
				869,
				"ahm_fio_SaveAhmInfo(): Can't save slot value",
				1
			);
			return 0;
		}
	}
	return 1;
}
#else
/* ADDRESS: GOLDTL 0x004eed10 */
/* ADDRESS: GOLD 0x004ecf10 */
/* ADDRESS: GOLDDETL 0x004db0e0 */
/* ADDRESS: GOLDDE 0x004ecf10 */
int ahm_fio_SaveAhmInfo(void* file, BUILDING_RECORD* obj)
{
	char buf[0x3c];
	char* data;
	int i;

	data = obj->f_65.p;
	memset(buf, 0, 0x3c);
	*(int*) buf = -1;
	if (data == 0) {
		data = buf;
	}
	if (vfs_fwrite(data, 4, 1, file) <= 0) {
		return 0;
	}
	if (vfs_fwrite(data + 4, 4, 1, file) <= 0) {
		return 0;
	}
	if (vfs_fwrite(data + 8, 1, 1, file) <= 0) {
		return 0;
	}
	if (vfs_fwrite(data + 9, 1, 1, file) <= 0) {
		return 0;
	}
	if (vfs_fwrite(data + 0xa, 1, 1, file) <= 0) {
		return 0;
	}
	if (vfs_fwrite(data + 0xb, 1, 1, file) <= 0) {
		return 0;
	}
	for (i = 0; i < 6; i++) {
		if (vfs_fwrite(data + 0xc + i * 8, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(data + 0x10 + i * 8, 4, 1, file) <= 0) {
			return 0;
		}
	}
	return 1;
}
#endif

/* ADDRESS: GOLDDETL 0x004db210 */
/* ADDRESS: SERVERDE 0x1000b790 */
/* ADDRESS: GOLDDE 0x004ed040 */
int ahm_AllocAhmInfo(void* stream, int arg2)
{
	char buf[0x3c];
	int i;

	if (!ls_ReadVfsDataChecked(buf, 4, 1, stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(buf + 4, 4, 1, stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(buf + 8, 1, 1, stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(buf + 9, 1, 1, stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(buf + 0xa, 1, 1, stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(buf + 0xb, 1, 1, stream)) {
		return 0;
	}
	for (i = 0; i < 6; i++) {
		if (!ls_ReadVfsDataChecked(buf + 0xc + i * 8, 4, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(buf + 0x10 + i * 8, 4, 1, stream)) {
			return 0;
		}
	}
	if (*(int*) (arg2 + 0x65) == 0) {
		*(int*) (arg2 + 0x65) = (int) m_alloc(0x3c, "ahm_AllocAhmInfo");
	}
	memcpy((void*) *(int*) (arg2 + 0x65), buf, 0x3c);
	return 1;
}

/* ADDRESS: SERVERDE 0x1000b8c0 */
char* ahm_InitRandomEntity(void)
{
	unsigned int idx;
	int counter;
	unsigned int off;
	float* table_cursor;
	double scaled;
	int n;

	idx = gm_RandomMod(0x20) & 0xffff;
	counter = 0x20;
	while (counter != 0) {
		if (*(unsigned char*) ((unsigned int) ahm_AvatarTable + AVATAR_BASE + 0xf2 + idx * 244) == 0) {
			goto found;
		}
		counter--;
		idx = (idx + 1) & 0x1f;
	}
	return 0;
found:
	off = idx * 244;
	table_cursor = (float*) ((unsigned int) ahm_AvatarTable + AVATAR_BASE + 0x30 + off);
	n = 0xe;
	do {
		scaled = table_cursor[-1] * gm_InitialAttributeScale;
		*table_cursor = (float) scaled;
		table_cursor += 3;
	} while (--n);
	*(unsigned char*) ((unsigned int) ahm_AvatarTable + AVATAR_BASE + 0xf2 + off) = 1;
	return (char*) ((unsigned int) ahm_AvatarTable + AVATAR_BASE + off);
}

/* Each avatar has 14 scaled attributes at 12-byte intervals. */
/* Client-only avatar-table helpers (discarded; see above).  The 32 0xf4-byte
 * avatar records (FourCC key, name, state at +0xf2) start four bytes into
 * ahm_AvatarTable. */

int ahm_CountUnusedAvatars(void)
{
	int n;
	unsigned int i;

	n = 0;
	for (i = 0; i < 32; i++) {
		if (ahm_AvatarTable[4 + i * 0xf4 + 0xf2] == 0) {
			n++;
		}
	}
	return n;
}

unsigned char* ahm_FindAvatar(int key)
{
	int i;

	for (i = 0; i < 32; i++) {
		if (*(int*) (ahm_AvatarTable + 4 + i * 0xf4) == key) {
			return ahm_AvatarTable + 4 + i * 0xf4;
		}
	}
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal(
		"D:\\Develop\\DieGildeAddOn\\game\\alchemistry_logic.c",
		970,
		"ahm_FindAvatar(): avatar not found",
		1
	);
	return 0;
}

/* Client-only (TL 0x4ef040, discarded): writes the avatar count and each avatar's key and state, the
 * records ahm_fio_LoadAvatars reads back. */
int ahm_fio_SaveAvatars(void* file)
{

	unsigned int count;
	unsigned int i;

	count = 32;
	if (file == 0) {
		return 0;
	}
	if (!vfs_fwrite(&count, 4, 1, file)) {
		return 0;
	}
	for (i = 0; i < count; i++) {
		if (!vfs_fwrite(ahm_AvatarTable + 4 + i * 0xf4, 4, 1, file)) {
			return 0;
		}
		if (!vfs_fwrite(ahm_AvatarTable + 4 + i * 0xf4 + 0xf2, 1, 1, file)) {
			return 0;
		}
	}
	return 1;
}

int ahm_fio_LoadAvatars(void* file)
{
	int sprintf(char* buffer, const char* format, ...);
	unsigned char state;
	char fourcc[5];
	unsigned int count;
	int key;
	char buf[0x100];
	unsigned int i;
	unsigned int k;

	if (file == 0) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&count, 4, 1, file)) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\alchemistry_logic.c",
			1016,
			"ahm_fio_LoadAvatars(): Can't load count",
			1
		);
		return 0;
	}
	if (count != 32) {
		sprintf(buf, "Inconsisten Avatar count: <Expected: %i> <Found: %i>", 32, count);
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\alchemistry_logic.c", 1022, buf, 1);
	}
	for (k = 0; k < 32; k++) {
		ahm_AvatarTable[4 + k * 0xf4 + 0xf2] = 0xff;
	}
	for (i = 0; i < count; i++) {
		if (!ls_ReadVfsDataChecked(&key, 4, 1, file)) {
			/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOn\\game\\alchemistry_logic.c",
				1030,
				"ahm_fio_LoadAvatars(): Can't load key",
				1
			);
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&state, 1, 1, file)) {
			/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOn\\game\\alchemistry_logic.c",
				1035,
				"ahm_fio_LoadAvatars(): Can't load state",
				1
			);
			return 0;
		}
		for (k = 0; k < 32; k++) {
			if (*(int*) (ahm_AvatarTable + 4 + k * 0xf4) == key) {
				ahm_AvatarTable[4 + k * 0xf4 + 0xf2] = state;
				break;
			}
		}
		if (k == 32) {
			fourcc[0] = (char) ((unsigned int) key >> 24);
			fourcc[1] = (char) ((unsigned int) key >> 16);
			fourcc[2] = (char) ((unsigned int) key >> 8);
			fourcc[3] = (char) key;
			fourcc[4] = 0;
			sprintf(buf, "Avatar >%s< not found in savegame, initializing to >unused<", fourcc);
			/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
			LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\alchemistry_logic.c", 1052, buf, 1);
		}
	}
	for (k = 0; k < 32; k++) {
		if (ahm_AvatarTable[4 + k * 0xf4 + 0xf2] == 0xff) {
			sprintf(
				buf,
				"Avatar >%s< not found in savegame, initializing to >unused<",
				(char*) (ahm_AvatarTable + 4 + k * 0xf4 + 4)
			);
			/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
			LogMessageInternal("D:\\Develop\\DieGildeAddOn\\game\\alchemistry_logic.c", 1060, buf, 1);
			ahm_AvatarTable[4 + k * 0xf4 + 0xf2] = 0;
		}
	}
	return 1;
}

/* The clients define this in gm_GetUnitWeaponSpec.c. */
#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x1000b930 */
int* gm_LookupWeaponSpec(int entity_id)
{
	int i;
	int* table_cursor;

	for (i = 0, table_cursor = (int*) ahm_CombatActionRecords;
		 (int) table_cursor < (int) (ahm_CombatActionRecords + 0x5c * 10);
		 table_cursor += 0x17, i++) {
		if (*table_cursor == entity_id) {
			return (int*) (ahm_CombatActionRecords + i * 0x5c);
		}
	}
	return (int*) 0;
}
#endif

/* Client-only alchemist trait and worker-pick helpers (discarded; see above). */

float ahm_CalcTraitBonus(int level, int percent, int count)
{
	float step;
	float sum;
	int k;

	if (level >= 4) {
		level = 4;
	}
	else if (level <= 0) {
		level = 0;
	}
	k = level + 1;
	if (percent >= 100) {
		percent = 100;
	}
	else if (percent <= 0) {
		percent = 0;
	}
	if (count >= 3) {
		count = 3;
	}
	else if (count <= 1) {
		count = 1;
	}
	step = k * (percent * 0.25f + 25.0f) * 0.002f + 0.1f;
	sum = g_const_0_0;
	while (count-- > 0) {
		sum += step;
		step *= 0.5f;
	}
	return sum;
}

void ahm_CalcTraitLimits(int level, int* out)
{
	float base;
	int i;

	if (level >= 4) {
		level = 4;
	}
	else if (level <= 0) {
		level = 0;
	}
	out[0] = level;
	out[1] = level + 2;
	base = level * 0.25f + 1.0f;
	for (i = 1; i <= 3; i++) {
		out[i + 1] = (int) (500.0f * (i * base) * 32.0f);
		out[i + 4] = (int) (i * base * 700.0f * 32.0f);
	}
}

int ahm_CanAffordUpgrade(char* entity, int level, int percent, int count, int* need_rank, int* need_money)
{
	int gm_SumStoreCount(int store, int season);

	if (level >= 4) {
		level = 4;
	}
	else if (level <= 0) {
		level = 0;
	}
	if (percent >= 100) {
		percent = 100;
	}
	else if (percent <= 0) {
		percent = 0;
	}
	if (count >= 3) {
		count = 3;
	}
	else if (count <= 1) {
		count = 1;
	}
	*need_rank = level + 2;
	*need_money = (int) ((percent + percent + 500.0f) * (level * 0.25f + 1.0f) * count * 32.0f);
	if (*(int*) (entity + 0x194) >= *need_rank &&
		gm_SumStoreCount(*(int*) (entity + 0x178), gm_ActiveTownIndex) >= *need_money) {
		return 1;
	}
	return 0;
}

void ahm_GetLabUpgrades(char* lab, int* furnace, int* tools)
{
	*tools = 0;
	*furnace = 0;
	if (gm_QueryEntities(*(int*) (lab + 0x5d), 2, 6, 0, 0x265)) {
		*furnace = 2;
	}
	else {
		*furnace = gm_QueryEntities(*(int*) (lab + 0x5d), 2, 6, 0, 0x263) != 0;
	}
	if (gm_QueryEntities(*(int*) (lab + 0x5d), 2, 6, 0, 0x264)) {
		*tools = 4;
	}
	else if (gm_QueryEntities(*(int*) (lab + 0x5d), 2, 6, 0, 0x262)) {
		*tools = 3;
	}
	else if (gm_QueryEntities(*(int*) (lab + 0x5d), 2, 6, 0, 0x25e)) {
		*tools = 2;
	}
	else {
		*tools = gm_QueryEntities(*(int*) (lab + 0x5d), 2, 6, 0, 0x25a) != 0;
	}
}

void ahm_GetLabRisk(char* lab, float* explode, float* fail)
{
	float x;
	float y;

	x = 0.02f;
	y = 0.2f;
	if (gm_QueryEntities(*(int*) (lab + 0x5d), 2, 6, 0, 0x25c)) {
		x = 0.02f - 0.003f;
		y = 0.17f;
	}
	if (gm_QueryEntities(*(int*) (lab + 0x5d), 2, 6, 0, 0x25f)) {
		x -= 0.003f;
		y -= 0.03f;
	}
	if (gm_QueryEntities(*(int*) (lab + 0x5d), 2, 6, 0, 0x260)) {
		x -= 0.004f;
		y -= 0.04f;
	}
	*explode = x;
	*fail = y;
}

float ahm_GetLabYieldFactor(char* lab)
{
	float v;

	v = 1.0f;
	if (gm_QueryEntities(*(int*) (lab + 0x5d), 2, 6, 0, 0x259)) {
		v = 1.05f;
	}
	if (gm_QueryEntities(*(int*) (lab + 0x5d), 2, 6, 0, 0x25b)) {
		v = v + 0.05f;
	}
	if (gm_QueryEntities(*(int*) (lab + 0x5d), 2, 6, 0, 0x261)) {
		return v + 0.05f;
	}
	return v;
}

int ahm_CountBusyWorkers(char* building)
{
	int cm_GetBuildingStatCount(unsigned char* building);
	int n;
	int c;
	char* p;

	n = cm_GetBuildingStatCount((unsigned char*) building);
	c = 0;
	if (n == 0) {
		return 0;
	}
	p = *(char**) (*(char**) (building + 0x65) + 0x20);
	for (; n > 0; n--, p += 0x44) {
		if (*(int*) p != -1) {
			c++;
		}
	}
	return c;
}

int ahm_PickBestWorker(char* workers, int n)
{
	char* best;
	int best_sum;
	int sum;
	int i;
	int j;

	best = 0;
	best_sum = 0;
	for (i = 0; i < n; i++, workers += 0x44) {
		if (*(int*) workers == -1) {
			continue;
		}
		sum = 0;
		for (j = 0; j < 5; j++) {
			sum += (unsigned char) workers[0x24 + j];
		}
		if (best == 0 || sum > best_sum) {
			best = workers;
			best_sum = sum;
		}
	}
	return best != 0 ? *(int*) best : -1;
}

int ahm_CompareBestWorkers(char* a, int na, char* b, int nb)
{
	char* best_a;
	char* best_b;
	int sum_a;
	int sum_b;
	int sum;
	int i;
	int j;

	best_a = best_b = 0;
	sum_a = sum_b = 0;
	for (i = 0; i < na; i++, a += 0x44) {
		if (*(int*) a == -1) {
			continue;
		}
		sum = 0;
		for (j = 0; j < 5; j++) {
			sum += (unsigned char) a[0x24 + j];
		}
		if (best_a == 0 || sum > sum_a) {
			best_a = a;
			sum_a = sum;
		}
	}
	for (i = 0; i < nb; i++, b += 0x44) {
		if (*(int*) b == -1) {
			continue;
		}
		sum = 0;
		for (j = 0; j < 5; j++) {
			sum += (unsigned char) b[0x24 + j];
		}
		if (best_b == 0 || sum > sum_b) {
			best_b = b;
			sum_b = sum;
		}
	}
	if (best_a == 0) {
		return best_b != 0 ? 1 : -2;
	}
	if (best_b == 0) {
		return -1;
	}
	if (sum_b > sum_a) {
		return 1;
	}
	return (sum_b >= sum_a) - 1;
}

#if defined(REBREW_SERVER)
/* Queries what building type an alchemy entity belongs to.
 * Returns the building type category for alchemy purposes. */

int* gm_GetEquippedCombatGear(int arg1)
{
	unsigned short* query;
	int* entry;

	query = gm_QueryEntities(*(int*) (arg1 + 0x178), 1, 5);
	while (query != 0) {
		entry = gm_LookupWeaponSpec(*(unsigned short*) query);
		if (entry != 0) {
			if ((*(int*) ((char*) entry + 0x58) == 1 || *(int*) ((char*) entry + 0x58) == 2) &&
				*(int*) ((char*) query + 0x20) <= 0) {
				entry = gm_LookupWeaponSpec(0);
			}
			return entry;
		}
		query = gm_NextEntityQueryMatch();
	}
	return gm_LookupWeaponSpec(0);
}

/* RELOC 752/752.  The switch-byte/index register pair (dl/ecx in the target,
 * cl/edx before this fix) is decided by which case-0x16 statement reads
 * cmd_payload first: assigning `cursor` from the `*cmd_payload == 0x16`
 * test before reading `cmd_payload[0x14]` into `count` pins the byte in dl.
 * The reverse order scores 742/752, and hoisting `total_size = 0x15` above
 * both scores 508/752. */
/* ADDRESS: SERVERDE 0x1000b9d0 */
int ahm_GetCommandPayloadSize(unsigned char* cmd_payload)

{
	int count;
	unsigned char* cursor;
	int total_size;
	int entry_size;

	/* switch table (103 cases) at 0x1000c864 */
#if defined(REBREW_SERVERDE)
	/* One return per case, in the clients' order: the Processor Pack compiler keeps
	 * the German flat jump table and block order only in this spelling. */
	switch ((unsigned char) *cmd_payload) {
	case 0x3:
		return 0x1c;
	case 0x13:
		return 0x1c;
	case 0x1a:
		return 0x1c;
	case 0x25:
		return 0x1c;
	case 0x2b:
		return 0x1c;
	case 0x34:
		return 0x1c;
	case 0x36:
		return 0x1c;
	case 0x38:
		return 0x1c;
	case 0x47:
		return 0x1c;
	case 0x52:
		return 0x1c;
	case 0x54:
		return 0x1c;
	case 0x5b:
		return 0x1c;
	case 0x5d:
		return 0x1c;
	case 0x4:
		return 0x11;
	case 0x8:
		return 0x14;
	case 0x1c:
		return 0x14;
	case 0x28:
		return 0x14;
	case 0x31:
		return 0x14;
	case 0x3b:
		return 0x14;
	case 0x42:
		return 0x14;
	case 0x43:
		return 0x14;
	case 0x4a:
		return 0x14;
	case 0x4d:
		return 0x14;
	case 0x57:
		return 0x14;
	case 0x58:
		return 0x14;
	case 0x69:
		return 0x14;
	case 0xa:
		return 0x50;
	case 0xb:
		return 0x2a;
	case 0xc:
		return 0x49;
	case 0xf:
		return 0x21;
	case 0x2c:
		return 0x21;
	case 0x11:
		return 0x27;
	case 0x3d:
		return 0x27;
	case 0x12:
		return 0x1e;
	case 0x1e:
		return 0x1e;
	case 0x14:
		return 0x16;
	case 0x15:
		return 0x39;
	case 0x16:
	case 0x17:
		/* Both commands have a 21-byte header. Keep the native opcode comparison. */
		if (*cmd_payload == 0x16) { /* NOLINT(bugprone-branch-clone) */
			cursor = cmd_payload + 0x15;
			total_size = 0x15;
		}
		else {
			cursor = cmd_payload + 0x15;
			total_size = 0x15;
		}
		count = cmd_payload[0x14];
		while (count > 0) {
			entry_size = cursor[1] * *cursor + 4;
			total_size = total_size + entry_size;
			cursor = cursor + entry_size;
			count = count - 1;
		}
		return total_size;
	case 0x18:
		return cmd_payload[0x14] * 5 + 0x15;
	case 0x19:
		return 0x24;
	case 0x53:
		return 0x24;
	case 0x1d:
		return 0x5f;
	case 0x20:
		return ((cmd_payload[0x10] != 0xe ? -1 : 0) & 0x7c) + 0x11;
	case 0x22:
		return 0x3d;
	case 0xd:
		return 0x18;
	case 0x21:
		return 0x18;
	case 0x23:
		return 0x18;
	case 0x24:
		return 0x18;
	case 0x26:
		return 0x18;
	case 0x27:
		return 0x18;
	case 0x29:
		return 0x18;
	case 0x2a:
		return 0x18;
	case 0x33:
		return 0x18;
	case 0x39:
		return 0x18;
	case 0x3a:
		return 0x18;
	case 0x5a:
		return 0x18;
	case 0x66:
		return 0x18;
	case 0x68:
		return 0x18;
	case 0x2d:
		return 0x1f;
	case 0x45:
		return 0x1f;
	case 0x2e:
		return 0x20;
	case 0x3c:
		return 0x20;
	case 0x2f:
		return 0x3c;
	case 0x30:
		return 0x3c;
	case 0x32:
		return 0x34;
	case 0x35:
		return 0x5d;
	case 0x37:
		return 0x45;
	case 0x3e:
		return 0x34;
	case 0x4f:
		return 0x34;
	case 0x5e:
		return 0x34;
	case 0x63:
		return 0x34;
	case 0x40:
		return 0x2f;
	case 0x60:
		return 0x2f;
	case 0x41:
		return 0x4a;
	case 0x44:
		return 0x17;
	case 0x46:
		return 0x19;
	case 0x48:
		return 0x15;
	case 0x49:
		return 0x36;
	case 0x4b:
		return 0x90;
	case 0x67:
		return 0x90;
	case 0x4c:
		return 0x35;
	case 0x4e:
		return 0x40;
	case 0x50:
		return 0x44;
	case 0x51:
		return 0x44;
	case 0x55:
		return 0x61;
	case 0x56:
		return 0x38;
	case 0x5c:
		return 0x1a;
	case 0x61:
		return 0x29;
	case 0x62:
		return 0x29;
	case 0x1b:
		return 0x28;
	case 0x64:
		return 0x28;
	case 0x5f:
		return 0x80;
	default:
		return 0x91;
	}
#else
	switch ((unsigned char) *cmd_payload) {
	case 0x3:
	case 0x13:
	case 0x1a:
	case 0x25:
	case 0x2b:
	case 0x34:
	case 0x36:
	case 0x38:
	case 0x47:
	case 0x52:
	case 0x54:
	case 0x5b:
	case 0x5d:
		return 0x1c;
	case 0x4:
		return 0x11;
	case 0x8:
	case 0x1c:
	case 0x28:
	case 0x31:
	case 0x3b:
	case 0x42:
	case 0x43:
	case 0x4a:
	case 0x4d:
	case 0x57:
	case 0x58:
	case 0x69:
		return 0x14;
	case 0xa:
		return 0x50;
	case 0xb:
		return 0x2a;
	case 0xc:
		return 0x49;
	case 0xf:
	case 0x2c:
		return 0x21;
	case 0x11:
	case 0x3d:
		return 0x27;
	case 0x12:
	case 0x1e:
		return 0x1e;
	case 0x14:
		return 0x16;
	case 0x15:
		return 0x39;
	case 0x16:
	case 0x17:
		cursor = (*cmd_payload == 0x16) ? (cmd_payload + 0x15) : (cmd_payload + 0x15);
		count = cmd_payload[0x14];
		total_size = 0x15;
		while (count > 0) {
			entry_size = cursor[1] * *cursor + 4;
			total_size = total_size + entry_size;
			cursor = cursor + entry_size;
			count = count - 1;
		}
		return total_size;
	case 0x18:
		return cmd_payload[0x14] * 5 + 0x15;
	case 0x19:
	case 0x53:
		return 0x24;
	case 0x1b:
	case 0x64:
		return 0x28;
	case 0x1d:
		return 0x5f;
	case 0x20:
		return ((cmd_payload[0x10] != 0xe ? -1 : 0) & 0x7c) + 0x11;
	case 0x22:
		return 0x3d;
	case 0xd:
	case 0x21:
	case 0x23:
	case 0x24:
	case 0x26:
	case 0x27:
	case 0x29:
	case 0x2a:
	case 0x33:
	case 0x39:
	case 0x3a:
	case 0x5a:
	case 0x66:
	case 0x68:
		return 0x18;
	case 0x2d:
	case 0x45:
		return 0x1f;
	case 0x2e:
	case 0x3c:
		return 0x20;
	case 0x2f:
	case 0x30:
		return 0x3c;
	case 0x35:
		return 0x5d;
	case 0x37:
		return 0x45;
	case 0x32:
	case 0x3e:
	case 0x4f:
	case 0x5e:
	case 0x63:
		return 0x34;
	case 0x40:
	case 0x60:
		return 0x2f;
	case 0x41:
		return 0x4a;
	case 0x44:
		return 0x17;
	case 0x46:
		return 0x19;
	case 0x48:
		return 0x15;
	case 0x49:
		return 0x36;
	case 0x4b:
	case 0x67:
		return 0x90;
	case 0x4c:
		return 0x35;
	case 0x4e:
		return 0x40;
	case 0x50:
	case 0x51:
		return 0x44;
	case 0x55:
		return 0x61;
	case 0x56:
		return 0x38;
	case 0x5c:
		return 0x1a;
	case 0x61:
	case 0x62:
		return 0x29;
	case 0x5f:
		return 0x80;
	default:
		return 0x91;
	}
#endif
	return total_size;
}
#endif
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_1002a1cc[7812];
#endif

#if defined(REBREW_GOLD)
unsigned char _dpad_772f90[76];
unsigned char _dpad_772fe4[468];
#elif !defined(REBREW_SERVER)
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_772f9c[60];
unsigned char _dpad_772fec[12];
unsigned char _dpad_773018[416];
#endif
