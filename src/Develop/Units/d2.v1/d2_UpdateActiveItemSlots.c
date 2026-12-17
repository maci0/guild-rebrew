/* clang-format off */
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/special_object_offer.h"
/* clang-format on */
extern int d2_InventoryPanelEntity;
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern int d2_InventoryPanelWindowId;
extern char* g_14b52c4;
extern int d2_ObjektNameTable[];
OBJECT_INSTANCE* gm_QueryEntities(int container_id, int arg_count, ...);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
int gm_LookupSpecialObject(unsigned short id);
int d2_GetControlValue(int handle);
void d2_SetElementEnabled(int handle, int value);
int d2_AddWindowField(int x, int y, int id, int group, char* name);
int sprintf(char* buf, char* fmt, ...);
/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern D2_ITEM_BUTTON d2_InventoryItemButtons[6];
#define ADDR_776C60 ((int) d2_InventoryItemButtons)
#define ADDR_776C64 ((int) ((char*) d2_InventoryItemButtons + 0x04))
#define ADDR_776C94 ((int) ((char*) d2_InventoryItemButtons + 0x34))
/* ADDRESS: GOLDTL 0x005c5e70 */
/* ADDRESS: GOLDDETL 0x005a80f0 */
unsigned int d2_UpdateActiveItemSlots(void)
{
	int container;
	volatile unsigned int result;
	int* slot;
	int* button;
	int handle;
	int used;
	OBJECT_INSTANCE* match;
	int i;
	int zero;
	int type_id;

	zero = 0;
	container = d2_InventoryPanelEntity;
	result = zero;
	if (container == zero) {
		return zero;
	}
	slot = (int*) ADDR_776C64;
	while ((int) slot < (int) ADDR_776C94) {
		match = (OBJECT_INSTANCE*) *slot;
		if (match != (OBJECT_INSTANCE*) zero) {
			if (gm_QueryEntities(*(int*) (container + 0x178), 1, zero, (int) *(unsigned short*) match) == zero) {
				handle = slot[-1];
				*slot = zero;
				d2_DestroyElement(handle);
				slot[-1] = -1;
			}
			else {
				handle = d2_GetControlValue(slot[-1]);
				d2_SetElementValue(slot[-1], zero, *(unsigned int*) (*slot + 0xe), handle);
				sprintf(
					((char*) &((D2_CONTROL_TL*) d2_Controls)[slot[-1]] + 0xcc),
					"%s~ %li %s",
					(unsigned int) d2_ObjektNameTable[*(unsigned short*) *slot * 2],
					*(unsigned int*) (*slot + 0xe),
					g_14b52c4
				);
				used = gm_LookupSpecialObject((int) *(unsigned short*) *slot);
				if (used != 0) {
					if (*(int*) (*slot + 0x21) != zero) {
						d2_SetElementEnabled(slot[-1], zero);
						*(float*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[slot[-1]].value_1f4)) =
							1.0 - (float) *(int*) (*slot + 0x1c) / ((SPECIAL_OBJECT_OFFER*) used)->f_4;
					}
					else {
						d2_SetElementEnabled(slot[-1], 1);
						*(unsigned int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[slot[-1]].value_060)) = zero;
						*(unsigned int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[slot[-1]].value_1f4)) = zero;
					}
				}
				if (handle != zero) {
					d2_SetDisplayCounter((int) *(unsigned short*) *slot + 0xdf, handle);
					result = 1;
				}
			}
		}
		slot += 2;
	}
	match = gm_QueryEntities(*(int*) (container + 0x178), 1, 5);
	if (match != (OBJECT_INSTANCE*) zero) {
		do {
			if ((*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[match->type.u16].kind) != 9) {
				for (i = 0; i < 6; i++) {
					if (*(int*) (i * 8 + ADDR_776C64) == (int) match) {
						break;
					}
				}
				if (i >= 6) {
					for (i = 0; i < 6; i++) {
						if (*(int*) (i * 8 + ADDR_776C64) == zero) {
							slot = (int*) (ADDR_776C64 + i * 8);
							button = (int*) (ADDR_776C60 + i * 8);
							*slot = (int) match;
							handle = d2_AddWindowField(
								(i % 3) * 0x38 + 0x15,
								(i / 3) * 0x36 + 0x4a,
								(int) *(unsigned short*) match + 0xdf,
								10,
								d2_InventoryPanelWindowId
							);
							*button = handle;
							*(unsigned int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[*button].flags_1d0)) = 0x23;
							*(unsigned int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[*button].value_1dc)) =
								0xffffffff;
							*(unsigned int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[*button].value_1e0)) = zero;
							sprintf(
								((char*) &((D2_CONTROL_TL*) d2_Controls)[*button] + 0x0cc),
								"%s~ %li St",
								(unsigned int) d2_ObjektNameTable[*(unsigned short*) *slot * 2],
								*(unsigned int*) (*slot + 0xe)
							);
							used = gm_LookupSpecialObject((int) *(unsigned short*) *slot);
							if (used != 0) {
								if (((OBJECT_INSTANCE*) *slot)->f_21.s32 != zero) {
									d2_SetElementEnabled(*button, zero);
									*(float*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[*button].value_1f4)) =
										1.0 - (float) ((OBJECT_INSTANCE*) *slot)->f_1c.s32 /
												  ((SPECIAL_OBJECT_OFFER*) used)->f_4;
								}
								else {
									d2_SetElementEnabled(*button, 1);
								}
							}
							break;
						}
					}
				}
			}
			match = gm_NextEntityQueryMatch();
		} while (match != (OBJECT_INSTANCE*) zero);
	}
	return result;
}
