#include "Develop/Units/d2.v1/d2_shape_entry.h"
extern int d2_ResourceCount, d2_ClipLeft, d2_ClipRight, d2_ClipTop, d2_ClipBottom, d2_DefaultFontId, d2_ResourceOffset;
#include "Develop/Units/d2.v1/d2_gui.h"
int d2_ResolveResourceEntry(int, int*, int*);
int d2_AllocAnimationSlot(int, int, int, int);
D2_SHAPE_ENTRY* d2_GetBankEntry(int, int);
#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLDDETL)
#define ELEMENT_SLOT_LIMIT 0x300
#else
#define ELEMENT_SLOT_LIMIT 0x400
#endif
/* ADDRESS: GOLDTL 0x004699c0 */
/* ADDRESS: GOLDDETL 0x0045d2e0 */
int d2_CreateElementCore(unsigned int x, int y, int resourceId)
{
	int resolvedResourceData;
	int resourceKindIndex;
	int idx;

	D2_CONTROL_TL* slot;
	char* tp;
	int kind;
	D2_SHAPE_ENTRY* r;

	resolvedResourceData = 0;
	if (resourceId > d2_ResourceCount) {
		return -1;
	}
	idx = d2_AllocateElement();

	slot = &((D2_CONTROL_TL*) d2_Controls)[idx];
	if (idx >= ELEMENT_SLOT_LIMIT) {
		return -1;
	}
	d2_ResolveResourceEntry(resourceId, &resolvedResourceData, &resourceKindIndex);
	tp = (char*) resolvedResourceData;
	slot->value_008 = resourceKindIndex;
	slot->data = tp;
	*&slot->kind = *(int*) (d2_FileObjTable + slot->value_008 * 0x54 + 0x3c);
	*&slot->x = x;
	*&slot->y = y;
	*&slot->clip_left = d2_ClipLeft;
	*&slot->clip_right = d2_ClipRight;
	*&slot->clip_top = d2_ClipTop;
	*&slot->clip_bottom = d2_ClipBottom;
	*&slot->mode = 2;
	*&slot->font = d2_DefaultFontId;
	d2_AddRefcount(slot->value_008);
	kind = *&slot->kind;
	if (kind == 8) {
		*&slot->value_05c = 1;
	}
	*&slot->overlay_sprite_resource_id = -1;
	*&slot->overlay_sprite_offset_x = 0;
	*&slot->overlay_sprite_offset_y = 0;
	switch (kind) {
	case 1:
		tp = (char*) *(int*) &((D2_CONTROL_TL*) d2_Controls)[idx].data;
		*&slot->width = *(unsigned short*) (tp + 6);
		*&slot->height = *(unsigned short*) (tp + 8);
		return idx;
	case 4:
		*&((D2_CONTROL_TL*) d2_Controls)[idx].value_088 =
			d2_AllocAnimationSlot(x, y, *(int*) &((D2_CONTROL_TL*) d2_Controls)[idx].data, 0);
		tp = (char*) *(int*) &((D2_CONTROL_TL*) d2_Controls)[idx].data;
		*&((D2_CONTROL_TL*) d2_Controls)[idx].width = *(unsigned short*) (tp + 6);
		*&((D2_CONTROL_TL*) d2_Controls)[idx].height = *(unsigned short*) (tp + 8);
		return idx;
	case 17:
		tp = (char*) *(int*) &((D2_CONTROL_TL*) d2_Controls)[idx].data;
		*&((D2_CONTROL_TL*) d2_Controls)[idx].width = *(short*) (tp + 0xc);
		*&((D2_CONTROL_TL*) d2_Controls)[idx].height = *(short*) (tp + 0xe);
		*&((D2_CONTROL_TL*) d2_Controls)[idx].value_088 = 2;
		return idx;
	case 5:
	case 8:
		*&slot->value_088 = d2_ResourceOffset;
		tp = (char*) *(int*) &((D2_CONTROL_TL*) d2_Controls)[idx].data;
		r = d2_GetBankEntry((int) tp, *&((D2_CONTROL_TL*) d2_Controls)[idx].value_088);
		*&slot->width = r->f_2.u16;
		*&slot->height = r->f_6.u16;
		*&slot->value_1dc = -1;
		*&slot->value_1e0 = -1;
		*&slot->value_1d4 = *(unsigned short*) (tp + 6);
		*&slot->value_1d8 = *(unsigned short*) (tp + 8);
		*(char*) &((D2_CONTROL_TL*) d2_Controls)[idx].value_07c = 8;
		*(char*) &((D2_CONTROL_TL*) d2_Controls)[idx].value_07d = 8;
		return idx;
	}
	return idx;
}
