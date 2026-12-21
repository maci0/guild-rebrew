#include "plant.h"

#include "../../Units/Error/error.h"
#include "bk_box.h"

/* The server link requires the legacy CRT aliases for its reference layout. */
#ifndef REBREW_SERVER
#define strnicmp _strnicmp
#define strcmpi _strcmpi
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

PLANT_INFO plt_PlantInfo[4] = {
	{0x1b7, "TANNE", 3, 1, 4},
	{0x1b8, "BUCHE", 5, 1, 4},
	{0x1b9, "EICHE", 5, 2, 8},
	{0, "", 0, 1, 0},
};

/* Finds a record in a linked table by matching type fields.
 * Iterates from base pointer, comparing type1/type2 bytes.
 * Returns pointer to matching record or NULL. */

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

/* Finds a zone record by x/y coordinates. Searches linked
 * records for a matching grid position. Returns record index
 * or -1 if not found. */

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

/* Client-only building-site boxes (TL 0x4bd1e0, after plt_SetPlantMap; discarded). The
 * boxes are the 0x60-byte records ls_LoadBuildingEntityState reads into g_aux_entity_buffer, counted
 * by g_aux_entity_count: a site name and the bounding box of its 3D object. The client compares names
 * with _strnicmp and _strcmpi; strnicmp and strcmpi are their old names. */

/* SIZE 0x50 */
typedef struct BK_VERTEX {
	float p[3];
	char pad[0x44];
} BK_VERTEX;

typedef BK_VERTEX* (*BK_GET_VERTICES)(char* name, char* obj, float* matrix);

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

#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_1002d4f9[895];
unsigned char _dpad_1002d878[280];
unsigned char _dpad_101de468[244];
#endif
