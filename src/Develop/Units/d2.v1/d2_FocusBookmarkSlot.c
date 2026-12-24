/* SIZE 0xc */
/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
typedef Slot_779d00 Slot;

extern Slot_779d00 main_CameraBookmarks[];
extern char io_LastKeyScancode;
extern char io_ShiftKeyDown[];
extern char str_empty[];

int gm_SearchTable67(int);
OBJECT_INSTANCE* gm_FindRecordById(int);
void d2_EnterBuildingObjekt(char* buildingRecord, int objektId, char* entryText);

/* ADDRESS: GOLDDETL 0x005779b0 */
/* ADDRESS: GOLDDE 0x005894d0 */
void d2_FocusBookmarkSlot(void)
{
	int i;
	int x;
	OBJECT_INSTANCE* r;

	if (io_LastKeyScancode != 0 && (*io_ShiftKeyDown) == 0) {
		for (i = 0; i < 11; i++) {
			if ((char) main_CameraBookmarks[i].a == io_LastKeyScancode && (*io_ShiftKeyDown) == 0) {
				d2_PruneBookmarkSlots();
				if (main_CameraBookmarks[i].b != -1) {
					x = gm_SearchTable67(main_CameraBookmarks[i].b);
					r = gm_FindRecordById(main_CameraBookmarks[i].c);
					if (r != 0) {
						d2_EnterBuildingObjekt((char*) x, r->entity_id.s32, str_empty);
						return;
					}
					d2_EnterBuildingObjekt((char*) x, -1, str_empty);
					return;
				}
			}
		}
	}
}
