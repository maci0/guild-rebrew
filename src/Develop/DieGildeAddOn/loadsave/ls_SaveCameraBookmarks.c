/* SIZE 0xc */
#include "Develop/client_types.h"
typedef struct {
	unsigned char hotkey_scancode;
	unsigned char padding[3];
	int scene_table_id;
	int entity_record_id;
} BOOKMARK_SLOT_SAVE_VIEW;

extern Slot_779d00 main_CameraBookmarks[];

unsigned int vfs_fwrite(void*, int, int, int);

/* ADDRESS: GOLDDETL 0x00577f90 */
/* ADDRESS: GOLDDE 0x00589aa0 */
int ls_SaveCameraBookmarks(int saveStream)
{
	int slotCount;
	int bookmarkIndex;

	slotCount = 0xb;
	if (vfs_fwrite(&slotCount, 4, 1, saveStream) <= 0) {
		return 0;
	}
	for (bookmarkIndex = 0; bookmarkIndex < slotCount; bookmarkIndex++) {
		if (vfs_fwrite(
				&((BOOKMARK_SLOT_SAVE_VIEW*) main_CameraBookmarks)[bookmarkIndex].hotkey_scancode,
				1,
				1,
				saveStream
			) <= 0) {
			return 0;
		}
		if (vfs_fwrite(
				&((BOOKMARK_SLOT_SAVE_VIEW*) main_CameraBookmarks)[bookmarkIndex].scene_table_id,
				4,
				1,
				saveStream
			) <= 0) {
			return 0;
		}
		if (vfs_fwrite(
				&((BOOKMARK_SLOT_SAVE_VIEW*) main_CameraBookmarks)[bookmarkIndex].entity_record_id,
				4,
				1,
				saveStream
			) <= 0) {
			return 0;
		}
	}
	return 1;
}
