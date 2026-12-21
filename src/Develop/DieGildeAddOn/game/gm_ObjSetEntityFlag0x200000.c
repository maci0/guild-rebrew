#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include <string.h>
void io_FormatTextBuffer(void* out, int id, ...);
void* gm_LookupEntityRecordById(int id);
void* d2_OpenTargetPicker(void* desc, void* buf, int a, int b);
void cm_RequestChangeBits(int entityId, int offset, int size, int setMask, int clearMask);

/* ADDRESS: GOLDTL 0x005de9a0 */
/* ADDRESS: GOLDDETL 0x005bff40 */
/* ADDRESS: GOLD 0x005d2470 */
/* ADDRESS: GOLDDE 0x005d2320 */
int gm_ObjSetEntityFlag0x200000(char* actor, char* action)
{
	char desc[0x50];
	char bufA[0x200];
	char bufB[0x400];
	void* p;

	if (actor[2] == 6) {
		memset(desc, 0, 0x50);
		memset(desc + 0x1c, 0xff, 0x20);
		io_FormatTextBuffer(bufA, 0x9c);

		*(int*) (desc + 0x00) = 0;
		*(int*) (desc + 0x04) = 0x400;
		*(int*) (desc + 0x10) = 6;
		*(__int64*) (desc + 0x08) = gm_TargetPersonTypeMask;
		p = d2_OpenTargetPicker(desc, bufA, 0, 0);
	}
	else {
		p = gm_LookupEntityRecordById(*(int*) (action + 4));
	}
	if (p == 0) {
		return 0;
	}
	cm_RequestChangeBits(((ENTITY_SLOT*) p)->entity_id.s32, 0x1cc, 4, 0x200000, 0);
	*(int*) (action + 0x10) = 1;
	if (actor[2] == 6) {
		io_FormatTextBuffer(bufA, 0x10a7, ((ENTITY_SLOT*) p)->entity_index.u16);
		io_FormatTextBuffer(bufB, 0xfe8, bufA);
		d2_ShowUseObjDialog(bufB);
	}
	return 1;
}
