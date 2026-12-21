/* SIZE 0xc */
#include "Develop/client_types.h"
typedef struct {
	unsigned char hotkey_scancode;
	unsigned char padding[3];
	int scene_table_id;
	int entity_record_id;
} BOOKMARK_SLOT_SAVE_VIEW;

extern Slot_779d00 main_CameraBookmarks[];

#include "Develop/DieGildeAddOn/loadsave/loadsave.h"

/* ADDRESS: GOLD 0x00589e00 */
/* ADDRESS: GOLDTL 0x00592370 */
/* ADDRESS: GOLDDETL 0x00578020 */
/* ADDRESS: GOLDDE 0x00589b30 */
int ls_LoadCameraBookmarks(void* saveStream)
{
	int slotCount;
	int bookmarkIndex;

	slotCount = 0;
	if (ls_ReadVfsDataChecked(&slotCount, 4, 1, saveStream) == 0) {
		return 0;
	}
	for (bookmarkIndex = 0; bookmarkIndex < slotCount; bookmarkIndex++) {
		if (ls_ReadVfsDataChecked(
				&((BOOKMARK_SLOT_SAVE_VIEW*) main_CameraBookmarks)[bookmarkIndex].hotkey_scancode,
				1,
				1,
				saveStream
			) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(
				&((BOOKMARK_SLOT_SAVE_VIEW*) main_CameraBookmarks)[bookmarkIndex].scene_table_id,
				4,
				1,
				saveStream
			) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(
				&((BOOKMARK_SLOT_SAVE_VIEW*) main_CameraBookmarks)[bookmarkIndex].entity_record_id,
				4,
				1,
				saveStream
			) == 0) {
			return 0;
		}
	}
	return 1;
}
