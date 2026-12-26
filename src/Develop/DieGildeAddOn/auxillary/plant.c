/* clang-format off */

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#include <stdlib.h>
#endif
#include "Develop/DieGildeAddOn/auxillary/plant.h"
#include "Develop/Units/Error/error.h"
#include "Develop/DieGildeAddOn/auxillary/bk_box.h"

#if !defined(REBREW_SERVER)
#include "Develop/DieGildeAddOn/game/plant_info.h"
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d3/d3_object.h"
#include <stdio.h>
#include <math.h>
#include <string.h>
#include "Develop/Units/d3/client_scene_transform.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#endif
/* clang-format on */

#if defined(REBREW_GOLD)
#define FLOOR_GRID 0x90 /* grid origin and axis vectors in the floor record */
#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
#define FLOOR_GRID 0x50
#endif

#if !defined(REBREW_SERVER)
/* Loads the 3D object named by the plant info record, appends the caller's object name and places
 * it on the placement cell's two axes. */
#define ADDR_6B8300 ((int) &d3_CurrentFloor)
#define SUPERMAP ((SupermapContext*) &rd_SupermapScenePtr)
#endif

/* Plant records (TANNE, BUCHE, EICHE) and a zero-id terminator, walked by
 * plt_FindPlantInfo.  A struct object 8-aligns this TU's .data, which the
 * reference shows (four zero bytes at 0x1002d874). */
/* SIZE 0x46 */
typedef struct {
	unsigned short id;                  /* +0x00 */
	char name[0x40];                    /* +0x02 */
	unsigned char footprint_width;      /* +0x42 */
	unsigned char growth_stage_divisor; /* +0x43 */
	unsigned short f44;                 /* +0x44 */
} PLANT_INFO;

/* Client-only building-site boxes (TL 0x4bd1e0, after plt_SetPlantMap; discarded). The
 * boxes are the 0x60-byte records ls_LoadBuildingEntityState reads into g_aux_entity_buffer, counted
 * by g_aux_entity_count: a site name and the bounding box of its 3D object. */
/* SIZE 0x50 */
typedef struct BK_VERTEX {
	float p[3];
	char pad[0x44];
} BK_VERTEX;

typedef BK_VERTEX* (*BK_GET_VERTICES)(char* name, char* obj, float* matrix);

#if !defined(REBREW_SERVER)
typedef struct PLANT_SLOT {
	int slot_id;
	char pad4[4];
	unsigned char map_x;
	unsigned char map_y;
	unsigned short id;
	unsigned char footprint_width;
	char state;
	char pad_e[2];
	int owner;
	void* object;
} PLANT_SLOT;

typedef struct {
	char pad0[0xa];
	unsigned short id;
	char padc;
	char state;
	char pade[6];
	void* obj;
} plt_UpdatePlantStages_Entry;

typedef struct {
	char pad0[0xd];
	unsigned char state;
	char padE[0x6];
	void* obj;
} D3_PFLANZEN_MAP_ENTRY;

typedef struct {
	char pad0[0xd];
	unsigned char state;
	char padE[0x6];
	void* obj;
} SUBTREE_SLOT_ENTRY;

#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* SIZE 0x60 */
/* SIZE 0x50 */
typedef struct BoxVtx {
	float p[3];
	char padc[0x44];
} BoxVtx;

typedef BoxVtx* (*BoxFn)(char* name, char* obj, float* m);

#endif

#if !defined(REBREW_SERVER)
/* One map cell (stride 0x1c). */
typedef struct SupermapCell {
	int kind;
	int unknown_04[6];
} SupermapCell;

/* The path-search context that starts at rd_SupermapScenePtr. */
typedef struct SupermapContext {
	int* scene;
	char* map;
	int nodeKindB;
	int nodeKindA;
	unsigned char subpath[0x800];
	int pathLength;
	unsigned char path[0x800];
	int subpathLength;
} SupermapContext;

/* The walkability map: size x size cells, row by row. */
typedef struct {
	int type;
	int rest[6];
} AI_WALK_CELL;

typedef struct {
	char pad00[0x20];
	int size;
	AI_WALK_CELL* cells;
} AI_WALK_MAP;

#endif

#if !defined(REBREW_SERVER)
extern char s_7e1ae0[];
int d3_LoadObjectFile(char* path, void* stream, char* parent);
extern void d3_SetNodePosition(void*, float*);
void d3_SetSubtreeVisible(void*, int);
extern int* rd_SupermapSceneSource;
extern char d3_Universes[];
char* d3sm_CreateMap(int* floor, int n, int mode);
int lc_GetBauplatzPrefix(int key, char* out);
int d3_TransformPoint(char* object, char* pos, float* result);
char d3_VisitSceneObjects(char* scene, char* node, unsigned int flags, char (*cb)(char*, char*), char* ctx);
int d3_CollectUnusedSceneObjects(int, int*);
#endif

#if defined(REBREW_GOLD)
void d3_ShowPflanzenMapEntries(void* entries);
#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
void d3_ShowPflanzenMapEntries(D3_PFLANZEN_MAP_ENTRY* tab);
#endif

PLANT_INFO plt_PlantInfo[4] = {
	{0x1b7, "TANNE", 3, 1, 4},
	{0x1b8, "BUCHE", 5, 1, 4},
	{0x1b9, "EICHE", 5, 2, 8},
	{0, "", 0, 1, 0},
};

#if !defined(REBREW_SERVER)
int plt_NextPlantSlotId = 0;
BK_BOX* g_aux_entity_buffer;
int* rd_SupermapScenePtr;
#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
char* rd_SupermapPathMap;
int rd_SupermapNodeKindB;
int rd_SupermapNodeKindA;
unsigned char rd_SupermapScratchBuf[2048];
int rd_SupermapPathLength;
unsigned char rd_SupermapPathOutputBuf[2048];
int rd_SupermapSubpathLength;
#endif

/* Finds the record with matching type1/type2 bytes in a linked table, starting at the base pointer.
 * Returns the record or NULL. */
/* Checks if a zone is available for planting. Validates
 * the zone record, checks plant capacity, and verifies
 * the zone type matches the requested plant type. */
/* ADDRESS: SERVER 0x10014ee0 */
/* ADDRESS: GOLD 0x004bc5a0 */
/* ADDRESS: GOLDTL 0x004bcb80 */
/* ADDRESS: GOLDDETL 0x004aaa00 */
/* ADDRESS: SERVERDE 0x100139a0 */
/* ADDRESS: GOLDDE 0x004bc5a0 */
char* plt_FindPlantInfo(int key)
{
	unsigned int idx;

	idx = 0;
	while (*(unsigned short*) ((char*) &plt_PlantInfo + idx * 0x46) != 0) {
		if ((int) *(unsigned short*) ((char*) &plt_PlantInfo + idx * 0x46) == key) {
			return (char*) &plt_PlantInfo + idx * 0x46;
		}
		idx++;
	}
	return 0;
}

/* ADDRESS: SERVER 0x10014f30 */
/* ADDRESS: GOLD 0x004bc5f0 */
/* ADDRESS: GOLDTL 0x004bcbd0 */
/* ADDRESS: GOLDDETL 0x004aaa50 */
/* ADDRESS: SERVERDE 0x100139f0 */
/* ADDRESS: GOLDDE 0x004bc5f0 */
char* plt_FindRecord(char* base, unsigned int type1, unsigned int type2)
{
	int i;
	char* record_cursor;
	unsigned char marker;

	i = 0;
	record_cursor = base + 9;
	marker = 0xff;
	while (i < 0x40) {
		if ((unsigned char) record_cursor[-1] == type1 && (unsigned char) record_cursor[0] == type2 &&
			record_cursor[4] != (char) marker) {
			return base + i * 0x18;
		}
		i++;
		record_cursor += 0x18;
	}
	return (char*) 0;
}

/* Client-only plant-record lookups (the Gold T&L client's plant order).  No
 * server function calls them, so /OPT:REF discards them. */
/* ADDRESS: GOLD 0x004bc640 */
/* ADDRESS: GOLDTL 0x004bcc20 */
/* ADDRESS: GOLDDETL 0x004aaaa0 */
/* ADDRESS: GOLDDE 0x004bc640 */
char* plt_FindRecordByOwner(char* base, int owner)
{
	char* p;
	int i;

	for (i = 0, p = base + 0x14; i < 0x40; i++, p += 0x18) {
		if (p[-7] != (char) 0xff && *(int*) p == owner) {
			return base + i * 0x18;
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x004bc670 */
/* ADDRESS: GOLDTL 0x004bcc50 */
/* ADDRESS: GOLDDETL 0x004aaad0 */
/* ADDRESS: GOLDDE 0x004bc670 */
char* plt_FindRecordById(char* base, int id)
{
	char* p;
	int i;

	for (i = 0, p = base; i < 0x40; i++, p += 0x18) {
		if (p[0xd] != (char) 0xff && *(int*) p == id) {
			return base + i * 0x18;
		}
	}
	return 0;
}

/* ADDRESS: SERVER 0x10014f80 */
/* ADDRESS: GOLD 0x004bc6a0 */
/* ADDRESS: GOLDTL 0x004bcc80 */
/* ADDRESS: GOLDDETL 0x004aab00 */
/* ADDRESS: SERVERDE 0x10013a40 */
/* ADDRESS: GOLDDE 0x004bc6a0 */
int plt_FindCoveringPlant(char* base, int map_x, int map_y)
{
	int i;
	char* rec;
	int half_width;
	i = 0;
	rec = base + 8;
	while (i < 64) {
		if (*(rec + 5) == (char) 0xff) {
			goto next;
		}
		half_width = (signed char) *(rec + 4) / 2;
		if (map_x < (int) (unsigned char) *rec - half_width) {
			goto next;
		}
		if (map_x > (int) (unsigned char) *rec + half_width) {
			goto next;
		}
		if (map_y < (int) (unsigned char) *(rec + 1) - half_width) {
			goto next;
		}
		if (map_y <= (int) (unsigned char) *(rec + 1) + half_width) {
			return (int) (base + i * 24);
		}
	next:
		i++;
		rec += 24;
	}
	return 0;
}

/* Finds a zone record by x/y grid position in the linked records. Returns the record index, or -1 if not found. */
/* ADDRESS: SERVER 0x10014ff0 */
/* ADDRESS: GOLD 0x004bc710 */
/* ADDRESS: GOLDTL 0x004bccf0 */
/* ADDRESS: GOLDDETL 0x004aab70 */
/* ADDRESS: SERVERDE 0x10013ab0 */
/* ADDRESS: GOLDDE 0x004bc710 */
int plt_CheckZoneAvailability(int zone_table, unsigned int map_x, unsigned int map_y, int footprint_width)
{
	int i;
	int j;
	int found_free;
	char* zone_cursor;

	found_free = 0;
	i = 0;
	zone_cursor = (char*) (zone_table + 8);
	while (i < 0x40) {
		if (*(signed char*) (zone_cursor + 5) == (char) 0xff) {
			found_free = 1;
		}
		else if ((unsigned char) *zone_cursor == map_x && (unsigned char) *(zone_cursor + 1) == map_y) {
			return 0;
		}
		i++;
		zone_cursor += 0x18;
	}
	if (found_free == 0) {
		return 0;
	}
	for (j = 0; j < footprint_width; j++) {
		for (i = 0; i < footprint_width; i++) {
			if (plt_FindCoveringPlant(
					(char*) zone_table,
					map_x + i - footprint_width / 2,
					map_y + j - footprint_width / 2
				)) {
				return 0;
			}
		}
	}
	return 1;
}

#if defined(REBREW_SERVER)
/* Sets/updates a plant map entry. Creates or modifies a
 * zone record with the specified plant type and coordinates.
 * Returns the record pointer on success. */
/* ADDRESS: SERVER 0x100150a0 */
/* ADDRESS: SERVERDE 0x10013b60 */
int plt_SetPlantMap(int zone_table, unsigned int map_x, unsigned int map_y, int plant_id, int extra)
{
	char* map;
	char* rec;
	char* record_cursor;
	int i;
	unsigned char marker;

	map = (char*) plt_FindPlantInfo(plant_id);
	if (zone_table == 0) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\auxillary\\plant.c",
			0x83,
			"plt_SetPlantMap(): Map is not alloced or PlantInfo not found...",
			1
		);
		return 0;
	}
	marker = 0xff;
	i = 0;
	record_cursor = (char*) zone_table + 9;
	while (i < 0x40) {
		if ((unsigned char) record_cursor[-1] == map_x && (unsigned char) record_cursor[0] == map_y &&
			record_cursor[4] != (char) marker) {
			goto apply;
		}
		i++;
		record_cursor += 0x18;
	}
#if defined(REBREW_SERVERDE)
	i = 0;
	record_cursor = (char*) zone_table + 0xd;
	for (;;) {
		if (i >= 0x40) {
			return 0;
		}
		if (record_cursor[0] == (char) marker) {
			goto store_new;
		}
		i++;
		record_cursor += 0x18;
	}
#else
	i = 0;
	record_cursor = (char*) zone_table + 0xd;
	while (i < 0x40) {
		if (record_cursor[0] == (char) marker) {
			goto store_new;
		}
		i++;
		record_cursor += 0x18;
	}
#endif
	LogMessageInternal(
		"D:\\Develop\\DieGildeAddOn\\auxillary\\plant.c",
		0x9b,
		"plt_SetPlantMap(): Could not find map-entry!",
		1
	);
	return 0;
store_new:
	*(int*) ((char*) zone_table + i * 24) = plt_NextDynamicMapEntryId;
	plt_NextDynamicMapEntryId++;
apply:
	rec = (char*) zone_table + i * 24;
	*(short*) (rec + 0xa) = (short) plant_id;
	if (extra != 0) {
		goto set_xy;
	}
	*(int*) (rec + 0x10) = -1;
	if (plant_id != 0) {
		*(char*) (rec + 0xd) = 1;
	}
	else {
		*(char*) (rec + 0xd) = 0xff;
	}
set_xy:
	*(char*) (rec + 8) = (char) map_x;
	*(char*) (rec + 9) = (char) map_y;
	if (map != 0) {
		*(char*) (rec + 0xc) = *(char*) (map + 0x42);
	}
	else {
		*(char*) (rec + 0xc) = 0;
	}
	return (int) rec;
}

/* Adds the box of a building-site object (name "bk_..." or "!bk_...") to the cache once. */
char rd_AddBKBox(char* name)
{
	extern int strnicmp(const char* a, const char* b, unsigned int n);
	extern int strcmpi(const char* a, const char* b);
	extern void* realloc(void* p, unsigned int size);
	float m[16];
	BK_VERTEX* v;
	char* d;
	char* obj;
	int i;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\auxillary\\plant.c", 290, "rd_AddBKBox(): enter", 1);
	if (strnicmp(name, "bk_", 3) != 0 && strnicmp(name, "!bk_", 4) != 0) {
		return 1;
	}
	for (i = 0; i < g_aux_entity_count; i++) {
		if (strcmpi(name, ((BK_BOX*) g_aux_entity_buffer)[i].name) == 0) {
			return 1;
		}
	}
	obj = *(char**) (name + 0x1cc);
	m[1] = m[2] = m[3] = m[4] = m[6] = m[7] = m[8] = m[9] = m[11] = m[12] = m[13] = m[14] = 0.0f;
	m[0] = m[5] = m[10] = m[15] = 1.0f;
	v = (*(BK_GET_VERTICES*) (*(char**) (obj + 0x318) + 0x1f0))(name, obj, m);
	g_aux_entity_buffer = realloc((void*) g_aux_entity_buffer, (g_aux_entity_count + 1) * sizeof(BK_BOX));
	d = ((BK_BOX*) g_aux_entity_buffer)[g_aux_entity_count].name;
	while ((*d++ = *name++) != 0) {
	}
	((BK_BOX*) g_aux_entity_buffer)[g_aux_entity_count].lo[0] = v->p[0];
	((BK_BOX*) g_aux_entity_buffer)[g_aux_entity_count].lo[1] = v->p[1];
	((BK_BOX*) g_aux_entity_buffer)[g_aux_entity_count].lo[2] = v->p[2];
	((BK_BOX*) g_aux_entity_buffer)[g_aux_entity_count].hi[0] = v->p[0];
	((BK_BOX*) g_aux_entity_buffer)[g_aux_entity_count].hi[1] = v->p[1];
	((BK_BOX*) g_aux_entity_buffer)[g_aux_entity_count].hi[2] = v->p[2];
	for (i = 1; i < 8; i++) {
		((BK_BOX*) g_aux_entity_buffer)[g_aux_entity_count].lo[0] =
			v[i].p[0] < ((BK_BOX*) g_aux_entity_buffer)[g_aux_entity_count].lo[0]
				? v[i].p[0]
				: ((BK_BOX*) g_aux_entity_buffer)[g_aux_entity_count].lo[0];
		((BK_BOX*) g_aux_entity_buffer)[g_aux_entity_count].lo[1] =
			v[i].p[1] < ((BK_BOX*) g_aux_entity_buffer)[g_aux_entity_count].lo[1]
				? v[i].p[1]
				: ((BK_BOX*) g_aux_entity_buffer)[g_aux_entity_count].lo[1];
		((BK_BOX*) g_aux_entity_buffer)[g_aux_entity_count].lo[2] =
			v[i].p[2] < ((BK_BOX*) g_aux_entity_buffer)[g_aux_entity_count].lo[2]
				? v[i].p[2]
				: ((BK_BOX*) g_aux_entity_buffer)[g_aux_entity_count].lo[2];
		((BK_BOX*) g_aux_entity_buffer)[g_aux_entity_count].hi[0] =
			v[i].p[0] > ((BK_BOX*) g_aux_entity_buffer)[g_aux_entity_count].hi[0]
				? v[i].p[0]
				: ((BK_BOX*) g_aux_entity_buffer)[g_aux_entity_count].hi[0];
		((BK_BOX*) g_aux_entity_buffer)[g_aux_entity_count].hi[1] =
			v[i].p[1] > ((BK_BOX*) g_aux_entity_buffer)[g_aux_entity_count].hi[1]
				? v[i].p[1]
				: ((BK_BOX*) g_aux_entity_buffer)[g_aux_entity_count].hi[1];
		((BK_BOX*) g_aux_entity_buffer)[g_aux_entity_count].hi[2] =
			v[i].p[2] > ((BK_BOX*) g_aux_entity_buffer)[g_aux_entity_count].hi[2]
				? v[i].p[2]
				: ((BK_BOX*) g_aux_entity_buffer)[g_aux_entity_count].hi[2];
	}
	g_aux_entity_count++;
	return 1;
}

/* Returns the cached box of a building site, or 0 (TL 0x4bdf40). */
BK_BOX* plt_LookupBauplatzBox(char* name)
{
	extern int strcmpi(const char* a, const char* b);
	extern int sprintf(char* buf, const char* fmt, ...);
	char buf[0x40];
	int i;

	for (i = 0; i < g_aux_entity_count; i++) {
		if (strcmpi(name, ((BK_BOX*) g_aux_entity_buffer)[i].name) == 0) {
			return &((BK_BOX*) g_aux_entity_buffer)[i];
		}
	}
	sprintf(buf, "rd_GetBKSize(): Unbekannter Bauplatz '%s'", name);
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\auxillary\\plant.c", 358, buf, 1);
	return 0;
}
#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x004bc7c0 */
/* ADDRESS: GOLDTL 0x004bcda0 */
/* ADDRESS: GOLDDETL 0x004aac20 */
/* ADDRESS: GOLDDE 0x004bc7c0 */
char* plt_SetPlantMapSlot(void* tab, unsigned int map_x, unsigned int map_y, int id, unsigned int mode)
{
	PLANT_SLOT* table;
	PLANT_SLOT* slot;
	char* info;
	char* cursor;
	int i;

	info = plt_FindPlantInfo(id);
	table = tab;
	i = 0;
	if (table != 0) {
		for (slot = table; i < 0x40; i++, slot++) {
			if ((unsigned int) slot->map_x != map_x) {
				continue;
			}
			if ((unsigned int) slot->map_y != map_y) {
				continue;
			}
			if (slot->state == (char) 0xff) {
				continue;
			}
			goto selected;
		}
		{
			i = 0;
			cursor = (char*) table + 13;
			do {
				if (*cursor == (char) 0xff) {
					break;
				}
				i++;
				cursor += sizeof(PLANT_SLOT);
				if (i >= 0x40) {
					return 0;
				}
			} while (i < 0x40);
			table[i].slot_id = plt_NextPlantSlotId;
			plt_NextPlantSlotId += 1;
		}
	selected:
		slot = &table[i];
		slot->id = id;
		if (mode == 0) {
			slot->owner = -1;
			if (id != 0) {
				slot->state = 1;
			}
			else {
				slot->state = 0xff;
				if (slot->object != 0) {
					d3_DestroyObject(slot->object);
					slot->object = 0;
				}
			}
		}
		else {
			if (slot->object != 0) {
				d3_DestroyObject(slot->object);
				slot->object = 0;
			}
			init_SetPflanzenMap((char*) slot, mode);
		}
		slot->map_x = map_x;
		slot->map_y = map_y;
		if (info != 0) {
			slot->footprint_width = ((PLANT_INFO_VIEW*) info)->footprint_width.u8;
			return (char*) slot;
		}
		slot->footprint_width = 0;
		i = (int) slot;
	}
	return (char*) i;
}

/* ADDRESS: GOLDTL 0x004bceb0 */
/* ADDRESS: GOLD 0x004bc8d0 */
/* ADDRESS: GOLDDETL 0x004aad30 */
/* ADDRESS: GOLDDE 0x004bc8d0 */
void plt_UpdatePlantStages(void* entries)
{
	plt_UpdatePlantStages_Entry* tab = entries;
	unsigned char* plant_info;
	int i;
	int id;
	char growth;

	for (i = 0; i < 64; i++) {
		if (tab[i].state != -1) {
			if (tab[i].obj != 0) {
				d3_DestroyObject((tab[i].obj));
				tab[i].obj = 0;
			}
			id = tab[i].id;
			plant_info = (unsigned char*) plt_FindPlantInfo(id);
			if (plant_info == 0) {
				plant_info = (unsigned char*) plt_FindPlantInfo(id);
			}
			growth = tab[i].state;
			if (growth < plant_info[0x44]) {
				tab[i].state = growth + 1;
			}
		}
	}
	d3_ShowPflanzenMapEntries(tab);
}

/* ADDRESS: GOLDTL 0x004bcf20 */
/* ADDRESS: GOLD 0x004bc940 */
/* ADDRESS: GOLDDE 0x004bc940 */
/* ADDRESS: GOLDDETL 0x004aada0 */
void init_SetPflanzenMap(char* slot, int mode)
{
	char model_path[256];
	char text_buffer[256];
	float pos[4];
	char* info;
	char* obj;
	char* mat;
	int axis_value;
	int growth_stage;

	info = plt_FindPlantInfo(*(unsigned short*) (slot + 0xa));
	if (mode == 0) {
		growth_stage = *(signed char*) (slot + 0xd) / (unsigned char) info[0x43];
		if (growth_stage < 1) {
			growth_stage = 1;
		}
		sprintf(model_path, "%svegetation/*pfl_%s_0%i.ogr", s_7e1ae0, info + 2, growth_stage);
	}
	else {
		growth_stage = *(signed char*) (slot + 0xd) / (unsigned char) info[0x43];
		if (growth_stage < 1) {
			growth_stage = 1;
		}
		sprintf(model_path, "%svegetation/*pfl_%s_0%i_FALL.ogr", s_7e1ae0, info + 2, growth_stage);
	}
	obj = ((void* (*)(char*, int, int) ) d3_LoadObjectFile)(model_path, 0, 0);
	if (obj == NULL) {
		sprintf(text_buffer, "init_SetPflanzenMap(): Could not load 3D-Objekt-roup '%s'...", model_path);
		ReportMessage(text_buffer);
		return;
	}
	*(char**) (slot + 0x14) = obj;
	sprintf(text_buffer, "_ID%i", *(int*) slot);
	strcat(obj, text_buffer);
	((D3_OBJECT*) obj)->pick_mask = 1;
	mat = (char*) *(int*) ADDR_6B8300;
	if (mat != NULL) {
		pos[0] = *(float*) (mat + FLOOR_GRID);
		pos[1] = *(float*) (mat + FLOOR_GRID + 0x4);
		pos[2] = *(float*) (mat + FLOOR_GRID + 0x8);
		axis_value = (unsigned char) slot[8];
		pos[0] = pos[0] + (axis_value * *(float*) (mat + FLOOR_GRID + 0x10));
		pos[1] += (axis_value * *(float*) (mat + FLOOR_GRID + 0x14));
		pos[2] += (axis_value * *(float*) (mat + FLOOR_GRID + 0x18));
		axis_value = (unsigned char) slot[9];
		pos[0] += (axis_value * *(float*) (mat + FLOOR_GRID + 0x20));
		pos[1] = (axis_value * *(float*) (mat + FLOOR_GRID + 0x24)) + pos[1];
		pos[2] += (axis_value * *(float*) (mat + FLOOR_GRID + 0x28));
		axis_value =
			*(unsigned char*) (*(int*) mat * (unsigned char) slot[9] + *(int*) (mat + 0x10) + (unsigned char) slot[8]);
		pos[0] += (axis_value * *(float*) (mat + FLOOR_GRID + 0x30));
		axis_value =
			*(unsigned char*) (*(int*) mat * (unsigned char) slot[9] + *(int*) (mat + 0x10) + (unsigned char) slot[8]);
		pos[1] += (axis_value * *(float*) (mat + FLOOR_GRID + 0x34));
		axis_value =
			*(unsigned char*) (*(int*) mat * (unsigned char) slot[9] + *(int*) (mat + 0x10) + (unsigned char) slot[8]);
		pos[2] += (axis_value * *(float*) (mat + FLOOR_GRID + 0x38));
		d3_SetNodePosition(obj, pos);
	}
#ifdef REBREW_GOLD
	d3_UpdateObjectHierarchyLighting(obj);
#endif
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004bcb90 */
/* ADDRESS: GOLDDE 0x004bcb90 */
void d3_ShowPflanzenMapEntries(void* entries)
{
	D3_PFLANZEN_MAP_ENTRY* tab = (D3_PFLANZEN_MAP_ENTRY*) entries;
	int i;

	if (tab != 0) {
		for (i = 0; i < 64; i++) {
			if (tab[i].state != 0xff) {
				if (tab[i].obj == 0) {
					init_SetPflanzenMap(&tab[i], tab[i].obj);
					if (tab[i].obj == 0) {
						continue;
					}
				}
				d3_SetSubtreeVisible(tab[i].obj, 1);
			}
		}
	}
}

#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004bd150 */
/* ADDRESS: GOLDDETL 0x004aafd0 */
void d3_ShowPflanzenMapEntries(D3_PFLANZEN_MAP_ENTRY* tab)
{
	int i;

	if (tab != 0) {
		for (i = 0; i < 64; i++) {
			if (tab[i].state != 0xff) {
				if (tab[i].obj == 0) {
					init_SetPflanzenMap(&tab[i], tab[i].obj);
					if (tab[i].obj == 0) {
						continue;
					}
				}
				d3_SetSubtreeVisible(tab[i].obj, 1);
			}
		}
	}
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004bd1a0 */
/* ADDRESS: GOLDDETL 0x004ab020 */
/* ADDRESS: GOLDDE 0x004bcbe0 */
void d3_HideSubtreeEntries(SUBTREE_SLOT_ENTRY* slots)
{
	int i;

	if (slots != 0) {
		for (i = 0; i < 64; i++) {
			if (slots[i].state != 0xff && slots[i].obj != 0) {
				d3_SetSubtreeVisible(slots[i].obj, 0);
			}
		}
	}
}

#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004bd1e0 */
char d3_CollectBkBoundingBox(char* name)
{
	float m[16];
	BoxVtx* v;
	char* d;
	char* obj;
	int i;

	if (strnicmp(name, "bk_", 3) != 0 && strnicmp(name, "!bk_", 4) != 0) {
		return 1;
	}
	for (i = 0; i < g_aux_entity_count; i++) {
		if (strcmpi(name, g_aux_entity_buffer[i].name) == 0) {
			return 1;
		}
	}
	obj = *(char**) (name + 0x1cc);
	m[1] = m[2] = m[3] = m[4] = m[6] = m[7] = m[8] = m[9] = m[11] = m[12] = m[13] = m[14] = 0.0f;
	m[0] = m[5] = m[10] = m[15] = 1.0f;
	v = (*(BoxFn*) (*(char**) (obj + 0x318) + 0x1f0))(name, obj, m);
	g_aux_entity_buffer = realloc(g_aux_entity_buffer, (g_aux_entity_count + 1) * sizeof(BK_BOX));
	d = g_aux_entity_buffer[g_aux_entity_count].name;
	strcpy(d, name);
	g_aux_entity_buffer[g_aux_entity_count].lo[0] = v->p[0];
	g_aux_entity_buffer[g_aux_entity_count].lo[1] = v->p[1];
	g_aux_entity_buffer[g_aux_entity_count].lo[2] = v->p[2];
	g_aux_entity_buffer[g_aux_entity_count].hi[0] = v->p[0];
	g_aux_entity_buffer[g_aux_entity_count].hi[1] = v->p[1];
	g_aux_entity_buffer[g_aux_entity_count].hi[2] = v->p[2];
	for (i = 1; i < 8; i++) {
		g_aux_entity_buffer[g_aux_entity_count].lo[0] =
			(double) v[i].p[0] < (double) g_aux_entity_buffer[g_aux_entity_count].lo[0]
				? v[i].p[0]
				: g_aux_entity_buffer[g_aux_entity_count].lo[0];
		g_aux_entity_buffer[g_aux_entity_count].lo[1] =
			(double) v[i].p[1] < (double) g_aux_entity_buffer[g_aux_entity_count].lo[1]
				? v[i].p[1]
				: g_aux_entity_buffer[g_aux_entity_count].lo[1];
		g_aux_entity_buffer[g_aux_entity_count].lo[2] =
			(double) v[i].p[2] < (double) g_aux_entity_buffer[g_aux_entity_count].lo[2]
				? v[i].p[2]
				: g_aux_entity_buffer[g_aux_entity_count].lo[2];
		g_aux_entity_buffer[g_aux_entity_count].hi[0] =
			(double) v[i].p[0] > (double) g_aux_entity_buffer[g_aux_entity_count].hi[0]
				? v[i].p[0]
				: g_aux_entity_buffer[g_aux_entity_count].hi[0];
		g_aux_entity_buffer[g_aux_entity_count].hi[1] =
			(double) v[i].p[1] > (double) g_aux_entity_buffer[g_aux_entity_count].hi[1]
				? v[i].p[1]
				: g_aux_entity_buffer[g_aux_entity_count].hi[1];
		g_aux_entity_buffer[g_aux_entity_count].hi[2] =
			(double) v[i].p[2] > (double) g_aux_entity_buffer[g_aux_entity_count].hi[2]
				? (*(2 + v[i].p))
				: (*(2 + g_aux_entity_buffer[g_aux_entity_count].hi));
	}
	g_aux_entity_count++;
	return 1;
}

#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004bd4e0 */
/* ADDRESS: GOLDDETL 0x004ab060 */
/* ADDRESS: GOLDDE 0x004bcc20 */
/* ADDRESS: GOLD 0x004bcc20 */
int rd_ConnectBuildingToSupermap(int sceneObjectArg, int typeIdArg)
{
	char name[0x40];
	char ctx[0x54];

	int j;
	int i;
	float step;
	float px;
	float pz;
	float t;
	float pos[4];
	float ox2;
	float oy2;
	float oy1;
	float dx;
	float dy;
	float ox1;
	int count;
	int k;
	char* box;
	char* map;
	char* dst;
	char* p;
	char c;
	int n;
	int d;

	SUPERMAP->scene = rd_SupermapSceneSource;
	if (rd_SupermapSceneSource == 0) {
		return 0;
	}
	SUPERMAP->map = d3sm_CreateMap(rd_SupermapSceneSource, *rd_SupermapSceneSource, 2);
	if (SUPERMAP->map == 0) {
		return 0;
	}
	SUPERMAP->nodeKindA = -1;
	SUPERMAP->nodeKindB = -1;
	for (k = 0; k < 8; k++) {
#if defined(REBREW_GOLD)
		strcpy(name, (char*) SUPERMAP->scene + 0x1a64 + k * 0x40);
#else
		strcpy(name, (char*) SUPERMAP->scene + 0x7e24 + k * 0x40);
#endif
		strupr(name);
		if (strstr(name, "EINFACHER_WEG") != 0) {
			SUPERMAP->nodeKindB = k;
		}
		if (strstr(name, "PRUNK_WEG") != 0) {
			SUPERMAP->nodeKindA = k;
		}
	}
	if (SUPERMAP->nodeKindA == -1) {
		SUPERMAP->nodeKindA = 1;
	}
	if (SUPERMAP->nodeKindB == -1) {
		SUPERMAP->nodeKindB = 2;
	}
	rd_AddUnusedBauplatzToSupermap((int) &rd_SupermapScenePtr);
	if (lc_GetBauplatzPrefix(typeIdArg, ctx) == 0) {
		d3sm_Destroy(SUPERMAP->map);
		return 0;
	}
	pos[0] = 0.0f;
	pos[1] = 0.0f;
	pos[2] = 0.0f;
	d3_TransformToWorldSpace((char*) sceneObjectArg, pos, (float*) (ctx + 0x40));
	*(int*) (ctx + 0x50) = 0;
	d3_VisitSceneObjects((char*) d3_ActiveScene, 0, 0x180, d3_MatchObjectByNameAndPos, ctx);
	if (*(int*) (ctx + 0x50) == 0) {
		d3sm_Destroy(SUPERMAP->map);
		return 0;
	}
	box = rd_GetBKSize(*(char**) (ctx + 0x50));
	if (box == 0) {
		d3sm_Destroy(SUPERMAP->map);
		return 0;
	}
#if defined(REBREW_GOLD)
	t = *(float*) (SUPERMAP->scene + 0x28) + *(float*) (box + 0x40);
#else
	t = *(float*) (SUPERMAP->scene + 0x18) + *(float*) (box + 0x40);
#endif
	pos[0] = t;
	t = *(float*) (box + 0x44);
	pos[1] = t;
#if defined(REBREW_GOLD)
	t = *(float*) (SUPERMAP->scene + 0x2e) + *(float*) (box + 0x48);
#else
	t = *(float*) (SUPERMAP->scene + 0x1e) + *(float*) (box + 0x48);
#endif
	pos[2] = t;
	rd_ProjectWorldToSupermap(&oy1, &ox1, pos, *(char**) (ctx + 0x50), (char**) &rd_SupermapScenePtr);
#if defined(REBREW_GOLD)
	t = *(float*) (box + 0x50) - *(float*) (SUPERMAP->scene + 0x28);
#else
	t = *(float*) (box + 0x50) - *(float*) (SUPERMAP->scene + 0x18);
#endif
	pos[0] = t;
	t = *(float*) (box + 0x44);
	pos[1] = t;
#if defined(REBREW_GOLD)
	t = *(float*) (SUPERMAP->scene + 0x2e) + *(float*) (box + 0x48);
#else
	t = *(float*) (SUPERMAP->scene + 0x1e) + *(float*) (box + 0x48);
#endif
	pos[2] = t;
	rd_ProjectWorldToSupermap(&oy2, &ox2, pos, *(char**) (ctx + 0x50), (char**) &rd_SupermapScenePtr);
	if (ai_FindPathFromNearestWalkable((int) &rd_SupermapScenePtr, oy1, ox1, -1, -1) == 0) {
		d3sm_Destroy(SUPERMAP->map);
		return 0;
	}
	memcpy(SUPERMAP->path, SUPERMAP->subpath, 0x800);
	SUPERMAP->pathLength = SUPERMAP->subpathLength;
	if (ai_FindPathFromNearestWalkable((int) &rd_SupermapScenePtr, oy2, ox2, -1, -1) == 0) {
		d3sm_Destroy(SUPERMAP->map);
		return 0;
	}
	if (SUPERMAP->pathLength > SUPERMAP->subpathLength) {
		if (SUPERMAP->pathLength >= 5) {
			memcpy(SUPERMAP->path, SUPERMAP->subpath, 0x800);
			SUPERMAP->pathLength = SUPERMAP->subpathLength;
		}
		else {
			memcpy(&SUPERMAP->path[SUPERMAP->pathLength * 2], SUPERMAP->subpath, 0x800);
			SUPERMAP->pathLength += SUPERMAP->subpathLength;
		}
	}
	else if (SUPERMAP->pathLength < 5) {
		memcpy(&SUPERMAP->path[SUPERMAP->pathLength * 2], SUPERMAP->subpath, 0x800);
		SUPERMAP->pathLength += SUPERMAP->subpathLength;
	}
	dy = oy2 - oy1;
	dx = ox2 - ox1;
	if (fabs(dy) > fabs(dx)) {
		dx = dx / fabs(dy);
		step = (dy > 0.0f) ? 1.0f : -1.0f;
		px = oy1;
		pz = ox1;
		while ((int) px != (int) oy2) {
			SUPERMAP->path[SUPERMAP->pathLength * 2] = (unsigned char) px;
			SUPERMAP->path[SUPERMAP->pathLength * 2 + 1] = (unsigned char) pz;
			SUPERMAP->pathLength++;
			(*(SupermapCell**) (SUPERMAP->map + 0x24))[(int) pz * *SUPERMAP->scene + (int) px].kind = 6;
			px += step;
			pz += dx;
		}
	}
	else {
		dy = dy / fabs(dx);
		step = (dx > 0.0f) ? 1.0f : -1.0f;
		px = oy1;
		pz = ox1;
		while ((int) pz != (int) ox2) {
			SUPERMAP->path[SUPERMAP->pathLength * 2] = (unsigned char) px;
			SUPERMAP->path[SUPERMAP->pathLength * 2 + 1] = (unsigned char) pz;
			SUPERMAP->pathLength++;
			(*(SupermapCell**) (SUPERMAP->map + 0x24))[(int) pz * *SUPERMAP->scene + (int) px].kind = 6;
			px += dy;
			pz += step;
		}
	}
	dst = d3_FindSceneObject((char*) sceneObjectArg, 0x100, 0, "dummy_TUER");
	if (dst == 0) {
		dst = (char*) sceneObjectArg;
	}
	d3_TransformPoint(dst, dst + 0x4c, pos);
	if (d3sm_3D2SuperMap((float*) SUPERMAP->map, pos, &i, &j, 0) == 0) {
		d3sm_Destroy(SUPERMAP->map);
		return 0;
	}
	if (ai_FindPathFromNearestWalkable((int) &rd_SupermapScenePtr, i, j, -1, -1) == 0) {
		d3sm_Destroy(SUPERMAP->map);
		return 0;
	}
	{
		d3sm_Destroy(SUPERMAP->map);
		if (d2_CityMapWidth >= 0x780) {
			for (n = 0; n < SUPERMAP->pathLength; n++) {
				*(*(char**) (SUPERMAP->scene + 5) + (unsigned int) SUPERMAP->path[n * 2 + 1] * *SUPERMAP->scene +
				  (unsigned int) SUPERMAP->path[n * 2]) = (unsigned char) SUPERMAP->nodeKindB;
			}
			for (n = 0; n < SUPERMAP->subpathLength; n++) {
				*(*(char**) (SUPERMAP->scene + 5) + (unsigned int) SUPERMAP->subpath[n * 2 + 1] * *SUPERMAP->scene +
				  (unsigned int) SUPERMAP->subpath[n * 2]) = (unsigned char) SUPERMAP->nodeKindB;
			}
		}
		else {
			n = 0;
			if (SUPERMAP->pathLength > 0) {
				p = (char*) SUPERMAP->path;
				do {
					for (d = -1; d < 2; d++) {
						for (count = -1; count < 2; count++) {
							map = *(char**) (SUPERMAP->scene + 5);
							*(map + ((unsigned int) (unsigned char) p[1] + d) * *SUPERMAP->scene +
							  (unsigned int) (unsigned char) p[0] + count) = (unsigned char) SUPERMAP->nodeKindB;
						}
					}
					n++;
					p += 2;
				} while (n < SUPERMAP->pathLength);
			}
			n = 0;
			if (SUPERMAP->subpathLength > 0) {
				p = (char*) SUPERMAP->subpath;
				do {
					for (d = -1; d < 2; d++) {
						for (count = -1; count < 2; count++) {
							map = *(char**) (SUPERMAP->scene + 5);
							*(map + ((unsigned int) (unsigned char) p[1] + d) * *SUPERMAP->scene +
							  (unsigned int) (unsigned char) p[0] + count) = (unsigned char) SUPERMAP->nodeKindB;
						}
					}
					n++;
					p += 2;
				} while (n < SUPERMAP->subpathLength);
			}
		}
#if defined(REBREW_GOLD)
		if ((d3_Universes[0x3d8] & 2) == 0) {
			d3_BuildFloorGeometry((int*) SUPERMAP->scene);
		}
#else
		if ((d3_Universes[0x3d8] & 2) == 0) {
			d3_FloorGeometryDirty = 1;
		}
#endif
		return 1;
	}
}

/* Picks the nearest walkable cell to (x, y) when no grid index was supplied. */
/* ADDRESS: GOLDTL 0x004bdbe0 */
/* ADDRESS: GOLDDETL 0x004ab760 */
/* ADDRESS: GOLDDE 0x004bd340 */
int ai_FindPathFromNearestWalkable(int obj, int x, int y, int i, int j)
{
	AI_WALK_MAP* map;
	int row;
	int col;
	int dx;
	int dy;
	float d;
	float best;

	if (i < 0 || j < 0) {
		map = *(AI_WALK_MAP**) (obj + 4);
		best = map->size * map->size * 2;
		i = -1;
		j = -1;
		for (row = 0; row < map->size; row++) {
			for (col = 0; col < map->size; col++) {
				if (map->cells[row * map->size + col].type == 6 || map->cells[row * map->size + col].type == 0xb) {
					dx = col - x;
					dy = row - y;
					if ((d = dx * dx + dy * dy) < best) {
						best = d;
						i = col;
						j = row;
					}
				}
			}
		}
	}
	if (i >= 0 && j >= 0) {
		*(int*) (obj + 0x1014) = 0;
		*(int*) (obj + 0x1018) = 0x400;
		*(int*) (obj + 0x101c) = obj + 0x10;
		return FindPath((void*) (obj + 0x1014), *(char**) (obj + 4), x, y, i, j, 3) != 0xffff;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004bdd40 */
/* ADDRESS: GOLDDETL 0x004ab8c0 */
/* ADDRESS: GOLDDE 0x004bd4a0 */
void rd_AddUnusedBauplatzToSupermap(int ctx)
{
	int list[256];
	int n;
	int i;

	memset(list, 0, sizeof(list));
	n = d3_CollectUnusedSceneObjects(0, list);
	if (n != 0) {
		for (i = 0; i < n; i++) {
			if (list[i] != 0) {
				rd_AllBauplatzToSupermap((char**) ctx, (char*) list[i]);
			}
		}
	}
}

/* ADDRESS: GOLDTL 0x004bdda0 */
/* ADDRESS: GOLDDETL 0x004ab920 */
/* ADDRESS: GOLDDE 0x004bd500 */
void rd_AllBauplatzToSupermap(char** context, char* object)
{
	char msg[0x40];
	float corner[4];
	float points[8];
	float* box;
	float t;

	box = (float*) rd_GetBKSize(object);
	if (box == 0) {
		sprintf(msg, "rd_AllBauplatzToSupermap(): Unbekannter Bauplatz '%s'", object);
		return;
	}
	t = box[0x10];
	corner[0] = t;
	t = box[0x11];
	corner[1] = t;
	t = box[0x12];
	corner[2] = t;
	rd_ProjectWorldToSupermap(&points[0], &points[1], corner, object, context);
	t = box[0x14];
	corner[0] = t;
	t = box[0x11];
	corner[1] = t;
	t = box[0x12];
	corner[2] = t;
	rd_ProjectWorldToSupermap(&points[2], &points[3], corner, object, context);
	t = box[0x14];
	corner[0] = t;
	t = box[0x11];
	corner[1] = t;
	t = box[0x16];
	corner[2] = t;
	rd_ProjectWorldToSupermap(&points[4], &points[5], corner, object, context);
	t = box[0x10];
	corner[0] = t;
	t = box[0x11];
	corner[1] = t;
	t = box[0x16];
	corner[2] = t;
	rd_ProjectWorldToSupermap(&points[6], &points[7], corner, object, context);
	rd_FillSupermapQuad(context, points, 0xff, 0);
}

/* ADDRESS: GOLDDETL 0x004aba30 */
/* ADDRESS: GOLDDE 0x004bd610 */
char d3_MatchObjectByNameAndPos(char* e, char* obj)
{
	float v[4];

	if (strnicmp(e, obj, strlen(obj)) == 0 || strnicmp(e + 1, obj, strlen(obj)) == 0) {
		d3_TransformPoint(e, e + 0x4c, v);
		if (CompareVector3WithinTolerance((float*) (obj + 0x40), v, 100.0f) != 0) {
			*(char**) (obj + 0x50) = e;
			return 0;
		}
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x004abac0 */
/* ADDRESS: GOLDDE 0x004bd6a0 */
char* rd_GetBKSize(char* name)
{
	char buf[0x40];
	int i;

	for (i = 0; i < g_aux_entity_count; i++) {
		if (strcmpi(name, (char*) g_aux_entity_buffer + i * 0x60) == 0) {
			return (char*) g_aux_entity_buffer + i * 0x60;
		}
	}
	sprintf(buf, "rd_GetBKSize(): Unbekannter Bauplatz '%s'", name);
	return 0;
}

/* ADDRESS: GOLD 0x004bd710 */
/* ADDRESS: GOLDTL 0x004bdfb0 */
/* ADDRESS: GOLDDETL 0x004abb30 */
/* ADDRESS: GOLDDE 0x004bd710 */
void rd_ProjectWorldToSupermap(float* ox, float* oy, float* position, char* object, char** ctx)
{
	float v[4];

	d3_TransformToWorldSpace(object, position, v);
#ifdef REBREW_GOLD
	*ox = (v[0] - *(float*) (*ctx + 0x90)) / *(float*) (*ctx + 0xa0);
	*oy = (v[2] - *(float*) (*ctx + 0x98)) / *(float*) (*ctx + 0xb8);
#else
	*ox = (v[0] - *(float*) (*ctx + 0x50)) / *(float*) (*ctx + 0x60);
	*oy = (v[2] - *(float*) (*ctx + 0x58)) / *(float*) (*ctx + 0x78);
#endif
}

/* ADDRESS: GOLDTL 0x004be000 */
/* ADDRESS: GOLDDETL 0x004abb80 */
/* ADDRESS: GOLDDE 0x004bd760 */
void rd_FillSupermapQuad(char** context, float* points, unsigned char byte_value, int record_value)
{
	float x0;
	float y0;
	float x1;
	float y1;
	float dx0;
	float dy0;
	float dx1;
	float dy1;
	float length0;
	float length1;
	float scale;
	float inner_scale;
	float x;
	float y;
	float dx;
	float dy;
	int count;
	int across;
	int i;
	int j;

	x0 = points[0];
	y0 = points[1];
	dx0 = points[2] - points[0];
	dy0 = points[3] - points[1];
	length0 = dx0 * dx0 + dy0 * dy0;
	x1 = points[6];
	y1 = points[7];
	dx1 = points[4] - points[6];
	dy1 = points[5] - points[7];
	length1 = dx1 * dx1 + dy1 * dy1;
	count = (int) (sqrt(length0 > length1 ? length0 : length1) + 0.9) * 2;
	if (count < 1) {
		count = 1;
	}
	scale = 1.0f / count;
	dx0 *= scale;
	dy0 *= scale;
	dx1 *= scale;
	dy1 *= scale;
	for (i = 0; i < count; i++) {
		x = x0;
		y = y0;
		dx = x1 - x0;
		dy = y1 - y0;
		across = (int) (sqrt(dx * dx + dy * dy) + 0.9) * 2;
		if (across < 1) {
			across = 1;
		}
		inner_scale = 1.0f / across;
		dx *= inner_scale;
		dy *= inner_scale;
		for (j = 0; j < across; j++) {
			if (byte_value != 0xff) {
				(*(unsigned char**) (context[0] + 0x14))[(int) y * *(int*) context[0] + (int) x] = byte_value;
			}
			if (record_value != 0xff) {
				*(int*) (*(char**) (context[1] + 0x24) + ((int) y * *(int*) context[0] + (int) x) * 0x1c) =
					record_value;
			}
			x += dx;
			y += dy;
		}
		x0 += dx0;
		y0 += dy0;
		x1 += dx1;
		y1 += dy1;
	}
}

#endif
