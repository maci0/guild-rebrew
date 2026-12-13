#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/special_object_offer.h"
extern int d2_InventoryPanelEntity;
#include "Develop/Units/d2.v1/d2_gui.h"
extern char* d2_InventoryPanelWindowId;
extern char* g_14b52c4;
extern int d2_ObjektNameTable[];
OBJECT_INSTANCE* gm_QueryEntities(int container_id, int arg_count, ...);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
int gm_LookupSpecialObject(unsigned short id);
int d2_GetControlValue(int handle);
void d2_SetElementEnabled(int handle, int value);
int d2_AddWindowField(int x, int y, int id, int group, char* name);
int sprintf(char* buf, char* fmt, ...);
#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x5a80f0: paired native operands (D18) */
#define ADDR_776C60 0x71fa00
#define ADDR_776C64 0x71fa04
#define ADDR_776C94 0x71fa34
#else
#define ADDR_776C60 0x776c60
#define ADDR_776C64 0x776c64
#define ADDR_776C94 0x776c94
#endif
/* ADDRESS: GOLDTL 0x005c5e70 */
/* ADDRESS: GOLDDE 0x005a80f0 */
unsigned int d2_UpdateActiveItemSlots(void)
{
	int zero;
	int* slot;
	volatile unsigned int result;
	volatile int container;
	int handle;
	int used;
	OBJECT_INSTANCE* match;
	int i;
	volatile int* btn;
	unsigned short type_id;
	int cont;
	unsigned short tid;

	handle = d2_InventoryPanelEntity;
	container = handle;
	zero = 0;
	result = 0;
	if (handle == zero) {
		return 0;
	}
	slot = (int*) ADDR_776C64;
	cont = handle;
	goto first_check;
first_body: {
	if (*slot != zero) {
		if (gm_QueryEntities(*(int*) (cont + 0x178), 1, zero, *(unsigned short*) *slot) == zero) {
			*slot = 0;
			d2_DestroyElement(slot[-1]);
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
			used = gm_LookupSpecialObject(*(unsigned short*) *slot);
			if (used != zero) {
				if (*(int*) (*slot + 0x21) != 0) {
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
				d2_SetDisplayCounter(*(unsigned short*) *slot + 0xdf, handle);
				result = 1;
			}
		}
	}
	slot += 2;
	cont = container;
}
first_check:
	if ((int) slot < ADDR_776C94) {
		goto first_body;
	}
	match = gm_QueryEntities(*(int*) (container + 0x178), 1, 5);
	while (match != (OBJECT_INSTANCE*) zero) {
		tid = *(unsigned short*) match;
		if ((*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[tid].kind) != 9) {
			for (i = 0; i < 6; i++) {
				if (*(unsigned short**) (i * 8 + ADDR_776C64) == ((unsigned short*) match)) {
					break;
				}
			}
			if (i < 6) {
				goto next_match;
			}
			{
				for (i = 0; i < 6; i++) {
					if (*(int*) (i * 8 + ADDR_776C64) == zero) {
						int* s;
						volatile int* b;
						s = (int*) (i * 8 + ADDR_776C64);
						b = (volatile int*) (i * 8 + ADDR_776C60);
						*s = (int) match;
						type_id = *(unsigned short*) match;
						*b = d2_AddWindowField(
							(i % 3) * 0x38 + 0x15,
							(i / 3) * 0x36 + 0x4a,
							type_id + 0xdf,
							10,
							d2_InventoryPanelWindowId
						);

						*(unsigned int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[*b].flags_1d0)) = 0x23;
						*(unsigned int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[*b].value_1dc)) = 0xffffffff;
						*(unsigned int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[*b].value_1e0)) = zero;
						sprintf(
							((char*) &((D2_CONTROL_TL*) d2_Controls)[*b] + 0x0cc),
							"%s~ %li St",
							(unsigned int) d2_ObjektNameTable[*(unsigned short*) *s * 2],
							*(unsigned int*) (*s + 0xe)
						);
						used = gm_LookupSpecialObject(*(unsigned short*) *s);
						if (used != zero) {
							if (*(int*) (*s + 0x21) != 0) {
								d2_SetElementEnabled(*b, zero);
								*(float*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[*b].value_1f4)) =
									1.0 - (float) *(int*) (*s + 0x1c) / ((SPECIAL_OBJECT_OFFER*) used)->f_4;
							}
							else {
								d2_SetElementEnabled(*b, 1);
							}
						}
						break;
					}
				}
			}
		}
	next_match:
		match = gm_NextEntityQueryMatch();
	}
	return result;
}
