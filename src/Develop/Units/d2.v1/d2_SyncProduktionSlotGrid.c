#if defined(REBREW_GOLD)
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

typedef struct {
	int kind;
	char pad4[0x10];
} SyncLane;
typedef struct {
	int itemType;
	int x4;
	int x8;
	int xc;
	int controlId;
	int x14;
	int x18;
	int x1c;
	int fillElementId;
	int x24;
	int x28;
	int scaledCapacity;
	int fieldValue;
	int capacity;
} SyncSlot;
extern SyncLane g_778d4c[4];
extern SyncSlot d2_StockUiSlots[16];

/* ADDRESS: GOLD 0x0058ef10 */
/* ADDRESS: GOLDDE 0x0058ee30 */
int d2_SyncProduktionSlotGrid(int market_context, char* storage_panel)
{
	unsigned int next_slot_fill_level;
	int layoutValues[68] = {2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0, 4, 0, 0, 0, 3, 2, 0,
							0, 4, 2, 0, 0, 4, 3, 0, 0, 4, 4, 0, 0, 4, 3, 2, 0, 4, 3, 3, 0, 4, 4,
							3, 0, 4, 4, 4, 0, 4, 4, 3, 2, 4, 4, 3, 3, 4, 4, 4, 3, 4, 4, 4, 4};
	unsigned short* slot_object;
	char* storage_record;
	int itemType;
	int controlId;
	int i, j, emptySlot, existingSlot, layoutIndex, hasActiveControl;

	for (i = 0; i < 4; i++) {
		layoutIndex = *(unsigned char*) (storage_panel + 0x1c);
		g_778d4c[i].kind = layoutValues[i + layoutIndex * 4];
	}

	slot_object = gm_QueryEntities(*(int*) (storage_panel + 0x14), 1, 5);
	if (slot_object != 0) {
		do {
			existingSlot = 0;
			itemType = *slot_object;
			for (; existingSlot < 16; existingSlot++) {
				if (d2_StockUiSlots[existingSlot].itemType == itemType) {
					break;
				}
			}
			if (existingSlot >= 16) {
				for (emptySlot = 0; emptySlot < 16; emptySlot++) {
					if (d2_StockUiSlots[emptySlot].itemType == 0) {
						break;
					}
				}
				if (emptySlot < 16) {
					if (*(short*) storage_panel == 0x1db || *(short*) storage_panel == 0x1dc) {
						storage_record = gm_FindSlotById(*(int*) (market_context + 0x65), itemType);
						if (storage_record != 0 && *(int*) (storage_record + 4) == 0) {
							goto next;
						}
					}
					d2_StockUiSlots[emptySlot].itemType = *slot_object;
					d2_StockUiSlots[emptySlot].scaledCapacity = 0;
					d2_StockUiSlots[emptySlot].fieldValue = 0;
					d2_StockUiSlots[emptySlot].capacity = 0;
				}
			}
			else {
				d2_StockUiSlots[existingSlot].fieldValue = gm_GetMsgField(storage_panel, (char*) slot_object);
			}
		next:
			slot_object = gm_NextEntityQueryMatch();
		} while (slot_object != 0);
	}

	for (j = 0; j < 16; j++) {
		slot_object = gm_QueryEntities(*(int*) (storage_panel + 0x14), 1, 0, d2_StockUiSlots[j].itemType);
		if (slot_object != 0) {
			if (*(short*) storage_panel == 0x1db || *(short*) storage_panel == 0x1dc) {
				storage_record = gm_FindSlotById(*(int*) (market_context + 0x65), *slot_object);
				if (storage_record != 0 && *(int*) (storage_record + 4) != 0) {
					d2_StockUiSlots[j].fieldValue = gm_GetMsgField(storage_panel, (char*) slot_object);
					d2_StockUiSlots[j].capacity = gm_GetStorageSlotCapacity(storage_panel, *slot_object);
				}
			}
			else {
				d2_StockUiSlots[j].scaledCapacity =
					(unsigned int) (gm_GetStorageSlotCapacity(storage_panel, *slot_object) *
									*(int*) (slot_object + 0xe)) >>
					2;
				d2_StockUiSlots[j].fieldValue = gm_GetMsgField(storage_panel, (char*) slot_object);
				d2_StockUiSlots[j].capacity = gm_GetStorageSlotCapacity(storage_panel, *slot_object);
			}
		}
		else {
			d2_StockUiSlots[j].itemType = 0;
		}
	}

	if ((d2_SelectedEntityUiFlags & 0x200) && io_LeftButtonPressed && !CountDisplayCounters()) {
		for (j = 0; j < 16; j++) {
			if (d2_StockUiSlots[j].fillElementId != -1 && d2_StockUiSlots[j].fillElementId == d2_CurrentElementId) {
				slot_object = gm_QueryEntities(*(int*) (storage_panel + 0x14), 1, 0, d2_StockUiSlots[j].itemType);
				if (slot_object == 0) {
					break;
				}
				if (*(unsigned int*) (slot_object + 0xe) >= 4) {
					next_slot_fill_level = 0;
				}
				else {
					next_slot_fill_level = *(unsigned int*) (slot_object + 0xe) + 1;
				}
				cm_BeginPacketFieldDelta(slot_object, *(int*) (slot_object + 1));
				cm_AppendCommandSyncField(4, 1, (char*) slot_object - cm_PacketDeltaBase + 0x1c, &next_slot_fill_level);
				cm_SendSetAttribute();
				*(unsigned int*) (slot_object + 0xe) = next_slot_fill_level;
			}
		}
	}

	hasActiveControl = 0;
	for (j = 0; hasActiveControl == 0 && j < 16; j++) {
		controlId = d2_StockUiSlots[j].controlId;
		if (controlId != -1) {
			if (((D2_CONTROL_GOLD*) d2_Controls)[controlId].kind == 0x41) {
				if (d2_GetControlValue(controlId)) {
					hasActiveControl = 1;
				}
			}
		}
	}
	return hasActiveControl;
}
#else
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

typedef struct {
	int kind;
	char pad4[0x10];
} SyncLane;
typedef struct {
	int itemType;
	int x4;
	int x8;
	int xc;
	int controlId;
	int x14;
	int x18;
	int x1c;
	int fillElementId;
	int x24;
	int x28;
	int scaledCapacity;
	int fieldValue;
	int capacity;
} SyncSlot;
extern SyncLane g_778d4c[4];
extern SyncSlot d2_StockUiSlots[16];

/* ADDRESS: GOLDTL 0x005974e0 */
/* ADDRESS: GOLDDETL 0x0057cfa0 */
int d2_SyncProduktionSlotGrid(int market_context, char* storage_panel)
{
	unsigned int next_slot_fill_level;
	int layoutValues[68] = {2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0, 4, 0, 0, 0, 3, 2, 0,
							0, 4, 2, 0, 0, 4, 3, 0, 0, 4, 4, 0, 0, 4, 3, 2, 0, 4, 3, 3, 0, 4, 4,
							3, 0, 4, 4, 4, 0, 4, 4, 3, 2, 4, 4, 3, 3, 4, 4, 4, 3, 4, 4, 4, 4};
	unsigned short* slot_object;
	char* storage_record;
	int itemType;
	int controlId;
	int i, j, emptySlot, existingSlot, layoutIndex, hasActiveControl;

	for (i = 0; i < 4; i++) {
		layoutIndex = *(unsigned char*) (storage_panel + 0x1c);
		g_778d4c[i].kind = layoutValues[i + layoutIndex * 4];
	}

	slot_object = gm_QueryEntities(*(int*) (storage_panel + 0x14), 1, 5);
	if (slot_object != 0) {
		do {
			existingSlot = 0;
			itemType = *slot_object;
			for (; existingSlot < 16; existingSlot++) {
				if (d2_StockUiSlots[existingSlot].itemType == itemType) {
					break;
				}
			}
			if (existingSlot >= 16) {
				for (emptySlot = 0; emptySlot < 16; emptySlot++) {
					if (d2_StockUiSlots[emptySlot].itemType == 0) {
						break;
					}
				}
				if (emptySlot < 16) {
					if (*(short*) storage_panel == 0x1db || *(short*) storage_panel == 0x1dc) {
						storage_record = gm_FindSlotById(*(int*) (market_context + 0x65), itemType);
						if (storage_record != 0 && *(int*) (storage_record + 4) == 0) {
							goto next;
						}
					}
					d2_StockUiSlots[emptySlot].itemType = *slot_object;
					d2_StockUiSlots[emptySlot].scaledCapacity = 0;
					d2_StockUiSlots[emptySlot].fieldValue = 0;
					d2_StockUiSlots[emptySlot].capacity = 0;
				}
			}
			else {
				d2_StockUiSlots[existingSlot].fieldValue = gm_GetMsgField(storage_panel, (char*) slot_object);
			}
		next:
			slot_object = gm_NextEntityQueryMatch();
		} while (slot_object != 0);
	}

	for (j = 0; j < 16; j++) {
		slot_object = gm_QueryEntities(*(int*) (storage_panel + 0x14), 1, 0, d2_StockUiSlots[j].itemType);
		if (slot_object != 0) {
			if (*(short*) storage_panel == 0x1db || *(short*) storage_panel == 0x1dc) {
				storage_record = gm_FindSlotById(*(int*) (market_context + 0x65), *slot_object);
				if (storage_record != 0 && *(int*) (storage_record + 4) != 0) {
					d2_StockUiSlots[j].fieldValue = gm_GetMsgField(storage_panel, (char*) slot_object);
					d2_StockUiSlots[j].capacity = gm_GetStorageSlotCapacity(storage_panel, *slot_object);
				}
			}
			else {
				d2_StockUiSlots[j].scaledCapacity =
					(unsigned int) (gm_GetStorageSlotCapacity(storage_panel, *slot_object) *
									*(int*) (slot_object + 0xe)) >>
					2;
				d2_StockUiSlots[j].fieldValue = gm_GetMsgField(storage_panel, (char*) slot_object);
				d2_StockUiSlots[j].capacity = gm_GetStorageSlotCapacity(storage_panel, *slot_object);
			}
		}
		else {
			d2_StockUiSlots[j].itemType = 0;
		}
	}

	if ((d2_SelectedEntityUiFlags & 0x200) && io_LeftButtonPressed && !CountDisplayCounters()) {
		for (j = 0; j < 16; j++) {
			if (d2_StockUiSlots[j].fillElementId != -1 && d2_StockUiSlots[j].fillElementId == d2_CurrentElementId) {
				slot_object = gm_QueryEntities(*(int*) (storage_panel + 0x14), 1, 0, d2_StockUiSlots[j].itemType);
				if (slot_object == 0) {
					break;
				}
				if (*(unsigned int*) (slot_object + 0xe) >= 4) {
					next_slot_fill_level = 0;
				}
				else {
					next_slot_fill_level = *(unsigned int*) (slot_object + 0xe) + 1;
				}
				cm_BeginPacketFieldDelta(slot_object, *(int*) (slot_object + 1));
				cm_AppendCommandSyncField(4, 1, (char*) slot_object - cm_PacketDeltaBase + 0x1c, &next_slot_fill_level);
				cm_SendSetAttribute();
				*(unsigned int*) (slot_object + 0xe) = next_slot_fill_level;
			}
		}
	}

	hasActiveControl = 0;
	for (j = 0; hasActiveControl == 0 && j < 16; j++) {
		controlId = d2_StockUiSlots[j].controlId;
		if (controlId != -1) {
			if (((D2_CONTROL_TL*) d2_Controls)[controlId].kind == 0x41) {
				if (d2_GetControlValue(controlId)) {
					hasActiveControl = 1;
				}
			}
		}
	}
	return hasActiveControl;
}
#endif
