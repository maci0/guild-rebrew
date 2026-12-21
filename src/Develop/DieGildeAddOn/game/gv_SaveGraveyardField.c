/* Save counterpart of the graveyard loader (GOLDTL 0x4f3bb0,
 * loadsave_dump1.c); twin of GOLD 0x4f17f0. */

#include "Develop/DieGildeAddOn/game/game_data.h"
int vfs_fwrite(void* buf, int elementSize, int elementCount, void* streamCtx);

/* SIZE 0x24 */
typedef struct {
	int id;                  /* 0x00 */
	int type;                /* 0x04 */
	char data[0x10];         /* 0x08 */
	char work_type_0_active; /* 0x18 */
	char work_type_1_active; /* 0x19 */
	char work_type_2_active; /* 0x1a */
	char work_type_3_active; /* 0x1b */
	void* worker;            /* 0x1c */
	void* entry_table;       /* 0x20 */
} GraveyardSlot;

/* ADDRESS: GOLD 0x004f17f0 */
/* ADDRESS: GOLDTL 0x004f3900 */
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
