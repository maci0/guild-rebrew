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
	int x0;
	int x4;
	int x8;
	int xc;
	int x10;
	int x14;
	int x18;
	int x1c;
	int x20;
	int x24;
	int x28;
	int x2c;
	int x30;
	int x34;
} SyncSlot;
extern SyncLane g_778d4c[4];
extern SyncSlot d2_StockUiSlots[16];

/* ADDRESS: GOLDTL 0x005974e0 */
/* ADDRESS: GOLDDE 0x0057cfa0 */
int d2_SyncProduktionSlotGrid(int market_context, char* storage_panel)
{
	unsigned int fill;
	int tbl[68] = {
		2,0,0,0, 2,0,0,0, 2,0,0,0, 3,0,0,0,
		4,0,0,0, 3,2,0,0, 4,2,0,0, 4,3,0,0,
		4,4,0,0, 4,3,2,0, 4,3,3,0, 4,4,3,0,
		4,4,4,0, 4,4,3,2, 4,4,3,3, 4,4,4,3,
		4,4,4,4
	};
	unsigned short* q;
	char* rec;
	int id;
	int i, j, slot, idx, b;

	for (i = 0; i < 4; i++) {
		b = *(unsigned char*)(storage_panel + 0x1c);
		g_778d4c[i].kind = tbl[i + b * 4];
	}

	q = gm_QueryEntities(*(int*)(storage_panel + 0x14), 1, 5);
	if (q != 0) {
		do {
			idx = 0;
			id = *q;
			for (; idx < 16; idx++) {
				if (d2_StockUiSlots[idx].x0 == id) {
					break;
				}
			}
			if (idx >= 16) {
				for (slot = 0; slot < 16; slot++) {
					if (d2_StockUiSlots[slot].x0 == 0) {
						break;
					}
				}
				if (slot < 16) {
					if (*(short*)storage_panel == 0x1db || *(short*)storage_panel == 0x1dc) {
						rec = gm_FindSlotById(*(int*)(market_context + 0x65), id);
						if (rec != 0 && *(int*)(rec + 4) == 0) {
							goto next;
						}
					}
					d2_StockUiSlots[slot].x0 = *q;
					d2_StockUiSlots[slot].x2c = 0;
					d2_StockUiSlots[slot].x30 = 0;
					d2_StockUiSlots[slot].x34 = 0;
				}
			} else {
				d2_StockUiSlots[idx].x30 = gm_GetMsgField(storage_panel, (char*)q);
			}
		next:
			q = gm_NextEntityQueryMatch();
		} while (q != 0);
	}

	for (j = 0; j < 16; j++) {
		q = gm_QueryEntities(*(int*)(storage_panel + 0x14), 1, 0, d2_StockUiSlots[j].x0);
		if (q != 0) {
			if (*(short*)storage_panel == 0x1db || *(short*)storage_panel == 0x1dc) {
				rec = gm_FindSlotById(*(int*)(market_context + 0x65), *q);
				if (rec != 0 && *(int*)(rec + 4) != 0) {
					d2_StockUiSlots[j].x30 = gm_GetMsgField(storage_panel, (char*)q);
					d2_StockUiSlots[j].x34 = gm_GetStorageSlotCapacity(storage_panel, *q);
				}
			} else {
				d2_StockUiSlots[j].x2c =
					(unsigned int)(gm_GetStorageSlotCapacity(storage_panel, *q) * *(int*)(q + 0xe)) >> 2;
				d2_StockUiSlots[j].x30 = gm_GetMsgField(storage_panel, (char*)q);
				d2_StockUiSlots[j].x34 = gm_GetStorageSlotCapacity(storage_panel, *q);
			}
		} else {
			d2_StockUiSlots[j].x0 = 0;
		}
	}

	if ((d2_SelectedEntityUiFlags & 0x200) && io_LeftButtonPressed && !CountDisplayCounters()) {
		for (j = 0; j < 16; j++) {
			if (d2_StockUiSlots[j].x20 != -1 && d2_StockUiSlots[j].x20 == d2_CurrentElementId) {
				q = gm_QueryEntities(*(int*)(storage_panel + 0x14), 1, 0, d2_StockUiSlots[j].x0);
				if (q == 0) {
					break;
				}
				if (*(unsigned int*)(q + 0xe) >= 4) {
					fill = 0;
				} else {
					fill = *(unsigned int*)(q + 0xe) + 1;
				}
				cm_BeginPacketFieldDelta(q, *(int*)(q + 1));
				cm_AppendCommandSyncField(4, 1, (char*)q - cm_PacketDeltaBase + 0x1c, &fill);
				cm_SendSetAttribute();
				*(unsigned int*)(q + 0xe) = fill;
			}
		}
	}

	b = 0;
	for (j = 0; b == 0 && j < 16; j++) {
		id = d2_StockUiSlots[j].x10;
		if (id != -1) {
			if (((D2_CONTROL_TL*) d2_Controls)[id].kind == 0x41) {
				if (d2_GetControlValue(id))
					b = 1;
			}
		}
	}
	return b;
}
