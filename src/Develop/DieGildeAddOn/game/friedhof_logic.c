#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Error/error.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/net/net.h"
#include "entity.h"
#include "rebrew_globals.h"
#include "rebrew_types.h"

/* The servers link these constants by name; the clients hold them as literals. */
#if !defined(REBREW_SERVER)
#define g_const_42_0 42.0f
#endif

extern const int g_field_worker_count_wt0[4];

extern const int g_field_worker_count_wt1[4];

extern const int g_field_worker_count_wt2[4];

extern const int g_field_worker_count_wt3[4];

/* ADDRESS: GOLDDETL 0x004dd6c0 */
/* ADDRESS: SERVERDE 0x1000f350 */
/* ADDRESS: GOLDDE 0x004ef4f0 */
int gv_CheckSlotActive(void* slot, int type)
{
	if (type == 0) {
		if (*(int*) ((char*) slot + 8) != 0 && *(unsigned char*) ((char*) slot + 0x18) != 0) {
			return 1;
		}
		return 0;
	}
	if (type == 1) {
		if (*(int*) ((char*) slot + 0xc) != 0 && *(unsigned char*) ((char*) slot + 0x19) != 0) {
			return 1;
		}
		return 0;
	}
	if (type == 2) {
		if (*(int*) ((char*) slot + 0x10) != 0 && *(unsigned char*) ((char*) slot + 0x1a) != 0) {
			return 1;
		}
		return 0;
	}
	if (type == 3) {
		if (*(int*) ((char*) slot + 0x14) != 0 && *(unsigned char*) ((char*) slot + 0x1b) != 0) {
			return 1;
		}
		return 0;
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x004dd740 */
/* ADDRESS: SERVERDE 0x1000f3d0 */
/* ADDRESS: GOLDDE 0x004ef570 */
void* gv_GetSlotEntry(void* worker, int worktype, unsigned char job)
{
	if (*(int*) ((char*) worker + 4) < 1 || *(int*) ((char*) worker + 4) > 3) {
		return 0;
	}
	if (worktype == 0) {
		if (!gv_CheckSlotActive(worker, 0)) {
			return 0;
		}
		if (*(int*) ((char*) worker + 4) == 1 && job >= 8) {
			return 0;
		}
		if (*(int*) ((char*) worker + 4) == 2 && job >= 0xc) {
			return 0;
		}
		if (*(int*) ((char*) worker + 4) == 3 && job >= 0x10) {
			return 0;
		}
		return (char*) *(void**) ((char*) worker + 8) + (unsigned int) job * 20;
	}
	if (worktype == 1) {
		if (!gv_CheckSlotActive(worker, 1)) {
			return 0;
		}
		if (*(int*) ((char*) worker + 4) == 1 && job >= 4) {
			return 0;
		}
		if (*(int*) ((char*) worker + 4) == 2 && job >= 6) {
			return 0;
		}
		if (*(int*) ((char*) worker + 4) == 3 && job >= 8) {
			return 0;
		}
		return (char*) *(void**) ((char*) worker + 0xc) + (unsigned int) job * 20;
	}
	if (worktype == 2) {
		if (!gv_CheckSlotActive(worker, 2)) {
			return 0;
		}
		if (*(int*) ((char*) worker + 4) == 1) {
			return 0;
		}
		if (*(int*) ((char*) worker + 4) == 2 && job >= 2) {
			return 0;
		}
		if (*(int*) ((char*) worker + 4) == 3 && job >= 4) {
			return 0;
		}
		return (char*) *(void**) ((char*) worker + 0x10) + (unsigned int) job * 20;
	}
	if (worktype == 3) {
		if (!gv_CheckSlotActive(worker, 3)) {
			return 0;
		}
		if (*(int*) ((char*) worker + 4) == 1 || *(int*) ((char*) worker + 4) == 2) {
			return 0;
		}
		if (*(int*) ((char*) worker + 4) == 3 && job >= 2) {
			return 0;
		}
		return (char*) *(void**) ((char*) worker + 0x14) + (unsigned int) job * 20;
	}
	return 0;
}

/* Slot helpers.  Except for gv_eval_SlotFrei no server function calls them, so
 * /OPT:REF discards them in the servers; their absolute fixups still count toward
 * LINK's .reloc reservation. */

/* Index of a 20-byte entry within the owner's array for its kind
 * (owner + 8 + kind * 4 holds the four array bases); -1 for other kinds. */
/* ADDRESS: GOLDTL 0x004f1790 */
/* ADDRESS: GOLD 0x004ef6b0 */
/* ADDRESS: GOLDDETL 0x004dd880 */
/* ADDRESS: GOLDDE 0x004ef6b0 */
int gm_GetEntitySlotIndex(int owner, void* item)
{
	if (*(int*) item == 0) {
		return ((int) item - *(int*) (owner + 8)) / 20;
	}
	if (*(int*) item == 1) {
		return ((int) item - *(int*) (owner + 0xc)) / 20;
	}
	if (*(int*) item == 2) {
		return ((int) item - *(int*) (owner + 0x10)) / 20;
	}
	if (*(int*) item == 3) {
		return ((int) item - *(int*) (owner + 0x14)) / 20;
	}
	return -1;
}

/* ADDRESS: GOLDTL 0x004f17f0 */
/* ADDRESS: GOLD 0x004ef710 */
/* ADDRESS: GOLDDETL 0x004dd8e0 */
/* ADDRESS: GOLDDE 0x004ef710 */
int gv_MatchEntityGraveyardSlot(void* entity_record, void* grave_slot)
{
	unsigned short entity_slot_index;

	entity_slot_index = *(unsigned short*) ((char*) entity_record + 0x50);
	if (*(unsigned short*) ((char*) grave_slot + 8) == entity_slot_index && entity_slot_index != 0x7fff) {
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004f1820 */
/* ADDRESS: GOLD 0x004ef740 */
/* ADDRESS: GOLDDETL 0x004dd910 */
/* ADDRESS: GOLDDE 0x004ef740 */
int gm_SameEntityId(int* wanted, int* entry)
{
	return entry[1] == wanted[1];
}

/* gv_eval_SlotFrei -- 14 bytes at 0x10010700, between this function and
 * gv_FindSlotEntryFiltered, in the same translation unit in the reference.  The 7
 * bytes of `nop` that separate the two are msvc6's 16-byte intra-section
 * function alignment.
 *
 * It is a filter CALLBACK, not an unreferenced helper.  An earlier version of
 * this comment said "no caller", which was wrong: it has three, none of them a
 * `call` instruction, because all three pass its ADDRESS as the fourth argument
 * of gv_FindSlotEntryFiltered -- gv_SpawnEntities.c:41, gv_HireProductionWorker.c:55
 * and gv_MoveSlotEntry.c:121.  That is also why the catalogue has no name for it
 * and why the callee invokes it indirectly:
 *
 *     if (((int (__cdecl*) (void*, void*)) filter)(filter_arg, cursor)) { ... }
 *
 * The contract is therefore the callee's: `filter(arg, entry)` returns non-zero
 * to accept `entry`.  This one accepts an entry whose owner id is -1, i.e. one
 * with no owner assigned.
 *
 * Named for that.  `_eval_` is this tree's predicate idiom
 * (`gm_eval_SlotVoll`, `gm_eval_ObjektBesitzer`); German `frei` parallels that
 * name's `Voll`, and the +4 field is the owner id -- gv_ReplaceProductionWorker
 * tests the same dword with `!= -1` before resolving it through
 * gm_ResolveEntityById and storing it into `slot + 4`. */

/* ADDRESS: SERVERDE 0x1000f510 */
int gv_eval_SlotFrei(void* unused, int* entry)
{
	(void) unused;
	return *(int*) ((char*) entry + 4) == -1;
}

#if !defined(REBREW_SERVER)
/* The clients' own gv_eval_SlotFrei. */
/* ADDRESS: GOLDTL 0x004f1840 */
/* ADDRESS: GOLD 0x004ef760 */
/* ADDRESS: GOLDDETL 0x004dd930 */
/* ADDRESS: GOLDDE 0x004ef760 */
int gv_IsGraveSlotFree(int unused, char* slot)
{
	return *(int*) (slot + 4) == -1;
}
#endif

/* ADDRESS: GOLDTL 0x004f1850 */
/* ADDRESS: GOLD 0x004ef770 */
/* ADDRESS: GOLDDETL 0x004dd940 */
/* ADDRESS: GOLDDE 0x004ef770 */
int gm_IsSlotEntryValid(int a1, char* slot_entry)
{
	return *(int*) (slot_entry + 4) != -1;
}

/* Reports whether one of the slot's 0x44-byte worker records is in use. */
/* ADDRESS: GOLDTL 0x004f1860 */
int gm_HasActiveCandidateSlot(void* unused, int* slot)
{
	int worker_index;
	int worker_count;
	int* worker;

	(void) unused;
	worker_index = 0;
	worker_count = gv_GraveWorkerEntryCapacityByType[*slot];
	if (worker_count <= 0) {
		return 0;
	}
	worker = (int*) slot[4];
	do {
		if (*worker != -1) {
			return 1;
		}
		worker_index++;
		worker += 0x11;
	} while (worker_index < worker_count);
	return 0;
}

/* ADDRESS: GOLDTL 0x004f1890 */
/* ADDRESS: GOLD 0x004ef780 */
/* ADDRESS: GOLDDETL 0x004dd950 */
/* ADDRESS: GOLDDE 0x004ef780 */
int gm_MatchSlotEntryId(int* worker_id, int* slot)
{
	int worker_count;
	int worker_index;

	worker_index = 0;
	worker_count = gv_GraveWorkerEntryCapacityByType[*slot];
	for (; worker_index < worker_count; worker_index++) {
		if (*(int*) ((char*) slot[4] + worker_index * 0x44) == *worker_id) {
			return 1;
		}
	}
	return 0;
}

#if defined(REBREW_SERVER)
extern int cm_GetBuildingStatCount(unsigned char* entity);
#define gv_BuildingStatCount(e) cm_GetBuildingStatCount((unsigned char*) (e))
#else
extern int cm_GetBuildingSlotCount(unsigned char* entity);
#define gv_BuildingStatCount(e) cm_GetBuildingSlotCount((unsigned char*) (e))
#endif
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
#define gv_SlotWorkerCount(worktype, index) (g_field_worker_count_wt##worktype[(index)])
#define gv_SlotTable (g_slot_table)
#define gv_SlotTableEnd ((char*) gm_CityEntity)
#else
#define gv_SlotWorkerCount(worktype, index) (((int*) (gv_SlotWorkerCountTable + (worktype) * 0x10))[(index)])
#define gv_SlotTable (gm_EntitySlotTable)
#define gv_SlotTableEnd (gm_CityEntity)
#endif

#if !defined(REBREW_GOLD)
/* Scans a graveyard slot list for an entry matching the filter callback.
 * The slot list is selected by type (0..3) or derived from the building
 * stats for type 0xff.  Returns the first slot for which the filter
 * returns non-zero, or NULL. */
/* ADDRESS: GOLDDETL 0x004dd990 */
/* ADDRESS: SERVERDE 0x1000f520 */
void* gv_FindSlotEntryFiltered(void* filter_arg, void* entity, void* cursor, void* filter, int type)
{
	unsigned char* entry;
	unsigned char* limit;
	void* workers;

	/* The walk reuses the `cursor` parameter rather than a separate local.
	 * That is what fixes the register assignment: with a distinct `cur`
	 * local msvc6 gives type/workers/entry edi/esi/ebx where the target
	 * uses ebx/edi/esi, scoring 263/320 (38 register and 6 structural
	 * diffs, the latter a prologue reschedule that sinks the type load
	 * below the entity load).  Writing the walker back into the parameter
	 * shortens the cursor value's live range so the dispatch result
	 * inherits esi and `limit` inherits ebp, reproducing the target
	 * exactly.  Permuting or retyping the locals, splitting the guard,
	 * hoisting the slot index, volatile pins and the CFLAGS sweep all
	 * leave the cycle in place.
	 *
	 * Now 320/320 RELOC for the server and 319/319 for the T&L client;
	 * the reloc bytes are the four g_10025* tables, g_entity_type_table
	 * and the two calls, so RELOC is the ceiling. */

	entry = (unsigned char*) ((g_entity_type_table + *(unsigned char*) entity) + *(unsigned char*) entity * 588);
	workers = *(void**) ((char*) entity + 0x65);
	if (type != 0xff && !gv_CheckSlotActive(workers, type)) {
		return 0;
	}
	if (type == 0) {
		limit = (unsigned char*) *(int*) ((char*) workers + 8) +
				gv_SlotWorkerCount(0, *(unsigned char*) (entry + 0x247)) * 20;
	}
	else if (type == 1) {
		limit = (unsigned char*) *(int*) ((char*) workers + 0xc) +
				gv_SlotWorkerCount(1, *(unsigned char*) (entry + 0x247)) * 20;
	}
	else if (type == 2) {
		limit = (unsigned char*) *(int*) ((char*) workers + 0x10) +
				gv_SlotWorkerCount(2, *(unsigned char*) (entry + 0x247)) * 20;
	}
	else if (type == 3) {
		limit = (unsigned char*) *(int*) ((char*) workers + 0x14) +
				gv_SlotWorkerCount(3, *(unsigned char*) (entry + 0x247)) * 20;
	}
	else if (type == 0xff) {
		limit = (unsigned char*) *(int*) ((char*) workers + 0x1c) + gv_BuildingStatCount(entity) * 20;
	}
	else {
		return 0;
	}
	if (!cursor) {
		if (type == 0) {
			cursor = *(void**) ((char*) workers + 8);
		}
		else if (type == 1) {
			cursor = *(void**) ((char*) workers + 0xc);
		}
		else if (type == 2) {
			cursor = *(void**) ((char*) workers + 0x10);
		}
		else if (type == 3) {
			cursor = *(void**) ((char*) workers + 0x14);
		}
		else {
			cursor = *(void**) ((char*) workers + 0x1c);
		}
	}
	else {
		cursor = (char*) cursor + 0x14;
	}
	while ((unsigned char*) cursor < limit) {
		if (!filter) {
			return cursor;
		}
		if (((int (*)(void*, void*)) filter)(filter_arg, cursor)) {
			return cursor;
		}
		cursor = (char*) cursor + 0x14;
	}
	return 0;
}
#else
#include "Develop/DieGildeAddOn/command/command.h"

/* ADDRESS: GOLD 0x004ef7c0 */
/* ADDRESS: GOLDDE 0x004ef7c0 */
void* gv_FindSlotEntryFiltered(
	void* predicate_context,
	void* building_record,
	void* slot_cursor,
	void* filter,
	int kind
)
{
	unsigned char* type;
	char* group;
	unsigned char* end;

	type = (unsigned char*) ((g_entity_type_table + *(unsigned char*) building_record) +
							 *(unsigned char*) building_record * 588);
	group = *(char**) ((char*) building_record + 0x65);
	if (kind != 0xff && !gv_CheckSlotActive(group, kind)) {
		return 0;
	}
	if (kind == 0) {
		end = (unsigned char*) *(int*) (group + 8) + ((int*) gv_SlotWorkerCountTable)[type[0x247]] * 20;
	}
	else if (kind == 1) {
		end = (unsigned char*) *(int*) (group + 0xc) +
			  ((int*) ((char*) gv_SlotWorkerCountTable + 0x10))[type[0x247]] * 20;
	}
	else if (kind == 2) {
		end = (unsigned char*) *(int*) (group + 0x10) +
			  ((int*) ((char*) gv_SlotWorkerCountTable + 0x20))[type[0x247]] * 20;
	}
	else if (kind == 3) {
		end = (unsigned char*) *(int*) (group + 0x14) +
			  ((int*) ((char*) gv_SlotWorkerCountTable + 0x30))[type[0x247]] * 20;
	}
	else if (kind == 0xff) {
		end = (unsigned char*) *(int*) (group + 0x1c) + cm_GetBuildingSlotCount(building_record) * 20;
	}
	else {
		return 0;
	}
	if (!slot_cursor) {
		if (kind == 0) {
			slot_cursor = *(void**) (group + 8);
		}
		else if (kind == 1) {
			slot_cursor = *(void**) (group + 0xc);
		}
		else if (kind == 2) {
			slot_cursor = *(void**) (group + 0x10);
		}
		else if (kind == 3) {
			slot_cursor = *(void**) (group + 0x14);
		}
		else {
			slot_cursor = *(void**) (group + 0x1c);
		}
	}
	else {
		slot_cursor = (char*) slot_cursor + 0x14;
	}
	while ((unsigned char*) slot_cursor < end) {
		if (!filter) {
			return slot_cursor;
		}
		if (((int (*)(void*, void*)) filter)(predicate_context, slot_cursor)) {
			return slot_cursor;
		}
		slot_cursor = (char*) slot_cursor + 0x14;
	}
	return 0;
}
#endif
void* gv_FindSlotEntryFiltered(void* filter_arg, void* entity, void* cursor, void* filter, int type);
/* The first slot of the building holding worker `entity`. */
/* ADDRESS: GOLDTL 0x004f1a10 */
/* ADDRESS: GOLD 0x004ef900 */
/* ADDRESS: GOLDDETL 0x004ddad0 */
/* ADDRESS: GOLDDE 0x004ef900 */
void* gv_LookupWorkerSlot(void* building, int* entity)
{
	if (entity == 0 || *entity == -1) {
		return 0;
	}
	return gv_FindSlotEntryFiltered(entity, building, 0, (void*) gm_MatchSlotEntryId, 0xff);
}

int gm_RandomMod(unsigned short range);
int gv_eval_SlotFrei(void* unused, int* entry);

#if !defined(REBREW_SERVER) || defined(REBREW_SERVERDE)
#if defined(REBREW_SERVERDE)
#define lpGebaeudePROT g_entity_type_table
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#else
int cm_GetBuildingStatCount(unsigned char* entity);
char* gm_FindOrAllocHeadSet(int gender, int age);
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/game/gv_slot_entry.h"
#include "Develop/Units/vfs/txt_text_ids.h"

#include <string.h>
#endif

/* SIZE 0x44 */
typedef struct {
	int id;
	char pad[0x40];
} GV_FIELD_WORKER;

/* ADDRESS: GOLDTL 0x004f1a40 */
/* ADDRESS: GOLD 0x004ef930 */
/* ADDRESS: GOLDDETL 0x004ddb00 */
/* ADDRESS: GOLDDE 0x004ef930 */
void* gv_PickRandomFieldEntry(unsigned char* e)
{
	BUILDING_PROTOTYPE* ent;
	char* d;
	GV_FIELD_WORKER* recs;
	int n;
	int k;
	int idx;

	ent = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e];
	d = *(char**) (e + 0x65);
	if (ent->category == 0x1d && ent->level >= 1 && ent->level <= 3) {
		n = cm_GetBuildingStatCount(e);
		idx = (unsigned short) gm_RandomMod((unsigned short) n);
		k = n;
		if (k != 0) {
			recs = *(GV_FIELD_WORKER**) (d + 0x20);
			while (k != 0) {
				if (recs[idx].id != -1) {
					return &recs[idx];
				}
				k--;
				idx = (idx + 1) % n;
			}
		}
	}
	return 0;
}

#if defined(REBREW_SERVERDE)
#undef lpGebaeudePROT
#endif
#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004f1ad0 */
/* ADDRESS: GOLD 0x004ef9c0 */
/* ADDRESS: GOLDDETL 0x004ddb90 */
/* ADDRESS: GOLDDE 0x004ef9c0 */
int gm_AssignBuildingResidents(BUILDING_RECORD* building, int count)
{
	GV_SLOT_ENTRY* hit;
	char* tbl;
	int i;
	int j;
	int idx;

	idx = (unsigned char) building->type.c;
	tbl = (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[idx];
	if (*tbl != 0x1d) {
		return 0;
	}
	if ((unsigned char) tbl[0x247] < 1 || (unsigned char) tbl[0x247] > 3) {
		return 0;
	}
	i = 0;

	for (; i < count; i++) {
		hit = gv_FindSlotEntryFiltered(0, building, 0, (void*) gv_IsGraveSlotFree, 0);
		if (hit == 0) {
			return i;
		}
		*(int*) hit->f_10 = gm_NextEntityId;
		gm_NextEntityId = gm_NextEntityId + 1;
		hit->f_4 = *(int*) hit->f_10;
		hit->f_8.u16 = 0x7fff;
		hit->f_a.u16 = (gm_CurrentYear + 5);
		hit->f_c = 0xff;
		for (j = 0; j < 5; j++) {
			*(hit->f_10 + j + 0x24) = ((float) (gm_RandomMod(8) & 0xffff) * 21.0f + 42.0f);
		}
		*(int*) (hit->f_10 + 0x2c) = (gm_RandomMod(9) & 0xffff) + 1;
		*(int*) (hit->f_10 + 0x30) = (gm_RandomMod(2) & 0xffff) + 1;
		*(int*) (hit->f_10 + 0x34) = (gm_RandomMod(0x5e) & 0xffff) + 1;
		*(int*) (hit->f_10 + 0x40) = gm_CurrentYear - (gm_RandomMod(4) & 0xffff) - 1;
		*(int*) (hit->f_10 + 0x38) = gm_RandomMod(2) & 0xffff;
		strncpy(hit->f_10 + 0x14, txt_TextEntries[1006 + (gm_RandomMod(0x95) & 0xffff)], 0xf);
		tbl = gm_FindOrAllocHeadSet(*(int*) (hit->f_10 + 0x38), *(int*) (hit->f_10 + 0x34));
		*(int*) (hit->f_10 + 0x3c) = 0xff;
		idx = gm_RandomMod(4) & 0xffff;
		j = 4;
		while (j != 0) {
			if (*(int*) (tbl + idx * 4 + 0x34) != 0xff) {
				*(int*) (hit->f_10 + 0x3c) = *(int*) (tbl + idx * 4 + 0x34) + 0x639;
				break;
			}
			j--;
			idx = (idx + 1) % 4;
		}
		if (*(int*) (hit->f_10 + 0x38) == 0) {
			strncpy(hit->f_10 + 4, txt_TextEntries[679 + (gm_RandomMod(0xbf) & 0xffff)], 0xf);
		}
		else {
			strncpy(hit->f_10 + 4, txt_TextEntries[TXT_FEMALE_NAMES + (gm_RandomMod(0x70) & 0xffff)], 0xf);
		}
	}
	return i;
}
#endif

/* Spawns up to *count* graveyard workers for the entity.  Validates the
 * entity type (0x1d) and maturity level (1..3), then fills each spawned
 * slot's record with a fresh object id, random stats and random role
 * values.  Returns the number of slots spawned. */

/* Byte-match note: RELOC 370/370.  The spawn loop must be a bare
 * `while (spawned < count)`; wrapping it in a redundant `if (count > 0)`
 * left the stat loop's store as `mov [edi+ecx+0x23],al` against the
 * reference's `mov [ecx+edi+0x23],al` (369/370).  The extra guard raises
 * register pressure enough to swap the SIB base and index roles.  The
 * addressing expression itself is not the lever: twelve spellings of the
 * store address (subscript, pointer walk, split index, addend order,
 * hoisted base) all emit identical bytes. */

/* ADDRESS: SERVERDE 0x1000f660 */
int gv_SpawnEntities(void* entity, int count)
{
	unsigned char type;
	unsigned char* taddr;
	void* slot;
	int attribute_index;
	int random_value;
	int spawned;

	type = *(unsigned char*) entity;
	taddr = (unsigned char*) (g_entity_type_table + type + type * 0x24c);
	if ((*taddr == 0x1d) && (*(taddr + 0x247) >= 1) && (*(taddr + 0x247) <= 3)) {
		spawned = 0;
		while (spawned < count) {
			slot = gv_FindSlotEntryFiltered(0, entity, 0, (void*) gv_eval_SlotFrei, 0);
			if (slot == 0) {
				break;
			}
			*(int*) *(int*) ((char*) slot + 0x10) = gm_NextObjectId;
			gm_NextObjectId++;
			*(int*) ((char*) slot + 4) = *(int*) *(int*) ((char*) slot + 0x10);
			*(unsigned short*) ((char*) slot + 8) = 0x7fff;
			*(unsigned short*) ((char*) slot + 0xa) = (unsigned short) (gm_CurrentYear + 5);
			*(unsigned char*) ((char*) slot + 0xc) = 0xff;
			for (attribute_index = 0; attribute_index < 5; attribute_index++) {
				random_value = gm_RandomMod(8) & 0xffff;
				*(unsigned char*) (attribute_index + *(int*) ((char*) slot + 0x10) + 0x24) =
					(unsigned char) ((float) random_value * gv_WorkerStatSeedStep + g_const_42_0);
			}
			*(int*) (*(int*) ((char*) slot + 0x10) + 0x2c) = (gm_RandomMod(9) & 0xffff) + 1;
			*(int*) (*(int*) ((char*) slot + 0x10) + 0x30) = (gm_RandomMod(2) & 0xffff) + 1;
			*(int*) (*(int*) ((char*) slot + 0x10) + 0x34) = (gm_RandomMod(0x5e) & 0xffff) + 1;
			*(int*) (*(int*) ((char*) slot + 0x10) + 0x40) = gm_CurrentYear - (gm_RandomMod(4) & 0xffff) - 1;
			*(int*) (*(int*) ((char*) slot + 0x10) + 0x38) = gm_RandomMod(2) & 0xffff;
			gm_RandomMod(0x10);
			gm_RandomMod(0x10);
			gm_RandomMod(0x10);
			spawned++;
		}
	}
	else {
		spawned = 0;
	}
	return spawned;
}

extern void* memset(void* dest, int c, unsigned int count);

/* Allocates a graveyard field slot: verifies the field type, allocates
 * the slot plus its worker table and slot-entry table, initializes the
 * production slots for the field type, and links the slot to the field. */

/* ADDRESS: GOLDDETL 0x004ddde0 */
/* ADDRESS: SERVERDE 0x1000f7e0 */
/* ADDRESS: GOLDDE 0x004efc10 */
int gv_AllocGraveyardField(unsigned char* field)
{
	unsigned char* entry;
	void* slot;
	char* entity_cursor;
	char* record_cursor;
	int entry_index;

	entry = (unsigned char*) (g_entity_type_table + field[0] + field[0] * 588);
	if (entry[0] != 0x1d) {
		return 0;
	}
	if (entry[0x247] < 1 || entry[0x247] > 3) {
		return 0;
	}
	slot = m_alloc(0x24, "gv_AllocGraveyardField");
	if (!slot) {
		return 0;
	}
	memset(slot, 0, 0x24);
	*(int*) slot = *(int*) (field + 1);
	*(int*) ((char*) slot + 4) = entry[0x247];
	*(void**) ((char*) slot + 0x1c) =
		(char*) m_alloc(gv_FieldWorkerCapacity[entry[0x247]] * 20, "gv_Alloc:_all_graves");
	if (!*(void**) ((char*) slot + 0x1c)) {
		goto cleanup;
	}
	memset(*(void**) ((char*) slot + 0x1c), 0, gv_FieldWorkerCapacity[entry[0x247]] * 20);
	*(void**) ((char*) slot + 0x20) =
		(char*) m_alloc(gv_FieldEntryCapacity[entry[0x247]] * 68, "gv_Alloc:_all_zombies");
	if (*(void**) ((char*) slot + 0x20) == 0) {
	cleanup:
		if (*(void**) ((char*) slot + 0x1c)) {
			m_FreeTracked(*(void**) ((char*) slot + 0x1c));
			*(void**) ((char*) slot + 0x1c) = 0;
		}
		if (*(void**) ((char*) slot + 0x20)) {
			m_FreeTracked(*(void**) ((char*) slot + 0x20));
			*(void**) ((char*) slot + 0x20) = 0;
		}
		m_FreeTracked(slot);
		return 0;
	}
	memset(*(void**) ((char*) slot + 0x20), 0, gv_FieldEntryCapacity[entry[0x247]] * 68);
	for (entry_index = 0; entry_index < gv_FieldEntryCapacity[entry[0x247]]; entry_index++) {
		*(unsigned*) ((char*) *(void**) ((char*) slot + 0x20) + entry_index * 0x44) = 0xFFFFFFFFu;
	}
	*(void**) ((char*) slot + 8) = *(void**) ((char*) slot + 0x1c);
	*(char*) ((char*) slot + 0x18) = 1;
	*(char*) ((char*) slot + 0x19) = 0;
	*(char*) ((char*) slot + 0x1a) = 0;
	*(char*) ((char*) slot + 0x1b) = 0;
	entity_cursor = (char*) *(void**) ((char*) slot + 0x1c);
	record_cursor = (char*) *(void**) ((char*) slot + 0x20);
	if (*(int*) ((char*) slot + 4) == 1) {
		*(void**) ((char*) slot + 0x10) = 0;
		*(void**) ((char*) slot + 0xc) = entity_cursor + 0xa0;
		*(void**) ((char*) slot + 0x14) = 0;
		for (entry_index = 0; entry_index < 8; entry_index++) {
			*(int*) entity_cursor = 0;
			*(void**) (entity_cursor + 0x10) = record_cursor;
			*(unsigned*) (entity_cursor + 4) = 0xFFFFFFFFu;
			*(unsigned short*) (entity_cursor + 8) = 0xFFFFu;
			record_cursor += 0x44;
			entity_cursor += 0x14;
		}
		for (entry_index = 0; entry_index < 4; entry_index++) {
			*(int*) entity_cursor = 1;
			*(void**) (entity_cursor + 0x10) = record_cursor;
			*(unsigned*) (entity_cursor + 4) = 0xFFFFFFFFu;
			*(unsigned short*) (entity_cursor + 8) = 0xFFFFu;
			record_cursor += 0x88;
			entity_cursor += 0x14;
		}
	}
	else if (*(int*) ((char*) slot + 4) == 2) {
		*(void**) ((char*) slot + 0x14) = 0;
		*(void**) ((char*) slot + 0xc) = entity_cursor + 0xf0;
		*(void**) ((char*) slot + 0x10) = entity_cursor + 0x168;
		for (entry_index = 0; entry_index < 0xc; entry_index++) {
			*(int*) entity_cursor = 0;
			*(void**) (entity_cursor + 0x10) = record_cursor;
			*(unsigned*) (entity_cursor + 4) = 0xFFFFFFFFu;
			*(unsigned short*) (entity_cursor + 8) = 0xFFFFu;
			record_cursor += 0x44;
			entity_cursor += 0x14;
		}
		for (entry_index = 0; entry_index < 6; entry_index++) {
			*(int*) entity_cursor = 1;
			*(void**) (entity_cursor + 0x10) = record_cursor;
			*(unsigned*) (entity_cursor + 4) = 0xFFFFFFFFu;
			*(unsigned short*) (entity_cursor + 8) = 0xFFFFu;
			record_cursor += 0x88;
			entity_cursor += 0x14;
		}
		for (entry_index = 0; entry_index < 2; entry_index++) {
			*(int*) entity_cursor = 2;
			*(void**) (entity_cursor + 0x10) = record_cursor;
			*(unsigned*) (entity_cursor + 4) = 0xFFFFFFFFu;
			*(unsigned short*) (entity_cursor + 8) = 0xFFFFu;
			record_cursor += 0x110;
			entity_cursor += 0x14;
		}
	}
	else {
		*(void**) ((char*) slot + 0xc) = entity_cursor + 0x140;
		*(void**) ((char*) slot + 0x10) = entity_cursor + 0x1e0;
		*(void**) ((char*) slot + 0x14) = entity_cursor + 0x230;
		for (entry_index = 0; entry_index < 0x10; entry_index++) {
			*(int*) entity_cursor = 0;
			*(void**) (entity_cursor + 0x10) = record_cursor;
			*(unsigned*) (entity_cursor + 4) = 0xFFFFFFFFu;
			*(unsigned short*) (entity_cursor + 8) = 0xFFFFu;
			record_cursor += 0x44;
			entity_cursor += 0x14;
		}
		for (entry_index = 0; entry_index < 8; entry_index++) {
			*(int*) entity_cursor = 1;
			*(void**) (entity_cursor + 0x10) = record_cursor;
			*(unsigned*) (entity_cursor + 4) = 0xFFFFFFFFu;
			*(unsigned short*) (entity_cursor + 8) = 0xFFFFu;
			record_cursor += 0x88;
			entity_cursor += 0x14;
		}
		for (entry_index = 0; entry_index < 4; entry_index++) {
			*(int*) entity_cursor = 2;
			*(void**) (entity_cursor + 0x10) = record_cursor;
			*(unsigned*) (entity_cursor + 4) = 0xFFFFFFFFu;
			*(unsigned short*) (entity_cursor + 8) = 0xFFFFu;
			record_cursor += 0x110;
			entity_cursor += 0x14;
		}
		for (entry_index = 0; entry_index < 2; entry_index++) {
			*(int*) entity_cursor = 3;
			*(void**) (entity_cursor + 0x10) = record_cursor;
			*(unsigned*) (entity_cursor + 4) = 0xFFFFFFFFu;
			*(unsigned short*) (entity_cursor + 8) = 0xFFFFu;
			record_cursor += 0x220;
			entity_cursor += 0x14;
		}
	}
	*(void**) (field + 0x65) = slot;
	return (int) slot;
}

int gv_AllocGraveyardField(unsigned char* field);
void d3sm_Destroy(int* slot);

/* Upgrades a graveyard field to the next maturity level: allocates a new
 * field slot via gv_AllocGraveyardField, copies the worker data across, then
 * frees the old allocation.  Returns the new field data pointer.
 *
 * RELOC, 570/570. Four shapes were needed together; each is noted at its
 * site below:
 *   - the old_alloc read hoisted above the entry-type guard, which pushes edi
 *     with the other callee-saves and puts the guard zero in it,
 *   - the third counter homed in a plain (not volatile) 4-dword array, which
 *     both reserves the target's `sub esp,0x10` frame and leaves the store
 *     reorderable into the first memcpy's setup,
 *   - the shared 0x88 element count of the last memcpy named in a local, which
 *     stops a tail merge that folded 8 bytes out of the two arms,
 *   - the copy loops written as `while` over a row counter with an explicit
 *     `* 0x14`, which fixes both the SIB base/index roles and the order of the
 *     preheader's two initializations.
 */
#if defined(REBREW_SERVER)
int gv_UpgradeField(unsigned char* field)
{
	unsigned char* entry;
	void* old_alloc;
	void* new_alloc;
	int maturity;
	int level;
	int type;
	int count8;
	int countc;
	/* The third counter is homed in memory, not a register: the target stores
	 * it to [esp+0x18] (0x10010d8c / 0x10010dc0) and reloads it once at
	 * 0x10010ec2. Taking the address of a 4-dword array forces the home and
	 * reserves the target's `sub esp,0x10` frame; a lone `volatile int` homes
	 * the value but reserves only one dword, and with the do/while copy loops
	 * register pressure is low enough that the frame then collapses to
	 * `push ecx`. Element [2] lands at [esp+0x18] under the four callee-save
	 * pushes.
	 *
	 * Plain, not volatile: volatile also pins the ordering, which blocks the
	 * scheduler from interleaving the store into the first memcpy's setup and
	 * forces a second load for the third loop's guard (LCS 177 against 185). */
	int slot[4];
	int* count10;
	int n10;
	int last_n;
	int i;
	int row;

	/* All four guard failures and the failed-alloc path share one epilogue in
	 * the target (0x10010d70), so they share one `goto fail` here.
	 *
	 * The old_alloc read is hoisted above the entry-type guard and the type
	 * byte is named, which is what puts `mov ebx,[ebp+0x65]` next to
	 * `mov cl,[ebp]` at 0x10010d23 and pushes edi with the other
	 * callee-saves, so the constant 0 lands in edi (0x10010d40). */
	count10 = &slot[2];
	type = field[0];
	old_alloc = *(void**) (field + 0x65);
	entry = (unsigned char*) (g_entity_type_table + type + type * 588);
	if (entry[0] != 0x1d) {
		goto fail;
	}
	if (old_alloc == 0) {
		goto fail;
	}
	level = *(int*) ((char*) old_alloc + 4);
	if (level >= 3) {
		goto fail;
	}
	maturity = entry[0x247];
	if (maturity - level != 1) {
		goto fail;
	}
	*(void**) (field + 0x65) = 0;
	new_alloc = (void*) gv_AllocGraveyardField(field);
	if (new_alloc == 0) {
		*(void**) (field + 0x65) = old_alloc;
		goto fail;
	}
	/* Re-read rather than reuse `maturity`: the target loads
	 * [esi+0x247] a second time at 0x10010d7a. */
	/* Both arms end in the same four instructions
	 * (`mov ecx,0x88` / two pointer loads / `rep movsd`), but the target
	 * cross-jumps only the last two, joining at 0x10010dfc and keeping
	 * `mov ecx,0x88` and one pointer load duplicated per arm. Naming the
	 * shared 0x88 element count in a local stops the deeper tail merge that
	 * otherwise folds all four and costs 8 bytes. */
	last_n = 0x88;
	if (entry[0x247] == 2) {
		count8 = 8;
		countc = 4;
		*count10 = 0;
		memcpy(
			*(void**) (*(char**) ((char*) new_alloc + 8) + 0x10),
			*(void**) (*(char**) ((char*) old_alloc + 8) + 0x10),
			0x88 * 4
		);
		memcpy(
			*(void**) (*(char**) ((char*) new_alloc + 0xc) + 0x10),
			*(void**) (*(char**) ((char*) old_alloc + 0xc) + 0x10),
			last_n * 4
		);
	}
	else {
		count8 = 0xc;
		countc = 6;
		*count10 = 2;
		memcpy(
			*(void**) (*(char**) ((char*) new_alloc + 8) + 0x10),
			*(void**) (*(char**) ((char*) old_alloc + 8) + 0x10),
			0xcc * 4
		);
		memcpy(
			*(void**) (*(char**) ((char*) new_alloc + 0xc) + 0x10),
			*(void**) (*(char**) ((char*) old_alloc + 0xc) + 0x10),
			0xcc * 4
		);
		memcpy(
			*(void**) (*(char**) ((char*) new_alloc + 0x10) + 0x10),
			*(void**) (*(char**) ((char*) old_alloc + 0x10) + 0x10),
			last_n * 4
		);
	}
	/* Byte-offset stride with a separate count decremented to zero, not
	 * `i * 0x14` off a signed compare: that is what emits the target's
	 * `add esi,0x14` / `dec edi` / `jne` back edge at 0x10010e58. */
	if (((char**) old_alloc)[2] != 0 && count8 > 0) {
		row = 0;
		i = count8;
		while (i != 0) {
			*(int*) (((char**) new_alloc)[2] + row * 0x14) = *(int*) (((char**) old_alloc)[2] + row * 0x14);
			*(int*) (((char**) new_alloc)[2] + row * 0x14 + 4) = *(int*) (((char**) old_alloc)[2] + row * 0x14 + 4);
			*(unsigned short*) (((char**) new_alloc)[2] + row * 0x14 + 8) =
				*(unsigned short*) (((char**) old_alloc)[2] + row * 0x14 + 8);
			*(unsigned short*) (((char**) new_alloc)[2] + row * 0x14 + 0xa) =
				*(unsigned short*) (((char**) old_alloc)[2] + row * 0x14 + 0xa);
			*(unsigned char*) (((char**) new_alloc)[2] + row * 0x14 + 0xc) =
				*(unsigned char*) (((char**) old_alloc)[2] + row * 0x14 + 0xc);
			row++;
			i--;
		}
	}
	if (((char**) old_alloc)[3] != 0 && countc > 0) {
		row = 0;
		i = countc;
		while (i != 0) {
			*(int*) (((char**) new_alloc)[3] + row * 0x14) = *(int*) (((char**) old_alloc)[3] + row * 0x14);
			*(int*) (((char**) new_alloc)[3] + row * 0x14 + 4) = *(int*) (((char**) old_alloc)[3] + row * 0x14 + 4);
			*(unsigned short*) (((char**) new_alloc)[3] + row * 0x14 + 8) =
				*(unsigned short*) (((char**) old_alloc)[3] + row * 0x14 + 8);
			*(unsigned short*) (((char**) new_alloc)[3] + row * 0x14 + 0xa) =
				*(unsigned short*) (((char**) old_alloc)[3] + row * 0x14 + 0xa);
			*(unsigned char*) (((char**) new_alloc)[3] + row * 0x14 + 0xc) =
				*(unsigned char*) (((char**) old_alloc)[3] + row * 0x14 + 0xc);
			row++;
			i--;
		}
	}
	/* One read, not two: the target loads the home into edi at 0x10010ec2 and
	 * uses that single value for both the guard and the loop counter. */
	n10 = *count10;
	if (((char**) old_alloc)[4] != 0 && n10 > 0) {
		row = 0;
		i = n10;
		while (i != 0) {
			*(int*) (((char**) new_alloc)[4] + row * 0x14) = *(int*) (((char**) old_alloc)[4] + row * 0x14);
			*(int*) (((char**) new_alloc)[4] + row * 0x14 + 4) = *(int*) (((char**) old_alloc)[4] + row * 0x14 + 4);
			*(unsigned short*) (((char**) new_alloc)[4] + row * 0x14 + 8) =
				*(unsigned short*) (((char**) old_alloc)[4] + row * 0x14 + 8);
			*(unsigned short*) (((char**) new_alloc)[4] + row * 0x14 + 0xa) =
				*(unsigned short*) (((char**) old_alloc)[4] + row * 0x14 + 0xa);
			*(unsigned char*) (((char**) new_alloc)[4] + row * 0x14 + 0xc) =
				*(unsigned char*) (((char**) old_alloc)[4] + row * 0x14 + 0xc);
			row++;
			i--;
		}
	}
	((char*) new_alloc)[0x18] = ((char*) old_alloc)[0x18];
	((char*) new_alloc)[0x19] = ((char*) old_alloc)[0x19];
	((char*) new_alloc)[0x1a] = ((char*) old_alloc)[0x1a];
	((char*) new_alloc)[0x1b] = ((char*) old_alloc)[0x1b];
	d3sm_Destroy((int*) old_alloc);
	return *(int*) (field + 0x65);

fail:
	return 0;
}
#endif
#if !defined(REBREW_SERVER)

/* Client (GOLDTL/GOLD) twin: same shape as the server build, but the old field
 * allocation is released by gv_FreeFieldAllocs (0x4f2290, frees +0x1c/+0x20),
 * not by d3sm_Destroy (0x45b790, frees +0x24/+0x28).
 */
/* ADDRESS: GOLDTL 0x004f2060 */
/* ADDRESS: GOLD 0x004eff50 */
/* ADDRESS: GOLDDETL 0x004de120 */
/* ADDRESS: GOLDDE 0x004eff50 */
int gv_UpgradeField(unsigned char* field)
{
	unsigned char* entry;
	void* old_alloc;
	void* new_alloc;
	int maturity;
	int level;
	int type;
	int count8;
	int countc;
	int slot[4];
	int* count10;
	int n10;
	int last_n;
	int i;
	int row;

	count10 = &slot[2];
	type = field[0];
	old_alloc = *(void**) (field + 0x65);
	entry = (unsigned char*) (g_entity_type_table + type + type * 588);
	if (entry[0] != 0x1d) {
		goto fail;
	}
	if (old_alloc == 0) {
		goto fail;
	}
	level = *(int*) ((char*) old_alloc + 4);
	if (level >= 3) {
		goto fail;
	}
	maturity = entry[0x247];
	if (maturity - level != 1) {
		goto fail;
	}
	*(void**) (field + 0x65) = 0;
	new_alloc = (void*) gv_AllocGraveyardField(field);
	if (new_alloc == 0) {
		*(void**) (field + 0x65) = old_alloc;
		goto fail;
	}
	last_n = 0x88;
	if (entry[0x247] == 2) {
		count8 = 8;
		countc = 4;
		*count10 = 0;
		memcpy(
			*(void**) (*(char**) ((char*) new_alloc + 8) + 0x10),
			*(void**) (*(char**) ((char*) old_alloc + 8) + 0x10),
			0x88 * 4
		);
		memcpy(
			*(void**) (*(char**) ((char*) new_alloc + 0xc) + 0x10),
			*(void**) (*(char**) ((char*) old_alloc + 0xc) + 0x10),
			last_n * 4
		);
	}
	else {
		count8 = 0xc;
		countc = 6;
		*count10 = 2;
		memcpy(
			*(void**) (*(char**) ((char*) new_alloc + 8) + 0x10),
			*(void**) (*(char**) ((char*) old_alloc + 8) + 0x10),
			0xcc * 4
		);
		memcpy(
			*(void**) (*(char**) ((char*) new_alloc + 0xc) + 0x10),
			*(void**) (*(char**) ((char*) old_alloc + 0xc) + 0x10),
			0xcc * 4
		);
		memcpy(
			*(void**) (*(char**) ((char*) new_alloc + 0x10) + 0x10),
			*(void**) (*(char**) ((char*) old_alloc + 0x10) + 0x10),
			last_n * 4
		);
	}
	if (((char**) old_alloc)[2] != 0 && count8 > 0) {
		row = 0;
		i = count8;
		while (i != 0) {
			*(int*) (((char**) new_alloc)[2] + row * 0x14) = *(int*) (((char**) old_alloc)[2] + row * 0x14);
			*(int*) (((char**) new_alloc)[2] + row * 0x14 + 4) = *(int*) (((char**) old_alloc)[2] + row * 0x14 + 4);
			*(unsigned short*) (((char**) new_alloc)[2] + row * 0x14 + 8) =
				*(unsigned short*) (((char**) old_alloc)[2] + row * 0x14 + 8);
			*(unsigned short*) (((char**) new_alloc)[2] + row * 0x14 + 0xa) =
				*(unsigned short*) (((char**) old_alloc)[2] + row * 0x14 + 0xa);
			*(unsigned char*) (((char**) new_alloc)[2] + row * 0x14 + 0xc) =
				*(unsigned char*) (((char**) old_alloc)[2] + row * 0x14 + 0xc);
			row++;
			i--;
		}
	}
	if (((char**) old_alloc)[3] != 0 && countc > 0) {
		row = 0;
		i = countc;
		while (i != 0) {
			*(int*) (((char**) new_alloc)[3] + row * 0x14) = *(int*) (((char**) old_alloc)[3] + row * 0x14);
			*(int*) (((char**) new_alloc)[3] + row * 0x14 + 4) = *(int*) (((char**) old_alloc)[3] + row * 0x14 + 4);
			*(unsigned short*) (((char**) new_alloc)[3] + row * 0x14 + 8) =
				*(unsigned short*) (((char**) old_alloc)[3] + row * 0x14 + 8);
			*(unsigned short*) (((char**) new_alloc)[3] + row * 0x14 + 0xa) =
				*(unsigned short*) (((char**) old_alloc)[3] + row * 0x14 + 0xa);
			*(unsigned char*) (((char**) new_alloc)[3] + row * 0x14 + 0xc) =
				*(unsigned char*) (((char**) old_alloc)[3] + row * 0x14 + 0xc);
			row++;
			i--;
		}
	}
	n10 = *count10;
	if (((char**) old_alloc)[4] != 0 && n10 > 0) {
		row = 0;
		i = n10;
		while (i != 0) {
			*(int*) (((char**) new_alloc)[4] + row * 0x14) = *(int*) (((char**) old_alloc)[4] + row * 0x14);
			*(int*) (((char**) new_alloc)[4] + row * 0x14 + 4) = *(int*) (((char**) old_alloc)[4] + row * 0x14 + 4);
			*(unsigned short*) (((char**) new_alloc)[4] + row * 0x14 + 8) =
				*(unsigned short*) (((char**) old_alloc)[4] + row * 0x14 + 8);
			*(unsigned short*) (((char**) new_alloc)[4] + row * 0x14 + 0xa) =
				*(unsigned short*) (((char**) old_alloc)[4] + row * 0x14 + 0xa);
			*(unsigned char*) (((char**) new_alloc)[4] + row * 0x14 + 0xc) =
				*(unsigned char*) (((char**) old_alloc)[4] + row * 0x14 + 0xc);
			row++;
			i--;
		}
	}
	((char*) new_alloc)[0x18] = ((char*) old_alloc)[0x18];
	((char*) new_alloc)[0x19] = ((char*) old_alloc)[0x19];
	((char*) new_alloc)[0x1a] = ((char*) old_alloc)[0x1a];
	((char*) new_alloc)[0x1b] = ((char*) old_alloc)[0x1b];
	gv_FreeFieldAllocs((int*) old_alloc);
	return *(int*) (field + 0x65);

fail:
	return 0;
}

/* Frees a field's worker table, its entry table, then the field itself. */
/* ADDRESS: GOLDTL 0x004f2290 */
/* ADDRESS: GOLD 0x004f0180 */
/* ADDRESS: GOLDDETL 0x004de350 */
/* ADDRESS: GOLDDE 0x004f0180 */
void gv_FreeFieldAllocs(int* slot)
{
	if (slot == 0) {
		return;
	}
	if (slot[7] != 0) {
		m_FreeTracked((void*) slot[7]);
		slot[7] = 0;
	}
	if (slot[8] != 0) {
		m_FreeTracked((void*) slot[8]);
		slot[8] = 0;
	}
	m_FreeTracked(slot);
}

#pragma pack(push, 1)
/* Slot command, dispatched by its first field: 0 bury, 1 rent, 2 extend,
 * 3 set holder, 4 activate a section, 5 change the condition, 6 add residents. */
/* SIZE 0x20 */
typedef struct {
	int command;     /* 0x00 */
	int entity_id;   /* 0x04 */
	int building_id; /* 0x08 */
	int slot_type;   /* 0x0c */
	char slot_index; /* 0x10 */
	short duration;  /* 0x11 */
	int value;       /* 0x13: price, condition change or count */
	char pad[9];     /* 0x17 */
} GV_SLOT_COMMAND_MSG;

/* SIZE 0x1c */
typedef struct {
	int payer_id;         /* 0x00 */
	int building_id;      /* 0x04 */
	int source_type;      /* 0x08 */
	char source_index;    /* 0x0c */
	int destination_type; /* 0x0d */
	int cost;             /* 0x11 */
	char pad[7];          /* 0x15 */
} GV_MOVE_SLOT_MSG;

/* SIZE 0x1c */
typedef struct {
	int h0;
	int h4;
	int id;
	int x0c;
	char x10;
	int x11;
	int x15;
	char pad[3];
} GV_WORKER_ALLOC_MSG;
#pragma pack(pop)

int gv_EnqueueSlotCommand(void*);
void cm_RequestMoveSlot(void*);
int cm_SendAllocGraveyardWorker(GV_WORKER_ALLOC_MSG* m);
void he_NotifyFriedhofEvent08(char*, void*, void*, int, int, int);

/* ADDRESS: GOLDTL 0x004f22e0 */
/* ADDRESS: GOLD 0x004f01d0 */
/* ADDRESS: GOLDDETL 0x004de3a0 */
/* ADDRESS: GOLDDE 0x004f01d0 */
int gv_RequestAddCandidateToOfficePool(int candidate, BUILDING_RECORD* building, int slot_type, int slot_index)
{
	GV_SLOT_COMMAND_MSG msg;

	if (candidate == 0 || building == 0 || slot_index == -1) {
		return -1;
	}
	msg.command = 0;
	msg.entity_id = *(int*) ((char*) candidate + 4);
	msg.building_id = building->entity_id.s32;
	msg.slot_type = slot_type;
	msg.slot_index = slot_index;
	msg.duration = 0;
	msg.value = 0;
	return gv_EnqueueSlotCommand(&msg);
}

#pragma pack(push, 1)
typedef struct PoolEntry5 {
	int a;
	char b;
} PoolEntry5;
#pragma pack(pop)

/* ADDRESS: GOLD 0x004f0240 */
/* ADDRESS: GOLDTL 0x004f2350 */
/* ADDRESS: GOLDDETL 0x004de410 */
/* ADDRESS: GOLDDE 0x004f0240 */
int gv_BuryInGrave(char* e)
{
	BUILDING_RECORD* p;
	ENTITY_SLOT* q;
	ENTITY_SLOT* r;
	char* ent;
	GV_SLOT_ENTRY* slot;
	int* base;
	int* best;
	int* cur;
	int i;
	int n;
	int kind;
	int slot_index;

	gm_ResolveEntityById((void**) &p, 0, 0, *(int*) (e + 8));
	if (p == 0 || p->slot_index.u16 == 0xffff ||
		((unsigned short*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[p->slot_index.u16]) == gm_CityEntity) {
		return -1;
	}
	kind = p->type.u8;
	if (((char) (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[kind].category)) != 0x1d) {
		return -2;
	}
	ent = p->f_65.p;
	if (ent == 0) {
		return -3;
	}
	if (gv_CheckSlotActive(ent, *(int*) (e + 0xc)) == 0) {
		return -4;
	}
	gm_ResolveEntityById(0, 0, (void**) &q, *(int*) (e + 4));
	if (q == 0) {
		return -6;
	}
	r = q;
	slot = gv_GetSlotEntry(ent, slot_index = *(int*) (e + 0xc), e[0x10]);
	if (slot == 0 || slot->f_8.s16 != r->max_hp.s16) {
		return -7;
	}
	base = (int*) slot->f_10;
	n = gm_PowerOfTwoMasks[slot_index];
	best = base;
	i = 0;
	if (i < n) {
		cur = base;
		for (; i < n; i++, cur += 0x11) {
			if (*best == -1) {
				break;
			}
			if (*cur == -1) {
				best = base + i * 0x11;
				break;
			}
			if (best[0x10] > cur[0x10]) {
				best = cur;
			}
		}
	}
	*best = r->entity_id.s32;
	strcpy((char*) best + 4, ((char*) q) + 0x30);
	strcpy((char*) best + 0x14, ((char*) q) + 0x40);
	*(PoolEntry5*) ((char*) best + 0x24) = *(PoolEntry5*) (((char*) q) + 0x80);
	*(int*) ((char*) best + 0x2c) = q->f_167.u8;
	*(int*) ((char*) best + 0x30) = q->is_active.u8;
	*(int*) ((char*) best + 0x34) = q->occupation_code.u8;
	*(int*) ((char*) best + 0x38) = q->gender.u8;
	*(int*) ((char*) best + 0x40) = *(int*) &gm_GameTime;
	*(int*) ((char*) best + 0x3c) = q->target_id;
	return 0;
}

/* ADDRESS: GOLDTL 0x004f2540 */
/* ADDRESS: GOLD 0x004f0430 */
/* ADDRESS: GOLDDETL 0x004de600 */
/* ADDRESS: GOLDDE 0x004f0430 */
int gv_RequestRentGrave(int entity, BUILDING_RECORD* graveyard, int slotType, short duration, int price)
{
	GV_SLOT_COMMAND_MSG msg;

	if (entity == 0 || graveyard == 0) {
		return -1;
	}
	msg.command = 1;
	msg.entity_id = *(int*) ((char*) entity + 4);
	msg.building_id = graveyard->entity_id.s32;
	msg.slot_type = slotType;
	msg.slot_index = 0xff;
	msg.duration = duration;
	msg.value = price;
	return gv_EnqueueSlotCommand(&msg);
}

/* ADDRESS: GOLDTL 0x004f25a0 */
/* ADDRESS: GOLD 0x004f0490 */
/* ADDRESS: GOLDDETL 0x004de660 */
/* ADDRESS: GOLDDE 0x004f0490 */
int gv_RentGravePlot(char* req)
{
	BUILDING_RECORD* entity1;
	ENTITY_SLOT* entity2;
	void* workers;
	GV_SLOT_ENTRY* slot;
	char* player;
	int type;
	int j;
	int off;

	gm_ResolveEntityById((void**) (&entity1), 0, 0, *(int*) (req + 8));
	if (entity1 == 0 || entity1->slot_index.u16 == 0xffff ||
		(char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity1->slot_index.u16] == gm_CityEntity) {
		return -1;
	}
	type = entity1->type.u8;
	if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[type].category != 0x1d) {
		return -2;
	}
	workers = entity1->f_65.vp;
	if (workers == 0) {
		return -3;
	}
	if (!gv_CheckSlotActive(workers, *(int*) (req + 0xc))) {
		return -4;
	}
	gm_ResolveEntityById(0, 0, (void**) (&entity2), *(int*) (req + 4));
	if (entity2 == 0) {
		return -6;
	}
	if (*(int*) (req + 0xc) < 0 || *(int*) (req + 0xc) > 3) {
		return -5;
	}
	slot = gv_FindSlotEntryFiltered(entity2, entity1, 0, (void*) gv_IsGraveSlotFree, *(int*) (req + 0xc));
	if (slot == 0) {
		return -7;
	}
	slot->f_4 = entity2->entity_id.s32;
	slot->f_8.u16 = entity2->max_hp.u16;
	slot->f_a.u16 = *(unsigned short*) (req + 0x11) + (unsigned short) gm_GameTime.a;
	slot->f_c = 0xff;
	for (j = 0; j < gm_PowerOfTwoMasks[*(int*) (req + 0xc)]; j++) {
		*(int*) (slot->f_10 + j * 0x44) = -1;
	}
	if (*(int*) (req + 0x13) > 0) {
		gm_SubObjectNoKill(
			entity2->entity_id.s32,
			(unsigned short) ((int*) gm_TownRegionTable)[gm_ActiveTownIndex * 189],
			*(int*) (req + 0x13)
		);
		gm_AddObjekt(
			*(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity1->slot_index.u16] + 4),
			(unsigned short) ((int*) gm_TownRegionTable)[gm_ActiveTownIndex * 189],
			(int) (*(int*) (req + 0x13) * gv_GraveOwnerShare[*(int*) (req + 0xc)])
		);
		off = entity1->slot_index.u16 * (int) sizeof(ENTITY_RECORD);
		player = gm_EntitySlotTable + off;
		if ((char*) entity2 != player && gm_EntitySlotTable[off + 2] == 6) {
			he_NotifyFriedhofEvent08(
				player,
				entity2,
				entity1,
				*(int*) (req + 0xc),
				*(int*) (req + 0x13),
				(*(int*) (req + 0x13) * gv_GraveOwnerShare[*(int*) (req + 0xc)])
			);
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004f2810 */
/* ADDRESS: GOLD 0x004f0700 */
/* ADDRESS: GOLDDETL 0x004de8d0 */
/* ADDRESS: GOLDDE 0x004f0700 */
int gv_SendExtendProductionTime(ENTITY_SLOT* slot, int building, int worktype, int slotIndex, short duration, int cost)
{
	GV_SLOT_COMMAND_MSG msg;

	if (slot == 0 || building == 0 || slotIndex == -1) {
		return -1;
	}
	msg.command = 2;
	msg.entity_id = slot->entity_id.s32;
	msg.building_id = *(int*) ((char*) building + 1);
	msg.slot_type = worktype;
	msg.slot_index = slotIndex;
	msg.duration = duration;
	msg.value = cost;
	return gv_EnqueueSlotCommand(&msg);
}
#endif

/* Frees a 3-field slot: releases the two tracked pointers at
 * +0x1c and +0x20 (if set), then the slot itself. */
#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x1000fd50 */
void d3sm_Destroy(int* slot)
{
	if (slot == 0) {
		return;
	}
	if (slot[7] != 0) {
		m_FreeTracked((void*) slot[7]);
		slot[7] = 0;
	}
	if (slot[8] != 0) {
		m_FreeTracked((void*) slot[8]);
		slot[8] = 0;
	}
	m_FreeTracked((void*) slot);
}
#endif

extern void* gv_GetSlotEntry(void* worker, int worktype, unsigned char job);

#pragma intrinsic(strcpy)

/* 4-byte value plus its trailing flag byte, copied as one 5-byte unit. */
#pragma pack(push, 1)
/* SIZE 0x5 */
struct slot_tail {
	int value;
	char flag;
};
#pragma pack(pop)

/* ADDRESS: SERVERDE 0x1000fda0 */
int AssignProductionSlot(void* req)
{
	void* building;
	void* owner;
	void* workers;
	void* slot;
	int* entries;
	int* selected;
	int* walk;
	int count;
	int i;

	gm_ResolveEntityById(&building, 0, 0, *(int*) ((char*) req + 8));
	if (!building || *(unsigned short*) ((char*) building + 0x27) == 0xffff ||
		(char*) &g_slot_table + *(unsigned short*) ((char*) building + 0x27) * 0x21c == (char*) gm_CityEntity) {
		return -1;
	}
	if (g_entity_type_table[*(unsigned char*) building + *(unsigned char*) building * 588] != 0x1d) {
		return -2;
	}
	workers = *(void**) ((char*) building + 0x65);
	if (!workers) {
		return -3;
	}
	if (!gv_CheckSlotActive(workers, *(int*) ((char*) req + 0xc))) {
		return -4;
	}
	gm_ResolveEntityById(0, 0, &owner, *(int*) ((char*) req + 4));
	if (!owner) {
		return -6;
	}
	slot = gv_GetSlotEntry(workers, *(int*) ((char*) req + 0xc), *(unsigned char*) ((char*) req + 0x10));
	if (!slot || *(unsigned short*) ((char*) slot + 8) != *(unsigned short*) ((char*) owner + 0x50)) {
		return -7;
	}

	i = 0;
	entries = *(int**) ((char*) slot + 0x10);
	selected = entries;
	count = gv_GraveWorkerEntryCapacityByType[*(int*) ((char*) req + 0xc)];
	for (; i < count; i++) {
		walk = (int*) ((char*) entries + i * 0x44);
		if (*selected == -1) {
			break;
		}
		if (*walk == -1) {
			selected = &entries[i * 17];
			break;
		}
		if (*(int*) ((char*) selected + 0x40) > *(int*) ((char*) walk + 0x40)) {
			selected = walk;
		}
	}

	*selected = *(int*) ((char*) owner + 4);
	strcpy((char*) selected + 4, (char*) owner + 0x30);
	strcpy((char*) selected + 0x14, (char*) owner + 0x40);
	*(struct slot_tail*) ((char*) selected + 0x24) = *(struct slot_tail*) ((char*) owner + 0x80);
	*(int*) ((char*) selected + 0x2c) = (unsigned char) *((char*) owner + 0x167);
	*(int*) ((char*) selected + 0x30) = (unsigned char) *((char*) owner + 0xd);
	*(int*) ((char*) selected + 0x34) = (unsigned char) *((char*) owner + 0x164);
	*(int*) ((char*) selected + 0x38) = (unsigned char) *((char*) owner + 9);
	*(int*) ((char*) selected + 0x40) = gm_CurrentYear;
	*(int*) ((char*) selected + 0x3c) = *(int*) ((char*) owner + 0x18c);
	return 0;
}

/* 189 4-byte entries per object type; only the low word of each entry is read. */
extern void* gv_FindSlotEntryFiltered(void* a, void* b, void* c, void* d, int e);
extern int gm_SubObjectNoKill(int parent_entity_id, int object_type, int amount); /* 0x10016ea0 */
extern int gm_AddObjekt(int parent_entity_id, int object_type, int amount);

/* ADDRESS: SERVERDE 0x1000ff90 */
int gv_HireProductionWorker(void* req)
{
	void* entity1;
	void* entity2;
	void* workers;
	void* slot;
	unsigned char field_id;
	unsigned short word1;
	unsigned short word2;
	int ftol_val;
	int j;

	gm_ResolveEntityById(&entity1, 0, 0, *(int*) ((char*) req + 8));
	if (!entity1 || *(unsigned short*) ((char*) entity1 + 0x27) == 0xffff ||
		(char*) &g_slot_table + *(unsigned short*) ((char*) entity1 + 0x27) * 0x21c == (char*) gm_CityEntity) {
		return -1;
	}
	field_id = *(unsigned char*) entity1;
	if (g_entity_type_table[field_id + field_id * 588] != 0x1d) {
		return -2;
	}
	workers = *(void**) ((char*) entity1 + 0x65);
	if (!workers) {
		return -3;
	}
	if (!gv_CheckSlotActive(workers, *(int*) ((char*) req + 0xc))) {
		return -4;
	}
	gm_ResolveEntityById(0, 0, &entity2, *(int*) ((char*) req + 4));
	if (!entity2) {
		return -6;
	}
	if (*(int*) ((char*) req + 0xc) < 0 || *(int*) ((char*) req + 0xc) > 3) {
		return -5;
	}
	slot = gv_FindSlotEntryFiltered(entity2, entity1, 0, (void*) gv_eval_SlotFrei, *(int*) ((char*) req + 0xc));
	if (!slot) {
		return -7;
	}
	*(int*) ((char*) slot + 4) = *(int*) ((char*) entity2 + 4);
	*(unsigned short*) ((char*) slot + 8) = *(unsigned short*) ((char*) entity2 + 0x50);
	*(unsigned short*) ((char*) slot + 0xa) =
		*(unsigned short*) ((char*) req + 0x11) + *(unsigned short*) ((char*) &gm_CurrentYear);
	*(unsigned char*) ((char*) slot + 0xc) = 0xff;
	for (j = 0; j < gv_GraveWorkerEntryCapacityByType[*(int*) ((char*) req + 0xc)]; j++) {
		*(int*) ((char*) *(void**) ((char*) slot + 0x10) + j * 0x44) = -1;
	}
	if (*(int*) ((char*) req + 0x13) > 0) {
		word1 = (unsigned short) g_entity_slot_table[(unsigned int) *(unsigned char*) &gm_ActiveTownIndex * 189];
		gm_SubObjectNoKill(*(int*) ((char*) entity2 + 4), word1, *(int*) ((char*) req + 0x13));
		word2 = (unsigned short) g_entity_slot_table[(unsigned int) *(unsigned char*) &gm_ActiveTownIndex * 189];
		ftol_val = (int) (*(int*) ((char*) req + 0x13) * gv_GraveOwnerShare[*(int*) ((char*) req + 0xc)]);
		gm_AddObjekt(
			*(int*) ((char*) &g_entity_id_field + *(unsigned short*) ((char*) entity1 + 0x27) * 0x21c),
			word2,
			ftol_val
		);
	}
	return 0;
}

/* 189 4-byte entries per object type; only the low word of each entry is read. */

/* Extends a production slot's remaining time: resolves the building's
 * entity, verifies the grave slot, then adds the building's production
 * time to the slot and accumulates the produced goods. */
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
#define gv_ExtendValidGrave(grave_id) ((char*) &g_slot_table + (grave_id) * 0x21c != (char*) gm_CityEntity)
#define gv_ExtendType(field_id) (g_entity_type_table[(field_id) + (field_id) * 588])
#else
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#define g_entity_slot_table ((unsigned int*) (gm_TownTable + 0x54))
#define gv_ExtendValidGrave(grave_id) (gm_EntitySlotTable + (grave_id) * 0x21c != gm_CityEntity)
#define gv_ExtendType(field_id) (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(field_id)].category)
#endif
/* ADDRESS: SERVERDE 0x10010190 */
/* ADDRESS: GOLDTL 0x004f2880 */
/* ADDRESS: GOLDDETL 0x004de940 */
/* ADDRESS: GOLDDE 0x004f0770 */
unsigned int gv_ExtendProductionTime(uint32_t* building)
{
	void* entity;
	void* workers;
	void* object;
	void* slot;
	unsigned short grave_id;
	unsigned char field_id;
	unsigned short word1;
	unsigned short word2;
	int obj4;
	int ftol_val;

	gm_ResolveEntityById(&entity, 0, 0, *(int*) ((char*) building + 8));
	if (entity) {
		grave_id = *(unsigned short*) ((char*) entity + 0x27);
		if (grave_id != 0xffff) {
			if (gv_ExtendValidGrave(grave_id)) {
				field_id = *(unsigned char*) entity;
				if (gv_ExtendType(field_id) != 0x1d) {
					return -2;
				}
				workers = *(void**) ((char*) entity + 0x65);
				if (!workers) {
					return -3;
				}
				if (!gv_CheckSlotActive(workers, *(int*) ((char*) building + 0xc))) {
					return -4;
				}
				gm_ResolveEntityById(0, 0, &object, *(int*) ((char*) building + 4));
				if (!object) {
					return -6;
				}
				slot = gv_GetSlotEntry(
					workers,
					*(int*) ((char*) building + 0xc),
					*(unsigned char*) ((char*) building + 0x10)
				);
				if (!slot) {
					return -7;
				}
				*(short*) ((char*) slot + 0xa) += *(short*) ((char*) building + 0x11);
				if (*(int*) ((char*) building + 0x13) > 0) {
					obj4 = *(int*) ((char*) object + 4);
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
					word1 = (unsigned short)
						g_entity_slot_table[(unsigned int) *(unsigned char*) &gm_ActiveTownIndex * 189];
					gm_SubObjectNoKill(obj4, word1, *(int*) ((char*) building + 0x13));
					word2 = (unsigned short)
						g_entity_slot_table[(unsigned int) *(unsigned char*) &gm_ActiveTownIndex * 189];
					ftol_val = (int) (*(int*) ((char*) building + 0x13) *
									  gv_GraveOwnerShare[*(int*) ((char*) building + 0xc)]);
					gm_AddObjekt(
						*(int*) ((char*) &g_entity_id_field + *(unsigned short*) ((char*) entity + 0x27) * 0x21c),
						word2,
						ftol_val
					);
#else
					word1 = (unsigned short) g_entity_slot_table[(unsigned int) gm_ActiveTownIndex * 189];
					gm_SubObjectNoKill(obj4, word1, *(int*) ((char*) building + 0x13));
					word2 = (unsigned short) g_entity_slot_table[(unsigned int) gm_ActiveTownIndex * 189];
					ftol_val = (int) (*(int*) ((char*) building + 0x13) *
									  gv_GraveOwnerShare[*(int*) ((char*) building + 0xc)]);
					gm_AddObjekt(
						*(int*) (gm_EntitySlotTable + 4 + *(unsigned short*) ((char*) entity + 0x27) * 0x21c),
						word2,
						ftol_val
					);
#endif
				}
				return 0;
			}
		}
	}
	return -1;
}
#undef gv_ExtendValidGrave
#undef gv_ExtendType
#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
#undef g_entity_slot_table
#endif

#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x10010320 */
int gv_SetGraveHolder(void* a)
{
	void* rec;
	void* rec2;
	void* slot;
	unsigned short slot_off;
	unsigned short limit;
	int owner_id;
	int worker;
	int type;

	owner_id = -1;
	limit = 0xffff;
	slot_off = limit;
	gm_ResolveEntityById(&rec, 0, 0, *(int*) ((char*) a + 8));
	if (rec == 0 || *(unsigned short*) ((char*) rec + 0x27) == limit ||
		(unsigned int) g_slot_table + (unsigned int) (*(unsigned short*) ((char*) rec + 0x27) & limit) * 540 ==
			gm_CityEntity) {
		return -1;
	}
	type = *(unsigned char*) rec;
	if (*(unsigned char*) (g_entity_type_table + type + type * 0x24c) != 0x1d) {
		return -2;
	}
	worker = *(int*) ((char*) rec + 0x65);
	if (worker == 0) {
		return -3;
	}
	if (!gv_CheckSlotActive((void*) worker, *(int*) ((char*) a + 0xc))) {
		return -4;
	}
	if (*(int*) ((char*) a + 4) != -1) {
		gm_ResolveEntityById(0, 0, &rec2, *(int*) ((char*) a + 4));
		if (rec2 == 0) {
			return -6;
		}
		owner_id = *(int*) ((char*) a + 4);
		slot_off = *(unsigned short*) ((char*) rec2 + 0x50);
	}
	slot = gv_GetSlotEntry((void*) worker, *(int*) ((char*) a + 0xc), *(unsigned char*) ((char*) a + 0x10));
	if (slot == 0) {
		return -7;
	}
	*(unsigned short*) ((char*) slot + 8) = slot_off;
	*(int*) ((char*) slot + 4) = owner_id;
	return 0;
}
#endif
#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004f2a10 */
/* ADDRESS: GOLD 0x004f0900 */
/* ADDRESS: GOLDDETL 0x004dead0 */
/* ADDRESS: GOLDDE 0x004f0900 */
int gv_SendSetGraveOwner(int* a, char* b, int c, int d)
{
	GV_SLOT_COMMAND_MSG msg;
	int t;

	if (b == 0 || d == -1) {
		return -1;
	}
	if (a == 0) {
		t = -1;
	}
	else {
		t = a[1];
	}
	msg.entity_id = t;
	msg.building_id = *(int*) (b + 1);
	msg.command = 3;
	msg.slot_type = c;
	msg.slot_index = d;
	msg.duration = 0;
	msg.value = 0;
	return gv_EnqueueSlotCommand(&msg);
}

/* ADDRESS: GOLDTL 0x004f2a80 */
/* ADDRESS: GOLD 0x004f0970 */
/* ADDRESS: GOLDDETL 0x004deb40 */
/* ADDRESS: GOLDDE 0x004f0970 */
int gv_SetGraveHolder(void* a)
{
	void* rec;
	void* rec2;
	void* slot;
	unsigned short slot_off;
	unsigned short limit;
	int owner_id;
	int worker;
	int type;

	owner_id = -1;
	limit = 0xffff;
	slot_off = limit;
	gm_ResolveEntityById(&rec, 0, 0, *(int*) ((char*) a + 8));
	if (rec == 0 || *(unsigned short*) ((char*) rec + 0x27) == limit ||
		gm_EntitySlotTable + (unsigned int) (*(unsigned short*) ((char*) rec + 0x27) & limit) * 540 == gm_CityEntity) {
		return -1;
	}
	type = *(unsigned char*) rec;
	if (*(unsigned char*) (((unsigned char*) g_entity_type_table) + type + type * 0x24c) != 0x1d) {
		return -2;
	}
	worker = *(int*) ((char*) rec + 0x65);
	if (worker == 0) {
		return -3;
	}
	if (!gv_CheckSlotActive((void*) worker, *(int*) ((char*) a + 0xc))) {
		return -4;
	}
	if (*(int*) ((char*) a + 4) != -1) {
		gm_ResolveEntityById(0, 0, &rec2, *(int*) ((char*) a + 4));
		if (rec2 == 0) {
			return -6;
		}
		owner_id = *(int*) ((char*) a + 4);
		slot_off = *(unsigned short*) ((char*) rec2 + 0x50);
	}
	slot = gv_GetSlotEntry((void*) worker, *(int*) ((char*) a + 0xc), *(unsigned char*) ((char*) a + 0x10));
	if (slot == 0) {
		return -7;
	}
	*(unsigned short*) ((char*) slot + 8) = slot_off;
	*(int*) ((char*) slot + 4) = owner_id;
	return 0;
}
#endif

/* Validates and activates a graveyard section: resolves the section's
 * entity, checks the grave slot is a free graveyard field, then enables
 * the production slots of the worker array for the section's field type. */
#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x10010440 */
int gv_ActivateSection(void* cmd)
{
	void* entity;
	void* workers;
	void* resolved;
	unsigned short grave_id;
	unsigned char field_id;
	int field_type;

	gm_ResolveEntityById(&entity, 0, 0, *(int*) ((char*) cmd + 8));
	if (entity) {
		grave_id = *(unsigned short*) ((char*) entity + 0x27);
		if (grave_id != 0xffff) {
			if ((char*) &g_slot_table + grave_id * 0x21c != (char*) gm_CityEntity) {
				field_id = *(unsigned char*) entity;
				if (g_entity_type_table[field_id + field_id * 588] != 0x1d) {
					return -2;
				}
				workers = *(void**) ((char*) entity + 0x65);
				if (!workers) {
					return -3;
				}
				gm_ResolveEntityById(0, 0, &resolved, *(int*) ((char*) cmd + 4));
				if (!resolved) {
					return -6;
				}
				field_type = *(int*) ((char*) cmd + 0xc);
				if (field_type == 3) {
					if (*(int*) ((char*) workers + 0x14) && *(int*) ((char*) workers + 4) >= 3) {
						*(char*) ((char*) workers + 0x1b) = 1;
						*(char*) ((char*) workers + 0x1a) = 1;
						*(char*) ((char*) workers + 0x19) = 1;
						return 0;
					}
					return -7;
				}
				if (field_type == 2) {
					if (*(int*) ((char*) workers + 0x10) != 0) {
						if (*(int*) ((char*) workers + 4) >= 2) {
							*(char*) ((char*) workers + 0x1a) = 1;
							*(char*) ((char*) workers + 0x19) = 1;
							return 0;
						}
					}
					return -7;
				}
				if (field_type == 1) {
					if (*(int*) ((char*) workers + 0xc) == 0) {
						return -7;
					}
					*(char*) ((char*) workers + 0x19) = 1;
					return 0;
				}
				return -8;
			}
		}
	}
	return -1;
}
#endif
#if !defined(REBREW_SERVER)
#include "Develop/DieGildeAddOn/game/entity_record.h"

/* ADDRESS: GOLDTL 0x004f2ba0 */
/* ADDRESS: GOLD 0x004f0a90 */
/* ADDRESS: GOLDDETL 0x004dec60 */
/* ADDRESS: GOLDDE 0x004f0a90 */
int gv_RequestActivateSection(char* owner, char* entity, int fieldType)
{
	GV_SLOT_COMMAND_MSG msg;
	int value;

	if (entity == 0) {
		return -1;
	}
	if (owner == 0) {
		value = -1;
	}
	else {
		value = ((ENTITY_SLOT*) owner)->entity_id.s32;
	}
	msg.entity_id = value;
	msg.building_id = ((BUILDING_RECORD*) entity)->entity_id.s32;
	msg.command = 4;
	msg.slot_type = fieldType;
	msg.slot_index = 0;
	msg.duration = 0;
	msg.value = 0;
	return gv_EnqueueSlotCommand(&msg);
}

/* ADDRESS: GOLDTL 0x004f2c00 */
/* ADDRESS: GOLD 0x004f0af0 */
/* ADDRESS: GOLDDETL 0x004decc0 */
/* ADDRESS: GOLDDE 0x004f0af0 */
int gv_ActivateSection(void* cmd)
{
	void* entity;
	void* workers;
	void* resolved;
	unsigned short grave_id;
	unsigned char field_id;
	int field_type;

	gm_ResolveEntityById(&entity, 0, 0, *(int*) ((char*) cmd + 8));
	if (entity) {
		grave_id = *(unsigned short*) ((char*) entity + 0x27);
		if (grave_id != 0xffff) {
			if (((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[grave_id]) != (char*) gm_CityEntity) {
				field_id = *(unsigned char*) entity;
				if (((unsigned char*) g_entity_type_table)[field_id + field_id * 588] != 0x1d) {
					return -2;
				}
				workers = *(void**) ((char*) entity + 0x65);
				if (!workers) {
					return -3;
				}
				gm_ResolveEntityById(0, 0, &resolved, *(int*) ((char*) cmd + 4));
				if (!resolved) {
					return -6;
				}
				field_type = *(int*) ((char*) cmd + 0xc);
				if (field_type == 3) {
					if (*(int*) ((char*) workers + 0x14) && *(int*) ((char*) workers + 4) >= 3) {
						*(char*) ((char*) workers + 0x1b) = 1;
						*(char*) ((char*) workers + 0x1a) = 1;
						*(char*) ((char*) workers + 0x19) = 1;
						return 0;
					}
					return -7;
				}
				if (field_type == 2) {
					if (*(int*) ((char*) workers + 0x10) != 0) {
						if (*(int*) ((char*) workers + 4) >= 2) {
							*(char*) ((char*) workers + 0x1a) = 1;
							*(char*) ((char*) workers + 0x19) = 1;
							return 0;
						}
					}
					return -7;
				}
				if (field_type == 1) {
					if (*(int*) ((char*) workers + 0xc) == 0) {
						return -7;
					}
					*(char*) ((char*) workers + 0x19) = 1;
					return 0;
				}
				return -8;
			}
		}
	}
	return -1;
}

/* ADDRESS: GOLDTL 0x004f2d30 */
/* ADDRESS: GOLD 0x004f0c20 */
/* ADDRESS: GOLDDETL 0x004dedf0 */
/* ADDRESS: GOLDDE 0x004f0c20 */
int gv_RequestUpdateProductionProgress(int building, int slot_type, int slot_index, int delta)
{
	GV_SLOT_COMMAND_MSG msg;

	if (building == 0 || slot_index == -1) {
		return -1;
	}
	msg.command = 5;
	msg.entity_id = -1;
	msg.building_id = *(int*) ((char*) building + 1);
	msg.slot_type = slot_type;
	msg.slot_index = slot_index;
	msg.duration = 0;
	msg.value = delta;
	return gv_EnqueueSlotCommand(&msg);
}
#endif

/* ADDRESS: GOLDDETL 0x004dee50 */
/* ADDRESS: GOLDDE 0x004f0c80 */
int gv_UpdateGraveCondition(void* building)
{
	void* entity;
	unsigned short grave_id;
	unsigned char field_id;
	void* workers;
	void* slot;
	int sum;
	int neg;

	gm_ResolveEntityById(&entity, 0, 0, *(int*) ((char*) building + 8));
	if (entity) {
		grave_id = *(unsigned short*) ((char*) entity + 0x27);
		if (grave_id != 0xffff) {
			if (gv_SlotTable + grave_id * 0x21c != gv_SlotTableEnd) {
				field_id = *(unsigned char*) entity;
				if (g_entity_type_table[field_id + field_id * 588] != 0x1d) {
					return -2;
				}
				workers = *(void**) ((char*) entity + 0x65);
				if (!workers) {
					return -3;
				}
				if (!gv_CheckSlotActive(workers, *(int*) ((char*) building + 0xc))) {
					return -4;
				}
				slot = gv_GetSlotEntry(
					workers,
					*(int*) ((char*) building + 0xc),
					*(unsigned char*) ((char*) building + 0x10)
				);
				if (!slot) {
					return -7;
				}
				sum = *(unsigned char*) ((char*) slot + 0xc);
				sum = *(int*) ((char*) building + 0x13) + sum;
				/* Spelling the negative clamp as an explicit setle/dec/and
				 * mask, rather than a ternary, is what emits the target's
				 * byte-load-then-copy pair ahead of the add. */
				neg = (sum <= 0) ? 1 : 0;
				sum &= neg - 1;
				if (sum >= 0xff) {
					sum = 0xff;
				}
				*(unsigned char*) ((char*) slot + 0xc) = (unsigned char) sum;
				return 0;
			}
		}
	}
	return -1;
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004f2e80 */
/* ADDRESS: GOLD 0x004f0d70 */
/* ADDRESS: GOLDDETL 0x004def40 */
/* ADDRESS: GOLDDE 0x004f0d70 */
int gv_SendSpawnEntities(int building, int count)
{
	GV_SLOT_COMMAND_MSG msg;

	if (building == 0) {
		return -1;
	}
	msg.command = 6;
	msg.entity_id = -1;
	msg.building_id = *(int*) ((char*) building + 1);
	msg.slot_type = 0;
	msg.slot_index = 0;
	msg.duration = 0;
	msg.value = count;
	return gv_EnqueueSlotCommand(&msg);
}
#endif

#if defined(REBREW_SERVER)
extern int gv_SpawnEntities(void* building, int count);
#define gv_ValidateValidGrave(grave_id) ((char*) &g_slot_table + (grave_id) * 0x21c != (char*) gm_CityEntity)
#define gv_ValidateType(field_id) (g_entity_type_table[(field_id) + (field_id) * 588])
#define gv_ValidateDispatch(entity, cmd) gv_SpawnEntities((entity), *(int*) ((char*) (cmd) + 0x13))
#elif defined(REBREW_GOLD)
#define gv_ValidateValidGrave(grave_id) ((char*) &g_slot_table + (grave_id) * 0x21c != (char*) gm_CityEntity)
#define gv_ValidateType(field_id) (g_entity_type_table[(field_id) + (field_id) * 588])
#define gv_ValidateDispatch(entity, cmd) gm_AssignBuildingResidents((entity), *(int*) ((char*) (cmd) + 0x13))
#else
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#define gv_ValidateValidGrave(grave_id) (gm_EntitySlotTable + (grave_id) * 0x21c != gm_CityEntity)
#define gv_ValidateType(field_id) (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(field_id)].category)
#define gv_ValidateDispatch(entity, cmd) gm_AssignBuildingResidents((entity), *(int*) ((char*) (cmd) + 0x13))
#endif

/* ADDRESS: GOLDTL 0x004f2ee0 */
/* ADDRESS: GOLDDETL 0x004defa0 */
/* ADDRESS: GOLDDE 0x004f0dd0 */
int gv_ValidateEntityAction(void* cmd)
{
	void* entity;
	unsigned short grave_id;
	unsigned char field_id;
#if !defined(REBREW_SERVER)
	int v;
#endif

	gm_ResolveEntityById(&entity, 0, 0, *(int*) ((char*) cmd + 8));
	if (entity) {
		grave_id = *(unsigned short*) ((char*) entity + 0x27);
		if (grave_id != 0xffff) {
			if (gv_ValidateValidGrave(grave_id)) {
				field_id = *(unsigned char*) entity;
				if (gv_ValidateType(field_id) != 0x1d) {
					return -2;
				}
				if (*(void**) ((char*) entity + 0x65) == 0) {
					return -3;
				}
#if defined(REBREW_SERVER)
				return gv_SpawnEntities(entity, *(int*) ((char*) cmd + 0x13)) > 0 ? 0 : -4;
#else
				v = gv_ValidateDispatch(entity, cmd);
				return v <= 0 ? -4 : 0;
#endif
			}
		}
	}
	return -1;
}
#undef gv_ValidateValidGrave
#undef gv_ValidateType
#undef gv_ValidateDispatch

#if !defined(REBREW_SERVER)
int gm_SubObjectNoKill(int parent_entity_id, int object_type, int amount);
int gm_AddObjekt(int parent_entity_id, int object_type, int amount);

/* ADDRESS: GOLDTL 0x004f2f90 */
/* ADDRESS: GOLD 0x004f0e80 */
/* ADDRESS: GOLDDETL 0x004df050 */
/* ADDRESS: GOLDDE 0x004f0e80 */
void gv_SendMoveSlotEntry(
	int payer,
	int dstWorktype,
	BUILDING_RECORD* building,
	int srcWorktype,
	char srcSlotIndex,
	int cost
)
{
	GV_MOVE_SLOT_MSG message;

	message.payer_id = *(int*) ((char*) payer + 4);
	message.building_id = building->entity_id.s32;
	message.source_type = srcWorktype;
	message.source_index = srcSlotIndex;
	message.destination_type = dstWorktype;
	message.cost = cost;
	cm_RequestMoveSlot(&message);
}
#endif

/* Moves a graveyard worker's slot entry into the field it currently works in:
 * resolve the command's entity and the worker entity, reject the empty or
 * inactive slot, find the free destination entry, migrate the source entry
 * (0x44 bytes, 17 dwords), clear the source, then account the produced goods
 * for the current season. */
/* ADDRESS: SERVER 0x10011940 */
/* ADDRESS: SERVERDE 0x10010710 */
/* ADDRESS: GOLDDETL 0x004df0a0 */
/* ADDRESS: GOLDDE 0x004f0ed0 */
int gv_MoveSlotEntry(void* a)
{
#if defined(REBREW_SERVER) && !defined(REBREW_SERVERDE)
	void* cmd;
	void* rec2;
	void* slot;
	void* found2;
	void* found;
	int* src_entry;
	int* dst_entry;
	int* dst_end;
	int* src_end;
	int src_count;
	int clear;
	int count;
	int i;

	cmd = a;
	gm_ResolveEntityById(0, 0, &a, *(int*) a);
	if (a == 0) {
		return -6;
	}
	gm_ResolveEntityById(&rec2, 0, 0, *(int*) ((char*) cmd + 4));
	/* The three -1 exits share one epilogue in the target (0x10011bd8),
	 * reached by a far jump from each guard. */
	if (rec2 == 0 || *(unsigned short*) ((char*) rec2 + 0x27) == 0xffff ||
		(unsigned int) g_slot_table + (*(unsigned short*) ((char*) rec2 + 0x27) & 0xffff) * 540 ==
			(char*) gm_CityEntity) {
		return -1;
	}
	if (*(unsigned char*) (g_entity_type_table + *(unsigned char*) rec2 + *(unsigned char*) rec2 * 588) != 0x1d) {
		return -2;
	}
	slot = *(void**) ((char*) rec2 + 0x65);
	if (slot == 0) {
		return -3;
	}
	if (!gv_CheckSlotActive(slot, *(int*) ((char*) cmd + 8))) {
		return -4;
	}
	found = gv_GetSlotEntry(slot, *(int*) ((char*) cmd + 8), *(unsigned char*) ((char*) cmd + 0xc));
	/* One -7 epilogue in the target at 0x10011a7b, shared by all three
	 * guards. */
	if (found == 0) {
		goto fail7;
	}
	if (*(unsigned short*) ((char*) found + 8) != *(unsigned short*) ((char*) a + 0x50)) {
		goto fail7;
	}

	src_entry = *(int**) ((char*) found + 0x10);
	/* The source bound is computed before the call (0x10011a4d) and spilled
	 * to [esp+0x10]. */
	src_count = gv_GraveWorkerEntryCapacityByType[*(int*) ((char*) cmd + 8)];
	found2 = gv_FindSlotEntryFiltered(a, rec2, 0, (void*) gv_eval_SlotFrei, *(int*) ((char*) cmd + 0xd));
	if (found2 == 0) {
		goto fail7;
	}
	dst_entry = *(int**) ((char*) found2 + 0x10);
	dst_end = dst_entry + gv_GraveWorkerEntryCapacityByType[*(int*) ((char*) cmd + 0xd)] * 17;
	src_end = src_entry + src_count * 17;

	if (dst_entry < dst_end) {
		for (;;) {
			if (*dst_entry == -1) {
				/* Skip occupied source entries by walking src, not dst;
				 * both bounds are the ends, not each other (0x10011ac0).
				 * The copy lives INSIDE the skip loop, exited by `break`:
				 * that is what emits the target's bare `jmp 0x10011ac4`
				 * back edge instead of a duplicated `cmp [ebx],-1`/`je`. */
				while (src_entry < src_end) {
					if (*src_entry != -1) {
						memcpy(dst_entry, src_entry, 0x44);
						memset(src_entry, 0, 0x44);
						*src_entry = -1;
						break;
					}
					src_entry += 0x11;
				}
				if (src_entry >= src_end) {
					goto done;
				}
			}
			dst_entry += 0x11;
			if (dst_entry < dst_end) {
				continue;
			}
			break;
		}
	}
done:

	/* The move clears the source entry (found) and fills the destination
	 * (found2): 0x10011b0d-0x10011b3e. */
	*(int*) ((char*) found2 + 4) = *(int*) ((char*) found + 4);
	*(int*) ((char*) found + 4) = -1;
	*(unsigned short*) ((char*) found2 + 8) = *(unsigned short*) ((char*) found + 8);
	*(unsigned short*) ((char*) found + 8) = 0xffff;
	/* 0xff is materialized once in a 32-bit register (0x10011b32) and reused
	 * by both the byte and the word store. */
	clear = 0xff;
	*(unsigned short*) ((char*) found2 + 0xa) = (unsigned short) (gm_CurrentYear + 0xa);
	*(unsigned char*) ((char*) found2 + 0xc) = (unsigned char) clear;
	*(unsigned short*) ((char*) found + 0xa) = (unsigned short) clear;
	*(int*) ((char*) cmd + 0x15) = gm_NextObjectId;

	count = *(int*) ((char*) cmd + 0x11);
	if (count > 0) {
		gm_SubObjectNoKill(
			*(int*) ((char*) a + 4),
			(unsigned int) *(unsigned short*) ((char*) g_entity_slot_table + gm_ActiveTownIndex * 756),
			count
		);
		/* fild re-reads the field (0x10011b7c) instead of the register, and
		 * the conversion is an implicit cast, not a pushed double. */
		i = (int) ((float) *(int*) ((char*) cmd + 0x11) * gv_GraveOwnerShare[*(int*) ((char*) cmd + 0xd)]);
		gm_AddObjekt(
			*(int*) ((int) g_slot_table + 4 + (unsigned short) *(unsigned short*) ((char*) rec2 + 0x27) * 540),
			(unsigned int) *(unsigned short*) ((char*) g_entity_slot_table + gm_ActiveTownIndex * 756),
			i
		);
	}
	return 0;

fail7:
	return -7;

fail1:
	return -1;
#elif defined(REBREW_SERVERDE)
	void* entity;
	void* rec2;
	void* slot;
	void* found2;
	void* found;
	int* src_entry;
	int* dst_entry;
	int* dst_end;
	int* src_end;
	int src_count;
	int clear;
	int count;
	int i;

	gm_ResolveEntityById(0, 0, &entity, *(int*) a);
	if (entity == 0) {
		return -6;
	}
	gm_ResolveEntityById(&rec2, 0, 0, *(int*) ((char*) a + 4));
	if (rec2 == 0 || *(unsigned short*) ((char*) rec2 + 0x27) == 0xffff ||
		(unsigned int) g_slot_table + (*(unsigned short*) ((char*) rec2 + 0x27) & 0xffff) * 540 ==
			(char*) gm_CityEntity) {
		goto fail1;
	}
	if (*(unsigned char*) (g_entity_type_table + *(unsigned char*) rec2 + *(unsigned char*) rec2 * 588) != 0x1d) {
		return -2;
	}
	slot = *(void**) ((char*) rec2 + 0x65);
	if (slot == 0) {
		return -3;
	}
	if (!gv_CheckSlotActive(slot, *(int*) ((char*) a + 8))) {
		return -4;
	}
	found = gv_GetSlotEntry(slot, *(int*) ((char*) a + 8), *(unsigned char*) ((char*) a + 0xc));
	if (found == 0) {
		goto fail7;
	}
	if (*(unsigned short*) ((char*) found + 8) != *(unsigned short*) ((char*) entity + 0x50)) {
		goto fail7;
	}

	src_entry = *(int**) ((char*) found + 0x10);
	src_count = gv_GraveWorkerEntryCapacityByType[*(int*) ((char*) a + 8)];
	found2 = gv_FindSlotEntryFiltered(entity, rec2, 0, (void*) gv_eval_SlotFrei, *(int*) ((char*) a + 0xd));
	if (found2 == 0) {
		goto fail7;
	}
	dst_entry = *(int**) ((char*) found2 + 0x10);
	dst_end = dst_entry + gv_GraveWorkerEntryCapacityByType[*(int*) ((char*) a + 0xd)] * 17;
	src_end = src_entry + src_count * 17;

	if (dst_entry < dst_end) {
		for (;;) {
			if (*dst_entry == -1) {
				while (src_entry < src_end) {
					if (*src_entry != -1) {
						memcpy(dst_entry, src_entry, 0x44);
						memset(src_entry, 0, 0x44);
						*src_entry = -1;
						break;
					}
					src_entry += 0x11;
				}
				if (src_entry >= src_end) {
					goto done;
				}
			}
			dst_entry += 0x11;
			if (dst_entry < dst_end) {
				continue;
			}
			break;
		}
	}
done:

	*(int*) ((char*) found2 + 4) = *(int*) ((char*) found + 4);
	*(int*) ((char*) found + 4) = -1;
	*(unsigned short*) ((char*) found2 + 8) = *(unsigned short*) ((char*) found + 8);
	*(unsigned short*) ((char*) found + 8) = 0xffff;
	clear = 0xff;
	*(unsigned short*) ((char*) found2 + 0xa) = (unsigned short) (gm_CurrentYear + 0xa);
	*(unsigned char*) ((char*) found2 + 0xc) = (unsigned char) clear;
	*(unsigned short*) ((char*) found + 0xa) = (unsigned short) clear;
	*(int*) ((char*) a + 0x15) = gm_NextObjectId;

	count = *(int*) ((char*) a + 0x11);
	if (count > 0) {
		gm_SubObjectNoKill(
			*(int*) ((char*) entity + 4),
			(unsigned int) *(unsigned short*) ((char*) g_entity_slot_table + gm_ActiveTownIndex * 756),
			count
		);
		i = (int) ((float) *(int*) ((char*) a + 0x11) * gv_GraveOwnerShare[*(int*) ((char*) a + 0xd)]);
		gm_AddObjekt(
			*(int*) ((int) g_slot_table + 4 + (unsigned short) *(unsigned short*) ((char*) rec2 + 0x27) * 540),
			(unsigned int) *(unsigned short*) ((char*) g_entity_slot_table + gm_ActiveTownIndex * 756),
			i
		);
	}
	return 0;

fail7:
	return -7;

fail1:
	return -1;
#else
	void* cmd;
	void* entity;
	void* rec2;
	void* slot;
	void* found2;
	void* found;
	int* src_entry;
	int* dst_entry;
	int* dst_end;
	int* src_end;
	int src_count;
	int count;

	cmd = a;
	gm_ResolveEntityById(0, 0, &entity, *(int*) a);
	if (entity == 0) {
		return -6;
	}
	gm_ResolveEntityById(&rec2, 0, 0, *(int*) ((char*) cmd + 4));
	if (rec2 == 0 || *(unsigned short*) ((char*) rec2 + 0x27) == 0xffff ||
		(char*) g_slot_table + (*(unsigned short*) ((char*) rec2 + 0x27)) * 540 == (char*) gm_CityEntity) {
		return -1;
	}
	if (*(unsigned char*) (g_entity_type_table + *(unsigned char*) rec2 + *(unsigned char*) rec2 * 588) != 0x1d) {
		return -2;
	}
	slot = *(void**) ((char*) rec2 + 0x65);
	if (slot == 0) {
		return -3;
	}
	if (!gv_CheckSlotActive(slot, *(int*) ((char*) cmd + 8))) {
		return -4;
	}
	found = gv_GetSlotEntry(slot, *(int*) ((char*) cmd + 8), *(unsigned char*) ((char*) cmd + 0xc));
	if (found == 0) {
		goto fail7;
	}
	if (*(unsigned short*) ((char*) found + 8) != *(unsigned short*) ((char*) entity + 0x50)) {
		goto fail7;
	}

	src_entry = *(int**) ((char*) found + 0x10);
	src_count = gv_GraveWorkerEntryCapacityByType[*(int*) ((char*) cmd + 8)];
	found2 = gv_FindSlotEntryFiltered(entity, rec2, 0, (void*) gv_IsGraveSlotFree, *(int*) ((char*) cmd + 0xd));
	if (found2 == 0) {
		goto fail7;
	}
	dst_entry = *(int**) ((char*) found2 + 0x10);
	dst_end = dst_entry + gv_GraveWorkerEntryCapacityByType[*(int*) ((char*) cmd + 0xd)] * 17;
	src_end = src_entry + src_count * 17;

	if (dst_entry < dst_end) {
		for (;;) {
			if (*dst_entry == -1) {
				while (src_entry < src_end) {
					if (*src_entry != -1) {
						memcpy(dst_entry, src_entry, 0x44);
						memset(src_entry, 0, 0x44);
						*src_entry = -1;
						break;
					}
					src_entry += 0x11;
				}
				if (src_entry >= src_end) {
					goto done;
				}
			}
			dst_entry += 0x11;
			if (dst_entry < dst_end) {
				continue;
			}
			break;
		}
	}
done:

	*(int*) ((char*) found2 + 4) = *(int*) ((char*) found + 4);
	*(int*) ((char*) found + 4) = -1;
	*(unsigned short*) ((char*) found2 + 8) = *(unsigned short*) ((char*) found + 8);
	*(unsigned short*) ((char*) found + 8) = 0xffff;
	*(unsigned short*) ((char*) found2 + 0xa) = (unsigned short) (gm_CurrentYear + 0xa);
	*(unsigned char*) ((char*) found2 + 0xc) = 0xff;
	*(unsigned short*) ((char*) found + 0xa) = 0xff;
	if (nt_ClientSocket != -1) {
		gm_NextEntityId = *(int*) ((char*) cmd + 0x15);
	}

	count = *(int*) ((char*) cmd + 0x11);
	if (count > 0) {
		gm_SubObjectNoKill(
			*(int*) ((char*) entity + 4),
			*(unsigned short*) (gm_TownTable + (unsigned char) gm_ActiveTownIndex * 756 + 0x54),
			count
		);
		gm_AddObjekt(
			*(int*) ((char*) g_slot_table + 4 + *(unsigned short*) ((char*) rec2 + 0x27) * 540),
			*(unsigned short*) (gm_TownTable + (unsigned char) gm_ActiveTownIndex * 756 + 0x54),
			(int) ((float) *(int*) ((char*) cmd + 0x11) * gv_GraveOwnerShare[*(int*) ((char*) cmd + 0xd)])
		);
	}
	return 0;

fail7:
	return -7;
#endif
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x004f3280 */
/* ADDRESS: GOLD 0x004f1170 */
/* ADDRESS: GOLDDETL 0x004df340 */
/* ADDRESS: GOLDDE 0x004f1170 */
int gv_SendAllocGraveyardWorker(char* obj, int fieldId, int slotIndex, int workerId, int actionKind)
{
	GV_WORKER_ALLOC_MSG m;

	if (*(unsigned short*) (obj + 0x27) == 0xffff ||
		*(unsigned short*) (obj + 0x27) == *((unsigned short*) gm_CityEntity) || slotIndex == -1) {
		return -1;
	}
	m.id = *(int*) (obj + 1);
	m.x0c = fieldId;
	m.x10 = slotIndex;
	m.x11 = workerId;
	m.x15 = actionKind;
	gm_TryRecordCrime(
		0x1b,
		1,
		((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (obj + 0x27)].entity_id,
		-1,
		*(int*) (obj + 1)
	);
	return cm_SendAllocGraveyardWorker(&m);
}
#endif

extern float gm_RandomFloat01(void);
extern char* strcpy(char* dest, const char* src);

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
#define GV_ADDON_CLIENT 1
struct Figure;
char* init_SpawnBuildingCharacter(int, int, int, int, int);
void ch_AssignHeadIcon(struct Figure*);
#else
#define GV_ADDON_CLIENT 0
#endif

/* ADDRESS: GOLD 0x004f1200 */
/* ADDRESS: GOLDDETL 0x004df3d0 */
/* ADDRESS: SERVERDE 0x100109b0 */
/* ADDRESS: GOLDDE 0x004f1200 */
uint gv_ExAllocGraveyardWorker(void* req)
{
	/* The Gold client has the add-on client body too: no log call, and the
	 * spawn and head-icon calls at 0x4f1556 and 0x4f155c. */
#if defined(REBREW_GOLD)
#undef GV_ADDON_CLIENT
#define GV_ADDON_CLIENT 1
	struct Figure;
	char* init_SpawnBuildingCharacter(int, int, int, int, int);
	void ch_AssignHeadIcon(struct Figure*);
#endif
	void* entry;
	void* entity;
	void* slot;
	void* workers;
	void* slot_ptr;
	int grave_cursor;
	char* grave;
	int chosen;
	int worker_entry_index;
	int count;
	int job_id;
	unsigned char field_id;
	int off;

	if (*(int*) ((char*) req + 0x15) != 0x1b && *(int*) ((char*) req + 0x15) != 0x1c) {
		return -6;
	}
	gm_ResolveEntityById(&entity, 0, 0, *(int*) ((char*) req + 8));
	if (!entity || *(unsigned short*) ((char*) entity + 0x27) == 0xffff ||
		(char*) g_slot_table + *(unsigned short*) ((char*) entity + 0x27) * 0x21c == (char*) gm_CityEntity) {
		return -1;
	}
	field_id = *(unsigned char*) entity;
	if (g_entity_type_table[field_id + field_id * 588] != 0x1d) {
		return -2;
	}
	workers = *(void**) ((char*) entity + 0x65);
	if (!workers) {
		return -3;
	}
	if (!gv_CheckSlotActive(workers, *(int*) ((char*) req + 0xc))) {
		return -4;
	}
	slot = gv_GetSlotEntry(workers, *(int*) ((char*) req + 0xc), *(unsigned char*) ((char*) req + 0x10));
	if (!slot) {
		return 0xffff;
	}
	slot_ptr = *(void**) ((char*) slot + 0x10);
	worker_entry_index = 0;
	count = gv_GraveWorkerEntryCapacityByType[*(int*) ((char*) req + 0xc)];
	if (worker_entry_index >= count) {
		goto fail_ffff;
	}
	job_id = *(int*) ((char*) req + 0x11);
	{
		char* q = (char*) slot_ptr;
		for (; worker_entry_index < count; worker_entry_index++, q = q + 0x44) {
			entry = q;
			if (*(int*) q == job_id) {
				break;
			}
		}
		slot_ptr = q;
	}
#if GV_ADDON_CLIENT || defined(REBREW_SERVERDE)
	if (*(int*) entry != job_id) {
		goto fail_ffff;
	}
#else
	if (!entry || *(int*) entry != job_id) {
		goto fail_ffff;
	}
#endif
	chosen = 0;
	grave_cursor = (int) g_slot_table;
	while (grave_cursor < (int) ((char*) g_slot_table + 0x65400)) {
		if (*(unsigned short*) grave_cursor == 0xffff) {
			break;
		}
		grave_cursor += 0x21c;
		chosen++;
	}
	if (chosen == 0x300) {
		chosen = 0;
		grave_cursor = (int) ((char*) g_slot_table + 2);
		while (grave_cursor < (int) ((char*) g_slot_table + 0x65402)) {
			if (*(unsigned char*) grave_cursor == 0xf) {
				break;
			}
			grave_cursor += 0x21c;
			chosen++;
		}
		if (chosen == 0x300) {
#if !GV_ADDON_CLIENT
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOn\\game\\friedhof_logic.c",
				0x6ef,
				"gv_ExAllocGraveyardWorker: array overflow...",
				1
			);
#endif
#if GV_ADDON_CLIENT || defined(REBREW_SERVERDE)
		fail_ffff:
#endif
			return 0xffff;
		}
	}
	if (*(unsigned char*) ((char*) g_slot_table + 2 + chosen * 0x21c) == 0xf) {
		gm_ActiveCharacterCount--;
	}
	off = chosen * 0x21c;
	grave = (char*) g_slot_table + off;
	memset(grave, 0, 0x21c);
	/* The 0xffff store goes through `grave` and the +4 store through the
	 * symbol: c2 cannot prove the two disjoint, so the +4 store depends on
	 * this one, giving the reference's `or eax,-1; mov word ptr [ebp],0xffff`
	 * at 0x10011db0.  The later slot-index store goes through the symbol,
	 * not `grave`, or msvc6 drops this store as dead. */
#if !GV_ADDON_CLIENT && !defined(REBREW_SERVERDE)
	*(unsigned short*) grave = 0xffff;
#endif
	*(int*) ((char*) g_slot_table + 4 + off) = -1;
	/* A loop, not memset: msvc6 turns it into the same rep stosd, but the
	 * destination stays its own register (`lea edx,[edx+...]; mov edi,edx`
	 * at 0x10011dbf) where memset computes it straight into edi, 5 bytes
	 * short (shapes 197).  Through the g_slot_table symbol it is a `lea`;
	 * through the raw address it is `add edx,0x100358fc`. */
#if defined(REBREW_SERVERDE)
	*(volatile unsigned short*) grave = 0xffff;
	for (worker_entry_index = 0; worker_entry_index < 8; worker_entry_index++) {
		*(int*) (g_slot_table + 0x5c + off + worker_entry_index * 4) = -1;
	}
#else
#if GV_ADDON_CLIENT
	*(unsigned short*) grave = 0xffff;
#endif
	for (worker_entry_index = 0; worker_entry_index < 8; worker_entry_index++) {
		*(int*) (g_slot_table + 0x5c + off + worker_entry_index * 4) = -1;
	}
#endif
	/* Plain /O2 issues equal-priority stores in source order.
	 * The slot-index store through the symbol may alias every later `grave`
	 * store and lifts it above them.  The citizen store's only successor is
	 * the `req` read, which may alias it, so it ties with the +2 store and
	 * issues right after the slot index (0x10011dff).  The byte copy is a
	 * named local: as a colouring candidate it takes ecx over the range of
	 * the constant 1, which moves the 1 to dl and hoists the `req` reload
	 * to 0x10011df5 (shapes 201).  Inline, the 1 takes cl and the reload
	 * edx; a plain read hoists above the counter stores. */
	{
		unsigned char type;

#if defined(REBREW_SERVERDE)
		gm_ActiveCharacterCount++;
		*(int*) (grave + 4) = gm_NextObjectId;
		*(unsigned short*) ((char*) g_slot_table + off) = (unsigned short) chosen;
		*(unsigned char*) (grave + 2) = 0x14;
		*(int*) (grave + 0x170) = (int) entity;
		*(int*) (grave + 0x16c) = (int) entity;
		*(int*) (grave + 0x1f0) = 0;
		*(int*) (grave + 0x210) = -1;
		*(unsigned char*) (grave + 0x215) = 0;
		*(unsigned char*) (grave + 0x216) = 0;
		*(unsigned char*) (grave + 0x217) = 0;
		*(unsigned char*) (grave + 0x218) = 1;
		gm_NextObjectId++;
#else
#if GV_ADDON_CLIENT
		int live;
		int seq;

		live = gm_ActiveCharacterCount + 1;
		gm_ActiveCharacterCount = live;
		seq = gm_NextObjectId;
		*(int*) (grave + 4) = seq;
		gm_NextObjectId = seq + 1;
		*(unsigned short*) ((char*) g_slot_table + off) = (unsigned short) chosen;
		*(unsigned char*) (grave + 2) = 0x14;
		*(int*) (grave + 0x170) = (int) entity;
		*(int*) (grave + 0x16c) = (int) entity;
#else
		*(int*) (grave + 0x170) = (int) entity;
		*(int*) (grave + 0x16c) = (int) entity;
		gm_ActiveCharacterCount++;
		*(int*) (grave + 4) = gm_NextObjectId++;
		*(unsigned short*) ((char*) g_slot_table + off) = (unsigned short) chosen;
		*(unsigned char*) (grave + 2) = 0x14;
#endif
		*(int*) (grave + 0x1f0) = 0;
		*(int*) (grave + 0x210) = -1;
		*(unsigned char*) (grave + 0x215) = 0;
		*(unsigned char*) (grave + 0x216) = 0;
		*(unsigned char*) (grave + 0x217) = 0;
		*(unsigned char*) (grave + 0x218) = 1;
#endif
		*(int*) (grave + 0x1e4) = 0x3f800000; /* 1.0f */
		*(unsigned char*) (grave + 8) = 0x64;
		*(unsigned short*) (grave + 0xa) = 0x10;
		*(unsigned char*) (grave + 0x164) = 0;
		*(unsigned char*) (grave + 0x166) = 0;
		type = *(volatile unsigned char*) ((char*) req + 0x15);
		*(unsigned char*) (grave + 0x165) = type;
		*(unsigned char*) (grave + 0x1f4) = 0;
		*(int*) (grave + 0x190) = 4;
		*(int*) (grave + 0x194) = 0;
		*(unsigned char*) (grave + 0xd) = 1;
		*(int*) (grave + 0x18c) = -1;
		*(int*) (grave + 0x20c) = -1;
		*(unsigned short*) (grave + 0x50) = 0x7fff;
	}
	{
		int n;
		for (n = 0; n < 5; n++) {
			*(unsigned char*) (grave + 0x80 + n) = *(unsigned char*) ((char*) entry + 0x24 + n) >> 1;
		}
	}
	*(unsigned char*) (grave + 9) = *(unsigned char*) ((char*) entry + 0x38);
	strcpy((char*) grave + 0x30, (char*) entry + 4);
	strcpy((char*) grave + 0x40, (char*) entry + 0x14);
	/* After both copies, as at 0x10011eed; volatile keeps it there. */
	*(volatile int*) (grave + 0x10) = 0;
	{
		int n;
		float f;
		double g;
		/* The product before the zero stores and the rest after lets the
		 * scheduler fill the x87 latency with those stores (0x10011ef5).
		 * The literal constant may alias the slot, so `fadd [0x100257c4]`
		 * stays behind the stores written before it: the sum goes between
		 * the +0x24 and +0x28 stores (0x10011f0b).  Dividing by `(float) g`
		 * rather than `g` gives `fdivr [mem]`; a plain variable divisor
		 * gives `fld; fdiv st,st(1)` plus a trailing `fstp st(0)`. */
		f = gm_RandomFloat01() * 4.0f;
		*(int*) (grave + 0x18) = 0;
		*(int*) (grave + 0x1c) = 0x447a0000; /* 1000.0f */
		*(int*) (grave + 0x20) = 0;
		*(int*) (grave + 0x24) = 0;
		g = f + 8.0f;
		*(unsigned short*) (grave + 0x28) = 0;
		*(int*) (grave + 0x2c) = 0;
		*(float*) (grave + 0x14) = 1000.0f / (float) g;
		/* Index expressions inline, each call inside its store: the index
		 * temporaries then rank below the strength-reduced n*0x300 (esi),
		 * n itself stays on the stack and the zeros come from ebx, as at
		 * 0x10011f27.  Named index locals take esi first. */
		for (n = 0; n < 0x300; n++) {
			g_relationship_matrix_primary[n * 0x300 + *(unsigned short*) grave] =
				(unsigned char) gm_RandomMod(0x40) - 0x20;
			g_relationship_matrix_secondary[n * 0x300 + *(unsigned short*) grave] = 0;
			g_relationship_matrix_primary[*(unsigned short*) grave * 0x300 + n] =
				(unsigned char) gm_RandomMod(0x40) - 0x20;
			g_relationship_matrix_secondary[*(unsigned short*) grave * 0x300 + n] = 0;
		}
	}
#if GV_ADDON_CLIENT
	init_SpawnBuildingCharacter(*(int*) (grave + 4), *(int*) ((char*) entity + 1), -1, 0, 0);
	ch_AssignHeadIcon((struct Figure*) grave);
#endif
	if (*(int*) entry == *(int*) ((char*) slot + 4)) {
		int n;
#if defined(REBREW_SERVERDE) || GV_ADDON_CLIENT
		n = 0;
#endif
		count = gv_GraveWorkerEntryCapacityByType[*(int*) ((char*) req + 0xc)];
		if (count > 0) {
			slot_ptr = *(void**) ((char*) slot + 0x10);
#if GV_ADDON_CLIENT || defined(REBREW_SERVERDE)
			do {
				if (*(int*) slot_ptr != -1 && *(int*) slot_ptr != *(int*) entry) {
					*(int*) ((char*) slot + 4) = *(int*) slot_ptr;
					goto clear_entry;
				}
				++n;
				slot_ptr = (char*) slot_ptr + 0x44;
			} while (n < count);
#else
			for (n = 0; n < count; n++, slot_ptr = (char*) slot_ptr + 0x44) {
				if (*(int*) slot_ptr == -1) {
					continue;
				}
				if (*(int*) slot_ptr != *(int*) entry) {
					*(int*) ((char*) slot + 4) = *(int*) slot_ptr;
					goto clear_entry;
				}
			}
#endif
		}
		*(int*) ((char*) slot + 4) = -1;
		*(unsigned short*) ((char*) slot + 8) = 0xffff;
	}
clear_entry:
	memset(entry, 0, 0x44);
	/* A plain zero-extending read lets msvc6 skip the `xor eax,eax`, since
	 * eax is still 0 from the memset: `mov ax,[ebp]` as at 0x10011fe2.  The
	 * volatile store keeps that read after the -1 store. */
	*(volatile int*) entry = -1;
	return *(unsigned short*) grave;
	/* With this label inside the log block, msvc6 routes the three
	 * entry-search exits to the `!slot` epilogue at 0x10011cdb; placed here
	 * they reach the log path's epilogue at 0x10011d77, as in the reference. */
#if !GV_ADDON_CLIENT && !defined(REBREW_SERVERDE)
fail_ffff:
	return 0xffff;
#endif
}

#if !defined(REBREW_SERVER)
/* Sends a new worker to a graveyard that has room for one. */
int gv_CanHireGraveyardWorker(unsigned char* building, int* count);

/* ADDRESS: GOLDTL 0x004f36f0 */
/* ADDRESS: GOLD 0x004f15e0 */
/* ADDRESS: GOLDDETL 0x004df7b0 */
/* ADDRESS: GOLDDE 0x004f15e0 */
int gv_AssignGraveyardField(char* e)
{
	int* r;
	int* s;
	int k;

	if (gv_CanHireGraveyardWorker((unsigned char*) e, 0) != 1) {
		return -1;
	}
	r = gv_PickRandomFieldEntry((unsigned char*) e);
	if (r == 0) {
		return -1;
	}
	s = gv_LookupWorkerSlot(e, r);
	if (s == 0) {
		return -1;
	}
	k = gm_GetEntitySlotIndex(*(int*) (e + 0x65), s);
	if (k == -1) {
		return k;
	}
	return gv_SendAllocGraveyardWorker(e, *s, k, *r, 0x1c);
}

#endif

float gv_CalcDecayReduction(char* graveyard);

/* The German server compiles it too; LINK counts its relocations. */
#if !defined(REBREW_SERVER) || defined(REBREW_SERVERDE)
#if defined(REBREW_SERVERDE)
#define flt_0_0 0.0f
#endif
void cm_RequestChangeFloat(int id, int kind, float v);

/* ADDRESS: GOLDTL 0x004f3770 */
/* ADDRESS: GOLD 0x004f1660 */
/* ADDRESS: GOLDDETL 0x004df830 */
/* ADDRESS: GOLDDE 0x004f1660 */
int gm_DecayServantHealth(char* entity)
{
	char* graveyard;
	float decay;
	float remaining;

	if (entity == 0 || entity[2] != 0x14 || entity[8] == 0) {
		return 0;
	}
	graveyard = *(char**) (entity + 0x16c);
	if (graveyard != 0 && *(unsigned short*) (graveyard + 0x27) != 0xffff &&
		*(unsigned short*) (graveyard + 0x27) != *((unsigned short*) gm_CityEntity)) {
		decay = *(float*) (entity + 0x14) - gv_CalcDecayReduction(graveyard) * 5.0e1f;
		remaining = *(float*) (entity + 0x1c) - decay;
		cm_RequestChangeFloat(*(int*) (entity + 4), 0x1c, -decay);
		if (!(remaining <= flt_0_0)) {
			return 0;
		}
	}
	else {
		cm_RequestChangeFloat(*(int*) (entity + 4), 0x1c, -1000.0f);
	}
	return 1;
}

#if defined(REBREW_SERVERDE)
#undef flt_0_0
#endif
#endif

/* The graveyard's upgrade bonus, 0.0125 per point of its upgrades. */
/* ADDRESS: GOLDTL 0x004f3800 */
/* ADDRESS: GOLD 0x004f16f0 */
/* ADDRESS: GOLDDETL 0x004df8c0 */
/* ADDRESS: GOLDDE 0x004f16f0 */
float gv_CalcDecayReduction(char* graveyard)
{
	unsigned short* gm_QueryEntities(int container, int arg_count, int first_arg, ...);
	int sum;

	sum = 0;
	if (gm_QueryEntities(*(int*) (graveyard + 0x5d), 2, 6, 0, 0x1ff) != 0) {
		sum = 10;
	}
	if (gm_QueryEntities(*(int*) (graveyard + 0x5d), 2, 6, 0, 0x202) != 0) {
		sum += 10;
	}
	if (gm_QueryEntities(*(int*) (graveyard + 0x5d), 2, 6, 0, 0x208) != 0) {
		sum += 10;
	}
	if (gm_QueryEntities(*(int*) (graveyard + 0x5d), 2, 6, 0, 0x20d) != 0) {
		sum += 15;
	}
	if (gm_QueryEntities(*(int*) (graveyard + 0x5d), 2, 6, 0, 0x214) != 0) {
		sum += 10;
	}
	if (gm_QueryEntities(*(int*) (graveyard + 0x5d), 2, 6, 0, 0x216) != 0) {
		sum += 10;
	}
	if (gm_QueryEntities(*(int*) (graveyard + 0x5d), 2, 6, 0, 0x219) != 0) {
		sum += 15;
	}
	return sum * 0.0125f;
}

int vfs_fwrite(void* buf, int elementSize, int elementCount, void* streamCtx);
int ls_ReadVfsDataChecked(void* outBuffer, int elementSize, int elementCount, void* streamCtx);

#include "Develop/DieGildeAddOn/game/friedhof_logic.h"

/* Writes the graveyard slot that ls_LoadGraveyardData reads back. */
/* ADDRESS: GOLDTL 0x004f3900 */
/* ADDRESS: GOLD 0x004f17f0 */
/* ADDRESS: GOLDDETL 0x004df9c0 */
/* ADDRESS: GOLDDE 0x004f17f0 */
int gv_SaveGraveyardField(void* stream_ctx, unsigned char* field)
{
	GraveyardSlot* slot;
	char* entry;
	char* worker;
	int i;

	slot = *(GraveyardSlot**) (field + 0x65);
	if (slot == 0) {
		return 0;
	}
	if (!vfs_fwrite(slot, 4, 1, stream_ctx)) {
		return 0;
	}
	if (!vfs_fwrite(&slot->type, 4, 1, stream_ctx)) {
		return 0;
	}
	if (!vfs_fwrite(&slot->work_type_0_active, 1, 1, stream_ctx)) {
		return 0;
	}
	if (!vfs_fwrite(&slot->work_type_1_active, 1, 1, stream_ctx)) {
		return 0;
	}
	if (!vfs_fwrite(&slot->work_type_2_active, 1, 1, stream_ctx)) {
		return 0;
	}
	if (!vfs_fwrite(&slot->work_type_3_active, 1, 1, stream_ctx)) {
		return 0;
	}
	entry = slot->entry_table;
	for (i = 0; i < gv_FieldEntryCapacity[slot->type]; i++, entry += 0x44) {
		if (!vfs_fwrite(entry, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(entry + 4, 0x10, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(entry + 0x14, 0x10, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(entry + 0x24, 5, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(entry + 0x2c, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(entry + 0x30, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(entry + 0x34, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(entry + 0x38, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(entry + 0x3c, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(entry + 0x40, 4, 1, stream_ctx)) {
			return 0;
		}
	}
	worker = slot->worker;
	for (i = 0; i < gv_FieldWorkerCapacity[slot->type]; i++, worker += 0x14) {
		int sid;

		if (!vfs_fwrite(worker, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(worker + 4, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(worker + 8, 2, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(worker + 0xa, 2, 1, stream_ctx)) {
			return 0;
		}
		if (!vfs_fwrite(worker + 0xc, 1, 1, stream_ctx)) {
			return 0;
		}
		sid = (*(char**) (worker + 0x10) - (char*) slot->entry_table) / 0x44;
		if (!vfs_fwrite(&sid, 4, 1, stream_ctx)) {
			return 0;
		}
	}
	return 1;
}

/* Reads a graveyard field: the slot header, gv_FieldEntryCapacity[type] entries
 * of 0x44 bytes and gv_FieldWorkerCapacity[type] workers of 0x14 bytes.  A
 * worker's index becomes a pointer into the entry table.
 *
 * The first loop reloads its bound at the end of the body, and the second reads
 * the index into a local of its own body: with a function-scope local the
 * counter of the first loop stays on the stack. */
/* ADDRESS: GOLDTL 0x004f3bb0 */
/* ADDRESS: GOLD 0x004f1aa0 */
/* ADDRESS: GOLDDETL 0x004dfc70 */
/* ADDRESS: GOLDDE 0x004f1aa0 */
/* ADDRESS: SERVER 0x10012000 */
/* ADDRESS: SERVERDE 0x10010d70 */
int ls_LoadGraveyardData(void* stream_ctx, unsigned char* field)
{
	GraveyardSlot* slot;
	char* entry;
	char* worker;
	int counter;
	int i;
	int n;

	slot = (GraveyardSlot*) gv_AllocGraveyardField(field);
	if (slot == 0) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(slot, 4, 1, stream_ctx)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&slot->type, 4, 1, stream_ctx)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&slot->work_type_0_active, 1, 1, stream_ctx)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&slot->work_type_1_active, 1, 1, stream_ctx)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&slot->work_type_2_active, 1, 1, stream_ctx)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&slot->work_type_3_active, 1, 1, stream_ctx)) {
		return 0;
	}
	entry = (char*) slot->entry_table;
	n = gv_FieldEntryCapacity[slot->type];
	counter = 0;
	while (counter < n) {
		if (!ls_ReadVfsDataChecked(entry, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry + 4, 0x10, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry + 0x14, 0x10, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry + 0x24, 5, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry + 0x2c, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry + 0x30, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry + 0x34, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry + 0x38, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry + 0x3c, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry + 0x40, 4, 1, stream_ctx)) {
			return 0;
		}
		n = gv_FieldEntryCapacity[slot->type];
		counter++;
		entry += 0x44;
	}
	/* `i` before `worker`, and both increments in the body: that keeps `slot`
	 * in ebx and the entry cursor in ebp. */
	i = 0;
	worker = (char*) slot->worker;
	while (i < gv_FieldWorkerCapacity[slot->type]) {
		int sid;

		if (!ls_ReadVfsDataChecked(worker, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(worker + 4, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(worker + 8, 2, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(worker + 0xa, 2, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(worker + 0xc, 1, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&sid, 4, 1, stream_ctx)) {
			return 0;
		}
		*(void**) (worker + 0x10) = (void*) &((int*) slot->entry_table)[sid * 0x11];
		i++;
		worker += 0x14;
	}
	return 1;
}

#if defined(REBREW_SERVER)
#define lpGebaeudePROT g_entity_type_table
#define gm_EntitySlotTable ((char*) g_slot_table)
#include "gv_CanHireGraveyardWorker.c"
#undef gm_EntitySlotTable
#undef lpGebaeudePROT
#endif

#if defined(REBREW_SERVERDE)
/* Compile the consecutive client helpers in the German graveyard unit.
 * LINK counts their relocations before discarding their bodies. */
#define gm_ConvertUnitsToAmount gm_UnitsToAmount
#define lpGebaeudeINST g_entity_ptr
#define lpGebaeudePROT g_entity_type_table

#include "gv_CalcGravePrice.c"
#include "gv_CalcGraveUpgradePrice.c"
#include "gv_CalcSeanceBonus.c"
#include "gv_FindEntityGraveSlot.c"
#include "gv_FindEntityGraveyardSlot.c"
#include "gv_FindLowestCostSlot.c"
/* clang-format off */
#include "gm_CalcScaledWealthValue.c"
/* clang-format on */
#endif
