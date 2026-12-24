extern char ls_SaveSessionState[];
extern char g_saved_dynasty_field[];
extern int gm_NextObjectId;
extern char s_gzip_mode_rb[];
extern char gm_DynastyInitialAttributeBase[];
#include "loadsave.h"

#include "../../Units/Error/error.h"
#include "../../Units/m_alloc/m_alloc.h"
#include "../../Units/vfs/vfs.h"
#include "../../download_state.h"
#include "../game/entity.h"
#include "Develop/DieGildeAddOn/auxillary/bk_box.h"
#include "Develop/DieGildeAddOn/game/friedhof_logic.h"
#include "rebrew_globals.h"
#include "rebrew_types.h"

#include <stdlib.h>

extern unsigned int ls_ID2Ptr(void);
#include "../../Units/Error/error.h"
#include "../../Units/m_alloc/m_alloc.h"
#include "../../Units/vfs/vfs.h"
#include "../game/entity.h"

extern int gm_ActiveCharacterCount;

extern unsigned int gm_LookupEntityRecordById(unsigned int);
extern void gm_EntitySetField(void);
unsigned short* gm_StartFilteredEntitySearch(int, int, int, ...);

extern int gm_ActiveObjectCount;
extern int cut_ServerNextCutsceneId;
extern int cm_NextCrimeId;

int ls_FileVersion = 0x1005a;

char ls_LegacyTitle[] = "Savegame";

extern int g_active_player_count; /* 0x1003543c */

#if defined(REBREW_SERVER)
/* MSVC's legacy save unit accesses the first equipment dword as a scalar. */
extern int gm_RichterKatholisch;
extern int gm_RichterEvangelisch;
extern int gm_DuelistEquippedItems;
#else
extern char* gm_RichterKatholisch;
extern char* gm_RichterEvangelisch;
extern char* gm_DuelistEquippedItems[8];
#endif

/* ls_LoadEntities -- deserializes the static-entity table from the save
 * stream.  Reads the header (2-byte id/count slot reused for the per-record
 * id read, 4-byte header field living in the ctx arg slot, extra fields),
 * then loops `header_field` times reading one entity record (0x21c stride)
 * with version-gated sections.
 *
 * Byte-match note: RELOC 2268/2268.  The reference reuses ONE local slot
 * for the initial 2-byte read and the per-iteration id read (so the C uses a
 * single `id` variable), bounds the loop with `header_field`, and allocates
 * header_field to the dead ctx arg slot (sub esp,0xc -- 3 frame dwords). */

extern int g_save_info[2];

int amt_fio_LoadAemter(void* stream, int version);

/* The box-buffer pointer is declared by bk_box.h. */

extern int g_recv_game_buffer;

#include <string.h>

extern int gm_RandomMod(int n);
extern void amt_SetType26OfficeHolder(int entity_id);
extern void amt_SetOfficeType0x27Handle(int entity_id);
extern int gm_AddObjekt(int parent_entity_id, int object_type, int amount);
extern unsigned char gm_ActiveTownIndex;
/* 189 4-byte entries per object type; only the low word of each entry is read. */

/* ADDRESS: SERVER 0x100122e0 */
/* ADDRESS: SERVERDE 0x10011020 */
void InitNewDynastyEntity(int a, void* unused, unsigned short word_arg, void* entity)
{
	int i;
	int j;
	int cursor;
	int off;
	int flags;
	int k;

	(void) unused;

	if (a == 0x15) {
		flags = *(int*) ((char*) entity + 0x1cc);
		flags |= 0x1000;
		*(int*) ((char*) entity + 0x1cc) = flags;
		amt_SetType26OfficeHolder(*(int*) ((char*) entity + 4));
	}
	else {
		flags = *(int*) ((char*) entity + 0x1cc);
		flags |= 0x2000;
		*(int*) ((char*) entity + 0x1cc) = flags;
		amt_SetOfficeType0x27Handle(*(int*) ((char*) entity + 4));
	}
	*(unsigned short*) ((char*) entity + 0xa) = word_arg;
	*(char*) ((char*) entity + 0xc) = 0;
	for (cursor = (int) g_relationship_matrix_primary; cursor < (int) g_relationship_matrix_primary + 0x90000;
		 cursor += 0x300) {
		i = 0;
		off = cursor - (int) g_relationship_matrix_primary;
		for (; i < 0x300; i++) {
			g_relationship_matrix_primary[off + i] = (unsigned char) (gm_RandomMod(0x40) - 0x20);
			g_relationship_matrix_secondary[off + i] = 0;
		}
	}
	*(unsigned short*) ((char*) entity + 0x50) = 0x7fff;
	*(int*) ((char*) entity + 0x7c) = 0;
	*(char*) ((char*) entity + 0x58) = 0;
	for (k = 0; k < 8; k++) {
		((int*) ((char*) entity + 0x5c))[k] = -1;
	}
	*(int*) ((char*) entity + 0x170) = 0;
	*(int*) ((char*) entity + 0x16c) = 0;
	*(float*) ((char*) entity + 0x1c) = 1000.0f;
	*(float*) ((char*) entity + 0x14) = 1.0f;
	*(float*) ((char*) entity + 0x20) = 12.0f;
	*(float*) ((char*) entity + 0x10) = 330.0f;
	*(float*) ((char*) entity + 0x18) = 1000.0f;
	for (j = 0; j < 5; j++) {
		*(char*) ((char*) entity + 0x80 + j) =
			(char) (long) ((float) (gm_RandomMod(0x2a) & 0xffff) + *(float*) &gm_DynastyInitialAttributeBase);
	}
	*(char*) ((char*) entity + 0xd) = 9;
	gm_AddObjekt(
		*(int*) ((char*) entity + 4),
		(unsigned short) g_entity_slot_table[(unsigned int) gm_ActiveTownIndex * 189],
		0xf42400
	);
	gm_RandomMod(2);
	*(char*) ((char*) entity + 2) = 3;
}

/* Client-only savegame writers (TL 0x51ebc0, 0x51f170, 0x520860; discarded). Each writes what the
 * matching loader reads back: the object table, the 16 dynamic entities and the two relationship
 * matrices. The client saves through vfs_fwrite, whose unsigned result 0 means failure. */

int ls_SaveObjects(void* file)
{
	int count;
	int i;
	unsigned char* rec;

	count = 0;
	for (i = 0; i < 0x5008; i++) {
		if (*(short*) ((unsigned char*) g_query_base + i * 0x43) != 0) {
			count++;
		}
	}
	if (vfs_fwrite(&count, 4, 1, file) <= 0) {
		return 0;
	}
	for (i = 0; i < 0x5008; i++) {
		rec = (unsigned char*) g_query_base + i * 0x43;
		if (*(short*) rec != 0) {
			if (vfs_fwrite(rec, 2, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(rec + 2, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(rec + 6, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(rec + 0xa, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(rec + 0xe, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(rec + 0x12, 1, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(rec + 0x13, 1, 1, file) <= 0) {
				return 0;
			}
			rec += 0x1c;
			if (vfs_fwrite(rec, 0x1f, 1, file) <= 0) {
				return 0;
			}
		}
	}
	return 1;
}

/* Client-only (TL 0x51ecf0, discarded): writes the building table that ls_LoadBuildingEntityState
 * reads back, the plant map, graveyard and alchemist records of special buildings, then the
 * building-site boxes. The client reallocates the box buffer to its own size before writing it. */
int ls_SaveBuildingEntityState(void* file)
{
	extern int ahm_fio_SaveAhmInfo(void* file, char* obj);
	int count;
	int i;
	char* esi;
	int j;

	count = 0;
	for (i = 0; i < 0x100; i++) {
		if (g_entity_ptr[i * 0xa9] != 0) {
			count++;
		}
	}
	if (vfs_fwrite(&count, 4, 1, file) <= 0) {
		return 0;
	}
	for (i = 0; i < 0x100; i++) {
		esi = (char*) (g_entity_ptr + i * 0xa9);
		if (esi[0] == 0) {
			continue;
		}
		if (vfs_fwrite(esi, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x01, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x05, 0x20, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x25, 2, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x27, 2, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x29, 2, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x2b, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x2f, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x34, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x35, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x39, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x3d, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x41, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x45, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x49, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x4d, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x51, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x55, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x5a, 2, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x5c, 1, 1, file) <= 0) {
			return 0;
		}
		if (esi[0] == 0x1e) {
			for (j = 0; j < 0x40; j++) {
				if (vfs_fwrite((void*) (*(int*) (esi + 0x71) + j * 0x18), 4, 1, file) <= 0) {
					return 0;
				}
				if (vfs_fwrite((void*) (*(int*) (esi + 0x71) + j * 0x18 + 4), 4, 1, file) <= 0) {
					return 0;
				}
				if (vfs_fwrite((void*) (*(int*) (esi + 0x71) + j * 0x18 + 8), 1, 1, file) <= 0) {
					return 0;
				}
				if (vfs_fwrite((void*) (*(int*) (esi + 0x71) + j * 0x18 + 9), 1, 1, file) <= 0) {
					return 0;
				}
				if (vfs_fwrite((void*) (*(int*) (esi + 0x71) + j * 0x18 + 0xa), 2, 1, file) <= 0) {
					return 0;
				}
				if (vfs_fwrite((void*) (*(int*) (esi + 0x71) + j * 0x18 + 0x10), 4, 1, file) <= 0) {
					return 0;
				}
				if (vfs_fwrite((void*) (*(int*) (esi + 0x71) + j * 0x18 + 0xc), 1, 1, file) <= 0) {
					return 0;
				}
				if (vfs_fwrite((void*) (*(int*) (esi + 0x71) + j * 0x18 + 0xd), 1, 1, file) <= 0) {
					return 0;
				}
			}
		}
		else if (esi[0] == 0x48 || esi[0] == 0x49 || esi[0] == 0x4a) {
			if (gv_SaveGraveyardField(file, (unsigned char*) esi) == 0) {
				return 0;
			}
		}
		else if (esi[0] == 0x4b || esi[0] == 0x4c || esi[0] == 0x4d) {
			if (ahm_fio_SaveAhmInfo(file, esi) == 0) {
				return 0;
			}
		}
		else {
			if (vfs_fwrite(esi + 0x65, 0x30, 1, file) <= 0) {
				return 0;
			}
		}
		if (vfs_fwrite(esi + 0x99, 0x10, 1, file) <= 0) {
			return 0;
		}
	}
	if (vfs_fwrite(&g_aux_entity_count, 4, 1, file) <= 0) {
		return 0;
	}
	g_aux_entity_buffer = realloc((void*) g_aux_entity_buffer, g_aux_entity_count * 0x60);
	for (i = 0; i < g_aux_entity_count; i++) {
		if (vfs_fwrite((void*) ((char*) g_aux_entity_buffer + i * 0x60), 0x40, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) ((char*) g_aux_entity_buffer + i * 0x60 + 0x40), 0x10, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) ((char*) g_aux_entity_buffer + i * 0x60 + 0x50), 0x10, 1, file) <= 0) {
			return 0;
		}
	}
	return 1;
}

#if defined(REBREW_SERVER) /* the clients link their own twin of this function */
int ls_SaveDynamicEntities(void* f)
{
	int i;

	for (i = 0; i < 16; i++) {
		if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0, 2, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x2, 0x10, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x14, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x28, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x1c, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x20, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x2c, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x30, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x34, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x38, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x40, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x44, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x48, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x4c, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x50, 4, 1, f) <= 0) {
			return 0;
		}
		if (ls_FileVersion >= 0x10014) {
			if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x54, 4, 1, f) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x58, 4, 1, f) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x5c, 4, 1, f) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x3c, 4, 1, f) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x64, 4, 1, f) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x68, 4, 1, f) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x6c, 4, 1, f) <= 0) {
				return 0;
			}
		}
		if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x60, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x74, 0x11, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x88, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x8c, 0x10, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x9c, 0xc, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0xa8, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) g_entity_base + i * 0xac + 0x70, 4, 1, f) <= 0) {
			return 0;
		}
	}
	return 1;
}
#endif

/* Client-only (TL 0x51f480, discarded): writes the player slots that ls_LoadEntities reads back, after
 * the slot count and the ids of the records the header pointers name (-1 for none). Two fields follow
 * the server's loader, not the client's: the client writes its local player slot (0x774970) first, and
 * the server reads that field into a local because it has no such variable; and the client writes the
 * fields at slot + 0x54 and + 0x18c less 0x59a and 0x639, which its loader adds back and the server's
 * loader does not. */
#if !defined(REBREW_SERVER)
extern unsigned short gm_LocalPlayerSlot;
#endif
/* ADDRESS: GOLD 0x0051a4e0 */
/* ADDRESS: GOLDTL 0x0051f480 */
/* ADDRESS: GOLDDETL 0x00508750 */
/* ADDRESS: GOLDDE 0x0051a4b0 */
int ls_SaveEntities(void* s)
{
#if defined(REBREW_SERVER)
	char* slot;
#else
	register char* slot;
#endif
	int i;
	int count;
	struct {
		int none, tmp, id;
	} ids;

	ids.none = -1;
#if defined(REBREW_SERVER)
	if (vfs_fwrite(&ids.none, 2, 1, s) <= 0) {
		return 0;
	}
#else
	if (vfs_fwrite(&gm_LocalPlayerSlot, 2, 1, s) <= 0) {
		return 0;
	}
#endif
	count = 0;
	for (slot = (char*) g_slot_table; (int) slot < (int) g_slot_table + 0x65400; slot += 0x21c) {
		if (*(unsigned short*) slot != 0xffff) {
			count++;
		}
	}
	if (vfs_fwrite(&count, 4, 1, s) <= 0) {
		return 0;
	}
#if defined(REBREW_SERVER)
	if (vfs_fwrite(gm_RichterKatholisch ? (char*) gm_RichterKatholisch + 4 : (char*) &ids.none, 4, 1, s) <= 0) {
		return 0;
	}
	if (vfs_fwrite(gm_RichterEvangelisch ? (char*) gm_RichterEvangelisch + 4 : (char*) &ids.none, 4, 1, s) <= 0) {
		return 0;
	}
	for (i = 0; i < 8; i++) {
		ids.id = -1;
		if (vfs_fwrite(
				(&gm_DuelistEquippedItems)[i] ? (char*) (&gm_DuelistEquippedItems)[i] + 4 : (char*) &ids.id,
				4,
				1,
				s
			) <= 0) {
			return 0;
		}
	}
	for (slot = (char*) g_slot_table; (int) slot < (int) g_slot_table + 0x65400; slot += 0x21c) {
#else
	if (gm_RichterKatholisch) {
		if (vfs_fwrite(gm_RichterKatholisch + 4, 4, 1, s) <= 0) {
			return 0;
		}
	}
	else {
		if (vfs_fwrite((char*) &ids.none, 4, 1, s) <= 0) {
			return 0;
		}
	}
	if (gm_RichterEvangelisch) {
		if (vfs_fwrite(gm_RichterEvangelisch + 4, 4, 1, s) <= 0) {
			return 0;
		}
	}
	else {
		if (vfs_fwrite((char*) &ids.none, 4, 1, s) <= 0) {
			return 0;
		}
	}
	slot = (char*) &gm_DuelistEquippedItems;
	while ((int) slot < (int) &gm_DuelistEquippedItems + 0x20) {
		ids.id = -1;
		if (*(char**) slot) {
			if (vfs_fwrite(*(char**) slot + 4, 4, 1, s) <= 0) {
				return 0;
			}
		}
		else {
			if (vfs_fwrite((char*) &ids.id, 4, 1, s) <= 0) {
				return 0;
			}
		}
		slot += 4;
	}
	for (i = 0; i < 0x300; i++) {
		slot = (char*) g_slot_table + i * 0x21c;
#endif
		if (*(unsigned short*) slot == 0xffff) {
			continue;
		}
		if (vfs_fwrite(slot, 2, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x20c, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 2, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 4, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 8, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 9, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0xa, 2, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0xc, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0xd, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x10, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x14, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x18, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1c, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x20, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x24, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x28, 2, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x2c, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x30, 0x10, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x40, 0x10, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x50, 2, 1, s) <= 0) {
			return 0;
		}
#if defined(REBREW_SERVER)
		if (vfs_fwrite(slot + 0x54, 4, 1, s) <= 0) {
			return 0;
		}
#else
		count = *(int*) (slot + 0x54) - 0x59a;
		if (vfs_fwrite(&count, 4, 1, s) <= 0) {
			return 0;
		}
#endif
		if (vfs_fwrite(slot + 0x58, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x5c, 0x20, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x7c, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x80, 5, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x88, 0xa8, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x164, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x165, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x166, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x167, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x168, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x169, 1, 1, s) <= 0) {
			return 0;
		}
#if defined(REBREW_SERVER)
		ids.none = -1;
		if (vfs_fwrite(*(char**) (slot + 0x16c) ? *(char**) (slot + 0x16c) + 1 : (char*) &ids.none, 4, 1, s) <= 0) {
			return 0;
		}
		ids.none = -1;
		if (vfs_fwrite(*(char**) (slot + 0x170) ? *(char**) (slot + 0x170) + 1 : (char*) &ids.none, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x174, 4, 1, s) <= 0) {
			return 0;
		}
		ids.none = -1;
		if (vfs_fwrite(*(char**) (slot + 0x17c) ? *(char**) (slot + 0x17c) + 4 : (char*) &ids.none, 4, 1, s) <= 0) {
			return 0;
		}
#else
		if (*(char**) (slot + 0x16c)) {
			if (vfs_fwrite(*(char**) (slot + 0x16c) + 1, 4, 1, s) <= 0) {
				return 0;
			}
		}
		else {
			ids.id = -1;
			if (vfs_fwrite((char*) &ids.id, 4, 1, s) <= 0) {
				return 0;
			}
		}
		if (*(char**) (slot + 0x170)) {
			if (vfs_fwrite(*(char**) (slot + 0x170) + 1, 4, 1, s) <= 0) {
				return 0;
			}
		}
		else {
			ids.id = -1;
			if (vfs_fwrite((char*) &ids.id, 4, 1, s) <= 0) {
				return 0;
			}
		}
		if (vfs_fwrite(slot + 0x174, 4, 1, s) <= 0) {
			return 0;
		}
		if (*(char**) (slot + 0x17c)) {
			if (vfs_fwrite(*(char**) (slot + 0x17c) + 4, 4, 1, s) <= 0) {
				return 0;
			}
		}
		else {
			ids.id = -1;
			if (vfs_fwrite((char*) &ids.id, 4, 1, s) <= 0) {
				return 0;
			}
		}
#endif
		if (vfs_fwrite(slot + 0x180, 1, 1, s) <= 0) {
			return 0;
		}
#if defined(REBREW_SERVER)
		if (vfs_fwrite(slot + 0x18c, 4, 1, s) <= 0) {
			return 0;
		}
#else
		count = *(int*) (slot + 0x18c) - 0x639;
		if (vfs_fwrite(&count, 4, 1, s) <= 0) {
			return 0;
		}
#endif
		if (vfs_fwrite(slot + 0x190, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x194, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x198, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x19c, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1a0, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1a4, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1a8, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1ac, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1b0, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1b1, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1b4, 0x10, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1c8, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1cc, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1d0, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1d4, 0x10, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1e4, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1e8, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1ec, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1f0, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1c5, 1, 1, s) <= 0) {
			return 0;
		}
#if defined(REBREW_SERVER)
		ids.id = *(int**) (slot + 0x184) ? **(int**) (slot + 0x184) : -1;
		if (vfs_fwrite(&ids.id, 4, 1, s) <= 0) {
#else
		ids.tmp = *(int**) (slot + 0x184) ? **(int**) (slot + 0x184) : -1;
		if (vfs_fwrite(&ids.tmp, 4, 1, s) <= 0) {
#endif
			return 0;
		}
		if (vfs_fwrite(slot + 0x1f4, 0x18, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x210, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x214, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x215, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x216, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x217, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + ENTITY_METHOD_ELIGIBILITY_OFFSET, 1, 1, s) <= 0) {
			return 0;
		}
	}
	return 1;
}

#if defined(REBREW_SERVERDE)
#include "../../Units/vfs/vfs_WriteFigure.c"
#endif

/* Client-only (TL 0x520310, discarded): writes the five town tables and four city records that
 * ls_LoadTownData reads back, always with 0x55 records per town. */
int ls_SaveTownData(void* file)
{
	extern unsigned char g_city_records[];
	typedef struct {
		short objekt_id; /* 0x00 */
		short pad02;
		int active; /* 0x04 */
		int a08;    /* 0x08 */
		int a0c;    /* 0x0c */
		char pad10[0x10];
		int basis;        /* 0x20 */
		int price_factor; /* 0x24 */
		char pad28[4];
		int remainder;         /* 0x2c */
		int supply_stock;      /* 0x30 */
		int production_supply; /* 0x34 */
		int price;             /* 0x38 */
		short target_id;       /* 0x3c */
		char pad3e[0x42];
	} TOWN_REC; /* 0x80 */

	typedef struct {
		int header_words[4]; /* 0x00 */
		TOWN_REC rec[0x55];  /* 0x10 */
	} TOWN;                  /* 0x2a90 */

	typedef struct {
		char name[0x20]; /* 0x000 */
		char pad20[0x20];
		char map_coordinates[8]; /* 0x040 */
		char max_players;        /* 0x048 */
		char pad49[3];
		int history_start_year;     /* 0x04c */
		int history_end_year;       /* 0x050 */
		short currency_object_type; /* 0x054 */
		short pad56;
		char a58[8];      /* 0x058 */
		char country_id;  /* 0x060 */
		char language_id; /* 0x061 */
		char pad62[2];
		char population_by_year[10][8]; /* 0x064 */
		char splendor_by_year[10][8];   /* 0x0b4 */
		char a104;                      /* 0x104 */
		char a105;                      /* 0x105 */
		char pad106[2];
		int seasonal_rain_chance[4]; /* 0x108 */
		int seasonal_snow_chance[4]; /* 0x118 */
		int freeze_chance;           /* 0x128 */
		char privileges[0xb];        /* 0x12c */
		char a137;                   /* 0x137 */
		char a138[7];                /* 0x138 */
		char a13f;                   /* 0x13f */
		char a140;                   /* 0x140 */
		char a141;                   /* 0x141 */
		char a142;                   /* 0x142 */
		char pad143;
		char outlying_area_records[8][0x12]; /* 0x144 */
		int a1d4;                            /* 0x1d4 */
		int a1d8;                            /* 0x1d8 */
		char law_settings[0xd0];             /* 0x1dc */
		char pad2ac[0x40];
		char map_offset[8]; /* 0x2ec */
	} City;                 /* 0x2f4 */
	int record_count_or_table_index;
	int entry_index;
	TOWN* town;
	TOWN_REC* rec;
	City* city;

	record_count_or_table_index = 0x55;
	if (vfs_fwrite(&record_count_or_table_index, 4, 1, file) <= 0) {
		return 0;
	}
	for (record_count_or_table_index = 0; record_count_or_table_index < 5; record_count_or_table_index++) {
		town = &((TOWN*) gm_SeasonalMarketTables)[record_count_or_table_index];
		if (vfs_fwrite(&town->header_words[0], 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&town->header_words[1], 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&town->header_words[2], 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&town->header_words[3], 4, 1, file) <= 0) {
			return 0;
		}
		for (entry_index = 0; entry_index < 0x55; entry_index++) {
			rec = &town->rec[entry_index];
			if (vfs_fwrite(&rec->objekt_id, 2, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&rec->active, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&rec->a08, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&rec->a0c, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&rec->basis, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&rec->price_factor, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&rec->supply_stock, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&rec->production_supply, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&rec->price, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&rec->target_id, 2, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&rec->remainder, 4, 1, file) <= 0) {
				return 0;
			}
		}
	}
	for (record_count_or_table_index = 0; record_count_or_table_index < 4; record_count_or_table_index++) {
		city = &((City*) g_city_records)[record_count_or_table_index];
		if (vfs_fwrite(city->name, 0x20, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(city->map_coordinates, 8, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&city->max_players, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&city->history_start_year, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&city->history_end_year, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&city->currency_object_type, 2, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(city->a58, 8, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&city->country_id, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&city->language_id, 1, 1, file) <= 0) {
			return 0;
		}
		for (entry_index = 0; entry_index < 10; entry_index++) {
			if (vfs_fwrite(city->population_by_year[entry_index], 8, 1, file) <= 0) {
				return 0;
			}
		}
		for (entry_index = 0; entry_index < 10; entry_index++) {
			if (vfs_fwrite(city->splendor_by_year[entry_index], 8, 1, file) <= 0) {
				return 0;
			}
		}
		if (vfs_fwrite(&city->a104, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&city->a105, 1, 1, file) <= 0) {
			return 0;
		}
		for (entry_index = 0; entry_index < 4; entry_index++) {
			if (vfs_fwrite(&city->seasonal_rain_chance[entry_index], 4, 1, file) <= 0) {
				return 0;
			}
		}
		for (entry_index = 0; entry_index < 4; entry_index++) {
			if (vfs_fwrite(&city->seasonal_snow_chance[entry_index], 4, 1, file) <= 0) {
				return 0;
			}
		}
		if (vfs_fwrite(&city->freeze_chance, 4, 1, file) <= 0) {
			return 0;
		}
		for (entry_index = 0; entry_index < 0xb; entry_index++) {
			if (vfs_fwrite(&city->privileges[entry_index], 1, 1, file) <= 0) {
				return 0;
			}
		}
		if (vfs_fwrite(&city->a137, 1, 1, file) <= 0) {
			return 0;
		}
		for (entry_index = 0; entry_index < 7; entry_index++) {
			if (vfs_fwrite(&city->a138[entry_index], 1, 1, file) <= 0) {
				return 0;
			}
		}
		if (vfs_fwrite(&city->a13f, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&city->a140, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&city->a141, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&city->a142, 1, 1, file) <= 0) {
			return 0;
		}
		for (entry_index = 0; entry_index < 8; entry_index++) {
			if (vfs_fwrite(city->outlying_area_records[entry_index], 0x12, 1, file) <= 0) {
				return 0;
			}
		}
		if (vfs_fwrite(&city->a1d4, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&city->a1d8, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(city->law_settings, 0xd0, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(city->map_offset, 8, 1, file) <= 0) {
			return 0;
		}
	}
	return 1;
}

int ls_SaveRelationships(void* stream)
{
	int column;
	int row;

	for (row = 0; row < 0x300; row++) {
		for (column = 0; column < 0x300; column++) {
			if (vfs_fwrite(&g_relationship_matrix_primary[row * 0x300 + column], 1, 1, stream) <= 0) {
				return 0;
			}
		}
	}
	for (row = 0; row < 0x300; row++) {
		for (column = 0; column < 0x300; column++) {
			if (vfs_fwrite(&g_relationship_matrix_secondary[row * 0x300 + column], 1, 1, stream) <= 0) {
				return 0;
			}
		}
	}
	return 1;
}

int vfs_ReadData(char* buf, int size, int count, char* stream);
/* ADDRESS: GOLD 0x0051c950 */
/* ADDRESS: GOLDTL 0x005218f0 */
/* ADDRESS: GOLDDETL 0x0050abc0 */
/* ADDRESS: SERVER 0x10012440 */
/* ADDRESS: SERVERDE 0x10011170 */
/* ADDRESS: GOLDDE 0x0051c920 */
int ls_ReadVfsDataChecked(void* outBuffer, int elementSize, int elementCount, void* streamCtx)
{
	/* vfs_ReadData wrapper: nonzero on success (unsigned > 0 carry idiom). */
	return (unsigned int) vfs_ReadData(outBuffer, elementSize, elementCount, streamCtx) > 0;
}

#if !defined(REBREW_SERVER)
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"

extern unsigned char* lpGebaeudeINST;
extern int cut_NextCutsceneId;
extern char* cm_LoadBuf;
extern int gm_DynastySequenceCounter;
extern pos14_7f4c00 gm_SyncGameTime;
int d3_LoadSceneAndTerrain(void* stream);
void d3_RebuildWorldScene(void);
extern int g_6f1bcc;
extern int g_76f920;
extern unsigned char g_76f924;
extern char g_76f9bc[];
void d3_ClearAllSceneContexts(void);
unsigned int ls_LoadStatsAndCrimeGrid(unsigned int stream);
void d3_SelectSceneContext(int, int);
void d3_RefreshBuildingPennants(void);
void d3_ResetWorldSceneState(void);
void d3_UpdateSceneDetailLevel(char* scene, unsigned char force);

/* ADDRESS: GOLDTL 0x00521920 */
/* ADDRESS: GOLD 0x0051c980 */
/* ADDRESS: GOLDDETL 0x0050abf0 */
/* ADDRESS: GOLDDE 0x0051c950 */
int ls_LoadSavegame(char* savegamePath)
{
	void* stream;

	stream = vfs_Tfopen(savegamePath, "rb", vfs_RootDir);
	if (stream == 0) {
		return 0;
	}
	gm_KillAllSpieler();
	ch_ClearCharacters();
	gm_CityEntity = 0;
	gm_RichterKatholisch = 0;
	gm_RichterEvangelisch = 0;
	d3_ClearAllSceneContexts();
	if (ls_LoadSavegameHeader(stream, (char*) &g_76f920) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (g_76f920 > 0x1005a || g_76f920 < 0x10026) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_ReadVfsDataChecked(&gm_NextEntityId, 4, 1, stream) == 0 ||
		ls_ReadVfsDataChecked(&he_NextEventSerial, 4, 1, stream) == 0 ||
		ls_ReadVfsDataChecked(&gm_GameTime, 0xe, 1, stream) == 0 ||
		ls_ReadVfsDataChecked(&gm_ActiveTownIndex, 1, 1, stream) == 0 ||
		ls_ReadVfsDataChecked(&gm_CityEntity, 4, 1, stream) == 0 ||
		ls_ReadVfsDataChecked(&gm_DynastySequenceCounter, 4, 1, stream) == 0 ||
		ls_ReadVfsDataChecked(&gm_CurrentHumanFamilyCount, 4, 1, stream) == 0 ||
		ls_ReadVfsDataChecked(&gm_ActiveCharacterCount, 4, 1, stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_FileVersion >= 0x10022) {
		ls_ReadVfsDataChecked(&g_6f1bcc, 4, 1, stream);
	}
	ls_ReadVfsDataChecked(&ai_NextTurnEntityIndex, 0x18, 1, stream);
	gm_SyncGameTime = gm_GameTime;
	if ((g_76f924 & 2) == 0) {
		gm_DifficultyLevel = ls_LoadedDifficultyLevel;
	}
	if (ls_FileVersion >= 0x10030) {
		ls_ReadVfsDataChecked(&cut_NextCutsceneId, 4, 1, stream);
	}
	if (ls_FileVersion >= 0x1003d) {
		ls_ReadVfsDataChecked(&cm_LastCrimeId, 4, 1, stream);
	}
	else {
		cm_LastCrimeId = 1000000;
	}
	if (ls_LoadExistingEntities(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadClientBuildingEntityState(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadDynamicEntities(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadEntities(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadTownData(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_FileVersion >= 0x10045 && amt_fio_LoadAemter(stream, ls_FileVersion) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (d3_LoadSceneAndTerrain(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if ((g_76f924 & 2) != 0) {
		CloseVfsStream(stream);
		gm_RichterKatholisch = 0;
		gm_RichterEvangelisch = 0;
		if (gm_RebuildLoadedReferences() == 0) {
			CloseVfsStream(stream);
			return 0;
		}
		return 1;
	}
	if (ls_FileVersion < 0x10045 && amt_fio_LoadAemter(stream, ls_FileVersion) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadCrimeRecords(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_FileVersion >= 0x10016 && ls_LoadGameMatrices(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadStatsAndCrimeGrid((unsigned int) stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_FileVersion >= 0x1002a && ls_ReloadAvatarStatesWrapper(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadActionsAndEvents(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadCutscenes(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadHistoryState(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadCommandQueue(stream) == 0) {
		CloseVfsStream(stream);
		gm_RebuildLoadedReferences();
		return 0;
	}
	if (ls_FileVersion >= 0x1002e && ls_LoadTabAndWeatherState(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (gm_RebuildLoadedReferences() == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	d3_SelectSceneContext(0, 1);
	d3_RebuildWorldScene();
	d3_RebuildSceneQuadtree();
	if (ls_LoadCharacter(stream) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked(cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	gm_RichterKatholisch = (char*) gm_LookupEntityRecordById((unsigned int) gm_RichterKatholisch);
	gm_RichterEvangelisch = (char*) gm_LookupEntityRecordById((unsigned int) gm_RichterEvangelisch);
	if (ls_LoadMissionJobs(stream) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked(cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	if (ls_FileVersion >= 0x10029 && ls_LoadCameraBookmarks(stream) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked(cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	if (ls_FileVersion >= 0x10047 && ls_LoadProdSettings(stream) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked(cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	if (ls_FileVersion >= 0x10049 && ls_LoadAlchemyDrawSlots(stream) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked(cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	if (ls_FileVersion >= 0x10052 && ls_LoadHighOfficeTargets(stream, ls_FileVersion) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked(cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	if (ls_FileVersion >= 0x10053 && ls_LoadRoutePoints((int) stream) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked(cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	CloseVfsStream(stream);
	d3_RefreshBuildingPennants();
	d3_RebuildWorldScene();
	d3_ResetWorldSceneState();
	d3_UpdateSceneDetailLevel((char*) d3_CurrentFloor, 1);
	strcpy(ls_CurrentSaveTitle, g_76f9bc);
	return 1;
}
#endif

#include "../../Units/Error/error.h"
#include "../../Units/m_alloc/m_alloc.h"
#include "../../Units/vfs/vfs.h"
#include "../game/entity.h"
#include "save_header_tail.h"

#include <stdlib.h>
#if !defined(REBREW_SERVER)
static char s_ls_tmp_1002d4fc[] = "ls:tmp";
int d2_PackColorForPixelFormat(char a, char b, char c);
#endif

/* ADDRESS: GOLD 0x0051cf10 */
/* ADDRESS: GOLDTL 0x00521eb0 */
/* ADDRESS: GOLDDETL 0x0050b180 */
/* ADDRESS: SERVER 0x10012470 */
/* ADDRESS: SERVERDE 0x100111a0 */
/* ADDRESS: GOLDDE 0x0051cee0 */
int ls_LoadSavegameHeader(void* stream, char* dest)
{
#if defined(REBREW_SERVER)
	void* buf;
	int i;

	buf = m_alloc(0xe100, "ls:tmp");
#else
	unsigned char* buf;
	int i;
	int n;
	int x;
	int y;

	n = 0;
	buf = m_alloc(0xe100, s_ls_tmp_1002d4fc);
#endif
	if (!ls_ReadVfsDataChecked(dest, 4, 1, stream)) {
		return 0;
	}
	ls_FileVersion = *(int*) dest;
	if (!ls_ReadVfsDataChecked(dest + 4, 1, 1, stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(dest + 5, 0x20, 1, stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(dest + 0x28, 8, 1, stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(dest + 0x30, 1, 1, stream)) {
		return 0;
	}
	if (ls_FileVersion >= 0x10033) {
		if (!ls_ReadVfsDataChecked(dest + 0x31, 1, 1, stream)) {
			return 0;
		}
	}
	if (ls_FileVersion >= 0x10028) {
		if (!ls_ReadVfsDataChecked(dest + 0x32, 0xe, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(dest + 0x40, 0x10, 1, stream)) {
			return 0;
		}
		if (ls_FileVersion >= 0x10054) {
			if (!ls_ReadVfsDataChecked(dest + 0x50, 0x10, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(dest + 0x63, 1, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(dest + 0x64, 4, 1, stream)) {
				return 0;
			}
		}
		if (!ls_ReadVfsDataChecked(dest + 0x60, 1, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(dest + 0x61, 1, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(dest + 0x62, 1, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(dest + 0x68, 4, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(dest + 0x6c, 1, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(dest + 0x6d, 1, 1, stream)) {
			return 0;
		}
		if (ls_FileVersion >= 0x1002b) {
			if (!ls_ReadVfsDataChecked(dest + 0x70, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(dest + 0x74, 4, 1, stream)) {
				return 0;
			}
		}
		else {
			*(int*) (dest + 0x70) = -1;
			*(int*) (dest + 0x74) = -1;
		}
		if (ls_FileVersion >= 0x10034) {
			for (i = 0; i < 8; i++) {
				if (!ls_ReadVfsDataChecked(dest + 0x78 + i * 4, 4, 1, stream)) {
					return 0;
				}
			}
		}
		if (!ls_ReadVfsDataChecked(buf, 0xe100, 1, stream)) {
			return 0;
		}
#if !defined(REBREW_SERVER)
		for (y = 0; y < 120; y++) {
			for (x = 0; x < 160; x++) {
				ls_SavePreviewPixels[n] =
					(unsigned short) d2_PackColorForPixelFormat(buf[n * 3], buf[n * 3 + 1], buf[n * 3 + 2]);
				n++;
			}
		}
#endif
	}
	if (buf != 0) {
		m_FreeTracked(buf);
	}
	if (ls_FileVersion < 0x10025) {
		return 0;
	}
	if (ls_FileVersion >= 0x10038) {
		if (!ls_ReadVfsDataChecked(dest + 0x98, 4, 1, stream)) {
			return 0;
		}
	}
	else {
		*(int*) (dest + 0x98) = 2;
	}
	if (ls_FileVersion >= 0x10039) {
		dest += 0x9c;
		if (!ls_ReadVfsDataChecked(dest, 0x60, 1, stream)) {
			return 0;
		}
	}
	else {
		*(struct SAVE_HEADER_LEGACY_PREFIX*) (dest + 0x9c) = *(struct SAVE_HEADER_LEGACY_PREFIX*) ls_LegacyTitle;
	}
	return 1;
}

#if !defined(REBREW_SERVER)
#include "Develop/Units/d3/client_scene_loader.h"

extern char tp_ch_PathGrid[];
extern char d3_FloorDetailStep;
char d3_DisposeSceneContext(int idx);
void d3_BindEntitySceneObject(char* obj, unsigned char* ent, int kind);

#if defined(REBREW_GOLD)
struct D3SM;
struct D3_FLOOR_HEADER_GOLD {
	int kind;
	char pad[0x1c6c];
	unsigned char lo : 2;
	unsigned char mode : 3;
};
struct D3SM* d3sm_CreateMap(int, int, int);
char d3_TraverseSceneObjects(char*, char*, unsigned int, void (*)(char*));
void d3_SetFloorTextureResolution(unsigned int);

/* Gold has a smaller floor layout and explicitly refreshes texture resolution. */
/* ADDRESS: GOLD 0x0051d300 */
/* ADDRESS: GOLDDE 0x0051d2d0 */
int d3_LoadSceneAndTerrain(void* stream)
{
	int save;

	d3_SelectSceneContext(1, 0);
	d3_DisposeSceneContext(0);
	d3_SelectSceneContext(0, 0);
	d3_LoadScene(0, stream, (SCENE_PROGRESS) d2_UpdateSceneLoadProgress);
	d3_SelectSceneContext(1, 0);
	d3_SelectSceneContext(0, 0);
	/* NOLINTNEXTLINE(bugprone-branch-clone): the native code repeats this branch body; merging the branches changes the jump layout */
	if (((struct D3_FLOOR_HEADER_GOLD*) d3_CurrentFloor)->kind == 0x80) {
		*(struct D3SM**) tp_ch_PathGrid = d3sm_CreateMap(d3_CurrentFloor, 0x100, 2);
	}
	else if (((struct D3_FLOOR_HEADER_GOLD*) d3_CurrentFloor)->kind == 0x40) {
		*(struct D3SM**) tp_ch_PathGrid = d3sm_CreateMap(d3_CurrentFloor, 0x80, 2);
	}
	else {
		*(struct D3SM**) tp_ch_PathGrid = d3sm_CreateMap(d3_CurrentFloor, 0x100, 2);
	}
	save = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 0);
	if (((struct D3_FLOOR_HEADER_GOLD*) d3_CurrentFloor) != 0) {
		((struct D3_FLOOR_HEADER_GOLD*) d3_CurrentFloor)->mode = d3_FloorDetailStep;
		d3_SetFloorTextureResolution(0x80);
	}
	d3_TraverseSceneObjects(*(char**) &d3_ActiveScene, 0, 0x1c0, (void (*)(char*)) d3_BindBuildingSceneObjects);
	d3_TraverseSceneObjects(*(char**) &d3_ActiveScene, 0, 0xc0, (void (*)(char*)) d3_ClearSceneObjectActiveFlag);
	d3_SelectSceneContext(save, 0);
	return 1;
}
#else
/* SIZE 0x8038 */
struct D3_FLOOR_HEADER {
	int kind;
	char pad[0x8032];
	unsigned char lo : 2;
	unsigned char mode : 3;
};

void d3_TraverseSceneObjects(int, int, int, void*);

/* ADDRESS: GOLDTL 0x005222a0 */
/* ADDRESS: GOLDDETL 0x0050b570 */
int d3_LoadSceneAndTerrain(void* stream)
{
	int save;

	d3_SelectSceneContext(1, 0);
	d3_DisposeSceneContext(0);
	d3_SelectSceneContext(0, 0);
	d3_LoadScene(0, stream, d2_UpdateSceneLoadProgress);
	d3_SelectSceneContext(1, 0);
	d3_SelectSceneContext(0, 0);
	/* NOLINTNEXTLINE(bugprone-branch-clone): the native code repeats this branch body; merging the branches changes the jump layout */
	if (((struct D3_FLOOR_HEADER*) d3_CurrentFloor)->kind == 0x80) {
		*(char**) tp_ch_PathGrid = d3sm_CreateMap((int*) d3_CurrentFloor, 0x100, 2);
	}
	else if (((struct D3_FLOOR_HEADER*) d3_CurrentFloor)->kind == 0x40) {
		*(char**) tp_ch_PathGrid = d3sm_CreateMap((int*) d3_CurrentFloor, 0x80, 2);
	}
	else {
		*(char**) tp_ch_PathGrid = d3sm_CreateMap((int*) d3_CurrentFloor, 0x100, 2);
	}
	save = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 0);
	if (((struct D3_FLOOR_HEADER*) d3_CurrentFloor) != 0) {
		((struct D3_FLOOR_HEADER*) d3_CurrentFloor)->mode = d3_FloorDetailStep;
	}
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x1c0, (void*) d3_BindBuildingSceneObjects);
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0xc0, (void*) d3_ClearSceneObjectActiveFlag);
	d3_SelectSceneContext(save, 0);
	return 1;
}
#endif
#endif

void gm_CleanupObjectEntities(void);
/* ADDRESS: GOLD 0x0051d400 */
/* ADDRESS: GOLDTL 0x00522390 */
/* ADDRESS: GOLDDETL 0x0050b660 */
/* ADDRESS: SERVER 0x100127d0 */
/* ADDRESS: SERVERDE 0x10011500 */
/* ADDRESS: GOLDDE 0x0051d3d0 */
int ls_LoadExistingEntities(void* stream_ctx)
{
	int count;
	int i;
	unsigned char* record_cursor;

	gm_CleanupObjectEntities();
	if (!ls_ReadVfsDataChecked(&count, 4, 1, stream_ctx)) {
		return 0;
	}
	for (i = 0; i < count; i++) {
		record_cursor = (unsigned char*) g_query_base + i * 0x43;
		if (!ls_ReadVfsDataChecked(record_cursor, 2, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(record_cursor + 2, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(record_cursor + 6, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(record_cursor + 0xa, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(record_cursor + 0xe, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(record_cursor + 0x12, 1, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(record_cursor + 0x13, 1, 1, stream_ctx)) {
			return 0;
		}
		record_cursor += 0x1c;
		if (!ls_ReadVfsDataChecked(record_cursor, 0x1f, 1, stream_ctx)) {
			return 0;
		}
	}
	gm_ActiveObjectCount = count;
	return 1;
}

#if !defined(REBREW_SERVER)
#if defined(REBREW_GOLD)
#define SCENE_OBJECT_ENTITY_ID 0x200
#define SCENE_OBJECT_STATE_FLAGS 0x213
#define SCENE_OBJECT_ACTIVE 4
#else
#define SCENE_OBJECT_ENTITY_ID 0x204
#define SCENE_OBJECT_STATE_FLAGS 0x217
#define SCENE_OBJECT_ACTIVE 1
#endif

/* Visitor callback: binds a scene object to the buildings with its entity id. */
/* ADDRESS: GOLDTL 0x005224b0 */
/* ADDRESS: GOLD 0x0051d520 */
/* ADDRESS: GOLDDETL 0x0050b780 */
/* ADDRESS: GOLDDE 0x0051d4f0 */
char d3_BindBuildingSceneObjects(char* e)
{
	int i;
	char* r;

	for (i = 0; i < 0x100; i++) {
		r = ((char*) lpGebaeudeINST) + i * 0xa9;
		if (*r != 0 && *(int*) (e + SCENE_OBJECT_ENTITY_ID) == ((BUILDING_RECORD*) r)->entity_id.s32) {
			d3_BindEntitySceneObject(e, r, 2);
		}
	}
	return 1;
}

/* Visitor callback: clears the active flag of a scene object. */
/* ADDRESS: GOLDTL 0x005224f0 */
/* ADDRESS: GOLD 0x0051d560 */
/* ADDRESS: GOLDDETL 0x0050b7c0 */
/* ADDRESS: GOLDDE 0x0051d530 */
char d3_ClearSceneObjectActiveFlag(unsigned char* obj)
{
	obj[SCENE_OBJECT_STATE_FLAGS] &= ~SCENE_OBJECT_ACTIVE;
	return 1;
}

int ahm_AllocAhmInfo(void* stream, int entity);

/* Client building-table reader. */
/* ADDRESS: GOLDTL 0x00522510 */
/* ADDRESS: GOLD 0x0051d580 */
/* ADDRESS: GOLDDETL 0x0050b7e0 */
/* ADDRESS: GOLDDE 0x0051d550 */
int ls_LoadClientBuildingEntityState(void* stream)
{
	int entityCount;
	int entityIndex;
	char* entityRecord;
	int load_result;
	int* stateField;
	int legacyData;
	register int invalid_value;

	gm_ResetAllEntities();

	if (!ls_ReadVfsDataChecked(&entityCount, 4, 1, stream)) {
		return 0;
	}

	entityIndex = 0;
	if (0 < entityCount) {
		invalid_value = -1;
		while (entityIndex < entityCount) {
			entityRecord = (char*) (lpGebaeudeINST + entityIndex * 0xa9);

			if (!ls_ReadVfsDataChecked(entityRecord, 1, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x01, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x05, 0x20, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x25, 2, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x27, 2, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x29, 2, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x2b, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x2f, 1, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x34, 1, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x35, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x39, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x3d, 4, 1, stream)) {
				return 0;
			}

			stateField = (int*) (entityRecord + 0x41);
			if (!ls_ReadVfsDataChecked(stateField, 4, 1, stream)) {
				return 0;
			}
			if (*stateField > 4) {
				*stateField = 2;
			}

			if (!ls_ReadVfsDataChecked(entityRecord + 0x45, 4, 1, stream)) {
				return 0;
			}

			if (ls_FileVersion >= 0x10028) {
				if (!ls_ReadVfsDataChecked(entityRecord + 0x49, 4, 1, stream)) {
					return 0;
				}
			}

			if (ls_FileVersion < 0x10032) {
				if (!ls_ReadVfsDataChecked(&legacyData, 4, 1, stream)) {
					return 0;
				}
			}

			if (ls_FileVersion >= 0x10057) {
				if (!ls_ReadVfsDataChecked(entityRecord + 0x4d, 4, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(entityRecord + 0x51, 4, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(entityRecord + 0x55, 4, 1, stream)) {
					return 0;
				}
			}

			if (!ls_ReadVfsDataChecked(entityRecord + 0x5a, 2, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x5c, 1, 1, stream)) {
				return 0;
			}

			if (entityRecord[0] == 0x1e) {
				((BUILDING_RECORD*) entityRecord)->plant_map.s32 = (int) m_alloc(0x600, "f3g:PlantMap");
				for (load_result = 0; load_result < 0x40; load_result++) {
					if (!ls_ReadVfsDataChecked(
							(void*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18),
							4,
							1,
							stream
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18 + 4),
							4,
							1,
							stream
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18 + 8),
							1,
							1,
							stream
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18 + 9),
							1,
							1,
							stream
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18 + 0xa),
							2,
							1,
							stream
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18 + 0x10),
							4,
							1,
							stream
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18 + 0xc),
							1,
							1,
							stream
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18 + 0xd),
							1,
							1,
							stream
						)) {
						return 0;
					}
					*(int*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18 + 0x14) = 0;
				}
			}
			else if (entityRecord[0] == 0x48 || entityRecord[0] == 0x49 || entityRecord[0] == 0x4a) {
				if (ls_FileVersion >= 0x10047) {
					load_result = ls_LoadGraveyardData(stream, (unsigned char*) entityRecord);
				}
				else {
					if (!ls_ReadVfsDataChecked(entityRecord + 0x65, 0x30, 1, stream)) {
						return 0;
					}
					((BUILDING_RECORD*) entityRecord)->f_65.s32 = gv_AllocGraveyardField((unsigned char*) entityRecord);
					goto label_tail;
				}
				if (load_result == 0) {
					return 0;
				}
			}
			else if (entityRecord[0] == 0x4b || entityRecord[0] == 0x4c || entityRecord[0] == 0x4d) {
				if (ls_FileVersion >= 0x10049) {
					load_result = ahm_AllocAhmInfo(stream, (int) entityRecord);
				}
				else {
					int* ahm_info;
					if (!ls_ReadVfsDataChecked(entityRecord + 0x65, 0x30, 1, stream)) {
						return 0;
					}
					ahm_info = m_alloc(0x3c, "AHM_INFO");
					((BUILDING_RECORD*) entityRecord)->f_65.s32 = (int) ahm_info;
					*ahm_info = invalid_value;
					goto label_tail;
				}
				if (load_result == 0) {
					return 0;
				}
			}
			else {
				if (!ls_ReadVfsDataChecked(entityRecord + 0x65, 0x30, 1, stream)) {
					return 0;
				}
			}

		label_tail:
			if (ls_FileVersion >= 0x10043) {
				if (!ls_ReadVfsDataChecked(entityRecord + 0x99, 0x10, 1, stream)) {
					return 0;
				}
			}
			else {
				memset(entityRecord + 0x99, 0, 0x10);
				((BUILDING_RECORD*) entityRecord)->f_99 |= 1;
				((BUILDING_RECORD*) entityRecord)->f_a5 = invalid_value;
			}

			((BUILDING_RECORD*) entityRecord)->f_30 = 0x1388;
			((BUILDING_RECORD*) entityRecord)->smoke_script_id = invalid_value;
			entityIndex++;
		}
	}

	if (!ls_ReadVfsDataChecked(&g_aux_entity_count, 4, 1, stream)) {
		return 0;
	}

	g_aux_entity_buffer = realloc((void*) g_aux_entity_buffer, g_aux_entity_count * 0x60);
	for (load_result = 0; load_result < g_aux_entity_count; load_result++) {
		if (!ls_ReadVfsDataChecked((void*) ((char*) g_aux_entity_buffer + load_result * 0x60), 0x40, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(
				(void*) ((char*) g_aux_entity_buffer + load_result * 0x60 + 0x40),
				0x10,
				1,
				stream
			)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(
				(void*) ((char*) g_aux_entity_buffer + load_result * 0x60 + 0x50),
				0x10,
				1,
				stream
			)) {
			return 0;
		}
	}

	return 1;
}
#endif

/* Loads building entity state from a save file. Reads
 * building type, owner, upgrade level, and production
 * state for each building entity. */

/* Loads town-level data from a save file. Reads town name,
 * treasury, population, building counts, and political
 * state (offices, elections). */

#include "../../Units/Error/error.h"
#include "../../Units/m_alloc/m_alloc.h"
#include "../../Units/vfs/vfs.h"
#include "../game/entity.h"
#include "rebrew_globals.h"
#include "rebrew_types.h"

#include <stdlib.h>
#include <string.h>

int ahm_AllocAhmInfo(void* stream, int slot);
/* The box-buffer pointer is declared by bk_box.h. */

/* Loads graveyard-specific data from a save file. Reads
 * production slots, worker assignments, and field states
 * for graveyard buildings.
 *
 * Shape notes (whole-image linked residue 5404 -> 4740 over the byte-offset form):
 * - The outer loop, the 0x1e arm and the aux loop are counted index loops
 *   (`ptr + i * 0xa9`; `base + i * 0x18 + N` with `i < 0x40`;
 *   `buf + i * 0x60 + N`).  Strength reduction then gives the reference's
 *   `xor ebx,ebx` / `lea [ebx+edx+N]` induction, its `mov ecx,ebx;
 *   add ecx,edx` first site, `lea esi,[edx+ecx]`, and `xor esi,esi` inside
 *   the aux guard.  Byte-offset loops (`i += 0x18`) put the load on the left
 *   of every address sum and lose 2 bytes at the first site.
 * - The state block is `memset` + `|= 1` (archived docs/msvc6-c-shapes.md section 71).
 *   Its extra candidates are what give the -1 sentinel `ebp` (`or ebp,-1` once,
 *   three `mov [..],ebp`), so the field reads need no `volatile` any more; with
 *   the plain loads the scheduler also hoists each load above the pushes, as
 *   the reference does.
 * - The state block addresses `esi + 0x99` directly (no `state_ptr` local).
 *   That lets c2 prove `[eax]` and `[esi+0xa5]` disjoint without /Ow, which
 *   is what places the 0xa5 store inside the `|= 1` read-modify-write.
 * - Byte-exact at the link under the default `/O2 /Gd` (measured, whole-image
 *   .text 4740 -> 4735).  Under `/O2 /Gd /Ow` the 0x4b-0x4d arm emits
 *   `add esp,8` before `mov [ebx],eax` (the stores stop aliasing), 5 bytes. */

/* ADDRESS: SERVER 0x100128f0 */
/* ADDRESS: SERVERDE 0x10011620 */
unsigned int ls_LoadBuildingEntityState(void* stream_ctx)
{
	int entity_count;
	int current_index;
	char* esi;
	int load_result;
	int* ebx;
	int dummy;
	register int neg1;

	gm_ResetAllEntities();

	if (!ls_ReadVfsDataChecked(&entity_count, 4, 1, stream_ctx)) {
		return 0;
	}

	current_index = 0;
	if (0 < entity_count) {
		neg1 = -1;
		while (current_index < entity_count) {
			esi = (char*) (g_entity_ptr + current_index * 0xa9);

			if (!ls_ReadVfsDataChecked(esi, 1, 1, stream_ctx)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(esi + 0x01, 4, 1, stream_ctx)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(esi + 0x05, 0x20, 1, stream_ctx)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(esi + 0x25, 2, 1, stream_ctx)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(esi + 0x27, 2, 1, stream_ctx)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(esi + 0x29, 2, 1, stream_ctx)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(esi + 0x2b, 4, 1, stream_ctx)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(esi + 0x2f, 1, 1, stream_ctx)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(esi + 0x34, 1, 1, stream_ctx)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(esi + 0x35, 4, 1, stream_ctx)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(esi + 0x39, 4, 1, stream_ctx)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(esi + 0x3d, 4, 1, stream_ctx)) {
				return 0;
			}

			ebx = (int*) (esi + 0x41);
			if (!ls_ReadVfsDataChecked(ebx, 4, 1, stream_ctx)) {
				return 0;
			}
			if (*ebx > 4) {
				*ebx = 2;
			}

			if (!ls_ReadVfsDataChecked(esi + 0x45, 4, 1, stream_ctx)) {
				return 0;
			}

			if (ls_FileVersion >= 0x10028) {
				if (!ls_ReadVfsDataChecked(esi + 0x49, 4, 1, stream_ctx)) {
					return 0;
				}
			}

			if (ls_FileVersion < 0x10032) {
				if (!ls_ReadVfsDataChecked(&dummy, 4, 1, stream_ctx)) {
					return 0;
				}
			}

			if (ls_FileVersion >= 0x10057) {
				if (!ls_ReadVfsDataChecked(esi + 0x4d, 4, 1, stream_ctx)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(esi + 0x51, 4, 1, stream_ctx)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(esi + 0x55, 4, 1, stream_ctx)) {
					return 0;
				}
			}

			if (!ls_ReadVfsDataChecked(esi + 0x5a, 2, 1, stream_ctx)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(esi + 0x5c, 1, 1, stream_ctx)) {
				return 0;
			}

			if (esi[0] == 0x1e) {
				*(int*) (esi + 0x71) = (int) m_alloc(0x600, "f3g:PlantMap");
				for (load_result = 0; load_result < 0x40; load_result++) {
					if (!ls_ReadVfsDataChecked((void*) (*(int*) (esi + 0x71) + load_result * 0x18), 4, 1, stream_ctx)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (*(int*) (esi + 0x71) + load_result * 0x18 + 4),
							4,
							1,
							stream_ctx
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (*(int*) (esi + 0x71) + load_result * 0x18 + 8),
							1,
							1,
							stream_ctx
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (*(int*) (esi + 0x71) + load_result * 0x18 + 9),
							1,
							1,
							stream_ctx
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (*(int*) (esi + 0x71) + load_result * 0x18 + 0xa),
							2,
							1,
							stream_ctx
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (*(int*) (esi + 0x71) + load_result * 0x18 + 0x10),
							4,
							1,
							stream_ctx
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (*(int*) (esi + 0x71) + load_result * 0x18 + 0xc),
							1,
							1,
							stream_ctx
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (*(int*) (esi + 0x71) + load_result * 0x18 + 0xd),
							1,
							1,
							stream_ctx
						)) {
						return 0;
					}
					*(int*) (*(int*) (esi + 0x71) + load_result * 0x18 + 0x14) = 0;
				}
			}
			else if (esi[0] == 0x48 || esi[0] == 0x49 || esi[0] == 0x4a) {
				if (ls_FileVersion >= 0x10047) {
					load_result = ls_LoadGraveyardData(stream_ctx, (unsigned char*) esi);
				}
				else {
					if (!ls_ReadVfsDataChecked(esi + 0x65, 0x30, 1, stream_ctx)) {
						return 0;
					}
					*(int*) (esi + 0x65) = gv_AllocGraveyardField((unsigned char*) esi);
					goto load_versioned_entity_tail;
				}
				if (load_result == 0) {
					return 0;
				}
			}
			else if (esi[0] == 0x4b || esi[0] == 0x4c || esi[0] == 0x4d) {
				if (ls_FileVersion >= 0x10049) {
					load_result = ahm_AllocAhmInfo(stream_ctx, (int) esi);
				}
				else {
					int* ahm_info;
					if (!ls_ReadVfsDataChecked(esi + 0x65, 0x30, 1, stream_ctx)) {
						return 0;
					}
					ahm_info = (int*) m_alloc(0x3c, "AHM_INFO");
					*(int*) (esi + 0x65) = (int) ahm_info;
					*ahm_info = neg1;
					goto load_versioned_entity_tail;
				}
				if (load_result == 0) {
					return 0;
				}
			}
			else {
				if (!ls_ReadVfsDataChecked(esi + 0x65, 0x30, 1, stream_ctx)) {
					return 0;
				}
			}

		load_versioned_entity_tail:
			if (ls_FileVersion >= 0x10043) {
				if (!ls_ReadVfsDataChecked(esi + 0x99, 0x10, 1, stream_ctx)) {
					return 0;
				}
			}
			else {
				memset(esi + 0x99, 0, 0x10);
				*(int*) (esi + 0x99) |= 1;
				*(int*) (esi + 0xa5) = neg1;
			}

			*(int*) (esi + 0x30) = 0x1388;
			*(int*) (esi + 0x95) = neg1;
			current_index++;
		}
	}

	if (!ls_ReadVfsDataChecked(&g_aux_entity_count, 4, 1, stream_ctx)) {
		return 0;
	}

	g_aux_entity_buffer = realloc((void*) g_aux_entity_buffer, g_aux_entity_count * 0x60);
	for (load_result = 0; load_result < g_aux_entity_count; load_result++) {
		if (!ls_ReadVfsDataChecked((void*) ((char*) g_aux_entity_buffer + load_result * 0x60), 0x40, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(
				(void*) ((char*) g_aux_entity_buffer + load_result * 0x60 + 0x40),
				0x10,
				1,
				stream_ctx
			)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(
				(void*) ((char*) g_aux_entity_buffer + load_result * 0x60 + 0x50),
				0x10,
				1,
				stream_ctx
			)) {
			return 0;
		}
	}

	return 1;
}

#include "../../Units/Error/error.h"
#include "../../Units/m_alloc/m_alloc.h"
#include "../../Units/vfs/vfs.h"
#include "../game/entity.h"
#include "rebrew_globals.h"
#include "rebrew_types.h"

#include <stdlib.h>

/* The load cursor starts after the first 16-bit field in each dynamic entity record. */
#define LS_DYNAMIC_ENTITY_DATA ((char*) g_entity_base + 2)

/* Reads the 16 dynamic entity records using the save version's field layout. */

/* ADDRESS: GOLD 0x0051db30 */
/* ADDRESS: GOLDTL 0x00522ac0 */
/* ADDRESS: GOLDDETL 0x0050bd90 */
/* ADDRESS: SERVER 0x10012eb0 */
/* ADDRESS: SERVERDE 0x10011bd0 */
/* ADDRESS: GOLDDE 0x0051db00 */
int ls_LoadDynamicEntities(void* file)
{
	int i;
	int count;
	int i2;

	for (i = 0; i < 16; i++) {

		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac - 2], 2, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac], 0x10, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x12], 4, 1, file)) {
			return 0;
		}
		if (ls_FileVersion >= 0x1002c) {
			if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x26], 4, 1, file)) {
				return 0;
			}
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x1a], 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x1e], 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x2a], 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x2e], 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x32], 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x36], 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x3e], 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x42], 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x46], 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x4a], 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x4e], 4, 1, file)) {
			return 0;
		}
		if (ls_FileVersion >= 0x10014) {
			if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x52], 4, 1, file)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x56], 4, 1, file)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x5a], 4, 1, file)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x3a], 4, 1, file)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x62], 4, 1, file)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x66], 4, 1, file)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x6a], 4, 1, file)) {
				return 0;
			}
		}
		if (ls_FileVersion >= 0x10056) {
			if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x5e], 4, 1, file)) {
				return 0;
			}
		}
		else {
			*(int*) (&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x5e]) = 0x3f800000;
		}
		if (ls_FileVersion >= 0x10015) {
			count = (ls_FileVersion < 0x10046) ? 0x0e : 0x11;
			for (i2 = 0; i2 < count; i2++) {
				if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x72 + i2], 1, 1, file)) {
					return 0;
				}
			}
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x86], 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x8a], 0x10, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x9a], 0x0c, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0xa6], 4, 1, file)) {
			return 0;
		}
		if (ls_FileVersion >= 0x10018) {
			if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x6e], 4, 1, file)) {
				return 0;
			}
		}
	}

	return 1;
}

#if !defined(REBREW_SERVER)
#include "Develop/DieGildeAddOn/game/game_player.h"
#endif

/* ADDRESS: GOLD 0x0051dea0 */
/* ADDRESS: GOLDTL 0x00522e30 */
/* ADDRESS: GOLDDETL 0x0050c100 */
/* ADDRESS: SERVER 0x10013230 */
/* ADDRESS: SERVERDE 0x10011f40 */
/* ADDRESS: GOLDDE 0x0051de70 */
int ls_LoadEntities(void* stream_ctx)
{
	int entity_id;
	int entity_count;
	char* entity_slot;
	int* slot_ext_ptr;
	int entity_index;

#if defined(REBREW_SERVER)
	if (ls_ReadVfsDataChecked(&entity_id, 2, 1, stream_ctx) == 0) {
		return 0;
	}
#else
	if (ls_ReadVfsDataChecked(&gm_LocalPlayerSlot, 2, 1, stream_ctx) == 0) {
		return 0;
	}
#endif
	if (ls_ReadVfsDataChecked(&entity_count, 4, 1, stream_ctx) == 0) {
		return 0;
	}
	gm_ActiveCharacterCount = entity_count;
	if (ls_ReadVfsDataChecked(&gm_RichterKatholisch, 4, 1, stream_ctx) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(&gm_RichterEvangelisch, 4, 1, stream_ctx) == 0) {
		return 0;
	}

	if (ls_FileVersion >= 0x10017) {
		int* equipped_item_cursor = (int*) &gm_DuelistEquippedItems;
		while ((int) equipped_item_cursor < (int) &gm_DuelistEquippedItems + 0x20) {
			if (ls_ReadVfsDataChecked(equipped_item_cursor, 4, 1, stream_ctx) == 0) {
				return 0;
			}
			equipped_item_cursor = equipped_item_cursor + 1;
		}
	}

	for (entity_index = 0; entity_index < entity_count; entity_index = entity_index + 1) {
		if (ls_ReadVfsDataChecked(&entity_id, 2, 1, stream_ctx) == 0) {
			return 0;
		}
		entity_slot = (char*) ((int) g_slot_table + ((int) (unsigned short) entity_id) * 0x21c);
		*(short*) entity_slot = entity_id;

		if (ls_FileVersion >= 0x1003e) {
			if (ls_ReadVfsDataChecked(entity_slot + 0x20c, 4, 1, stream_ctx) == 0) {
				return 0;
			}
		}
		else {
			*(int*) (entity_slot + 0x20c) = -1;
		}

		if (ls_ReadVfsDataChecked(entity_slot + 2, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 4, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 8, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 9, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0xa, 2, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0xc, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0xd, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x10, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x14, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x18, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1c, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x20, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x24, 4, 1, stream_ctx) == 0) {
			return 0;
		}

		if (ls_FileVersion >= 0x1003b) {
			if (ls_ReadVfsDataChecked(entity_slot + 0x28, 2, 1, stream_ctx) == 0) {
				return 0;
			}
			if (ls_ReadVfsDataChecked(entity_slot + 0x2c, 4, 1, stream_ctx) == 0) {
				return 0;
			}
		}

		if (ls_ReadVfsDataChecked(entity_slot + 0x30, 0x10, 1, stream_ctx) == 0) {
			return 0;
		}

		if (ls_FileVersion >= 0x10031) {
			if (ls_ReadVfsDataChecked(entity_slot + 0x40, 0x10, 1, stream_ctx) == 0) {
				return 0;
			}
		}

		if (ls_ReadVfsDataChecked(entity_slot + 0x50, 2, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x54, 4, 1, stream_ctx) == 0) {
			return 0;
		}
#if !defined(REBREW_SERVER)
		*(int*) (entity_slot + 0x54) += 0x59a;
#endif
		if (ls_ReadVfsDataChecked(entity_slot + 0x58, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x5c, 0x20, 1, stream_ctx) == 0) {
			return 0;
		}

		if (ls_FileVersion >= 0x10024) {
			if (ls_ReadVfsDataChecked(entity_slot + 0x7c, 4, 1, stream_ctx) == 0) {
				return 0;
			}
		}

		if (ls_ReadVfsDataChecked(entity_slot + 0x80, 5, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x88, 0xa8, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x164, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x165, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x166, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x167, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x168, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x169, 1, 1, stream_ctx) == 0) {
			return 0;
		}

		*(int*) (entity_slot + 0x16c) = 0;
		if (ls_ReadVfsDataChecked(entity_slot + 0x16c, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		*(int*) (entity_slot + 0x170) = 0;
		if (ls_ReadVfsDataChecked(entity_slot + 0x170, 4, 1, stream_ctx) == 0) {
			return 0;
		}

		if (ls_FileVersion >= 0x10020) {
			if (ls_ReadVfsDataChecked(entity_slot + 0x174, 4, 1, stream_ctx) == 0) {
				return 0;
			}
		}
		else {
			if (ls_ReadVfsDataChecked(entity_slot + 0x174, 2, 1, stream_ctx) == 0) {
				return 0;
			}
		}

		*(int*) (entity_slot + 0x17c) = 0;
		if (ls_ReadVfsDataChecked(entity_slot + 0x17c, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x180, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x18c, 4, 1, stream_ctx) == 0) {
			return 0;
		}
#if !defined(REBREW_SERVER)
		*(int*) (entity_slot + 0x18c) += 0x639;
#endif

		slot_ext_ptr = (int*) (entity_slot + 0x190);
		if (ls_ReadVfsDataChecked(slot_ext_ptr, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_FileVersion < 0x1003e) {
			*slot_ext_ptr = 4;
		}

		if (ls_ReadVfsDataChecked(entity_slot + 0x194, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x198, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x19c, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1a0, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1a4, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1a8, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1ac, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1b0, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1b1, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1b4, 0x10, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1c8, 4, 1, stream_ctx) == 0) {
			return 0;
		}

		if (ls_FileVersion >= 0x10049) {
			if (ls_ReadVfsDataChecked(entity_slot + 0x1cc, 4, 1, stream_ctx) == 0) {
				return 0;
			}
		}
		else {
			*(int*) (entity_slot + 0x1cc) = 0;
		}

		if (ls_ReadVfsDataChecked(entity_slot + 0x1d0, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1d4, 0x10, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1e4, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1e8, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1ec, 4, 1, stream_ctx) == 0) {
			return 0;
		}

		if (ls_FileVersion >= 0x1002a) {
			if (ls_ReadVfsDataChecked(entity_slot + 0x1f0, 4, 1, stream_ctx) == 0) {
				return 0;
			}
		}

		if (ls_FileVersion >= 0x10021) {
			if (ls_ReadVfsDataChecked(entity_slot + 0x1c5, 1, 1, stream_ctx) == 0) {
				return 0;
			}
		}

		{
			int field_184_value;
			if (ls_ReadVfsDataChecked(&field_184_value, 4, 1, stream_ctx) == 0) {
				return 0;
			}
			*(int*) (entity_slot + 0x184) = field_184_value;
		}

		if (ls_FileVersion >= 0x10021) {
			if (ls_ReadVfsDataChecked(entity_slot + 0x1f4, 0x18, 1, stream_ctx) == 0) {
				return 0;
			}
		}

		if (ls_FileVersion >= 0x10036) {
			if (ls_ReadVfsDataChecked(entity_slot + 0x210, 4, 1, stream_ctx) == 0) {
				return 0;
			}
			if (ls_ReadVfsDataChecked(entity_slot + 0x214, 1, 1, stream_ctx) == 0) {
				return 0;
			}
			if (ls_ReadVfsDataChecked(entity_slot + 0x215, 1, 1, stream_ctx) == 0) {
				return 0;
			}
			if (ls_ReadVfsDataChecked(entity_slot + 0x216, 1, 1, stream_ctx) == 0) {
				return 0;
			}
			if (ls_ReadVfsDataChecked(entity_slot + 0x217, 1, 1, stream_ctx) == 0) {
				return 0;
			}
			if (ls_ReadVfsDataChecked(entity_slot + ENTITY_METHOD_ELIGIBILITY_OFFSET, 1, 1, stream_ctx) == 0) {
				return 0;
			}
		}
	}

	(void) entity_index;
	return 1;
}

#include "../../Units/Error/error.h"
#include "../../Units/m_alloc/m_alloc.h"
#include "../../Units/vfs/vfs.h"
#include "../game/entity.h"
#include "rebrew_globals.h"
#include "rebrew_types.h"

#include <stdlib.h>

/* ls_LoadTownData -- two-phase save load.  Phase 1 walks the per-player
 * building-slot table (0x1009b768, stride 0x2a90): 4 header dwords, then
 * `count` (default 0x3e) records of 0x80 bytes.  Phase 2 walks the town
 * records (0x100a8c88, stride 0x2f4) with name/timestamps/flags/population/
 * resource pairs/political state.
 *
 * Byte-match note: RELOC, 1361/1361.  The
 * count-read is MSVC6-split: `&count` lands in the dead file-arg slot
 * (lea [esp+0x18]) while the phase-1 loop bound reloads the 0x3e copy at
 * [esp+0x10] -- the read value is dead, exactly as in the reference build.
 * Phase 1 needs the derived-sub-pointer forms (`hdr = ptr - 8`,
 * `r = inner - 8`) so MSVC6 folds them back into single-base lea [ebx-8]/
 * [edi-8] addressing instead of normalizing extra induction bases; the
 * outer loop variable must be an `int` (signed `jl` bound compare).
 * Phase 2 needs a `while` loop (the `for` form miscompiles: stride 0x5e8
 * instead of 0x2f4, skipping records) with an `int` loop variable (signed
 * `jl` bound compare, as in the reference) and the reads anchored on the
 * derived `q = ptr2 - 8`; ptr2 then stays memory-resident (arg-slot
 * induction, `mov ebx,[esp+0x18]` reload at the head) matching the
 * reference.
 *
 * Phase 2 uses TWO bases, matching the reference: the head reads (through
 * ptr2+0x21) stay on `q = ptr2 - 8`, and everything from the second
 * 10x8 loop onward moves to `b = ptr2 - 0x48`, which the reference holds
 * in ebp for the rest of the record (`lea edi,[ebp+0xb4]`,
 * `lea eax,[ebp+0x104]`, `add ebp,0x2ec` for the final version-gated
 * read).  Anchoring that tail on `q` instead cost 25 matches and 19 bytes.
 *
 * Every phase-2 read from the second 10x8 loop onward used to sit 0x10 too
 * high (b+0xc4 where the reference reads b+0xb4, through b+0x2fc against
 * b+0x2ec).  That was a real read-offset bug, not just a byte mismatch: the
 * reference's record layout is contiguous, the first 10x8 loop ending at
 * b+0xb4 exactly where the second begins (`lea edi,[ebp+0xb4]` at
 * 0x10013dfb, `add ebp,0x2ec` at 0x10014025).  Corrected, 727 -> 729.
 *
 * What closed the remaining edi<->ebx role swap (729 -> RELOC): `inner` and
 * `i` were function-scope locals shared by the phase-1 and phase-2 loops.
 * That shared residency pinned phase 2's record base into ebx instead of the
 * reference's edi, shifting every instruction from 174 on.  Declaring a
 * separate `inner`/`i` pair inside each of the two loop bodies freed the
 * register and the tail fell out with the reference's roles: 729 -> 1290.
 * The seven phase-2 sub-loops then needed the reference's statement order,
 * counter zeroed before the pointer is set up and incremented before the
 * pointer advances, which the `do { } while (i < N)` form emits: 1290 ->
 * 1357.  The last four bytes were the first 10x8 loop's latch, fixed by
 * moving its `inner += 8` into the `for` third clause so the increment pairs
 * with the counter: 1357 -> 1361/1361, RELOC.
 *
 * All 46 `~~` operands resolved: the only call target is 0x10012440
 * (ls_ReadVfsDataChecked, db/server.dll_functions.csv) and the only global
 * is 0x1002d4ec (g_file_version, rebrew_globals.h:18). */

#if defined(REBREW_SERVER) /* the clients link their own twin of this function */
/* ADDRESS: SERVER 0x10013b10 */
/* ADDRESS: SERVERDE 0x10012810 */
int ls_LoadTownData(void* file)
{
	int count;
	extern unsigned char g_city_records[];
	int building_slot_cursor;
	int town_record_cursor;
	void* stream_context;
#if defined(REBREW_SERVERDE)
	char* record_cursor;
	int record_index;
#endif

	stream_context = (void*) file;
	count = 0x3e;
	if (ls_FileVersion >= 0x10048) {
		if (!ls_ReadVfsDataChecked(&count, 4, 1, stream_context)) {
			return 0;
		}
	}

	for (building_slot_cursor = (int) gm_SeasonalMarketTables + 8;
		 building_slot_cursor < (int) gm_SeasonalMarketTables + 0xd4d8;
		 building_slot_cursor += 0x2a90) {
#if !defined(REBREW_SERVERDE)
		char* record_cursor;
		int record_index;
#endif
		char* building_slot_header = (char*) (building_slot_cursor - 8);
		if (!ls_ReadVfsDataChecked(building_slot_header, 4, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(building_slot_header + 4, 4, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(building_slot_header + 8, 4, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(building_slot_header + 0xc, 4, 1, stream_context)) {
			return 0;
		}

		record_index = 0;
		if (count > 0) {
			record_cursor = (char*) (building_slot_cursor + 0x10);
			do {
				char* building_record = record_cursor - 8;
				if (!ls_ReadVfsDataChecked(building_record, 2, 1, stream_context)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(building_record + 4, 4, 1, stream_context)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(building_record + 8, 4, 1, stream_context)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(building_record + 0xc, 4, 1, stream_context)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(building_record + 0x20, 4, 1, stream_context)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(building_record + 0x24, 4, 1, stream_context)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(building_record + 0x30, 4, 1, stream_context)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(building_record + 0x34, 4, 1, stream_context)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(building_record + 0x38, 4, 1, stream_context)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(building_record + 0x3c, 2, 1, stream_context)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(building_record + 0x2c, 4, 1, stream_context)) {
					return 0;
				}
				record_index++;
				record_cursor += 0x80;
			} while (record_index < count);
		}
	}

	town_record_cursor = (int) g_city_records + 0x48;
	while (town_record_cursor < (int) g_city_records + 0xc18) {
#if defined(REBREW_SERVERDE)
		char* town_record_prefix = (char*) (town_record_cursor - 8);
		char* town_record_base = (char*) (town_record_cursor - 0x48);
#else
		char* town_record_prefix = (char*) (town_record_cursor - 8);
		char* town_record_base = (char*) (town_record_cursor - 0x48);
		char* record_cursor;
		int record_index;
#endif

		if (!ls_ReadVfsDataChecked(town_record_prefix - 0x40, 0x20, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_prefix, 8, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_prefix + 8, 1, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_prefix + 0xc, 4, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_prefix + 0x10, 4, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_prefix + 0x14, 2, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_prefix + 0x18, 8, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_prefix + 0x20, 1, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_prefix + 0x21, 1, 1, stream_context)) {
			return 0;
		}

#if defined(REBREW_SERVERDE)
		record_index = 0;
		record_cursor = (char*) (town_record_cursor + 0x1c);
		do {
			if (!ls_ReadVfsDataChecked(record_cursor, 8, 1, stream_context)) {
				return 0;
			}
			record_index++;
			record_cursor += 8;
		} while (record_index < 10);
#else
		record_cursor = (char*) (town_record_cursor + 0x1c);
		for (record_index = 0; record_index < 10; record_index++, record_cursor += 8) {
			if (!ls_ReadVfsDataChecked(record_cursor, 8, 1, stream_context)) {
				return 0;
			}
		}
#endif

		record_index = 0;
		record_cursor = town_record_base + 0xb4;
		do {
			if (!ls_ReadVfsDataChecked(record_cursor, 8, 1, stream_context)) {
				return 0;
			}
			record_index++;
			record_cursor += 8;
		} while (record_index < 10);

		if (!ls_ReadVfsDataChecked(town_record_base + 0x104, 1, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_base + 0x105, 1, 1, stream_context)) {
			return 0;
		}

		record_index = 0;
		record_cursor = town_record_base + 0x108;
		do {
			if (!ls_ReadVfsDataChecked(record_cursor, 4, 1, stream_context)) {
				return 0;
			}
			record_index++;
			record_cursor += 4;
		} while (record_index < 4);

		record_index = 0;
		record_cursor = town_record_base + 0x118;
		do {
			if (!ls_ReadVfsDataChecked(record_cursor, 4, 1, stream_context)) {
				return 0;
			}
			record_index++;
			record_cursor += 4;
		} while (record_index < 4);

		if (!ls_ReadVfsDataChecked(town_record_base + 0x128, 4, 1, stream_context)) {
			return 0;
		}

		record_index = 0;
		record_cursor = town_record_base + 0x12c;
		do {
			if (!ls_ReadVfsDataChecked(record_cursor, 1, 1, stream_context)) {
				return 0;
			}
			record_index++;
			record_cursor++;
		} while (record_index < 0xb);

		if (!ls_ReadVfsDataChecked(town_record_base + 0x137, 1, 1, stream_context)) {
			return 0;
		}

		record_index = 0;
		record_cursor = town_record_base + 0x138;
		do {
			if (!ls_ReadVfsDataChecked(record_cursor, 1, 1, stream_context)) {
				return 0;
			}
			record_index++;
			record_cursor++;
		} while (record_index < 7);

		if (!ls_ReadVfsDataChecked(town_record_base + 0x13f, 1, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_base + 0x140, 1, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_base + 0x141, 1, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_base + 0x142, 1, 1, stream_context)) {
			return 0;
		}

		record_index = 0;
		record_cursor = town_record_base + 0x144;
		do {
			if (!ls_ReadVfsDataChecked(record_cursor, 0x12, 1, stream_context)) {
				return 0;
			}
			record_index++;
			record_cursor += 0x12;
		} while (record_index < 8);

		if (!ls_ReadVfsDataChecked(town_record_base + 0x1d4, 4, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_base + 0x1d8, 4, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_base + 0x1dc, 0xd0, 1, stream_context)) {
			return 0;
		}

		if (ls_FileVersion >= 0x10037) {
			if (!ls_ReadVfsDataChecked(town_record_base + 0x2ec, 8, 1, stream_context)) {
				return 0;
			}
		}

		town_record_cursor += 0x2f4;
	}

	return 1;
}
#endif

/* Client-only: reads the two 768x768 relationship matrices of a savegame
 * (256 or 512 rows in older versions).  No server function calls it, so
 * /OPT:REF discards it; its absolute fixups still count toward LINK's .reloc
 * reservation. */
int ls_LoadRelationships(void* stream_ctx)
{
	int n;
	int i;
	int j;

	if (ls_FileVersion < 0x1003a) {
		n = 0x100;
	}
	else {
		n = ls_FileVersion < 0x10042 ? 0x200 : 0x300;
	}
	for (j = 0; j < n; j++) {
		for (i = 0; i < n; i++) {
			if (ls_ReadVfsDataChecked(&g_relationship_matrix_primary[j * 0x300 + i], 1, 1, stream_ctx) == 0) {
				return 0;
			}
		}
	}
	if (ls_FileVersion >= 0x10036) {
		for (j = 0; j < n; j++) {
			for (i = 0; i < n; i++) {
				if (ls_ReadVfsDataChecked(&g_relationship_matrix_secondary[j * 0x300 + i], 1, 1, stream_ctx) == 0) {
					return 0;
				}
			}
		}
	}
	return 1;
}

/* RELOC, 491/491. The entity loop indexes from the record base (rec = entity_cursor - */
/* 0x170, positive offsets) so msvc6 keeps the address CSE out of the */
/* null-check; with entity_cursor-relative negative offsets it hoists `lea [esi-4]` above */
/* the `je` and shifts every following byte (187/491). */
/* The list walks need both the target'record_cursor copy-propagation and its eax/ecx */
/* roles, and those are two separate decisions. Guarding on node'record_cursor successor */
/* then walking a second cursor (nxt) that is seeded from node and written */
/* back at the end gives `mov ecx,eax` + `mov eax,[ecx+0x3f]`; walking node */
/* itself gives the same shape with the registers swapped (461/491), and the */
/* original do/while over nxt copy-propagates into `mov eax,[eax+0x3f]` */
/* (488/491). Probed in .scratch/pv3/w3-w6.c. */

/* ADDRESS: SERVER 0x10014070 */
/* ADDRESS: SERVERDE 0x10012d60 */
unsigned int ls_ID2Ptr(void)
{
	int dynamic_entity;
	int existing_entity;
	int static_entity;
	unsigned char* entity_cursor;
	int* id_cursor;
	int i;
	char* record_cursor;
	unsigned int idx;
	void* node;
	void* nxt;
	unsigned char* rec;

	gm_CityEntity = (void*) gm_LookupEntityRecordById((unsigned int) gm_CityEntity);
	if (gm_CityEntity == 0) {
#if !defined(REBREW_SERVERDE)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\loadsave\\loadsave.c",
			0x1016,
			"ls_ID2Ptr(): Stadtspieler Id not found",
			1
		);
#endif
		return 0;
	}
	g_active_player_count = (int) gm_StartFilteredEntitySearch(1, 5, 0xa);
	if (ls_FileVersion >= 0x10017) {
		for (id_cursor = (int*) &gm_DuelistEquippedItems;
			 (int) id_cursor < (int) ((char*) &gm_DuelistEquippedItems + 0x20);
			 id_cursor++) {
			*id_cursor = gm_LookupEntityRecordById(*id_cursor);
		}
	}
	for (entity_cursor = (unsigned char*) g_slot_table + 0x170; (int) entity_cursor < (int) g_slot_table + 0x65570;
		 entity_cursor += 0x21c) {
		rec = entity_cursor - 0x170;
		if (*(unsigned short*) rec == 0xffff) {
			continue;
		}
		if (*(int*) (rec + 0x16c) == -1) {
			*(int*) (rec + 0x16c) = 0;
		}
		else {
			gm_ResolveEntityById((void**) (rec + 0x16c), 0, 0, *(int*) (rec + 0x16c));
		}
		if (*(int*) (rec + 0x170) == -1) {
			*(int*) (rec + 0x170) = 0;
		}
		else {
			gm_ResolveEntityById((void**) (rec + 0x170), 0, 0, *(int*) (rec + 0x170));
		}
	}
	for (i = 0; i < gm_ActiveObjectCount; i++) {
		record_cursor = (char*) g_query_base + i * 0x43;
		idx = *(unsigned short*) record_cursor;
		if (*(char*) (g_item_def_table + idx * 64 + idx) == 0x1d) {
			*(int*) (record_cursor + 0x24) = 0;
		}
		if (*(int*) (record_cursor + 6) != -1) {
			if (!gm_ResolveEntityById(
					(void**) &dynamic_entity,
					(void**) &existing_entity,
					(void**) &static_entity,
					*(int*) (record_cursor + 6)
				)) {
#if !defined(REBREW_SERVERDE)
				LogMessageInternal(
					"D:\\Develop\\DieGildeAddOn\\loadsave\\loadsave.c",
					0x1050,
					"ls_ID2Ptr(): Houston, wir haben ein Problem...",
					1
				);
#endif
			}
			else if (dynamic_entity != 0) {
				node = *(void**) (dynamic_entity + 0x5d);
				if (node == 0) {
					*(void**) (dynamic_entity + 0x5d) = record_cursor;
				}
				else {
					if (*(void**) ((char*) node + 0x3f) != 0) {
						nxt = node;
						do {
							nxt = *(void**) ((char*) nxt + 0x3f);
						} while (*(void**) ((char*) nxt + 0x3f) != 0);
						node = nxt;
					}
					*(void**) ((char*) node + 0x3f) = record_cursor;
				}
			}
			else if (existing_entity != 0) {
				node = *(void**) (existing_entity + 0x14);
				if (node == 0) {
					*(void**) (existing_entity + 0x14) = record_cursor;
				}
				else {
					if (*(void**) ((char*) node + 0x3f) != 0) {
						nxt = node;
						do {
							nxt = *(void**) ((char*) nxt + 0x3f);
						} while (*(void**) ((char*) nxt + 0x3f) != 0);
						node = nxt;
					}
					*(void**) ((char*) node + 0x3f) = record_cursor;
				}
			}
			else {
				node = *(void**) (static_entity + 0x178);
				if (node == 0) {
					*(void**) (static_entity + 0x178) = record_cursor;
				}
				else {
					if (*(void**) ((char*) node + 0x3f) != 0) {
						nxt = node;
						do {
							nxt = *(void**) ((char*) nxt + 0x3f);
						} while (*(void**) ((char*) nxt + 0x3f) != 0);
						node = nxt;
					}
					*(void**) ((char*) node + 0x3f) = record_cursor;
				}
			}
		}
	}
	gm_EntitySetField();
	return 1;
}

/* Canonical definitions live in Units/m_alloc/m_alloc2.c. */
/* Canonical definition lives in game/spiel_c/gm_NextEntityQueryMatch.c. */

/* ADDRESS: SERVER 0x10014260 */
/* ADDRESS: SERVERDE 0x10012f20 */
int srv_RecvGame(void)
{
	void* file_handle;
	int load_status;
	char* entity_state_ptr;

	file_handle = vfs_OpenStream(
		(unsigned char*) srv_DownloadState.buffer,
		srv_DownloadState.total_size,
		s_gzip_mode_rb
	); /* shortcut: integer buffer view; type after download-state ownership review. */
	if (file_handle == 0) {
#if !defined(REBREW_SERVERDE)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\loadsave\\loadsave.c",
			0x11fe,
			"ls_RecvGame(): Can\'t open File",
			1
		);
#endif
		m_FreeTracked((void*) g_recv_game_buffer);
		g_recv_game_buffer = 0;
		return 0;
	}
	ls_LoadSavegameHeader(file_handle, (char*) g_save_info);
	if (((g_save_info[1] & 2) == 0) || (0x1005a < g_save_info[0]) || (g_save_info[0] < 0x10013)) {
#if !defined(REBREW_SERVERDE)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\loadsave\\loadsave.c",
			0x120a,
			"srv_RecvGame(): Can\'t load Counter",
			1
		);
#endif
		CloseVfsStream(file_handle);
		m_FreeTracked((void*) g_recv_game_buffer);
		g_recv_game_buffer = 0;
		return 0;
	}
	*(int*) &gm_CityEntity = 0;
	if (ls_ReadVfsDataChecked((void*) &gm_NextObjectId, 4, 1, file_handle) == 0 ||
		ls_ReadVfsDataChecked((void*) &cm_NextActionChainId, 4, 1, file_handle) == 0 ||
		ls_ReadVfsDataChecked((void*) &gm_CurrentYear, 0xe, 1, file_handle) == 0 ||
		ls_ReadVfsDataChecked((void*) &gm_ActiveTownIndex, 1, 1, file_handle) == 0 ||
		ls_ReadVfsDataChecked((void*) &gm_CityEntity, 4, 1, file_handle) == 0 ||
		ls_ReadVfsDataChecked((void*) &gm_NextNonHumanFamilyId, 4, 1, file_handle) == 0 ||
		ls_ReadVfsDataChecked((void*) &gm_CurrentHumanFamilyCount, 4, 1, file_handle) == 0 ||
		ls_ReadVfsDataChecked((void*) &gm_ActiveCharacterCount, 4, 1, file_handle) == 0) {
#if !defined(REBREW_SERVERDE)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\loadsave\\loadsave.c",
			0x121e,
			"srv_RecvGame(): Can\'t load Counter",
			1
		);
#endif
		CloseVfsStream(file_handle);
		m_FreeTracked((void*) g_recv_game_buffer);
		g_recv_game_buffer = 0;
		return 0;
	}
	ls_ReadVfsDataChecked((void*) &g_saved_dynasty_field, 4, 1, file_handle);
	ls_ReadVfsDataChecked((void*) &ls_SaveSessionState, 0x18, 1, file_handle);
	if (ls_FileVersion >= 0x10030) {
		ls_ReadVfsDataChecked((void*) &cut_ServerNextCutsceneId, 4, 1, file_handle);
	}
	if (ls_FileVersion >= 0x1003d) {
		ls_ReadVfsDataChecked((void*) &cm_NextCrimeId, 4, 1, file_handle);
	}
	else {
		cm_NextCrimeId = 1000000;
	}
	load_status = ls_LoadExistingEntities(file_handle);
	if (load_status == 0) {
#if !defined(REBREW_SERVERDE)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\loadsave\\loadsave.c",
			0x1234,
			"srv_RecvGame(): Can\'t load Objects",
			1
		);
#endif
		CloseVfsStream(file_handle);
		m_FreeTracked((void*) g_recv_game_buffer);
		g_recv_game_buffer = 0;
		return 0;
	}
	load_status = ls_LoadBuildingEntityState(file_handle);
	if (load_status == 0) {
#if !defined(REBREW_SERVERDE)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\loadsave\\loadsave.c",
			0x123d,
			"LoadGame(): Can\'t load Buildings",
			1
		);
#endif
		CloseVfsStream(file_handle);
		m_FreeTracked((void*) g_recv_game_buffer);
		g_recv_game_buffer = 0;
		return 0;
	}
	load_status = ls_LoadDynamicEntities(file_handle);
	if (load_status == 0) {
#if !defined(REBREW_SERVERDE)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\loadsave\\loadsave.c",
			0x1246,
			"srv_RecvGame(): Can\'t load Dynasties",
			1
		);
#endif
		CloseVfsStream(file_handle);
		m_FreeTracked((void*) g_recv_game_buffer);
		g_recv_game_buffer = 0;
		return 0;
	}
	load_status = ls_LoadEntities(file_handle);
	if (load_status == 0) {
#if !defined(REBREW_SERVERDE)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\loadsave\\loadsave.c",
			0x124f,
			"srv_RecvGame(): Can\'t load Players",
			1
		);
#endif
		CloseVfsStream(file_handle);
		m_FreeTracked((void*) g_recv_game_buffer);
		g_recv_game_buffer = 0;
		return 0;
	}
	entity_state_ptr = (char*) &gm_EntitySlotKind;
	do {
		if (*(unsigned short*) (entity_state_ptr - 2) != 0xffff && *entity_state_ptr == '\x06') {
			*entity_state_ptr = '\x05';
		}
		entity_state_ptr = entity_state_ptr + 0x21c;
	} while ((int) entity_state_ptr < (int) ((char*) &gm_EntitySlotKind + 0x65400));
	load_status = ls_LoadTownData(file_handle);
	if (load_status == 0) {
#if !defined(REBREW_SERVERDE)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\loadsave\\loadsave.c",
			0x125b,
			"srv_RecvGame(): Can\'t load Towns",
			1
		);
#endif
		CloseVfsStream(file_handle);
		m_FreeTracked((void*) g_recv_game_buffer);
		g_recv_game_buffer = 0;
		return 0;
	}
	if (ls_FileVersion >= 0x10045) {
		load_status = amt_fio_LoadAemter(file_handle, ls_FileVersion);
		if (load_status == 0) {
#if !defined(REBREW_SERVERDE)
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOn\\loadsave\\loadsave.c",
				0x1266,
				"srv_RecvGame(): Can\'t load Aemter",
				1
			);
#endif
			CloseVfsStream(file_handle);
			return 0;
		}
	}
	load_status = ls_ID2Ptr();
	if (load_status == 0) {
#if !defined(REBREW_SERVERDE)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\loadsave\\loadsave.c",
			0x126f,
			"srv_RecvGame(): Can\'t convert IDs to Pointers",
			1
		);
#endif
		CloseVfsStream(file_handle);
		m_FreeTracked((void*) g_recv_game_buffer);
		g_recv_game_buffer = 0;
		return 0;
	}
	CloseVfsStream(file_handle);
	return 1;
}
#if defined(REBREW_SERVER) && !defined(REBREW_SERVERDE)
/* SERVER gap before ls_FileVersion (span row g_before_g_file_version). */
unsigned char _dpad_1002d444[168];
#endif
