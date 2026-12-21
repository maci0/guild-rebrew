#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern int d2_SelectedEntityUiFlags;
#include "Develop/client_types.h"
extern char* lpObjektePROT;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char* cm_PacketDeltaBase;

typedef struct {
	int x0;
	int x4;
	int x8;
	int xc;
	int x10;
} Pair;

extern Pair g_778d48[4];
extern Pair d2_WareOutputLanes[2];
extern Slot_778da0 d2_StockUiSlots[16];
extern Slot_778da0 d2_TradeCartUiSlots[8];

OBJECT_INSTANCE* gm_QueryEntities(int, int, int, ...);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
int gm_GetBuildingTypeCategory(int);
int gm_GetStorageSlotCapacity(char*, int);
int gm_GetMsgField(char*, void*);
int cm_BeginPacketFieldDelta(int, int);
int cm_AppendCommandSyncField(int, int, int, int*);
int d2_GetControlValue(int);

/* ADDRESS: GOLD 0x0058d800 */
/* ADDRESS: GOLDDE 0x0058d720 */
int d2_SyncWareProduktionSlotGrid(char* building, char* a1)
{
	unsigned int tbl1[9][4] = {{2, 0}, {2, 0}, {2, 0}, {3, 0}, {4, 0}, {3, 2}, {4, 2}, {4, 3}, {4, 4}};
	unsigned int tbl2[9][2] = {{0, 2}, {0, 2}, {0, 2}, {0, 3}, {0, 4}, {2, 3}, {2, 4}, {3, 4}, {4, 4}};
	int cat;
	register int found;
	int i;
	OBJECT_INSTANCE* ent;

	cat = gm_GetBuildingTypeCategory(*(unsigned char*) building);

	for (i = 0; i < 4; i++) {
		g_778d48[i].x4 = tbl1[*(unsigned char*) (a1 + 0x1c)][i];
	}
	for (i = 0; i < 2; i++) {
		d2_WareOutputLanes[i].x4 = tbl2[*(unsigned char*) (a1 + 0x1d)][i];
	}

	ent = gm_QueryEntities(*(int*) (a1 + 0x14), 1, 5);
	while (ent != 0) {
		if ((cat == 2 && ((OBJECT_PROTOTYPE*) lpObjektePROT)[ent->type.u16].kind == 0x17) ||
			(cat != 2 && (((OBJECT_PROTOTYPE*) lpObjektePROT)[ent->type.u16].kind == 0x17 ||
						  ((OBJECT_PROTOTYPE*) lpObjektePROT)[ent->type.u16].kind == 0x25))) {
			for (i = 0; i < 16; i++) {
				if (d2_StockUiSlots[i].x0 == ent->type.u16) {
					break;
				}
			}
			if (i >= 16) {
				for (i = 0; i < 16; i++) {
					if (d2_StockUiSlots[i].x0 == 0) {
						break;
					}
				}
				if (i < 16) {
					d2_StockUiSlots[i].x0 = ent->type.u16;
					d2_StockUiSlots[i].x2c =
						(unsigned int) (gm_GetStorageSlotCapacity(a1, ent->type.u16) * ent->f_1c.s32) >> 2;
					d2_StockUiSlots[i].x30 = gm_GetMsgField(a1, ent);
					d2_StockUiSlots[i].x34 = gm_GetStorageSlotCapacity(a1, ent->type.u16);
				}
			}
			else {
				d2_StockUiSlots[i].x2c =
					(unsigned int) (gm_GetStorageSlotCapacity(a1, ent->type.u16) * ent->f_1c.s32) >> 2;
				d2_StockUiSlots[i].x30 = gm_GetMsgField(a1, ent);
				d2_StockUiSlots[i].x34 = gm_GetStorageSlotCapacity(a1, ent->type.u16);
			}
		}
		else {
			for (i = 0; i < 8; i++) {
				if (d2_TradeCartUiSlots[i].x0 == ent->type.u16) {
					break;
				}
			}
			if (i >= 8) {
				for (i = 0; i < 8; i++) {
					if (d2_TradeCartUiSlots[i].x0 == 0) {
						break;
					}
				}
				if (i < 8) {
					d2_TradeCartUiSlots[i].x0 = ent->type.u16;
					d2_TradeCartUiSlots[i].x2c =
						(unsigned int) (gm_GetStorageSlotCapacity(a1, ent->type.u16) * ent->f_1c.s32) >> 2;
					d2_TradeCartUiSlots[i].x30 = gm_GetMsgField(a1, ent);
					d2_TradeCartUiSlots[i].x34 = gm_GetStorageSlotCapacity(a1, ent->type.u16);
				}
			}
			else {
				d2_TradeCartUiSlots[i].x2c =
					(unsigned int) (gm_GetStorageSlotCapacity(a1, ent->type.u16) * ent->f_1c.s32) >> 2;
				d2_TradeCartUiSlots[i].x30 = gm_GetMsgField(a1, ent);
				d2_TradeCartUiSlots[i].x34 = gm_GetStorageSlotCapacity(a1, ent->type.u16);
			}
		}
		ent = gm_NextEntityQueryMatch();
	}

	for (i = 0; i < 16; i++) {
		if (!gm_QueryEntities(*(int*) (a1 + 0x14), 1, 0, d2_StockUiSlots[i].x0)) {
			d2_StockUiSlots[i].x0 = 0;
		}
	}
	for (i = 0; i < 8; i++) {
		if (!gm_QueryEntities(*(int*) (a1 + 0x14), 1, 0, d2_TradeCartUiSlots[i].x0)) {
			d2_TradeCartUiSlots[i].x0 = 0;
		}
	}

	found = 0;
	for (i = 0; !found && i < 16; i++) {
		if (d2_StockUiSlots[i].x10 != -1 &&
			*(int*) (((char*) &((D2_CONTROL_GOLD*) d2_Controls)[d2_StockUiSlots[i].x10].kind)) == 0x41 &&
			d2_GetControlValue(d2_StockUiSlots[i].x10)) {
			found = 1;
		}
	}
	for (i = 0; !found && i < 8; i++) {
		if (d2_TradeCartUiSlots[i].x10 != -1 &&
			*(int*) (((char*) &((D2_CONTROL_GOLD*) d2_Controls)[d2_TradeCartUiSlots[i].x10].kind)) == 0x41 &&
			d2_GetControlValue(d2_TradeCartUiSlots[i].x10)) {
			found = 1;
		}
	}

	if ((d2_SelectedEntityUiFlags & 0x200) != 0 && io_LeftButtonPressed != 0 && !CountDisplayCounters()) {
		for (i = 0; i < 16; i++) {
			if (d2_StockUiSlots[i].x20 == -1 || d2_StockUiSlots[i].x20 != d2_CurrentElementId) {
				continue;
			}
			ent = gm_QueryEntities(*(int*) (a1 + 0x14), 1, 0, d2_StockUiSlots[i].x0);
			if (ent == 0) {
				break;
			}
			if (ent->f_1c.u32 >= 4) {
				cat = 0;
			}
			else {
				cat = ent->f_1c.u32 + 1;
			}
			cm_BeginPacketFieldDelta((int) ent, ent->entity_id.s32);
			cm_AppendCommandSyncField(4, 1, (((char*) ent) - cm_PacketDeltaBase) + 0x1c, &cat);
			cm_SendSetAttribute();
			ent->f_1c.s32 = cat;
		}
		for (i = 0; i < 8; i++) {
			if (d2_TradeCartUiSlots[i].x20 == -1 || d2_TradeCartUiSlots[i].x20 != d2_CurrentElementId) {
				continue;
			}
			ent = gm_QueryEntities(*(int*) (a1 + 0x14), 1, 0, d2_TradeCartUiSlots[i].x0);
			if (ent == 0) {
				break;
			}
			if (ent->f_1c.u32 >= 4) {
				cat = 0;
			}
			else {
				cat = ent->f_1c.u32 + 1;
			}
			cm_BeginPacketFieldDelta((int) ent, ent->entity_id.s32);
			cm_AppendCommandSyncField(4, 1, (((char*) ent) - cm_PacketDeltaBase) + 0x1c, &cat);
			cm_SendSetAttribute();
			ent->f_1c.s32 = cat;
		}
	}
	return found;
}
#else
/* clang-format off */
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/command/command.h"
/* clang-format on */
extern int d2_SelectedEntityUiFlags;
/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
/* clang-format on */
extern char* cm_PacketDeltaBase;

typedef struct {
	int x0;
	int x4;
	int x8;
	int xc;
	int x10;
} Pair;

extern Pair g_778d48[4];
extern Pair d2_WareOutputLanes[2];
extern Slot_778da0 d2_StockUiSlots[16];
extern Slot_778da0 d2_TradeCartUiSlots[8];

OBJECT_INSTANCE* gm_QueryEntities(int, int, int, ...);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
int gm_GetBuildingTypeCategory(int);
int gm_GetStorageSlotCapacity(char*, int);
int gm_GetMsgField(char*, void*);
int cm_BeginPacketFieldDelta(int, int);
int cm_AppendCommandSyncField(int, int, int, int*);
int d2_GetControlValue(int);

/* ADDRESS: GOLDTL 0x00595e20 */
/* ADDRESS: GOLDDETL 0x0057b8e0 */
int d2_SyncWareProduktionSlotGrid(char* building, char* a1)
{
	unsigned int tbl1[9][4] = {{2, 0}, {2, 0}, {2, 0}, {3, 0}, {4, 0}, {3, 2}, {4, 2}, {4, 3}, {4, 4}};
	unsigned int tbl2[9][2] = {{0, 2}, {0, 2}, {0, 2}, {0, 3}, {0, 4}, {2, 3}, {2, 4}, {3, 4}, {4, 4}};
	int cat;
	register int found;
	int i;
	OBJECT_INSTANCE* ent;

	cat = gm_GetBuildingTypeCategory(*(unsigned char*) building);

	for (i = 0; i < 4; i++) {
		g_778d48[i].x4 = tbl1[*(unsigned char*) (a1 + 0x1c)][i];
	}
	for (i = 0; i < 2; i++) {
		d2_WareOutputLanes[i].x4 = tbl2[*(unsigned char*) (a1 + 0x1d)][i];
	}

	ent = gm_QueryEntities(*(int*) (a1 + 0x14), 1, 5);
	while (ent != 0) {
		if ((cat == 2 && ((OBJECT_PROTOTYPE*) lpObjektePROT)[ent->type.u16].kind == 0x17) ||
			(cat != 2 && (((OBJECT_PROTOTYPE*) lpObjektePROT)[ent->type.u16].kind == 0x17 ||
						  ((OBJECT_PROTOTYPE*) lpObjektePROT)[ent->type.u16].kind == 0x25))) {
			for (i = 0; i < 16; i++) {
				if (d2_StockUiSlots[i].x0 == ent->type.u16) {
					break;
				}
			}
			if (i >= 16) {
				for (i = 0; i < 16; i++) {
					if (d2_StockUiSlots[i].x0 == 0) {
						break;
					}
				}
				if (i < 16) {
					d2_StockUiSlots[i].x0 = ent->type.u16;
					d2_StockUiSlots[i].x2c =
						(unsigned int) (gm_GetStorageSlotCapacity(a1, ent->type.u16) * ent->f_1c.s32) >> 2;
					d2_StockUiSlots[i].x30 = gm_GetMsgField(a1, ent);
					d2_StockUiSlots[i].x34 = gm_GetStorageSlotCapacity(a1, ent->type.u16);
				}
			}
			else {
				d2_StockUiSlots[i].x2c =
					(unsigned int) (gm_GetStorageSlotCapacity(a1, ent->type.u16) * ent->f_1c.s32) >> 2;
				d2_StockUiSlots[i].x30 = gm_GetMsgField(a1, ent);
				d2_StockUiSlots[i].x34 = gm_GetStorageSlotCapacity(a1, ent->type.u16);
			}
		}
		else {
			for (i = 0; i < 8; i++) {
				if (d2_TradeCartUiSlots[i].x0 == ent->type.u16) {
					break;
				}
			}
			if (i >= 8) {
				for (i = 0; i < 8; i++) {
					if (d2_TradeCartUiSlots[i].x0 == 0) {
						break;
					}
				}
				if (i < 8) {
					d2_TradeCartUiSlots[i].x0 = ent->type.u16;
					d2_TradeCartUiSlots[i].x2c =
						(unsigned int) (gm_GetStorageSlotCapacity(a1, ent->type.u16) * ent->f_1c.s32) >> 2;
					d2_TradeCartUiSlots[i].x30 = gm_GetMsgField(a1, ent);
					d2_TradeCartUiSlots[i].x34 = gm_GetStorageSlotCapacity(a1, ent->type.u16);
				}
			}
			else {
				d2_TradeCartUiSlots[i].x2c =
					(unsigned int) (gm_GetStorageSlotCapacity(a1, ent->type.u16) * ent->f_1c.s32) >> 2;
				d2_TradeCartUiSlots[i].x30 = gm_GetMsgField(a1, ent);
				d2_TradeCartUiSlots[i].x34 = gm_GetStorageSlotCapacity(a1, ent->type.u16);
			}
		}
		ent = gm_NextEntityQueryMatch();
	}

	for (i = 0; i < 16; i++) {
		if (!gm_QueryEntities(*(int*) (a1 + 0x14), 1, 0, d2_StockUiSlots[i].x0)) {
			d2_StockUiSlots[i].x0 = 0;
		}
	}
	for (i = 0; i < 8; i++) {
		if (!gm_QueryEntities(*(int*) (a1 + 0x14), 1, 0, d2_TradeCartUiSlots[i].x0)) {
			d2_TradeCartUiSlots[i].x0 = 0;
		}
	}

	found = 0;
	for (i = 0; !found && i < 16; i++) {
		if (d2_StockUiSlots[i].x10 != -1 &&
			*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[d2_StockUiSlots[i].x10].kind)) == 0x41 &&
			d2_GetControlValue(d2_StockUiSlots[i].x10)) {
			found = 1;
		}
	}
	for (i = 0; !found && i < 8; i++) {
		if (d2_TradeCartUiSlots[i].x10 != -1 &&
			*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[d2_TradeCartUiSlots[i].x10].kind)) == 0x41 &&
			d2_GetControlValue(d2_TradeCartUiSlots[i].x10)) {
			found = 1;
		}
	}

	if ((d2_SelectedEntityUiFlags & 0x200) != 0 && io_LeftButtonPressed != 0 && !CountDisplayCounters()) {
		for (i = 0; i < 16; i++) {
			if (d2_StockUiSlots[i].x20 == -1 || d2_StockUiSlots[i].x20 != d2_CurrentElementId) {
				continue;
			}
			ent = gm_QueryEntities(*(int*) (a1 + 0x14), 1, 0, d2_StockUiSlots[i].x0);
			if (ent == 0) {
				break;
			}
			if (ent->f_1c.u32 >= 4) {
				cat = 0;
			}
			else {
				cat = ent->f_1c.u32 + 1;
			}
			cm_BeginPacketFieldDelta((int) ent, ent->entity_id.s32);
			cm_AppendCommandSyncField(4, 1, (((char*) ent) - cm_PacketDeltaBase) + 0x1c, &cat);
			cm_SendSetAttribute();
			ent->f_1c.s32 = cat;
		}
		for (i = 0; i < 8; i++) {
			if (d2_TradeCartUiSlots[i].x20 == -1 || d2_TradeCartUiSlots[i].x20 != d2_CurrentElementId) {
				continue;
			}
			ent = gm_QueryEntities(*(int*) (a1 + 0x14), 1, 0, d2_TradeCartUiSlots[i].x0);
			if (ent == 0) {
				break;
			}
			if (ent->f_1c.u32 >= 4) {
				cat = 0;
			}
			else {
				cat = ent->f_1c.u32 + 1;
			}
			cm_BeginPacketFieldDelta((int) ent, ent->entity_id.s32);
			cm_AppendCommandSyncField(4, 1, (((char*) ent) - cm_PacketDeltaBase) + 0x1c, &cat);
			cm_SendSetAttribute();
			ent->f_1c.s32 = cat;
		}
	}
	return found;
}
#endif
