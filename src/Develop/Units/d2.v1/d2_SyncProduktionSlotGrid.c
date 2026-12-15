#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char* cm_PacketDeltaBase;
extern int d2_SelectedEntityUiFlags;
unsigned short* gm_QueryEntities(int, int, ...);
int gm_GetStorageSlotCapacity(char*, int);
int gm_GetMsgField(char*, char*);
void* gm_NextEntityQueryMatch(void);
char* gm_FindSlotById(int, int);
void cm_BeginPacketFieldDelta(void*, int);
void cm_AppendCommandSyncField(int, int, int, void*);
int d2_GetControlValue(int);

/* Build the message slot table for one packet: widen the four 0x14-byte
   attribute rows selected by the packet's type byte, merge the queried
   message records into the 0x38-byte slot rows, then resolve each slot
   reference to its field values. */
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x57cfa0: addresses read from its body (D18) */
#define SLOT_LAYOUT_ROWS_VA 0x7210cc
#define SLOT_LAYOUT_ROWS_END_VA 0x72111c
#define SLOT_ITEM_TYPE_VA 0x721120
#define SLOT_ITEM_TYPE_END_VA 0x7214a0
#else
#define SLOT_LAYOUT_ROWS_VA 0x778d4c
#define SLOT_LAYOUT_ROWS_END_VA 0x778d9c
#define SLOT_ITEM_TYPE_VA 0x778da0
#define SLOT_ITEM_TYPE_END_VA 0x779120
#endif
#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x57cfa0: paired native operands (D18) */
#define SLOT_VALUE_CONTROL_VA 0x721130
#define SLOT_EDIT_CONTROL_VA 0x721140
#define SLOT_FILL_LEVEL_VA 0x72114c
#define SLOT_DISPLAY_VALUE_VA 0x721150
#define SLOT_CAPACITY_VA 0x721154
#define SLOT_VALUE_CONTROL_END_VA 0x7214b0
#define SLOT_EDIT_CONTROL_END_VA 0x7214c0
#define SLOT_DISPLAY_VALUE_END_VA 0x7214d0
#define SLOT_EDIT_CONTEXT_VA 0x14737d8
#else
#define SLOT_VALUE_CONTROL_VA 0x778db0
#define SLOT_EDIT_CONTROL_VA 0x778dc0
#define SLOT_FILL_LEVEL_VA 0x778dcc
#define SLOT_DISPLAY_VALUE_VA 0x778dd0
#define SLOT_CAPACITY_VA 0x778dd4
#define SLOT_VALUE_CONTROL_END_VA 0x779130
#define SLOT_EDIT_CONTROL_END_VA 0x779140
#define SLOT_DISPLAY_VALUE_END_VA 0x779150
#define SLOT_EDIT_CONTEXT_VA 0x14ce8d8
#endif
/* ADDRESS: GOLDTL 0x005974e0 */
/* ADDRESS: GOLDDE 0x0057cfa0 */
int d2_SyncProduktionSlotGrid(int market_context, char* storage_panel)
{
	char _pad_9[12];
	int _dummy_19;
	BOOL tmp;
	register unsigned char _mk_95 = 4;
	register unsigned char _mk_19 = 0x65;
	register int _dummy_reg_72 = 0;
	register int _dummy_reg_62 = 0;
	register DWORD _dummy_reg_83 = 0;
	int _dummy_reg_65;
	register int _dummy_reg_49 = 0;
	int _dummy_29;
	unsigned char _mk_55 = 3;
	unsigned int layoutValues[68] = {2, 0, 0, 0, 2, 0, 0,      0, 2, 0, 0, 0, 3, 0, 0,      0, 4, 0, 0, 0, 3, 2, 0,
									 0, 4, 2, 0, 0, 4, _mk_55, 0, 0, 4, 4, 0, 0, 4, 3,      2, 0, 4, 3, 3, 0, 4, 4,
									 3, 0, 4, 4, 4, 0, 4,      4, 3, 2, 4, 4, 3, 3, _mk_95, 4, 4, 3, 4, 4, 4, 4};
	unsigned int* layout_or_slot_value_cursor;

	register unsigned short* query_match;
	unsigned short* slot_object;
	unsigned int* item_row_scan;
	int layout_index_or_lookup_value;
	volatile int* slot_or_control_cursor;
	register int slot_index_or_object_or_active;
	int layout_row_or_item_type;
	short record_or_item_type;
	char* storage_record;
	int next_slot_fill_level;
	_dummy_reg_65 = 0;

	storage_record = (char*) (unsigned int) storage_panel;

	layout_row_or_item_type = 0;
	layout_or_slot_value_cursor = (unsigned int*) SLOT_LAYOUT_ROWS_VA;
	do {
		layout_or_slot_value_cursor += 5;
		layout_index_or_lookup_value = layout_row_or_item_type + *(unsigned char*) (storage_record + 0x1c) * 4;
		layout_row_or_item_type += 1;
		*(layout_or_slot_value_cursor - 5) = layoutValues[layout_index_or_lookup_value];
	} while ((int) layout_or_slot_value_cursor < SLOT_LAYOUT_ROWS_END_VA);

	query_match = gm_QueryEntities(*(unsigned int*) (storage_record + 0x14), 1, 5);
_loop_4:
	if (!(query_match)) {
		goto _end_4;
	}
	item_row_scan = (unsigned int*) SLOT_ITEM_TYPE_VA, slot_index_or_object_or_active = 0;
	layout_row_or_item_type = *query_match;
	while ((int) item_row_scan < SLOT_ITEM_TYPE_END_VA) {
		if (*item_row_scan == (unsigned int) layout_row_or_item_type) {
			break;
		}
		item_row_scan = &*(item_row_scan + 0xe), slot_index_or_object_or_active += 1;
	}
	if ((int) item_row_scan >= SLOT_ITEM_TYPE_END_VA) {
		goto empty_slot;
	}
	if (slot_index_or_object_or_active >= 0x10) {
	empty_slot:
		slot_or_control_cursor = (int*) SLOT_ITEM_TYPE_VA, slot_index_or_object_or_active = 0;
		while ((int) slot_or_control_cursor < SLOT_ITEM_TYPE_END_VA) {
			if (!*slot_or_control_cursor) {
				break;
			}
			slot_or_control_cursor = &*(slot_or_control_cursor + 0xe), slot_index_or_object_or_active += 1;
		}
		if (slot_index_or_object_or_active < 0x10) {
			record_or_item_type = *(unsigned short*) storage_record;
			if (record_or_item_type == 0x1db || record_or_item_type == 0x1dc) {
				layout_index_or_lookup_value =
					(int) gm_FindSlotById(*(unsigned int*) ((char*) market_context + 0x65), layout_row_or_item_type);
				if (layout_index_or_lookup_value) {
					if (!*(int*) (layout_index_or_lookup_value + 4)) {
						goto next_match;
					}
				}
			}
			record_or_item_type = *query_match;
			*(unsigned int*) (slot_index_or_object_or_active + SLOT_FILL_LEVEL_VA) = 0;
			*(unsigned int*) (slot_index_or_object_or_active + SLOT_ITEM_TYPE_VA) = record_or_item_type;
			slot_index_or_object_or_active *= 0x38;
			*(unsigned int*) (slot_index_or_object_or_active + SLOT_DISPLAY_VALUE_VA) = 0;
			*(unsigned int*) (slot_index_or_object_or_active + SLOT_CAPACITY_VA) = 0;
		}
	}
	else {
		slot_index_or_object_or_active *= 0x38;
		*(unsigned int*) (slot_index_or_object_or_active + SLOT_DISPLAY_VALUE_VA) =
			gm_GetMsgField(storage_record, (char*) query_match);
	}
next_match:
	query_match = gm_NextEntityQueryMatch();
	goto _loop_4;
_end_4:;

	layout_or_slot_value_cursor = (unsigned int*) SLOT_DISPLAY_VALUE_VA;
	do {
		slot_object =
			gm_QueryEntities(*(unsigned int*) (storage_record + 0x14), 1, 0, *(layout_or_slot_value_cursor - 12));
		if (!slot_object) {
			layout_or_slot_value_cursor[-12] = 0;
		}
		else {
			record_or_item_type = *(unsigned short*) storage_record;
			if (record_or_item_type == 0x1db || record_or_item_type == 0x1dc) {
				layout_index_or_lookup_value =
					(int) gm_FindSlotById(*(unsigned int*) ((char*) market_context + 0x65), *slot_object);
				if (layout_index_or_lookup_value && *(int*) (layout_index_or_lookup_value + 4)) {
					0 [layout_or_slot_value_cursor] = gm_GetMsgField(storage_record, (char*) slot_object);
					*(layout_or_slot_value_cursor + 1) = gm_GetStorageSlotCapacity(storage_record, *slot_object);
				}
			}
			else {
				*(layout_or_slot_value_cursor - 1) =
					(unsigned int) (gm_GetStorageSlotCapacity(storage_record, *slot_object) *
									((OBJECT_INSTANCE*) slot_object)->f_1c.s32) >>
					2;
				layout_or_slot_value_cursor[0] = gm_GetMsgField(storage_record, (char*) slot_object);
				*(layout_or_slot_value_cursor + 1) = gm_GetStorageSlotCapacity(storage_record, *slot_object);
			}
		}
		layout_or_slot_value_cursor = &layout_or_slot_value_cursor[0xe];
	} while ((int) layout_or_slot_value_cursor < SLOT_DISPLAY_VALUE_END_VA);

	if ((*(unsigned int*) &d2_SelectedEntityUiFlags & 0x200) && *(int*) SLOT_EDIT_CONTEXT_VA &&
		!CountDisplayCounters()) {
		slot_or_control_cursor = (int*) SLOT_EDIT_CONTROL_VA;
		do {
			if (*slot_or_control_cursor != -1) {
				if ((*slot_or_control_cursor == d2_CurrentElementId)) {
					if (0) {
					}
					layout_index_or_lookup_value = slot_or_control_cursor[-8];
					slot_index_or_object_or_active = (int) gm_QueryEntities(
						*(volatile unsigned int*) (storage_record + 0x14),
						1,
						0,
						layout_index_or_lookup_value
					);
					if (!slot_index_or_object_or_active) {
						break;
					}
					next_slot_fill_level = 4 <= *(unsigned int*) (0x1c + slot_index_or_object_or_active)
											   ? 0
											   : *(unsigned int*) (slot_index_or_object_or_active + 0x1c) + 1;
					cm_BeginPacketFieldDelta(
						(void*) slot_index_or_object_or_active,
						*(unsigned int*) (slot_index_or_object_or_active + 2)
					);
					layout_index_or_lookup_value = slot_index_or_object_or_active - *(int*) &cm_PacketDeltaBase + 0x1c;
					cm_AppendCommandSyncField(4, 1, layout_index_or_lookup_value, &next_slot_fill_level);
					cm_SendSetAttribute();
					*(int*) (slot_index_or_object_or_active + 0x1c) = next_slot_fill_level;
				}
			}
			slot_or_control_cursor = &slot_or_control_cursor[0xe];
		} while ((int) slot_or_control_cursor < SLOT_EDIT_CONTROL_END_VA);
	}

	slot_index_or_object_or_active &= 0;
	slot_or_control_cursor = (int*) SLOT_VALUE_CONTROL_VA;
	do {
		if ((int) slot_or_control_cursor >= SLOT_VALUE_CONTROL_END_VA) {
			break;
		}
		layout_index_or_lookup_value = *slot_or_control_cursor;
		if (layout_index_or_lookup_value != -1 &&
			((D2_CONTROL_TL*) d2_Controls)[layout_index_or_lookup_value].kind == 0x41 &&
			d2_GetControlValue(layout_index_or_lookup_value)) {
			slot_index_or_object_or_active = 1;
		}
		slot_or_control_cursor = &slot_or_control_cursor[0xe];
	} while (!slot_index_or_object_or_active);
	return slot_index_or_object_or_active;
}
