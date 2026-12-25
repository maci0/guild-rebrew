/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d3/d3_gold_scene_lookup.h"
#include "Develop/DieGildeAddOn/game/ambient_animal_slot.h"
#include "Develop/Units/d3/client_scene_transform.h"
#include "Develop/DieGildeAddOn/game/ch_character_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/Units/d3/d3_gold_scene_visit.h"
/* clang-format on */

struct D3_AMBIENT_POINT {
	float x;
	float y;
	float z;
	float w;
};

typedef struct {
	char name[0x20];
	char* list[0x20];
	int n;
} pickctx;

extern char gm_GameTime[];
extern unsigned char d3_GfxDetails;
int gm_GetSeason(char*);
void d3_SelectSceneContext(int, int);
unsigned short gm_RandomMod(unsigned short);
double gm_RandomFloat01(void);
AMBIENT_ANIMAL_SLOT* gm_AllocAmbientAnimalSlot(void);
void gm_DestroyAmbientAnimal(AMBIENT_ANIMAL_SLOT*);
void gm_InitAmbientBirds(AMBIENT_ANIMAL_SLOT*);
void gm_SpawnAmbientCat(AMBIENT_ANIMAL_SLOT*);
void ch_SpawnAmbientDog(AMBIENT_ANIMAL_SLOT*);
void gm_SpawnAmbientSheep(AMBIENT_ANIMAL_SLOT*);
void ch_SpawnAmbientCow(AMBIENT_ANIMAL_SLOT*);
void ch_SpawnAmbientLivestock(AMBIENT_ANIMAL_SLOT*, int);
void anm_UpdateCat(AMBIENT_ANIMAL_SLOT*);
void anm_UpdateSheep(AMBIENT_ANIMAL_SLOT*);
unsigned char* gm_StartFilteredEntitySearch(int, int);
unsigned char* gm_AddObjekt(void);
unsigned char* gm_FindNextFilteredEntity(void);
int gm_CheckEntityType(unsigned char*);
int gm_IsWarehouse(unsigned char*);
void d3_TransformPoint(int, int, void*);
void ch_CreateAction(char*, int, int);
int ch_QueuePlayAnimation(char*, char*, int);
void d3_GridPointToWorld(char*, int, int, float*);
/* SIZE 0xa4 */
int d3_CollectSceneObjectsByName(char*, pickctx*);

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(int scene, int node, int flags, int (*callback)(char*, pickctx*), pickctx* context);
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
char* d3_AcquireModel(char* key, char* val);
void d3_ReleaseModelIfUsed(char*);
void anm_SpawnQueuedAnimals(void);
char* anm_QueueAnimalModel(char*);
#endif

char ch_AmbientLivestockNames[8][32] = {"DOG", "CAT", "BIRD", "COW", "SHEEP", "CHICK", "PIG", "HORSE"};
int gm_ActiveAmbientAnimalCount = 0;
AMBIENT_ANIMAL_SLOT* gm_AmbientAnimals = 0;
int gm_AmbientAnimalRetireCursor = 0;
unsigned int gm_AmbientAnimalSpawnTick = 0;

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
int gm_QueuedAnimalModelCount = 0;
char* gm_QueuedAnimalModels[32];
#endif

/* ADDRESS: GOLDTL 0x004bbd20 */
/* ADDRESS: GOLDDETL 0x004a9c70 */
/* ADDRESS: GOLDDE 0x004bb810 */
void gm_AllocAmbientAnimals(void)
{
	void* p;

	p = m_alloc(0x2480, "anm:animals");
	gm_AmbientAnimals = p;
	gm_ActiveAmbientAnimalCount = 0;
	((AMBIENT_ANIMAL_SLOT*) p)->objekt = 0;
}

/* ADDRESS: GOLDTL 0x004bbd50 */
/* ADDRESS: GOLDDETL 0x004a9ca0 */
/* ADDRESS: GOLD 0x004bb840 */
/* ADDRESS: GOLDDE 0x004bb840 */
void gm_FreeAmbientAnimalSlots(void)
{
	if (gm_AmbientAnimals != 0) {
		m_FreeTracked(gm_AmbientAnimals);
		gm_AmbientAnimals = 0;
	}
}

/* Per-tick driver for the 32 ambient slots: may spawn one, then updates and
   retires the slot at the rotating cursor g_7728ec. */
/* ADDRESS: GOLDTL 0x004bbd70 */
/* ADDRESS: GOLDDETL 0x004a9cc0 */
/* ADDRESS: GOLDDE 0x004bb860 */
void gm_UpdateAmbientAnimals(void)
{
	int saved;
	int season;
	int lim;
	AMBIENT_ANIMAL_SLOT* animal_slot;

	saved = d3_CurrentContextIndex;
	season = gm_GetSeason(gm_GameTime);
	d3_SelectSceneContext(0, 1);
	if (d3_GfxDetails == 0) {
		lim = 0;
	}
	else {
		lim = d3_GfxDetails == 1 ? 0x10 : 0x20;
	}
	if (((unsigned int) gm_GameTicks) > gm_AmbientAnimalSpawnTick + 0x15e) {
		if ((int) gm_RandomMod(lim * 2) - lim > gm_ActiveAmbientAnimalCount && season != 3) {
			animal_slot = gm_AllocAmbientAnimalSlot();
			if (animal_slot != 0) {
				switch (gm_RandomMod(100) > 30 ? gm_RandomMod(5) + 3 : gm_RandomMod(2)) {
				case 1:
					gm_SpawnAmbientCat(animal_slot);
					break;
				case 0:
					ch_SpawnAmbientDog(animal_slot);
					break;
				case 4:
					gm_SpawnAmbientSheep(animal_slot);
					break;
				case 3:
					ch_SpawnAmbientCow(animal_slot);
					break;
				case 6:
					ch_SpawnAmbientLivestock(animal_slot, 6);
					break;
				case 7:
					ch_SpawnAmbientLivestock(animal_slot, 7);
					break;
				}
			}
		}
		gm_AmbientAnimalSpawnTick = ((unsigned int) gm_GameTicks);
	}
	animal_slot = &gm_AmbientAnimals[gm_AmbientAnimalRetireCursor];
	if (animal_slot->objekt != 0) {
		switch (animal_slot->kind) {
		case 0:
		case 1:
			anm_UpdateCat(animal_slot);
			break;
		case 3:
		case 4:
		case 5:
		case 6:
		case 7:
			anm_UpdateSheep(animal_slot);
			break;
		case 2:
			gm_InitAmbientBirds(animal_slot);
			break;
		}
		if (season == 3) {
			gm_AmbientAnimals[gm_AmbientAnimalRetireCursor].done = 1;
		}
		if (((unsigned int) gm_GameTicks) > gm_AmbientAnimals[gm_AmbientAnimalRetireCursor].created_tick + 0x834 &&
			gm_RandomFloat01() > (gm_AmbientAnimals[gm_AmbientAnimalRetireCursor].created_tick + 0x834) /
									 (((unsigned int) gm_GameTicks) -
									  (gm_AmbientAnimals[gm_AmbientAnimalRetireCursor].created_tick + 0x834))) {
			gm_AmbientAnimals[gm_AmbientAnimalRetireCursor].done = 1;
		}
		animal_slot = &gm_AmbientAnimals[gm_AmbientAnimalRetireCursor];
		if (animal_slot->done != 0 &&
#if defined(REBREW_GOLD)
			((*(unsigned char*) (*(char**) (*(char**) (animal_slot->objekt + 0x34) + 0x1ec) + 0x096d) & 0x40) ||
			 season == 3 ||
#else
			((*(unsigned char*) (*(char**) (*(char**) (animal_slot->objekt + 0x34) + 0x1ec) + 0x163d) & 0x40) ||
			 season == 3 ||
#endif
			 gm_ActiveAmbientAnimalCount > lim)) {
			gm_DestroyAmbientAnimal(animal_slot);
		}
	}
	d3_SelectSceneContext(saved, 1);
	gm_AmbientAnimalRetireCursor = (gm_AmbientAnimalRetireCursor + 1) % 32;
}

/* ADDRESS: GOLD 0x004bbb00 */
/* ADDRESS: GOLDTL 0x004bc010 */
/* ADDRESS: GOLDDETL 0x004a9f60 */
/* ADDRESS: GOLDDE 0x004bbb00 */
AMBIENT_ANIMAL_SLOT* gm_AllocAmbientAnimalSlot(void)
{
	int i;

	for (i = 0; i < 32; i++) {
		if (gm_AmbientAnimals[i].objekt == 0) {
			break;
		}
	}
	if (i == 32) {
		return 0;
	}
	gm_ActiveAmbientAnimalCount++;
	gm_AmbientAnimals[i].created_tick = gm_GameTicks;
	return &gm_AmbientAnimals[i];
}

/* ADDRESS: GOLD 0x004bbb50 */
/* ADDRESS: GOLDTL 0x004bc060 */
/* ADDRESS: GOLDDETL 0x004a9fb0 */
/* ADDRESS: GOLDDE 0x004bbb50 */
void gm_DestroyAmbientAnimal(AMBIENT_ANIMAL_SLOT* s)
{
	ch_DestroyCharacter(s->objekt);
	memset(s, 0, sizeof(*s));
	gm_ActiveAmbientAnimalCount--;
}

/* SIZE 0x10 */
/* ADDRESS: GOLDTL 0x004bc090 */
/* ADDRESS: GOLDDETL 0x004a9fe0 */
/* ADDRESS: GOLDDE 0x004bbb80 */
void gm_InitAmbientBirds(AMBIENT_ANIMAL_SLOT* result)
{
	unsigned char* chosen;
	struct D3_AMBIENT_POINT pb;
	struct D3_AMBIENT_POINT pa;
	struct D3_AMBIENT_POINT pts[16];
	unsigned char* ents[256];
	unsigned char* it;
	unsigned char* b;
	unsigned short n;
	unsigned short cnt;
	int i;

	if (result->bird_count != -1) {
		return;
	}
	n = 0;
	for (it = gm_StartFilteredEntitySearch(1, 6); it != 0; it = gm_FindNextFilteredEntity()) {
		if (gm_CheckEntityType(it) == 0 && gm_IsWarehouse(it) == 0 && ((BUILDING_RECORD*) it)->scene_object.s32 != 0) {
			ents[n++] = it;
		}
	}
	chosen = ents[gm_RandomMod(n)];
	d3_TransformPoint(*(int*) (chosen + 0x61), *(int*) (chosen + 0x61) + 0x4c, &pa);
	cnt = 0;
	for (i = 0; i < n; i++) {
		if (cnt >= 0x10) {
			break;
		}
		b = ents[i];
		d3_TransformPoint(*(int*) (b + 0x61), *(int*) (b + 0x61) + 0x4c, &pb);
		if (b != chosen && CompareVector3WithinTolerance((float*) &pa, (float*) &pb, 6000.0f) != 0) {
			pts[cnt++].x = pb.x;
			pts[cnt++].y = pb.y;
			pts[cnt++].z = pb.z;
		}
	}
	result->bird_count = cnt;
}

/* ADDRESS: GOLDDETL 0x004aa130 */
/* ADDRESS: GOLDDE 0x004bbcd0 */
void gm_SpawnAmbientCat(AMBIENT_ANIMAL_SLOT* s)
{
	float v[4];

	if (gm_PickRandomBuildingPoint(v) == 0) {
		return;
	}
	s->objekt = ch_CreateAtPosition("katze_KATZE", v);
	if (s->objekt == 0) {
		return;
	}
	*(float*) (s->objekt + 0x1a0) = 1.0f;
	s->pos[0] = v[0];
	s->pos[1] = v[1];
	s->pos[2] = v[2];
	s->kind = 1;
	*(int*) (s->objekt + 4) = 2;
	(*(D3_OBJECT**) (s->objekt + 0x34))->pick_mask = 0;
	ch_CreateAction(s->objekt, 0x38, 1);
}

/* ADDRESS: GOLDDETL 0x004aa1c0 */
/* ADDRESS: GOLDDE 0x004bbd60 */
void ch_SpawnAmbientDog(AMBIENT_ANIMAL_SLOT* s)
{
	float v[4];

	if (gm_PickRandomBuildingPoint(v) == 0) {
		return;
	}
	s->objekt = ch_CreateAtPosition("hund_HUND", v);
	if (s->objekt == 0) {
		return;
	}
	*(float*) (s->objekt + 0x1a0) = 1.0f;
	s->pos[0] = v[0];
	s->pos[1] = v[1];
	s->pos[2] = v[2];
	s->kind = 0;
	*(int*) (s->objekt + 4) = 2;
	(*(D3_OBJECT**) (s->objekt + 0x34))->pick_mask = 0;
	ch_CreateAction(s->objekt, 0x38, 1);
}

/* ADDRESS: GOLDDETL 0x004aa240 */
/* ADDRESS: GOLDDE 0x004bbde0 */
void gm_SpawnAmbientSheep(AMBIENT_ANIMAL_SLOT* s)
{
	float v[4];
	char* o;

	o = d3_PickRandomSceneObjectByName("dummy_SHEEP");
	if (o == 0) {
		return;
	}
	d3_TransformPoint(o, o + 0x4c, v);
	s->objekt = ch_CreateAtPosition("schaf_SCHAF", v);
	if (s->objekt == 0) {
		return;
	}
	*(float*) (s->objekt + 0x1a0) = 1.5f;
	s->pos[0] = v[0];
	s->pos[1] = v[1];
	s->pos[2] = v[2];
	s->kind = 4;
	*(int*) (s->objekt + 4) = 2;
	(*(D3_OBJECT**) (s->objekt + 0x34))->pick_mask = 0;
	ch_CreateAction(s->objekt, 0x38, 1);
}

/* ADDRESS: GOLDDETL 0x004aa2d0 */
/* ADDRESS: GOLDDE 0x004bbe70 */
void ch_SpawnAmbientCow(AMBIENT_ANIMAL_SLOT* s)
{
	float v[4];
	char* o;

	o = d3_PickRandomSceneObjectByName("dummy_COW");
	if (o == 0) {
		return;
	}
	d3_TransformPoint(o, o + 0x4c, v);
	s->objekt = ch_CreateAtPosition("kuh_KUH", v);
	if (s->objekt == 0) {
		return;
	}
	*(float*) (s->objekt + 0x1a0) = 1.5f;
	s->pos[0] = v[0];
	s->pos[1] = v[1];
	s->pos[2] = v[2];
	s->kind = 3;
	*(int*) (s->objekt + 4) = 2;
	(*(D3_OBJECT**) (s->objekt + 0x34))->pick_mask = 0;
	ch_CreateAction(s->objekt, 0x38, 1);
}

/* ADDRESS: GOLD 0x004bbf00 */
/* ADDRESS: GOLDTL 0x004bc410 */
/* ADDRESS: GOLDDETL 0x004aa360 */
/* ADDRESS: GOLDDE 0x004bbf00 */
void ch_SpawnAmbientLivestock(AMBIENT_ANIMAL_SLOT* entry, int kind)
{
	float pos[4];
	char buf[0x80];
	char* ent;
	char* obj;

	sprintf(buf, "dummy_%s", ch_AmbientLivestockNames[kind]);
	ent = d3_PickRandomSceneObjectByName(buf);
	if (ent == 0) {
		return;
	}
	d3_TransformPoint(ent, ent + 0x4c, pos);
	if (kind == 3) {
		strcpy(buf, "kuh_KUH");
	}
	else if (kind == 7) {
		strcpy(buf, "pferd_PFERD");
	}
	else if (kind == 6) {
		strcpy(buf, "schwein_SCHWEIN");
	}
	obj = ch_CreateAtPosition(buf, pos);
	entry->objekt = obj;
	if (obj != 0) {
		((CH_CHARACTER_RECORD*) obj)->f_1a0 = 1.0f;
		entry->pos[0] = pos[0];
		entry->pos[1] = pos[1];
		entry->pos[2] = pos[2];
		entry->kind = kind;
		*(int*) (entry->objekt + 4) = 2;
		(*(D3_OBJECT**) (entry->objekt + 0x34))->pick_mask = 0;
		ch_CreateAction(entry->objekt, 0x38, 1);
	}
}

/* ADDRESS: GOLD 0x004bc030 */
/* ADDRESS: GOLDTL 0x004bc540 */
/* ADDRESS: GOLDDETL 0x004aa490 */
/* ADDRESS: GOLDDE 0x004bc030 */
void anm_UpdateCat(AMBIENT_ANIMAL_SLOT* state)
{
	int x;
	int g;
	int y;
	int z;
	float pts[8][4];
	float* pt;
	int n;
	char* o;

	if (*(int*) (state->objekt + 0x128) != 0) {
		return;
	}
	if (gm_RandomMod(0x64) > 0x1e) {
		if (state->kind == 0) {
			if (gm_RandomMod(0x64) > 0x32) {
				ch_QueuePlayAnimation(state->objekt, "bewegung/stehen", gm_RandomMod(3) + 1);
			}
			else {
				ch_QueuePlayAnimation(state->objekt, "bewegung/bellen", gm_RandomMod(3) + 1);
			}
		}
		else {
			ch_QueuePlayAnimation(state->objekt, "bewegung/stehen", gm_RandomMod(3) + 1);
		}
		return;
	}
	g = *(int*) (((char*) d3_ActiveScene) + 0xb0);
	n = gm_RandomMod(3) + 1;
	n = ch_GenerateNearbyWalkablePoints((float*) state->pos, n, pts[0]);
	if (n <= 0) {
		return;
	}
	for (pt = pts[0]; n != 0; n--, pt += 4) {
		if (d3sm_3D2SuperMap(g, pt, &x, &y, &z) != 0) {
			o = ((char* (*)(char*, int, int, int, int) ) ch_CreateAction)(state->objekt, 0x2d, x, y, 0);
			strcpy(o + 0x70, "anm_UpdateCat");
		}
	}
}

/* ADDRESS: GOLD 0x004bc1a0 */
/* ADDRESS: GOLDTL 0x004bc6b0 */
/* ADDRESS: GOLDDETL 0x004aa600 */
/* ADDRESS: GOLDDE 0x004bc1a0 */
void anm_UpdateSheep(AMBIENT_ANIMAL_SLOT* state)
{
	int x;
	int g;
	int y;
	int z;
	float pts[8][4];
	float* pt;
	int n;
	char* o;

	if (*(int*) (state->objekt + 0x128) != 0) {
		return;
	}
	if (gm_RandomMod(0x64) > 0x14) {
		if (gm_RandomMod(0x64) > 0x32) {
			ch_QueuePlayAnimation(state->objekt, "bewegung/stehen", gm_RandomMod(3) + 1);
		}
		else {
			ch_QueuePlayAnimation(state->objekt, "bewegung/fressen", gm_RandomMod(3) + 1);
		}
		return;
	}
	g = *(int*) (((char*) d3_ActiveScene) + 0xb0);
	n = gm_RandomMod(3) + 1;
	n = ch_GenerateNearbyWalkablePoints((float*) state->pos, n, pts[0]);
	if (n <= 0) {
		return;
	}
	for (pt = pts[0]; n != 0; n--, pt += 4) {
		if (d3sm_3D2SuperMap(g, pt, &x, &y, &z) != 0) {
			o = ((char* (*)(char*, int, int, int, int) ) ch_CreateAction)(state->objekt, 0x2d, x, y, 0);
			strcpy(o + 0x70, "anm_UpdateSheep");
		}
	}
}

#if !defined(REBREW_GOLD)
#define d3_FindSceneObject ((char* (*)(int, int, int, char*) ) d3_FindSceneObject)
#endif
/* ADDRESS: GOLDDETL 0x004aa740 */
/* ADDRESS: GOLDDE 0x004bc2e0 */
int gm_PickRandomBuildingPoint(float* out)
{
	char* list[0x100];
	unsigned short n;
	char* e;
	char* r;

	n = 0;
	for (e = gm_StartFilteredEntitySearch(1, 6); e != 0; e = gm_FindNextFilteredEntity()) {
		if (gm_CheckEntityType(e) == 0 && gm_IsWarehouse(e) == 0 && *(int*) (e + 0x61) != 0) {
			list[n++] = e;
		}
	}
	e = list[gm_RandomMod(n)];
	r = d3_FindSceneObject(*(int*) (e + 0x61), 0x300, 0, "dummy_TUER");
	if (r != 0) {
		d3_TransformPoint(r, r + 0x4c, out);
	}
	else {
		e = *(char**) (e + 0x61);
		d3_TransformPoint(e, e + 0x4c, out);
	}
	return 1;
}
#if !defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif

/* ADDRESS: GOLDTL 0x004bc8a0 */
/* ADDRESS: GOLDDETL 0x004aa7f0 */
/* ADDRESS: GOLDDE 0x004bc390 */
int ch_GenerateNearbyWalkablePoints(float* position, int count, float* out)
{
	int ny;
	int y;
	int x;
	int z;
	int nx;
	int idx;
	char* grid;

	grid = *(char**) (((char*) d3_ActiveScene) + 0xb0);
	d3sm_3D2SuperMap(grid, position, &x, &y, &z);
	for (idx = 0; idx < count; idx++) {
		nx = gm_RandomMod(10) + x - 4;
		ny = gm_RandomMod(10) + y - 4;
		if (*(int*) (grid + 0x20) - 2 < nx) {
			nx = *(int*) (grid + 0x20) - 2;
		}
		if (nx < 2) {
			nx = 2;
		}
		if (*(int*) (grid + 0x20) - 2 < ny) {
			ny = *(int*) (grid + 0x20) - 2;
		}
		if (ny < 2) {
			ny = 2;
		}
		if (ch_FindWalkableCell(grid, position, position, nx, ny, &nx, &ny, 0x258, 0) != 0) {
			d3_GridPointToWorld(grid, nx, ny, out + idx * 4);
		}
		else {
			d3_GridPointToWorld(grid, x, y, out + idx * 4);
		}
	}
	return count;
}

/* SIZE 0xa4 */
/* ADDRESS: GOLDDETL 0x004aa910 */
/* ADDRESS: GOLDDE 0x004bc4b0 */
int d3_CollectSceneObjectsByName(char* name, pickctx* c)
{
	if (strcmp(name, c->name) == 0) {
		c->list[c->n] = name;
		c->n++;
	}
	return c->n < 0x20;
}

/* ADDRESS: GOLDDETL 0x004aa980 */
/* ADDRESS: GOLDDE 0x004bc520 */
char* d3_PickRandomSceneObjectByName(char* name)
{
	pickctx c;

	c.n = 0;
	strcpy(c.name, name);
	d3_VisitSceneObjects(d3_ActiveScene, 0, 0x380, d3_CollectSceneObjectsByName, &c);
	if (c.n == 0) {
		return 0;
	}
	return c.list[((unsigned short (*)(int)) gm_RandomMod)(c.n)];
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004bcab0 */
char* anm_QueueAnimalModel(char* name)
{
	gm_QueuedAnimalModels[gm_QueuedAnimalModelCount++] = d3_AcquireModel(name, name);
	return gm_QueuedAnimalModels[gm_QueuedAnimalModelCount - 1];
}

/* ADDRESS: GOLDTL 0x004bcae0 */
void anm_SpawnQueuedAnimals(void)
{
	int i;

	for (i = 0; i < gm_QueuedAnimalModelCount; i++) {
		if (gm_QueuedAnimalModels[i] != 0) {
			d3_ReleaseModelIfUsed(gm_QueuedAnimalModels[i]);
		}
		gm_QueuedAnimalModels[i] = 0;
	}
}

/* ADDRESS: GOLDTL 0x004bcb20 */
void anm_QueueDefaultAnimalModels(void)
{
	if (gm_QueuedAnimalModelCount != 0) {
		anm_SpawnQueuedAnimals();
	}
	anm_QueueAnimalModel("hund_HUND");
	anm_QueueAnimalModel("katze_KATZE");
	anm_QueueAnimalModel("kuh_KUH");
	anm_QueueAnimalModel("pferd_PFERD");
	anm_QueueAnimalModel("schaf_SCHAF");
	anm_QueueAnimalModel("pferd_PFERD");
	anm_QueueAnimalModel("schwein_SCHWEIN");
}

#endif
