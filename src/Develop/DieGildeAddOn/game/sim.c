#include "../../Units/Error/error.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "rebrew_globals.h"
#include "rebrew_types.h"
#if !defined(REBREW_SERVER)
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/Units/d2.v1/rgb.h"

#include <io.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#endif

extern unsigned char gm_EntityOccupationCode[1];
extern int gm_RandomMod(unsigned short range);
unsigned int gm_AllocSpieler(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8);
extern unsigned char g_slot_table[];
/* Worker role byte in each entity slot. */
#define SIM_WORKER_ROLE_IDS ((unsigned char*) g_slot_table + 0x165)
unsigned short* gm_QueryEntities(int, int, ...);
extern int plt_PairTable[][2];

#if defined(REBREW_SERVER)
int gm_GetBuildingSlotLimits(int, int*);
#else
/* Copies pair index of the table to out; returns 0 past its end. The clients
 * have it in this file (gm_FindAvailableResidence is compiled with its body
 * known), the servers in plant_pairs.c, their own object. */
/* ADDRESS: GOLD 0x004f8890 */
/* ADDRESS: GOLDDE 0x004f8890 */
/* ADDRESS: GOLDDETL 0x004e6a60 */
/* ADDRESS: GOLDTL 0x004fac80 */
int gm_GetBuildingSlotLimits(int index, int* out)
{
	if (index >= 0x58) {
		return 0;
	}
	*out = *(int*) ((int) plt_PairTable + index * 8);
	*(int*) ((char*) out + 4) = *(int*) ((int) plt_PairTable + 4 + index * 8);
	return 1;
}
#endif

#if !defined(REBREW_SERVER)
#if defined(REBREW_GOLD)
extern unsigned char* lpGebaeudeINST;
#endif
extern char str_dot_BMP_upper[];
extern char str_dot_bmp_lower[];
extern RGB_COLOR shp_KeyColor;
extern char d2_ResourceBaseDir[];
extern char str_sCharacter_Names_dat[];
extern char str_tmp[];

typedef struct {
	int word[2];
} QUERY_LIMIT;

/* SIZE 0x21c */
typedef struct {
	unsigned short id;
	unsigned char type;
	char pad3[6];
	unsigned char cls;
	unsigned short age;
	char padc[0x20 - 0xc];
	float years;
	char pad24[0x164 - 0x24];
	unsigned char group;
	unsigned char kind;
	char pad166[0x16c - 0x166];
	int home;
	char pad170[0x1c8 - 0x170];
	int flags;
	char pad1cc[0x21c - 0x1cc];
} Obj;

#pragma pack(push, 2)
typedef struct {
	int day;
	unsigned short hour;
	int min;
	int sec;
} Time;
/* SIZE 0xe */
#pragma pack(pop)

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

char* gm_StartFilteredEntitySearch(int, int, int);
char* gm_FindNextFilteredEntity(void);
void d3_TransformPoint(int, int, float*);
int gm_GetEntityRelation(int a, int i);
int init_SpawnBuildingCharacter(int, int, int, int, int);
int d2_ReadBmp24Dimensions(const char* name);
int d2_LoadBmp24Surface(char* path);
int shp_CreateSpriteFromSurface(int originX, int originY, int width, int height, int surface, int mode, int alpha);
typedef struct Shape Shape;
typedef struct Bank Bank;
int d2_AppendShapeToBank(Shape* shape, Bank* bank);
void m_FreeTracked(void*);
void d2_ReleaseSurface(int h);
char* m_alloc(int size, char* tag);
float gm_GetEntityAge(int);
#endif

/* Simulation entity records are 0x21c bytes, based at g_slot_table
 * (0x100358a0).  Fields used here: +0x00 slot id (0xffff = free),
 * +0x02 state byte, +0x04 entity id, +0x08 usable flag, +0x0a weight,
 * +0x20 float threshold, +0x68 five linked children.
 *
 * Records are addressed by byte offset into g_slot_table rather than
 * through a struct pointer.  Subscripting the array keeps the pure record
 * offset in a register and leaves the symbol as each access's displacement
 * (`lea ecx,[eax+eax*8]` / `shl ecx,2` / `cmp word[ecx+g_slot_table+0x0]`),
 * which is what the target does.  A struct pointer built from the address
 * of a scalar folds the final *4 into the SIB scale and adds the symbol
 * into the pointer instead, which cost every access in both scan loops. */
#define SIM_ENT_OFF(i) (((i) & 0xffff) * 0x21c)

/* Client-only family check (the Gold T&L client's sim order).  No server
 * function calls it, so /OPT:REF discards it; its absolute fixups still count
 * toward LINK's .reloc reservation. */
#if defined(REBREW_SERVERDE)
#include "gm_ApplyEntityHealthDelta.c"
#endif

#if !defined(REBREW_SERVER)
typedef struct {
	unsigned short id;
	char pad2[6];
	unsigned char x8;
	char pad9;
	unsigned short xa;
	char padc[4];
	float f10;
	char pad14[8];
	float f1c;
	float f20;
	int x24;
} ENTITY_HEALTH_OBJ;
/* SIZE 0x28 */

/* ADDRESS: GOLDDETL 0x004eaa00 */
/* ADDRESS: GOLDDE 0x004fc820 */
float gm_GetEntityHealth(ENTITY_HEALTH_OBJ* p)
{
	float x;
	float v;

	if (p->id == 0xffff) {
		return -1.0f;
	}
	if (p->x8 == 0) {
		return -1.0f;
	}
	x = p->xa;
	if (x <= p->f20) {
		v = x * ((p->f1c - p->f10) / p->f20) + p->f10;
	}
	else {
		v = p->f1c;
	}
	v += p->x24;
	return (v > 0.0 ? v : 0.0);
}

typedef struct {
	unsigned short id;
	char p2[6];
	char active;
	char p9;
	unsigned short cur;
	char pc[4];
	float lo;
	char p14[8];
	float hi;
	float max;
} ENTITY_HEALTH_VIEW;
/* SIZE 0x24 */

/* ADDRESS: GOLDDETL 0x004eaa70 */
/* ADDRESS: GOLDDE 0x004fc890 */
float gm_GetEntityMaxHealth(ENTITY_HEALTH_VIEW* bar)
{
	float v;

	if (bar->id == 0xffff) {
		return -1.0f;
	}
	if (bar->active == 0) {
		return -1.0f;
	}
	v = bar->cur;
	if (v <= bar->max) {
		return (bar->hi - bar->lo) / bar->max * v + bar->lo;
	}
	return bar->hi;
}

/* ADDRESS: GOLDTL 0x004ff040 */
/* ADDRESS: GOLDDETL 0x004eaac0 */
/* ADDRESS: GOLDDE 0x004fc8e0 */
float gm_GetEntityHealthRatio(char* ent)
{
	ENTITY_HEALTH_VIEW* bar = (ENTITY_HEALTH_VIEW*) ent;
	if (bar->id == 0xffff) {
		return flt_0_0;
	}
	if (bar->active == 0) {
		return flt_0_0;
	}
	return gm_GetEntityHealth((ENTITY_HEALTH_OBJ*) bar) / gm_GetEntityMaxHealth(bar);
}

/* Named float addends: the two rounding stores die late and leave the
 * reference's fxch; fxch before faddp. */
/* ADDRESS: GOLDTL 0x004ff080 */
float gm_CalcEntityHealthScore(unsigned short id)
{
	ENTITY_HEALTH_VIEW* p;
	float v;
	float a;
	float b;

	p = (ENTITY_HEALTH_VIEW*) (((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id]));
	if (p->active == 1 || p->active == 0) {
		return flt_0_0;
	}
	v = gm_GetEntityMaxHealth(p);
	a = (gm_GetEntityHealth((ENTITY_HEALTH_OBJ*) p) / v * 0.8);
	b = (v * 0.001f * 0.2);
	return a + b;
}
#endif

int sim_IsUnrelated(unsigned char* entity)
{
	int id;
	int slot_index;
	int child_index;
	int found;
	int count;
	unsigned char* candidate;

	if (entity[2] == 6 || entity[2] == 7) {
		return 0;
	}
	id = *(int*) (entity + 4);
	for (slot_index = 0; slot_index < 0x300; slot_index++) {
		candidate = g_slot_table + slot_index * 0x21c;
		found = 0;
		count = 0;
		if (*(int*) (candidate + 4) != id && (candidate[2] == 6 || candidate[2] == 7)) {
			if (*(int*) (candidate + 0x5c) == id || *(int*) (candidate + 0x60) == id ||
				*(int*) (candidate + 0x64) == id) {
				return 0;
			}
			for (child_index = 0; child_index < 5; child_index++) {
				if (*(int*) (candidate + 0x68 + child_index * 4) == id) {
					found |= 1;
					count++;
				}
				else if (*(int*) (candidate + 0x68 + child_index * 4) != -1) {
					count++;
				}
			}
			if (found && count < 5) {
				return 0;
			}
		}
	}
	return 1;
}

/* Searches for matching parent entities by type and creates
 * family tree linkages. Used in citizen creation to find
 * compatible parents for stat inheritance. */
#if defined(REBREW_SERVER)
#if defined(REBREW_SERVERDE)
#define SIM_PARENT_AGE_OK(a, b) !(a < b)
#else
#define SIM_PARENT_AGE_OK(a, b) a >= b
#endif
/* ADDRESS: SERVERDE 0x10013c60 */
unsigned short sim_FindAndMatchParents(unsigned int param)
{
	int weights[6];
	unsigned int off;
	unsigned int rnd;
	unsigned int count;
	unsigned short parentA;
	unsigned short parentB;
	int slot_limit;
	int attempt = 0;
	int child_index;
	float candidate_age_a;
	float candidate_age_b;
	weights[0] = 0x60;
	weights[1] = 0x4b;
	weights[2] = 0x28;
	weights[3] = 0x17;
	weights[4] = 9;
	weights[5] = 0;
	slot_limit = 0x300;
	for (; attempt < 0x10; attempt++) {
		rnd = gm_RandomMod(slot_limit);
		parentA = rnd;
		off = SIM_ENT_OFF(rnd);
		if (*(unsigned short*) &g_slot_table[off] == 0xffff) {
			slot_limit = slot_limit * 3 / 4;
			continue;
		}
		candidate_age_a = (float) *(unsigned short*) &g_slot_table[off + 0xa];
		if (g_slot_table[off + 0x2] < 6 && SIM_PARENT_AGE_OK(candidate_age_a, *(float*) &g_slot_table[off + 0x20]) &&
			g_slot_table[off + 0x8] != 0) {
			count = 0;
			for (child_index = 0; child_index < 5; child_index++) {
				if (((int*) &g_slot_table[off + 0x68])[child_index] != -1) {
					count++;
				}
			}
			if ((int) ((gm_RandomMod(0x100) & 0xffff) + 1) < weights[count]) {
				goto done1;
			}
		}
		else {
			parentA = 0xffff;
		}
	}
done1:
	if (parentA == 0xffff) {
		return 0;
	}
	for (attempt = 0; attempt < 0x10; attempt++) {
		rnd = gm_RandomMod(slot_limit);
		parentB = rnd;
		off = SIM_ENT_OFF(rnd);
		if (*(unsigned short*) &g_slot_table[off] == 0xffff) {
			slot_limit = slot_limit * 3 / 4;
			continue;
		}
		candidate_age_b = (float) *(unsigned short*) &g_slot_table[off + 0xa];
		if (g_slot_table[off + 0x2] < 6 && SIM_PARENT_AGE_OK(candidate_age_b, *(float*) &g_slot_table[off + 0x20]) &&
			g_slot_table[off + 0x8] != 0) {
			count = 0;
			for (child_index = 0; child_index < 5; child_index++) {
				if (((int*) &g_slot_table[off + 0x68])[child_index] != -1) {
					count++;
				}
			}
			if ((int) ((gm_RandomMod(0x100) & 0xffff) + 1) < weights[count]) {
				goto done2;
			}
		}
		else {
			parentB = 0xffff;
		}
	}
done2:
	if (parentB == 0xffff) {
		return 0;
	}
	return (unsigned short) gm_AllocSpieler(
		0,
		*(int*) &g_slot_table[SIM_ENT_OFF(parentA) + 0x4],
		*(int*) &g_slot_table[SIM_ENT_OFF(parentB) + 0x4],
		(int) param,
		0,
		0,
		0,
		2
	);
}
#endif
#if !defined(REBREW_SERVER)
/* The T&L build of sim_FindAndMatchParents (SERVER 0x100151e0). The
 * Processor Pack code generator needs the weight test spelled as
 * !(f < w) to emit the reference's test ah,5 / jnp. */
/* ADDRESS: GOLDTL 0x004ffd90 */
/* ADDRESS: GOLD 0x004fd5c0 */
/* ADDRESS: GOLDDETL 0x004eb7a0 */
/* ADDRESS: GOLDDE 0x004fd5c0 */
unsigned short sim_FindAndMatchParents(unsigned int param)
{
	int weights[6];
	unsigned int off;
	unsigned int rnd;
	unsigned int count;
	unsigned short parentA;
	unsigned short parentB;
	int slot_limit;
	int attempt = 0;
	int child_index;
	float candidate_age_a;
	float candidate_age_b;

	weights[0] = 0x60;
	weights[1] = 0x4b;
	weights[2] = 0x28;
	weights[3] = 0x17;
	weights[4] = 9;
	weights[5] = 0;
	slot_limit = 0x300;
	for (; attempt < 0x10; attempt++) {
		rnd = gm_RandomMod(slot_limit);
		parentA = rnd;
		off = SIM_ENT_OFF(rnd);
		if (*(unsigned short*) &((unsigned char*) gm_EntitySlotTable)[off] == 0xffff) {
			slot_limit = slot_limit * 3 / 4;
			continue;
		}
		candidate_age_a = (float) *(unsigned short*) &((unsigned char*) gm_EntitySlotTable)[off + 0xa];
		if (((unsigned char*) gm_EntitySlotTable)[off + 0x2] < 6 &&
			!(candidate_age_a < *(float*) &((unsigned char*) gm_EntitySlotTable)[off + 0x20]) &&
			((unsigned char*) gm_EntitySlotTable)[off + 0x8] != 0) {
			count = 0;
			for (child_index = 0; child_index < 5; child_index++) {
				if (((int*) &((unsigned char*) gm_EntitySlotTable)[off + 0x68])[child_index] != -1) {
					count++;
				}
			}
			if ((int) ((gm_RandomMod(0x100) & 0xffff) + 1) < weights[count]) {
				goto done1;
			}
		}
		else {
			parentA = 0xffff;
		}
	}
done1:
	if (parentA == 0xffff) {
		return 0;
	}

	for (attempt = 0; attempt < 0x10; attempt++) {
		rnd = gm_RandomMod(slot_limit);
		parentB = rnd;
		off = SIM_ENT_OFF(rnd);
		if (*(unsigned short*) &((unsigned char*) gm_EntitySlotTable)[off] == 0xffff) {
			slot_limit = slot_limit * 3 / 4;
			continue;
		}
		candidate_age_b = (float) *(unsigned short*) &((unsigned char*) gm_EntitySlotTable)[off + 0xa];
		if (((unsigned char*) gm_EntitySlotTable)[off + 0x2] < 6 &&
			!(candidate_age_b < *(float*) &((unsigned char*) gm_EntitySlotTable)[off + 0x20]) &&
			((unsigned char*) gm_EntitySlotTable)[off + 0x8] != 0) {
			count = 0;
			for (child_index = 0; child_index < 5; child_index++) {
				if (((int*) &((unsigned char*) gm_EntitySlotTable)[off + 0x68])[child_index] != -1) {
					count++;
				}
			}
			if ((int) ((gm_RandomMod(0x100) & 0xffff) + 1) < weights[count]) {
				goto done2;
			}
		}
		else {
			parentB = 0xffff;
		}
	}
done2:
	if (parentB == 0xffff) {
		return 0;
	}

	return (unsigned short) gm_AllocClientSpieler(
		0,
		*(int*) &((unsigned char*) gm_EntitySlotTable)[SIM_ENT_OFF(parentA) + 0x4],
		*(int*) &((unsigned char*) gm_EntitySlotTable)[SIM_ENT_OFF(parentB) + 0x4],
		(int) param,
		0,
		0,
		0,
		2
	);
}
#endif

/* Client-only: whether an entity is younger than its adult age (discarded). */
int sim_IsUnderage(int slot)
{
	unsigned int i;

	i = (unsigned int) slot & 0xffff;
	return *(unsigned short*) (g_slot_table + 0xa + i * 0x21c) < *(float*) (g_slot_table + 0x20 + i * 0x21c);
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x004fd7e0 */
/* ADDRESS: GOLDTL 0x004fffb0 */
/* ADDRESS: GOLDDETL 0x004eb9c0 */
/* ADDRESS: GOLDDE 0x004fd7e0 */
int gm_CheckEntityAgeLimit(int index)
{
	unsigned short w;
	unsigned int slot;
	int v;

	slot = (unsigned int) index & 0xffff;
	w = *(unsigned short*) (gm_EntityAgeField + slot * 540);
	v = w;
	return v < *(float*) (gm_EntityAgeLimitField + slot * 540);
}
#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004ffff0 */
/* ADDRESS: GOLDDETL 0x004eba00 */
char* gm_FindAvailableResidence(int unused, int nearEntity)
{
	char* candidate_building;
	char* best;
	char* list[0x10];
	QUERY_LIMIT selected;
	float near_position[4];
	float building_position[4];
	float bestd;
	float distance;
	int count;

	best = 0;
	bestd = 1e8f;
	gm_GetBuildingSlotLimits(1, selected.word);
	candidate_building = gm_StartFilteredEntitySearch(1, 5, 1);
	if (candidate_building != 0) {
		do {
			QUERY_LIMIT current;

			gm_GetBuildingSlotLimits(*(unsigned char*) candidate_building, current.word);
			if ((unsigned short) *(unsigned char*) (candidate_building + 0x65) < (unsigned short) current.word[0] &&
				(*(unsigned char*) (candidate_building + 0x5a) & 1) == 0) {
				if (nearEntity != 0 && *(int*) (nearEntity + 0x61) != 0 && *(int*) (candidate_building + 0x61) != 0) {
					d3_TransformPoint(
						*(int*) (candidate_building + 0x61),
						*(int*) (candidate_building + 0x61) + 0x4c,
						building_position
					);
					d3_TransformPoint(*(int*) (nearEntity + 0x61), *(int*) (nearEntity + 0x61) + 0x4c, near_position);
					building_position[0] -= near_position[0];
					building_position[1] -= near_position[1];
					building_position[2] -= near_position[2];
					distance = sqrt(
						building_position[0] * building_position[0] + building_position[1] * building_position[1] +
						building_position[2] * building_position[2]
					);
					if (distance < bestd) {
						best = candidate_building;
						selected = current;
						bestd = distance;
					}
				}
				else if (best == 0) {
					best = candidate_building;
					selected = current;
				}
				else {
					if ((float) *(unsigned char*) (candidate_building + 0x65) / (float) (current.word[0] & 0xffff) <
						(float) *(unsigned char*) (best + 0x65) / (float) (selected.word[0] & 0xffff)) {
						best = candidate_building;
					}
				}
			}
			candidate_building = gm_FindNextFilteredEntity();
		} while (candidate_building != 0);
	}
	if (best == 0) {
		candidate_building = gm_StartFilteredEntitySearch(1, 5, 0x16);
		memset(list, 0, sizeof(list));
		count = 0;
		while (candidate_building != 0 && (*(unsigned char*) (candidate_building + 0x5a) & 1) == 0 && count < 0x10) {
			list[count] = candidate_building;
			candidate_building = gm_FindNextFilteredEntity();
			count++;
		}
		return list[gm_RandomMod((unsigned short) count) & 0xffff];
	}
	return best;
}
#endif

/* Updates entity priority/scheduling. Called during simulation
 * tick to adjust entity processing order based on game state. */

/* ADDRESS: GOLDDETL 0x004ebbf0 */
/* ADDRESS: SERVERDE 0x10013e80 */
/* ADDRESS: GOLDDE 0x004fda10 */
void sim_PriorityUpdate(char* ctx, char* entity)
{
	unsigned short tmp[4];
	char* old;

	gm_GetBuildingSlotLimits((unsigned char) entity[0], (int*) tmp);
	if ((unsigned short) (unsigned char) entity[0x65] < tmp[0]) {
		old = *(char**) (ctx + 0x170);
		if (old != 0) {
			if ((unsigned char) old[0x65] > 0) {
				old[0x65]--;
			}
		}
		*(char**) (ctx + 0x170) = entity;
		entity[0x65]++;
	}
}

/* Client-only: claims a free, adult resident of `kind` (or of `group`) that
 * gets on with `who`'s household (discarded). */
unsigned char* sim_ClaimResident(char* who, int kind, int group)
{
	int gm_GetRelationship(int a, int b);
	unsigned char* candidate;
	int slot_index;
	int class_code;

	if (kind != 0) {
		for (slot_index = 0; slot_index < 0x300; slot_index++) {
			candidate = g_slot_table + slot_index * 0x21c;
			if (*(unsigned short*) candidate != 0xffff && !(*(int*) (candidate + 0x1c8) & 0x2000) &&
				candidate[2] <= 1 && (candidate[0x165] == kind || candidate[0x165] == 0) &&
				*(int*) (candidate + 0x16c) == 0 &&
				(float) *(unsigned short*) (candidate + 0xa) >= *(float*) (candidate + 0x20) &&
				candidate[0x164] == group) {
				class_code = gm_EntityClassCheck(kind);
				if ((class_code == 2 || candidate[9] == class_code) &&
					(*(unsigned short*) (who + 0x27) == 0xffff ||
					 gm_GetRelationship(*(unsigned short*) (who + 0x27), slot_index) > -30)) {
					goto found;
				}
			}
		}
		return 0;
	}
	if (group == 0) {
		return 0;
	}
	class_code = gm_IsInRange((unsigned char) group);
	for (slot_index = 0; slot_index < 0x300; slot_index++) {
		candidate = g_slot_table + slot_index * 0x21c;
		if (*(unsigned short*) candidate != 0xffff && !(*(int*) (candidate + 0x1c8) & 0x2000) && candidate[2] <= 1 &&
			candidate[0x164] == group && *(int*) (candidate + 0x16c) == 0 &&
			(class_code == 2 || candidate[9] == class_code) &&
			(*(unsigned short*) (who + 0x27) == 0xffff ||
			 gm_GetRelationship(*(unsigned short*) (who + 0x27), slot_index) > -30)) {
			goto found;
		}
	}
	return 0;
found:
	candidate = g_slot_table + slot_index * 0x21c;
	*(int*) (candidate + 0x1c8) |= 0x2000;
	return candidate;
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x00500240 */
/* ADDRESS: GOLD 0x004fda70 */
/* ADDRESS: GOLDDETL 0x004ebc50 */
/* ADDRESS: GOLDDE 0x004fda70 */
Obj* gm_FindAndReserveEntity(char* who, int kind, int group)
{
	int slot_index;
	int class_code;

	if (kind != 0) {
		for (slot_index = 0; slot_index < 768; slot_index++) {
			if (((Obj*) gm_EntitySlotTable)[slot_index].id != 0xffff &&
				!(((Obj*) gm_EntitySlotTable)[slot_index].flags & 0x2000) &&
				((Obj*) gm_EntitySlotTable)[slot_index].type <= 1 &&
				(((Obj*) gm_EntitySlotTable)[slot_index].kind == kind ||
				 ((Obj*) gm_EntitySlotTable)[slot_index].kind == 0) &&
				((Obj*) gm_EntitySlotTable)[slot_index].home == 0 &&
				(float) ((Obj*) gm_EntitySlotTable)[slot_index].age >= ((Obj*) gm_EntitySlotTable)[slot_index].years &&
				((Obj*) gm_EntitySlotTable)[slot_index].group == group) {
				class_code = gm_EntityClassCheck(kind);
				if ((class_code == 2 || ((Obj*) gm_EntitySlotTable)[slot_index].cls == class_code) &&
					(*(unsigned short*) (who + 0x27) == 0xffff ||
					 gm_GetEntityRelation(*(unsigned short*) (who + 0x27), slot_index) > -30)) {
					goto found;
				}
			}
		}
		return 0;
	}
	if (group == 0) {
		return 0;
	}
	class_code = gm_IsInRange((unsigned char) group);
	for (slot_index = 0; slot_index < 768; slot_index++) {
		if (((Obj*) gm_EntitySlotTable)[slot_index].id != 0xffff &&
			!(((Obj*) gm_EntitySlotTable)[slot_index].flags & 0x2000) &&
			((Obj*) gm_EntitySlotTable)[slot_index].type <= 1 &&
			((Obj*) gm_EntitySlotTable)[slot_index].group == group &&
			((Obj*) gm_EntitySlotTable)[slot_index].home == 0 &&
			(class_code == 2 || ((Obj*) gm_EntitySlotTable)[slot_index].cls == class_code) &&
			(*(unsigned short*) (who + 0x27) == 0xffff ||
			 gm_GetEntityRelation(*(unsigned short*) (who + 0x27), slot_index) > -30)) {
			goto found;
		}
	}
	return 0;
found:
	((Obj*) gm_EntitySlotTable)[slot_index].flags |= 0x2000;
	return &((Obj*) gm_EntitySlotTable)[slot_index];
}
#endif

/* Starts an entity query filtered by type byte from arg1.
 * Dispatches entity iteration across buildings, citizens, or
 * other entity categories based on the type selector. */

/* ADDRESS: GOLDDETL 0x004ebdf0 */
/* ADDRESS: SERVERDE 0x10013ee0 */
/* ADDRESS: GOLDDE 0x004fdc10 */
unsigned short* sim_StartEntityQueryByType(unsigned char* entity)
{
	unsigned short* result = 0;
	unsigned char cls;
	unsigned char* base;
	unsigned char* slot;
	unsigned int idx;
	unsigned int off;

	/* The function returns the query handle, and that is what produced the
	 * `xor eax,eax` that ten earlier probing rounds chased as a constant-0
	 * argument.  eax holds the fall-through return value 0, materialised
	 * before the dispatch; the cls==1 arm reuses that still-live register for
	 * its third argument (`push eax`) while the three later arms, whose eax
	 * was clobbered by the preceding call, push the literal.  The extra live
	 * value across all four calls is also what forces the second callee-saved
	 * register (edi) the target saves.  Nothing about the argument spelling
	 * was ever reachable; the signature was wrong.
	 *
	 * Prior rounds measured a ceiling of 18/145 on the void signature and
	 * logged the zero argument as unreachable; that conclusion was an artefact
	 * of the missing return value.  Also confirmed while closing this: the
	 * volatile record read gives the target's `lea` + `mov cl,[ecx]` pair where
	 * a plain read folds into a scaled `mov cl,[edi+ecx*4]`, and the table must
	 * be read as a plain pointer, not through a volatile alias, or
	 * `mov ecx,[esp+4]` sinks below `push edi`. */
	idx = entity[0];
	base = (unsigned char*) g_entity_type_table + idx;
	off = idx * 588;
	slot = base + off;
	cls = *(volatile unsigned char*) slot;
	if (cls == 1) {
		result = gm_QueryEntities(*(int*) (entity + 0x5d), 1, 0, 0x12);
	}
	else if (cls == 2) {
		result = gm_QueryEntities(*(int*) (entity + 0x5d), 1, 0, 0x13);
	}
	else if (cls == 0x1d) {
		result = gm_QueryEntities(*(int*) (entity + 0x5d), 1, 0, 0xfd);
	}
	else if (cls == 0x16) {
		result = gm_QueryEntities(*(int*) (entity + 0x5d), 1, 0, 0x120);
	}
	return result;
}

/* Client-only: the entity's service building, else the next market, mill or
 * tavern after the last one handed out (cursor kept at TL 0x773d64, the last
 * dword of the server's unnamed 0x10035410 block).  Discarded. */
char* sim_NextServiceBuilding(char* entity, int* id, int* sub)
{
	extern char g_gap_10035410[28];
	unsigned short* query;
	unsigned char* type;
	int cursor;
	int attempts_remaining;

	attempts_remaining = 0xff;
	if (*(char**) (entity + 0x170) != 0) {
		query = sim_StartEntityQueryByType(*(unsigned char**) (entity + 0x170));
		*sub = query != 0 ? *(int*) ((char*) query + 2) : -1;
		*id = *(int*) (*(char**) (entity + 0x170) + 1);
		return *(char**) (entity + 0x170);
	}
	cursor = *(int*) (g_gap_10035410 + 0x18);
	do {
		if (g_entity_ptr[cursor * 0xa9] != 0) {
			type = (unsigned char*) g_entity_type_table + g_entity_ptr[cursor * 0xa9] * 0x24d;
			if (*type == 3 || *type == 0x16 || *type == 0xf) {
				*(int*) (g_gap_10035410 + 0x18) = cursor + 1;
				*sub = -1;
				*id = *(int*) (g_entity_ptr + cursor * 0xa9 + 1);
				return (char*) g_entity_ptr + cursor * 0xa9;
			}
		}
		cursor = (cursor + 1) % 0x100;
	} while (--attempts_remaining != 0);
	return 0;
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x00500480 */
/* ADDRESS: GOLD 0x004fdcb0 */
/* ADDRESS: GOLDDETL 0x004ebe90 */
/* ADDRESS: GOLDDE 0x004fdcb0 */
char* gm_FindFallbackPublicBuilding(char* entity, int* id, int* sub)
{
	char* found_ent;
	int idx;
	int rem;
	char* proto;

	rem = 255;
	if (*(char**) (entity + 0x170) != 0) {
		found_ent = (char*) sim_StartEntityQueryByType(*(unsigned char**) (entity + 0x170));
		if (found_ent != 0) {
			*sub = *(int*) (found_ent + 2);
		}
		else {
			*sub = -1;
		}
		*id = *(int*) (*(char**) (entity + 0x170) + 1);
		return *(char**) (entity + 0x170);
	}
	idx = gm_HeadIconAllocCursor;
	do {
		if (((char*) lpGebaeudeINST)[idx * 169] != 0) {
			proto =
				(char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) ((char*) lpGebaeudeINST)[idx * 169]];
			if (*proto == 3 || *proto == 0x16 || *proto == 0xf) {
				gm_HeadIconAllocCursor = idx + 1;
				*sub = -1;
				*id = *(int*) (((char*) lpGebaeudeINST) + idx * 169 + 1);
				return ((char*) lpGebaeudeINST) + idx * 169;
			}
		}
		idx = (idx + 1) % 256;
	} while (--rem != 0);
	return 0;
}
#endif

/* Creates a new citizen entity with initial stats generated
 * from parent entities. Allocates entity memory, assigns random
 * stats via gm_AllocSpieler, and links to home. */

#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x10013f80 */
char* sim_CreateCitizen(
	char flags,
	unsigned int citizen_type,
	int initial_age,
	unsigned char occupation_code,
	unsigned char worker_role_id,
	unsigned short* workplace
)
{
	unsigned int new_entity_slot;

	(void) workplace;

	if ((flags & 1) != 0) {
		new_entity_slot = sim_FindAndMatchParents(initial_age) & 0xffff;
		if (new_entity_slot == 0xffff) {
			goto error;
		}
		if ((flags & 2) != 0) {
			SIM_WORKER_ROLE_IDS[new_entity_slot * 0x21c] = worker_role_id;
			gm_EntityOccupationCode[new_entity_slot * 0x21c] = occupation_code;
		}
	}
	else {
		new_entity_slot = gm_AllocSpieler(
							  citizen_type,
							  -1,
							  -1,
							  initial_age,
							  0,
							  (unsigned int) occupation_code,
							  (unsigned int) worker_role_id,
							  2
						  ) &
						  0xffff;
	}
	if (new_entity_slot == 0xffff) {
		goto error;
	}
	return g_slot_table + new_entity_slot * 0x21c;
error:
	LogMessageInternal(
		"D:\\Develop\\DieGildeAddOn\\game\\sim.c",
		0x127d,
		"sim_CreateCitizen(): could not alloc spieler",
		1
	);
	return (void*) 0;
}
#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x00500580 */
/* ADDRESS: GOLDDETL 0x004ebf90 */
/* ADDRESS: GOLD 0x004fddb0 */
/* ADDRESS: GOLDDE 0x004fddb0 */
char* sim_CreateCitizen(
	char flags,
	unsigned int citizen_type,
	int initial_age,
	unsigned char occupation_code,
	unsigned char worker_role_id,
	unsigned short* workplace
)
{
	int new_entity_slot;
	char* citizen_record;
	char* query_result;

	if (flags & 1) {
		new_entity_slot = sim_FindAndMatchParents(initial_age) & 0xffff;
		if (new_entity_slot != 0xffff && (flags & 2)) {
			*(char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[new_entity_slot].active = (char) worker_role_id;
			*(char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[new_entity_slot].stat_category =
				(char) occupation_code;
		}
	}
	else {
		new_entity_slot =
			gm_AllocClientSpieler(citizen_type, -1, -1, initial_age, 0, occupation_code, worker_role_id, 2) & 0xffff;
	}
	if (new_entity_slot == 0xffff) {
		return 0;
	}
	citizen_record = ((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[new_entity_slot]);
	if (!(flags & 4)) {
		return citizen_record;
	}
	{
		if (workplace != 0) {
			query_result = (char*) sim_StartEntityQueryByType((unsigned char*) workplace);
			if (query_result != 0) {
				init_SpawnBuildingCharacter(
					*(int*) (citizen_record + 4),
					*(int*) ((char*) workplace + 1),
					*(int*) (query_result + 2),
					0,
					0
				);
			}
		}
	}
	return citizen_record;
}
#endif

#if defined(REBREW_SERVER)
/* Client-only: calls `visit` for every file below `dir` (discarded). */
void sim_WalkDirectory(char* dir, int arg, void (*visit)(char* path))
{
	struct SIM_FINDDATA {
		unsigned attrib;
		long time_create;
		long time_access;
		long time_write;
		unsigned long size;
		char name[260];
	};
	long _findfirst(const char* spec, struct SIM_FINDDATA* data);
	int _findnext(long handle, struct SIM_FINDDATA* data);
	int _findclose(long handle);
	char* strcpy(char* dst, const char* src);
	char* strcat(char* dst, const char* src);
	int strcmp(const char* a, const char* b);
	char path[0x100];
	struct SIM_FINDDATA fd;
	long h;

	strcpy(path, dir);
	strcat(path, "*");
	h = _findfirst(path, &fd);
	if (h == -1) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\sim.c",
			__LINE__,
			"sim_WalkDirectory(): Can't open directory",
			1
		);
		return;
	}
	do {
		if (strcmp(fd.name, ".") != 0 && strcmp(fd.name, "..") != 0) {
			if (fd.attrib & 0x10) {
				strcpy(path, dir);
				strcat(path, fd.name);
				strcat(path, "\\");
				sim_WalkDirectory(path, arg, visit);
			}
			else {
				strcpy(path, dir);
				strcat(path, fd.name);
				if (visit != 0) {
					visit(path);
				}
			}
		}
	} while (_findnext(h, &fd) == 0);
	_findclose(h);
}
#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00500660 */
void sim_WalkDirectoryClient(char* dir, int arg, void (*visit)(char*))
{
	char path[0x100];
	struct _finddata_t fd;
	long h;

	strcpy(path, dir);
	strcat(path, "*");
	h = _findfirst(path, &fd);
	if (h == -1) {
		return;
	}
	do {
		if (strcmp(fd.name, ".") != 0 && strcmp(fd.name, "..") != 0) {
			if (fd.attrib & _A_SUBDIR) {
				strcpy(path, dir);
				strcat(path, fd.name);
				strcat(path, "\\");
				sim_WalkDirectoryClient(path, arg, visit);
			}
			else {
				strcpy(path, dir);
				strcat(path, fd.name);
				if (visit != 0) {
					visit(path);
				}
			}
		}
	} while (_findnext(h, &fd) == 0);
	_findclose(h);
}

/* ADDRESS: GOLDTL 0x005007f0 */
void sim_CountBmpFiles(char* path)
{
	if (strstr(path, str_dot_BMP_upper) != 0 || strstr(path, str_dot_bmp_lower) != 0) {
		gm_HeadIconCount++;
	}
}

/* ADDRESS: GOLDTL 0x00500830 */
void sim_LoadBmpShape(char* path)
{
	int packed_dimensions;
	int surface;
	int sprite;
	char* extension;

	packed_dimensions = d2_ReadBmp24Dimensions(path);
	if (packed_dimensions == -1) {
		return;
	}
	surface = d2_LoadBmp24Surface(path);
	if (surface == 0) {
		return;
	}
	sprite = shp_CreateSpriteFromSurface(0, 0, packed_dimensions & 0xffff, packed_dimensions >> 16, surface, 0, 1);
	if (sprite != 0) {
		d2_AppendShapeToBank(sprite, gm_ShapeBankIndex);
		m_FreeTracked((void*) sprite);
		strcpy(gm_HeadIconEntries + gm_HeadIconCount * 0x30, strrchr(path, '\\') + 1);
		extension = strrchr(gm_HeadIconEntries + gm_HeadIconCount * 0x30, '.');
		if (extension != 0) {
			*extension = 0;
		}
		gm_HeadIconCount++;
	}
	d2_ReleaseSurface(surface);
}
#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x00500900 */
/* ADDRESS: GOLD 0x004fde90 */
/* ADDRESS: GOLDDETL 0x004ec070 */
/* ADDRESS: GOLDDE 0x004fde90 */
void init_LoadCharacterNames(void)
{
	char path[260];
	char line[260];
	FILE* file;

	shp_KeyColor.g = 0xff;
	shp_KeyColor.r = 0;
	shp_KeyColor.b = 0;
	gm_HeadIconCount = 0;
	sprintf(path, str_sCharacter_Names_dat, d2_ResourceBaseDir);
	file = fopen(path, str_rb);
	if (file != 0) {
		do {
			fread(line, 0x80, 1, file);
			gm_HeadIconCount++;
		} while (!feof(file));
		fclose(file);
	}
	gm_HeadIconEntries = m_alloc(gm_HeadIconCount * 48, str_tmp);
	gm_HeadIconCount = 0;
	file = fopen(path, str_rb);
	if (file != 0) {
		do {
			fread(line, 0x80, 1, file);
			strcpy(gm_HeadIconEntries + gm_HeadIconCount++ * 48, line);
		} while (!feof(file));
		fclose(file);
	}
}
#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00500a20 */
/* ADDRESS: GOLDDETL 0x004ec190 */
void gm_FreeHeadIconTable(void)
{
	if (*(int*) &gm_HeadIconEntries != 0) {
		m_FreeTracked((void*) *(int*) &gm_HeadIconEntries);
		*(int*) &gm_HeadIconEntries = 0;
	}
}
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004fdfb0 */
/* ADDRESS: GOLDDE 0x004fdfb0 */
void gm_FreeHeadIconTable(void)
{
	int h;
	h = *(int*) &gm_HeadIconEntries;
	if (h != 0) {
		m_FreeTracked((void*) h);
		*(int*) &gm_HeadIconEntries = 0;
	}
}
#endif

#if !defined(REBREW_SERVER)
/* gm_SimCityStatsRecord fields. */
typedef struct {
	int count;
	int age_count[8];
	float over_age_pct;
	float health[8];
	float max_health[8];
} SIM_CITY_STATS;
/* SIZE 0x68 */
#define SIM_CITY_STATS_REC ((SIM_CITY_STATS*) gm_SimCityStatsRecord)

/* ADDRESS: GOLDTL 0x00500a40 */
/* ADDRESS: GOLD 0x004fdfd0 */
/* ADDRESS: GOLDDETL 0x004ec1b0 */
/* ADDRESS: GOLDDE 0x004fdfd0 */
void gm_CollectPopulationStats(void)
{
	char* entity_record;
	int slot_index;
	int idx;
	float* max_health_cursor;
#if defined(REBREW_GOLDDETL)
	const int entityTableEnd = ((int) g_entity_base);
#elif defined(REBREW_GOLD)
	const int entityTableEnd = ((int) g_entity_base);
#else
	const int entityTableEnd = ((int) g_entity_base);
#endif

	entity_record = gm_EntitySlotTable;
	memset(gm_SimCityStatsRecord, 0, 0x68);
	slot_index = 0;
	do {
		if (*(unsigned short*) entity_record != 0xffff && *(unsigned char*) (entity_record + 8) > 0 &&
			*(unsigned char*) (entity_record + 2) < 0xa) {
			SIM_CITY_STATS_REC->count += 1;
			idx = (int) MAX(MIN(gm_GetEntityAge(slot_index) * 0.1f, 7.0f), 0.0f);
			SIM_CITY_STATS_REC->age_count[idx] += 1;
			if (gm_CheckEntityAgeLimit(slot_index) != 0) {
				SIM_CITY_STATS_REC->over_age_pct += 1.0f;
			}
			SIM_CITY_STATS_REC->health[idx] += gm_GetEntityHealth((ENTITY_HEALTH_OBJ*) entity_record);
			SIM_CITY_STATS_REC->max_health[idx] += gm_GetEntityMaxHealth((ENTITY_HEALTH_VIEW*) entity_record);
		}
		entity_record += 0x21c;
		slot_index++;
	} while ((int) entity_record < entityTableEnd);
	max_health_cursor = SIM_CITY_STATS_REC->max_health;
	do {
		*(max_health_cursor - 8) = (*(max_health_cursor - 8) / *max_health_cursor) * flt_100_0;
		*max_health_cursor = *max_health_cursor / (float) *(int*) ((char*) max_health_cursor - 0x44);
		max_health_cursor++;
	} while ((int) max_health_cursor < (int) (SIM_CITY_STATS_REC->max_health + 8));
	SIM_CITY_STATS_REC->over_age_pct =
		(SIM_CITY_STATS_REC->over_age_pct / (float) SIM_CITY_STATS_REC->count) * flt_100_0;
}
#endif

/* Advance the packed game clock and carry elapsed time into the day count. */

#pragma pack(push, 1)
/* SIZE 0xe */
typedef struct {
	int day;             /* +0x00 */
	unsigned short hour; /* +0x04 */
	int minute;          /* +0x06 */
	int second;          /* +0x0a */
} SIM_CLOCK;
#pragma pack(pop)

#if defined(REBREW_SERVER)
#pragma optimize("a", on)
/* ADDRESS: SERVERDE 0x10014020 */
void sim_AdvanceGameClock(SIM_CLOCK* clock, int hours_to_add, int minutes_to_add, int seconds_to_add)
{
	unsigned short* hour_field = &clock->hour;
	int hours;
	int day_carry;

	/* Each of the three carries takes its own argument: the target reads
	 * [esp+0x10] before `push esi` (seconds_to_add), [esp+0x10] after the push
	 * (minutes_to_add) and [esp+0xc] after it (hours_to_add).
	 *
	 * Three shapes are load-bearing for the byte match:
	 *   - `#pragma optimize("a", on)` (assume no aliasing) lets msvc6 hoist
	 *     the hour read above the minute store at 0x64, matching the target's
	 *     `xor esi,esi; mov si,[ecx+4]; mov [ecx+6],edx` order.  Without it
	 *     the two are transposed and the body scores 187/197.
	 *   - Both base-60 carries are written without temporaries: each
	 *     sum appears twice, once under `/ 60` and once under `% 60`, and
	 *     msvc6 CSEs the pair into one imul/idiv chain.  Naming a sum in a
	 *     local costs 5 bytes (192 against the 197-byte target).
	 *   - Both `hours < 0` and the fallthrough exit through one tail store
	 *     to hour.  With a `return` inside the branch and a duplicated store,
	 *     loop 2's `mov [ecx],esi` schedules ahead of `dec edx` (194/197);
	 *     merged, the store sinks below the decrement as the target has it.
	 *
	 * `hours += *(volatile int*) &hours_to_add` is required: read plain, msvc6
	 * folds the load into `add esi,[esp+0xc]` and the tail loses 76 bytes.
	 * `hour_field`, a plain `unsigned short*` alias of hour, gives the target's
	 * `xor esi,esi` + `mov si,word[ecx+4]`; a volatile ushort read emits a
	 * 6-byte `and esi,0xffff` instead. */
#if defined(REBREW_SERVERDE)
	clock->minute = clock->minute + (seconds_to_add + clock->second) / 60;
	clock->second = (seconds_to_add + clock->second) % 60;
	clock->hour = (unsigned short) (clock->hour + (minutes_to_add + clock->minute) / 60);
	hours = *hour_field;
	clock->minute = (minutes_to_add + clock->minute) % 60;
	hours += *(volatile int*) &hours_to_add;
	while (hours >= 24) {
		clock->day++;
		hours -= 24;
	}
	if (hours < 0) {
		int previous_day = *(volatile int*) &clock->day;
		unsigned int day_borrow = (unsigned int) (-1 - hours) / 24 + 1;
		clock->day = previous_day - day_borrow;
		hours += day_borrow * 24;
	}
	clock->hour = (unsigned short) hours;
#else
	clock->minute = clock->minute + (seconds_to_add + clock->second) / 60;
	clock->second = (seconds_to_add + clock->second) % 60;
	clock->hour = (unsigned short) (clock->hour + (minutes_to_add + clock->minute) / 60);
	clock->minute = (minutes_to_add + clock->minute) % 60;
	hours = *hour_field;
	hours += *(volatile int*) &hours_to_add;
	if (hours >= 24) {
		day_carry = (unsigned int) hours / 24;
		hours = hours - day_carry * 24;
		do {
			clock->day++;
		} while (--day_carry != 0);
	}
	if (hours < 0) {
		day_carry = (unsigned int) (23 - hours) / 24;
		hours = hours + day_carry * 24;
		do {
			clock->day--;
		} while (--day_carry != 0);
	}
	clock->hour = (unsigned short) hours;
#endif
}
#pragma optimize("", on)
#endif

#if !defined(REBREW_SERVER)
#pragma optimize("a", on)
/* ADDRESS: GOLD 0x004fe140 */
/* ADDRESS: GOLDTL 0x00500bb0 */
/* ADDRESS: GOLDDETL 0x004ec320 */
/* ADDRESS: GOLDDE 0x004fe140 */
void gm_AddTime(Time* clock, int hours_to_add, int minutes_to_add, int seconds_to_add)
{
	unsigned short* hour_field = &clock->hour;
	int hour_total;

	clock->min += (seconds_to_add + clock->sec) / 60;
	clock->sec = (seconds_to_add + clock->sec) % 60;
	clock->hour += (unsigned short) ((minutes_to_add + clock->min) / 60);
	hour_total = *hour_field;
	clock->min = (minutes_to_add + clock->min) % 60;
	hour_total += hours_to_add;

	while (hour_total >= 24) {
		clock->day++;
		hour_total -= 24;
	}
	while (hour_total < 0) {
		clock->day--;
		hour_total += 24;
	}

	clock->hour = (unsigned short) hour_total;
}
#pragma optimize("", on)
#endif

/* Sets the simulation sync parameters for the entity query
 * engine. Stores target, type, and field values for later use
 * by the query dispatcher. */

/* ADDRESS: GOLDTL 0x00500c50 */
/* ADDRESS: GOLD 0x004fe1e0 */
/* ADDRESS: GOLDDETL 0x004ec3c0 */
/* ADDRESS: SERVERDE 0x100140c0 */
/* ADDRESS: GOLDDE 0x004fe1e0 */
void sim_SetSyncParams(int target, unsigned char type_id, unsigned int field_6, unsigned int field_10)
{
	*(unsigned int*) (target + 10) = field_10 & 0xff;
	*(unsigned short*) (target + 4) = (unsigned short) type_id;
	*(unsigned int*) (target + 6) = field_6 & 0xff;
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x00500cb0 */
/* ADDRESS: GOLD 0x004fe210 */
/* ADDRESS: GOLDDETL 0x004ec3f0 */
/* ADDRESS: GOLDDE 0x004fe210 */
int gm_CompareGameTime(Time* first_time, Time* second_time)
{
	int first_seconds;
	int second_seconds;

	if (first_time->day < second_time->day) {
		return -1;
	}
	if (first_time->day > second_time->day) {
		return 1;
	}
	first_seconds = (first_time->hour * 60 + first_time->min) * 60 + first_time->sec;
	second_seconds = (second_time->hour * 60 + second_time->min) * 60 + second_time->sec;
	if (first_seconds < second_seconds) {
		return -1;
	}
	return first_seconds > second_seconds;
}

/* ADDRESS: GOLDTL 0x00500d20 */
/* ADDRESS: GOLD 0x004fe280 */
/* ADDRESS: GOLDDETL 0x004ec460 */
/* ADDRESS: GOLDDE 0x004fe280 */
int gm_GetElapsedMinutes(Time* start, Time* end)
{
	return ((end->day - start->day) * 24 - start->hour + end->hour) * 60 - start->min + end->min;
}
#endif

#if !defined(REBREW_SERVER)
/* Entity slot table viewed as entity records. */
#define SIM_ENTITY(i) (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i])

/* ADDRESS: GOLDTL 0x00507540 */
/* ADDRESS: GOLD 0x00504510 */
/* ADDRESS: GOLDDETL 0x004f26e0 */
/* ADDRESS: GOLDDE 0x00504510 */
float gm_CalcActionCompletionTime(int entity_slot_index, int* completion_time)
{
	int opposite_stat_index;
	int mapped_stat_range;
	int n;
	int d;
	unsigned short current_hour;
	float skill_value;
	float base_effort;
	float fd;
	float ratio;

	opposite_stat_index = gm_GetOppositeStatIndex(SIM_ENTITY(entity_slot_index).stat_category);
	if (opposite_stat_index == 0 || opposite_stat_index >= 6) {
		return 0.0f;
	}
	mapped_stat_range = gm_MapEntityStatRange(SIM_ENTITY(entity_slot_index).stat_category);
	if (mapped_stat_range == 0xb) {
		skill_value = gm_GetEntitySkill((char*) &SIM_ENTITY(entity_slot_index), 2);
	}
	else if (mapped_stat_range == 0xc) { /* NOLINT(bugprone-branch-clone): keep native branches. */
		skill_value = gm_GetEntitySkill((char*) &SIM_ENTITY(entity_slot_index), 3);
	}
	else if (mapped_stat_range == 0xa) {
		skill_value = gm_GetEntitySkill((char*) &SIM_ENTITY(entity_slot_index), 3);
	}
	else if (mapped_stat_range == 8) {
		skill_value = gm_GetEntitySkill((char*) &SIM_ENTITY(entity_slot_index), 0);
	}
	else if (mapped_stat_range == 9) {
		skill_value = gm_GetEntitySkill((char*) &SIM_ENTITY(entity_slot_index), 4);
	}
	else {
		skill_value = gm_GetEntitySkill((char*) &SIM_ENTITY(entity_slot_index), 1);
	}
	if (!(skill_value > 0.25f)) {
		skill_value = 0.25f;
	}
	base_effort = (float) opposite_stat_index * 16.0f + 72.0f;
	n = (base_effort / (skill_value + 1.0f));
	{
		Time duration_time;
		Time current_time;
		Time zero_time;
		memset(&duration_time, 0, sizeof(duration_time));
		memset(&current_time, 0, sizeof(current_time));
		memset(&zero_time, 0, sizeof(zero_time));

		duration_time.day = ((double) n * 0.041666666666666664);
		duration_time.hour = (int) fmod(n, 24.0);
		if ((float) duration_time.hour > 21.0f) {
			duration_time.day++;
			duration_time.hour = (int) ((float) duration_time.hour - 21.0f + 7.0f);
		}
		else if ((float) duration_time.hour < 7.0f) {
			duration_time.hour += 6;
		}
		d = SIM_ENTITY(entity_slot_index).value_174;
		current_hour = gm_GameTime.b;
		current_time.day = d;
		current_time.hour = current_hour;
		if (gm_CompareGameTime(&current_time, &duration_time) < 0) {
			n = gm_GetElapsedMinutes(&zero_time, &current_time);
			fd = gm_GetElapsedMinutes(&zero_time, &duration_time);
			ratio = n / fd;
			gm_AddTime(&duration_time, gm_GameTime.a * 24 + current_hour, 0, 0);
			gm_AddTime(&duration_time, -current_hour - d * 24, 0, 0);
			*(Time*) completion_time = duration_time;
			return ratio;
		}
	}
	return 1.0f;
}
#endif

#if !defined(REBREW_SERVER)
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
/* clang-format on */
extern int d2_DependencyDiagramFormId;
/* clang-format off */
#include "Develop/Units/d2.v1/d2_dependency_node.h" /* NOLINT(readability-duplicate-include): no second copy in this file; the check misreports the first include after declarations. */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x4c];
	int value_05c;
	int value_060;
	int value_064;
	char pad58[0x1e4 - 0x58];
	int value_1f4;
	char pad1e8[0x2ec - 0x1e8];
} D2_CONTROL_TL;
extern unsigned char* lpObjektePROT;
#endif
/* clang-format off */
#include "Develop/DieGildeAddOn/game/object_prototype.h" /* NOLINT(readability-duplicate-include): no second copy in this file; the check misreports the first include after declarations. */
/* clang-format on */

HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);
#if defined(REBREW_GOLD)
int d2_CreateChildWindow(short, short, short, short, int, int);
int d2_AddElementToWindow(short, short, int, int);
#else
int d2_CreateChildWindow(int, int, int, int, int, int);
int d2_AddElementToWindow(int, int, int, int);
#endif
int d2_CloseWindow(int);
int io_AppendText(char*, ...);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x4f9bc0: addresses read from its body (D18) */
#define ADDR_1038150 ((int) d2_Forms + 0x10)
#define ITEM_STRIDE 0x2bc
#elif defined(REBREW_GOLD)
#define ADDR_1038150 0xfb1030
#define ITEM_STRIDE 0x2ac
#else
#define ADDR_1038150 0x1038150
#define ITEM_STRIDE 0x2bc
#endif
#if defined(REBREW_GOLD)
#define INIT_DEP_WIN(wid)                                                                                              \
	*(short*) ((char*) d2_Windows + (wid) * 0x3c4 + 0x27c) = 0x54;                                                     \
	*(short*) ((char*) d2_Windows + (wid) * 0x3c4 + 0x14) = 1;                                                         \
	*(short*) ((char*) d2_Windows + (wid) * 0x3c4 + 0x16) = 1
#else
#define INIT_DEP_WIN(wid)                                                                                              \
	*(int*) ((char*) d2_Windows + (wid) * 0x3cc + 0x28c) = 0x54;                                                       \
	*(int*) ((char*) d2_Windows + (wid) * 0x3cc + 0x20) = 1;                                                           \
	*(int*) ((char*) d2_Windows + (wid) * 0x3cc + 0x24) = 1
#endif
/* ADDRESS: GOLDTL 0x0050ee80 */
/* ADDRESS: GOLD 0x0050b9f0 */
/* ADDRESS: GOLDDETL 0x004f9bc0 */
/* ADDRESS: GOLDDE 0x0050b9f0 */
void d2_UpdateDependencyDiagram(unsigned char* a, OBJECT_INSTANCE* b)
{
	DEPENDENCY_DIAGRAM_NODE* p;
	HE_ACTION_RECORD* q;
	int i;
	int st;
	int n;
	int v1;
	int windowId;
	int h;
	int k;
	int ia;

	i = 0;
	v1 = *(int*) (ADDR_1038150 + d2_DependencyDiagramFormId * ITEM_STRIDE);
	for (; i < d2_DependencyNodeCount; i++) {
		st = 0;
		if (((OBJECT_PROTOTYPE*) lpObjektePROT)[((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id]
				.kind == 6) {
			if (gm_QueryEntities(
					*(int*) (a + 0x5d),
					1,
					0,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id
				) != 0) {
				st = 1;
				for (q = he_StartHandlungSearch(2, 0, 0xc, 3, *(int*) (a + 1)); q != 0; q = he_fn_Handlung()) {
					if (q->f_b4.s32 == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id) {
						goto set_st3;
					}
				}
			}
			else {
				n = 0;
				if (i > 0) {
					p = (DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes;
					for (k = i; k != 0; p++, k--) {
						if (p->item_id == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_a &&
							(gm_QueryEntities(*(int*) (a + 0x5d), 1, 0, p->item_id) != 0 ||
							 gm_QueryEntities(b->children, 1, 0, p->item_id) != 0) &&
							/* NOLINTNEXTLINE(bugprone-branch-clone): the native code repeats this branch body; merging the branches changes the jump layout */
							*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[p->icon_id].value_060)) == 0) {
							n++;
						}
						else if (
							p->item_id == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_b &&
							(gm_QueryEntities(*(int*) (a + 0x5d), 1, 0, p->item_id) != 0 ||
							 gm_QueryEntities(b->children, 1, 0, p->item_id) != 0) &&
							*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[p->icon_id].value_060)) == 0
						) {
							n++;
						}
					}
				}
				/* NOLINTNEXTLINE(bugprone-branch-clone): the native code repeats this branch body; merging the branches changes the jump layout */
				if (n == 0 && ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_a == 0) {
					st = 2;
				}
				else if (n == 1 && ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_b == 0) {
					st = 2;
				}
				else if (n == 2) {
					st = 2;
				}
			}
		}
		else {
			if (gm_QueryEntities(
					b->children,
					1,
					0,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id
					/* NOLINTNEXTLINE(bugprone-branch-clone): the native code repeats this branch body; merging the branches changes the jump layout */
				) != 0) {
				st = 1;
			}
			else if (
				b->type.u16 == 0xfd && gm_QueryEntities(
										   *(int*) (a + 0x5d),
										   1,
										   0,
										   ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id
									   ) != 0
			) {
				st = 1;
			}
			else {
				n = 0;
				if (i > 0) {
					p = (DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes;
					for (k = i; k != 0; p++, k--) {
						if (p->item_id == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_a &&
							(gm_QueryEntities(*(int*) (a + 0x5d), 1, 0, p->item_id) != 0 ||
							 /* NOLINTNEXTLINE(bugprone-branch-clone): the native code repeats this branch body; merging the branches changes the jump layout */
							 gm_QueryEntities(b->children, 1, 0, p->item_id) != 0)) {
							n++;
						}
						else if (
							p->item_id == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_b &&
							(gm_QueryEntities(*(int*) (a + 0x5d), 1, 0, p->item_id) != 0 ||
							 gm_QueryEntities(b->children, 1, 0, p->item_id) != 0)
						) {
							n++;
						}
					}
				}
				/* NOLINTNEXTLINE(bugprone-branch-clone): the native code repeats this branch body; merging the branches changes the jump layout */
				if (n == 0 && ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_a == 0) {
					st = 2;
				}
				else if (n == 1 && ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_b == 0) {
					st = 2;
				}
				else if (n == 2) {
					st = 2;
				}
				if (st == 2) {
					for (q = he_StartHandlungSearch(2, 0, 2, 3, *(int*) (a + 1)); q != 0; q = he_fn_Handlung()) {
						if (q->f_b0 == b->entity_id.s32 &&
							q->f_ac.u16 == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id) {
							goto set_st3;
						}
					}
				}
			}
		}
		goto skip_st3;
	set_st3:
		st = 3;
	skip_st3:
		if (st != ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].state) {
			if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id != -1) {
				d2_CloseWindow(((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id = -1;
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_ctrl_id = -1;
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id = -1;
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].extra_icon_id = -1;
			}
			if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].label_window_id != -1) {
				d2_CloseWindow(((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].label_window_id);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].label_window_id = -1;
			}
			h = d2_CurrentWindowId;
			if (st == 0) {
				windowId = d2_CreateChildWindow(
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x - 4,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y - 4,
					0x36,
					0x36,
					0x400,
					v1
				);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id = windowId;
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_ctrl_id =
					d2_AddElementToWindow(0, 0, 0x52b, windowId);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id = d2_AddElementToWindow(
					3,
					3,
					0x4fb,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id
				);
			}
			else if (st == 1) {
				windowId = d2_CreateChildWindow(
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x - 4,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y - 4,
					0x36,
					0x36,
					0x400,
					v1
				);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id = windowId;
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_ctrl_id =
					d2_AddElementToWindow(0, 0, 0x529, windowId);
				if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id < 0x2dc) {
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id = d2_AddElementToWindow(
						3,
						3,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id + 0xdf,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id
					);
				}
				else {
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id = d2_AddElementToWindow(
						3,
						3,
						0xdf,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id
					);
				}
				*(&((D2_CONTROL_TL*) d2_Controls)[((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id]
					   .value_064) = 1;
				*(&((D2_CONTROL_TL*) d2_Controls)[((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id]
					   .value_05c) = 1;
				d2_CurrentWindowId = h;
				windowId = d2_CreateChildWindow(
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x - 0x18,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y + 0x32,
					0x60,
					0x11,
					0x4510,
					v1
				);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].label_window_id = windowId;
				INIT_DEP_WIN(windowId);
				if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id < 0x2dc) {
					io_AppendText((char*) (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id * 2 +
										   0x9a8));
				}
			}
			else if (st == 2) {
				windowId = d2_CreateChildWindow(
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x - 4,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y - 4,
					0x36,
					0x36,
					0x400,
					v1
				);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id = windowId;
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_ctrl_id =
					d2_AddElementToWindow(0, 0, 0x52a, windowId);
				if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id < 0x2dc) {
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id = d2_AddElementToWindow(
						3,
						3,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id + 0xdf,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id
					);
				}
				else {
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id = d2_AddElementToWindow(
						3,
						3,
						0xdf,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id
					);
				}
				*(&((D2_CONTROL_TL*) d2_Controls)[((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id]
					   .value_05c) = 1;
				d2_CurrentWindowId = h;
				windowId = d2_CreateChildWindow(
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x - 0x18,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y + 0x32,
					0x60,
					0x11,
					0x4510,
					v1
				);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].label_window_id = windowId;
				INIT_DEP_WIN(windowId);
				if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id < 0x2dc) {
					io_AppendText((char*) (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id * 2 +
										   0x9a8));
				}
			}
			else {
				windowId = d2_CreateChildWindow(
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x - 4,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y - 4,
					0x36,
					0x36,
					0x400,
					v1
				);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id = windowId;
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_ctrl_id =
					d2_AddElementToWindow(0, 0, 0x529, windowId);
				if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id < 0x2dc) {
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id = d2_AddElementToWindow(
						3,
						3,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id + 0xdf,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id
					);
				}
				else {
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id = d2_AddElementToWindow(
						3,
						3,
						0xdf,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id
					);
				}
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].extra_icon_id = d2_AddElementToWindow(
					3,
					3,
					0x4fc,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id
				);
				d2_CurrentWindowId = h;
				windowId = d2_CreateChildWindow(
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x - 0x18,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y + 0x32,
					0x60,
					0x11,
					0x4510,
					v1
				);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].label_window_id = windowId;
				INIT_DEP_WIN(windowId);
				if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id < 0x2dc) {
					io_AppendText((char*) (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id * 2 +
										   0x9a8));
				}
				*(&((D2_CONTROL_TL*) d2_Controls)[((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id]
					   .value_064) = 1;
			}
			d2_CurrentWindowId = h;
			((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].state = st;
		}
		if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].state == 3) {
			ia = 0;
			if (((OBJECT_PROTOTYPE*) lpObjektePROT)[((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id]
					.kind == 6) {
				if (gm_QueryEntities(
						*(int*) (a + 0x5d),
						1,
						0,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id
					) != 0) {
					for (q = he_StartHandlungSearch(2, 0, 0xc, 3, *(int*) (a + 1)); q != 0; q = he_fn_Handlung()) {
						if (q->f_b4.s32 == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id) {
							ia = 1;
							break;
						}
					}
				}
			}
			else {
				for (q = he_StartHandlungSearch(2, 0, 2, 3, *(int*) (a + 1)); q != 0; q = he_fn_Handlung()) {
					if (q->f_b0 == b->entity_id.s32 &&
						q->f_ac.u16 == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id) {
						ia = 1;
						break;
					}
				}
			}
			if (ia == 1) {
				int elapsed;
				float duration;
				elapsed = gm_GetElapsedMinutes((Time*) (((char*) q) + 0x44), (Time*) &gm_GameTime);
				duration = gm_GetElapsedMinutes((Time*) (((char*) q) + 0x44), (Time*) (((char*) q) + 0x52));
				*(float*) (&(
								(D2_CONTROL_TL*) d2_Controls
				)[((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id]
								.value_1f4) = (float) elapsed / duration;
			}
			else {
				*(int*) (&(
							  (D2_CONTROL_TL*) d2_Controls
				)[((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id]
							  .value_1f4) = 0;
			}
		}
	}
}
unsigned char _dpad_7f3b40[960];
unsigned char _dpad_7f3f00[3328];
#endif
