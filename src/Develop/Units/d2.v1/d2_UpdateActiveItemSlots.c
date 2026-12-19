#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"

typedef struct {
	char pad[0x2ec];
} D2_CTRL_2EC;

extern char *g_6f2f60;
extern D2_ITEM_BUTTON d2_InventoryItemButtons[6];
extern int d2_InfoPanelChildWindowId;
extern int d2_ObjektNameTable[];
extern char* txt_TextEntries[];

unsigned short *gm_QueryEntities(int container_id, int arg_count, ...);
void d2_DestroyGuiElement(int slot);
int d2_GetControlValue(int slot);
void d2_SetElementValue(int id, ...);
char *gm_LookupSpecialObject(int id);
void d2_SetElementEnabledVisibility(int idx, int flag);
void d2_SetDisplayCounter(int id, int val);
int d2_AddWindowField(int x, int y, int def, int flags, int win);
void *gm_NextEntityQueryMatch(void);
int sprintf(char *buffer, const char *format, ...);
/* ADDRESS: GOLD 0x005ba3e0 */
unsigned int d2_UpdateActiveItemSlots(void)
{
	char *container;
	unsigned int result;
	int *slot;
	int handle;
	int i;
	float *special;
	OBJECT_INSTANCE *match;

	container = g_6f2f60;
	result = 0;
	if (container == 0) {
		return 0;
	}

	slot = (int *)((char *)d2_InventoryItemButtons + 4);
	while ((int)slot < (int)((char *)d2_InventoryItemButtons + 0x34)) {
		if (*slot != 0) {
			if (gm_QueryEntities(*(int *)(container + 0x178), 1, 0,
					(int)*(unsigned short *)(*slot)) == 0) {
				handle = slot[-1];
				*slot = 0;
				d2_DestroyGuiElement(handle);
				slot[-1] = -1;
			} else {
				handle = d2_GetControlValue(slot[-1]);
				d2_SetElementValue(slot[-1], 0, *(unsigned int *)(*slot + 0xe), handle);
				sprintf(
					(char *)(&((D2_CTRL_2EC *)d2_Controls)[slot[-1]]) + 0xbc,
					"%s~ %li %s",
					d2_ObjektNameTable[*(unsigned short *)(*slot) * 2],
					*(unsigned int *)(*slot + 0xe),
					txt_TextEntries[16361]
				);
				special = (float *)gm_LookupSpecialObject((int)*(unsigned short *)(*slot));
				if (special != 0) {
					if (*(int *)(*slot + 0x21) != 0) {
						d2_SetElementEnabledVisibility(slot[-1], 0);
						*(float *)((char *)(&((D2_CTRL_2EC *)d2_Controls)[slot[-1]]) + 0x1e4) =
							1.0 - (float)*(int *)(*slot + 0x1c) / *(int *)((char *)special + 4);
					} else {
						d2_SetElementEnabledVisibility(slot[-1], 1);
						*(int *)((char *)(&((D2_CTRL_2EC *)d2_Controls)[slot[-1]]) + 0x50) = 0;
						*(int *)((char *)(&((D2_CTRL_2EC *)d2_Controls)[slot[-1]]) + 0x1e4) = 0;
					}
				}
				if (handle != 0) {
					d2_SetDisplayCounter((int)*(unsigned short *)(*slot) + 0xdf, handle);
					result = 1;
				}
			}
		}
		slot += 2;
	}

	match = (OBJECT_INSTANCE *)gm_QueryEntities(*(int *)(container + 0x178), 1, 5);
	while (match != 0) {
		if (g_item_def_table[match->type.u16 * 0x41] != 9) {
			for (i = 0; i < 6; i++) {
				if (d2_InventoryItemButtons[i].item == (char *)match) {
					break;
				}
			}
			if (i >= 6) {
				for (i = 0; i < 6; i++) {
					if (d2_InventoryItemButtons[i].item == 0) {
						d2_InventoryItemButtons[i].item = (char *)match;
						handle = d2_AddWindowField(
							(i % 3) * 0x38 + 0x15,
							(i / 3) * 0x36 + 0x4a,
							(int)match->type.u16 + 0xdf,
							10,
							d2_InfoPanelChildWindowId
						);
						d2_InventoryItemButtons[i].btn = handle;
						*(int *)((char *)(&((D2_CTRL_2EC *)d2_Controls)[d2_InventoryItemButtons[i].btn]) + 0x1c0) = 0x23;
						*(int *)((char *)(&((D2_CTRL_2EC *)d2_Controls)[d2_InventoryItemButtons[i].btn]) + 0x1cc) = -1;
						*(int *)((char *)(&((D2_CTRL_2EC *)d2_Controls)[d2_InventoryItemButtons[i].btn]) + 0x1d0) = 0;
						sprintf(
							(char *)(&((D2_CTRL_2EC *)d2_Controls)[d2_InventoryItemButtons[i].btn]) + 0xbc,
							"%s~ %li St\374ck",
							d2_ObjektNameTable[*(unsigned short *)(d2_InventoryItemButtons[i].item) * 2],
							*(unsigned int *)(d2_InventoryItemButtons[i].item + 0xe)
						);
						special = (float *)gm_LookupSpecialObject((int)*(unsigned short *)(d2_InventoryItemButtons[i].item));
						if (special != 0) {
							if (*(int *)(d2_InventoryItemButtons[i].item + 0x21) != 0) {
								d2_SetElementEnabledVisibility(d2_InventoryItemButtons[i].btn, 0);
								*(float *)((char *)(&((D2_CTRL_2EC *)d2_Controls)[d2_InventoryItemButtons[i].btn]) + 0x1e4) =
									1.0 - (float)*(int *)(d2_InventoryItemButtons[i].item + 0x1c) / *(int *)((char *)special + 4);
							} else {
								d2_SetElementEnabledVisibility(d2_InventoryItemButtons[i].btn, 1);
							}
						}
						break;
					}
				}
			}
		}
		match = (OBJECT_INSTANCE *)gm_NextEntityQueryMatch();
	}

	return result;
}
#else
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"

extern char *d2_InventoryPanelEntity;
extern D2_ITEM_BUTTON d2_InventoryItemButtons[6];
extern int d2_InventoryPanelWindowId;
extern int d2_ObjektNameTable[];

unsigned short *gm_QueryEntities(int container_id, int arg_count, ...);
void d2_DestroyElement(int id);
int d2_GetControlValue(int slot);
void d2_SetElementValue(int id, ...);
float *gm_LookupSpecialObject(int id);
void d2_SetElementEnabled(int elementId, int enabled);
void d2_SetDisplayCounter(int id, int val);
int d2_AddWindowField(int x, int y, int def, int flags, int win);
void *gm_NextEntityQueryMatch(void);
int sprintf(char *buffer, const char *format, ...);
/* ADDRESS: GOLDTL 0x005c5e70 */
/* ADDRESS: GOLDDETL 0x005a80f0 */
unsigned int d2_UpdateActiveItemSlots(void)
{
	char *container;
	unsigned int result;
	int *slot;
	int handle;
	int i;
	float *special;
	OBJECT_INSTANCE *match;

	container = d2_InventoryPanelEntity;
	result = 0;
	if (container == 0) {
		return 0;
	}

	slot = (int *)((char *)d2_InventoryItemButtons + 4);
	while ((int)slot < (int)((char *)d2_InventoryItemButtons + 0x34)) {
		if (*slot != 0) {
			if (gm_QueryEntities(*(int *)(container + 0x178), 1, 0,
					(int)*(unsigned short *)(*slot)) == 0) {
				handle = slot[-1];
				*slot = 0;
				d2_DestroyElement(handle);
				slot[-1] = -1;
			} else {
				handle = d2_GetControlValue(slot[-1]);
				d2_SetElementValue(slot[-1], 0, *(unsigned int *)(*slot + 0xe), handle);
				sprintf(
					(char *)(&((D2_CONTROL_TL *)d2_Controls)[slot[-1]]) + 0xcc,
					"%s~ %li %s",
					d2_ObjektNameTable[*(unsigned short *)(*slot) * 2],
					*(unsigned int *)(*slot + 0xe),
					txt_TextEntries[16361]
				);
				special = (float *)gm_LookupSpecialObject((int)*(unsigned short *)(*slot));
				if (special != 0) {
					if (*(int *)(*slot + 0x21) != 0) {
						d2_SetElementEnabled(slot[-1], 0);
						*(float *)((char *)(&((D2_CONTROL_TL *)d2_Controls)[slot[-1]]) + 0x1f4) =
							1.0 - (float)*(int *)(*slot + 0x1c) / *(int *)((char *)special + 4);
					} else {
						d2_SetElementEnabled(slot[-1], 1);
						*(int *)((char *)(&((D2_CONTROL_TL *)d2_Controls)[slot[-1]]) + 0x60) = 0;
						*(int *)((char *)(&((D2_CONTROL_TL *)d2_Controls)[slot[-1]]) + 0x1f4) = 0;
					}
				}
				if (handle != 0) {
					d2_SetDisplayCounter((int)*(unsigned short *)(*slot) + 0xdf, handle);
					result = 1;
				}
			}
		}
		slot += 2;
	}

	match = (OBJECT_INSTANCE *)gm_QueryEntities(*(int *)(container + 0x178), 1, 5);
	while (match != 0) {
		if ((*(char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[match->type.u16].kind) != 9) {
			for (i = 0; i < 6; i++) {
				if (d2_InventoryItemButtons[i].item == (char *)match) {
					break;
				}
			}
			if (i >= 6) {
				for (i = 0; i < 6; i++) {
					if (d2_InventoryItemButtons[i].item == 0) {
						d2_InventoryItemButtons[i].item = (char *)match;
						handle = d2_AddWindowField(
							(i % 3) * 0x38 + 0x15,
							(i / 3) * 0x36 + 0x4a,
							(int)match->type.u16 + 0xdf,
							10,
							d2_InventoryPanelWindowId
						);
						d2_InventoryItemButtons[i].btn = handle;
						*(int *)((char *)(&((D2_CONTROL_TL *)d2_Controls)[d2_InventoryItemButtons[i].btn]) + 0x1d0) = 0x23;
						*(int *)((char *)(&((D2_CONTROL_TL *)d2_Controls)[d2_InventoryItemButtons[i].btn]) + 0x1dc) = -1;
						*(int *)((char *)(&((D2_CONTROL_TL *)d2_Controls)[d2_InventoryItemButtons[i].btn]) + 0x1e0) = 0;
						sprintf(
							(char *)(&((D2_CONTROL_TL *)d2_Controls)[d2_InventoryItemButtons[i].btn]) + 0xcc,
							"%s~ %li St\374ck",
							d2_ObjektNameTable[*(unsigned short *)(d2_InventoryItemButtons[i].item) * 2],
							*(unsigned int *)(d2_InventoryItemButtons[i].item + 0xe)
						);
						special = (float *)gm_LookupSpecialObject((int)*(unsigned short *)(d2_InventoryItemButtons[i].item));
						if (special != 0) {
							if (*(int *)(d2_InventoryItemButtons[i].item + 0x21) != 0) {
								d2_SetElementEnabled(d2_InventoryItemButtons[i].btn, 0);
								*(float *)((char *)(&((D2_CONTROL_TL *)d2_Controls)[d2_InventoryItemButtons[i].btn]) + 0x1f4) =
									1.0 - (float)*(int *)(d2_InventoryItemButtons[i].item + 0x1c) / *(int *)((char *)special + 4);
							} else {
								d2_SetElementEnabled(d2_InventoryItemButtons[i].btn, 1);
							}
						}
						break;
					}
				}
			}
		}
		match = (OBJECT_INSTANCE *)gm_NextEntityQueryMatch();
	}

	return result;
}
#endif
