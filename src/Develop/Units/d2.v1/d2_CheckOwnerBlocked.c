/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
void* gm_FindBuildingOwner(void*);
void io_FormatTextBuffer(void*, int, ...);
int d2_ShowModalMessageBox(void*, int);

/* ADDRESS: GOLDDETL 0x0050f270 */
/* ADDRESS: GOLDDE 0x00520fe0 */
int d2_CheckOwnerBlocked(void* entity)
{
	char buf[0x100];
	void* p;

	p = gm_FindBuildingOwner(entity);
	if (p != 0 && (((ENTITY_SLOT*) p)->f_1b4.u8 & 1)) {
		io_FormatTextBuffer(buf, 0x78, ((ENTITY_SLOT*) p)->entity_index.u16);
		d2_ShowModalMessageBox(buf, 0x100);
		return 1;
	}
	return 0;
}
