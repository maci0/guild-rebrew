typedef struct {
	int kind;
	char pad4[0x10];
} Lane;
/* SIZE 0x14 */

typedef struct {
	int item_type_id;
	char pad4[0xc];
	int ent;
	char pad14[0x2c - 0x14];
	int f2c;
	int item_quantity;
	int storage_capacity;
} Watch;
/* SIZE 0x38 */

typedef struct {
	char pad0[0x20];
	int type;
	char pad24[0x2f4 - 0x24];
} Ent;
/* SIZE 0x2f4 */

#include "Develop/client_types.h"

extern Lane g_778d4c[4];
extern Slot_778da0 d2_StockUiSlots[16];

unsigned short* gm_QueryEntities(int, int, int, ...);
unsigned short* gm_NextEntityQueryMatch(void);
int gm_GetMsgField(char*, unsigned short*);
int gm_GetStorageSlotCapacity(char*, int);
int d2_GetControlValue(int);
#include "Develop/Units/d2.v1/d2_gui.h"
extern char d2_WareInputLanes[];
#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0058e210 */
/* ADDRESS: GOLDDE 0x0058e130 */
int d2_BuildProduktionSlotGrid(char* arg0, char* arg1)
{
	int tbl[17][4] = {
		{2, 0, 0, 0},
		{2, 0, 0, 0},
		{2, 0, 0, 0},
		{3, 0, 0, 0},
		{4, 0, 0, 0},
		{3, 2, 0, 0},
		{4, 2, 0, 0},
		{4, 3, 0, 0},
		{4, 4, 0, 0},
		{4, 3, 2, 0},
		{4, 3, 3, 0},
		{4, 4, 3, 0},
		{4, 4, 4, 0},
		{4, 4, 3, 2},
		{4, 4, 3, 3},
		{4, 4, 4, 3},
		{4, 4, 4, 4}
	};
	int i;
	int found;
	int idx;
	int id;
	unsigned short* ent;
	int dst;

	for (i = 0, dst = ((int) &d2_WareInputLanes + 0xc); dst < ((int) &d2_WareInputLanes + 0x5c); i++, dst += 0x14) {
		*(int*) dst = tbl[(unsigned char) arg0[0x1c]][i];
	}

	ent = gm_QueryEntities(*(int*) (arg1 + 0x14), 1, 5);
	while (ent != 0) {
		for (i = 0, id = *ent; i < 16; i++) {
			if (*(int*) (((int) d2_StockUiSlots) + i * 0x38) == id) {
				break;
			}
		}
		if (i >= 16) {
			for (i = 0; i < 16; i++) {
				if (*(int*) (((int) d2_StockUiSlots) + i * 0x38) == 0) {
					break;
				}
			}
			if (i < 16) {
				*(int*) (((int) d2_StockUiSlots) + i * 0x38) = id;
				*(int*) (((int) d2_StockUiSlots + 0x2c) + i * 0x38) = 0;
				*(int*) (((int) d2_StockUiSlots + 0x30) + i * 0x38) = 0;
				*(int*) (((int) d2_StockUiSlots + 0x34) + i * 0x38) = 0;
			}
		}
		else {
			*(int*) (((int) d2_StockUiSlots + 0x30) + i * 0x38) = 0;
		}
		ent = gm_NextEntityQueryMatch();
	}

	for (i = 0; i < 16; i++) {
		ent = gm_QueryEntities(*(int*) (arg0 + 0x14), 1, 0, *(int*) (((int) d2_StockUiSlots) + i * 0x38));
		if (ent != 0) {
			*(int*) (((int) d2_StockUiSlots + 0x30) + i * 0x38) = gm_GetMsgField(arg0, ent);
			*(int*) (((int) d2_StockUiSlots + 0x34) + i * 0x38) = gm_GetStorageSlotCapacity(arg0, *ent);
		}
	}

	found = 0;
	for (i = 0; found == 0 && i < 16; i++) {
		idx = *(int*) (((int) d2_StockUiSlots + 0x10) + i * 0x38);
		if (idx != -1 && d2_Controls[idx].kind == 0x41 && d2_GetControlValue(idx) != 0) {
			found = 1;
		}
	}
	return found;
}
#else
/* ADDRESS: GOLDDETL 0x0057c2d0 */
int d2_BuildProduktionSlotGrid(char* msg, char* src)
{
	int tbl[17][4];
	unsigned short* p;
	unsigned short* q;
	int key;
	int i;
	int id;
	int result;

	tbl[0][0] = 2;
	tbl[0][1] = 0;
	tbl[0][2] = 0;
	tbl[0][3] = 0;
	tbl[1][0] = 2;
	tbl[1][1] = 0;
	tbl[1][2] = 0;
	tbl[1][3] = 0;
	tbl[2][0] = 2;
	tbl[2][1] = 0;
	tbl[2][2] = 0;
	tbl[2][3] = 0;
	tbl[3][0] = 3;
	tbl[3][1] = 0;
	tbl[3][2] = 0;
	tbl[3][3] = 0;
	tbl[4][0] = 4;
	tbl[4][1] = 0;
	tbl[4][2] = 0;
	tbl[4][3] = 0;
	tbl[5][0] = 3;
	tbl[5][1] = 2;
	tbl[5][2] = 0;
	tbl[5][3] = 0;
	tbl[6][0] = 4;
	tbl[6][1] = 2;
	tbl[6][2] = 0;
	tbl[6][3] = 0;
	tbl[7][0] = 4;
	tbl[7][1] = 3;
	tbl[7][2] = 0;
	tbl[7][3] = 0;
	tbl[8][0] = 4;
	tbl[8][1] = 4;
	tbl[8][2] = 0;
	tbl[8][3] = 0;
	tbl[9][0] = 4;
	tbl[9][1] = 3;
	tbl[9][2] = 2;
	tbl[9][3] = 0;
	tbl[10][0] = 4;
	tbl[10][1] = 3;
	tbl[10][2] = 3;
	tbl[10][3] = 0;
	tbl[11][0] = 4;
	tbl[11][1] = 4;
	tbl[11][2] = 3;
	tbl[11][3] = 0;
	tbl[12][0] = 4;
	tbl[12][1] = 4;
	tbl[12][2] = 4;
	tbl[12][3] = 0;
	tbl[13][0] = 4;
	tbl[13][1] = 4;
	tbl[13][2] = 3;
	tbl[13][3] = 2;
	tbl[14][0] = 4;
	tbl[14][1] = 4;
	tbl[14][2] = 3;
	tbl[14][3] = 3;
	tbl[15][0] = 4;
	tbl[15][1] = 4;
	tbl[15][2] = 4;
	tbl[15][3] = 3;
	tbl[16][0] = 4;
	tbl[16][1] = 4;
	tbl[16][2] = 4;
	tbl[16][3] = 4;
	for (i = 0; i < 4; i++) {
		g_778d4c[i].kind = tbl[(unsigned char) msg[0x1c]][i];
	}
	p = gm_QueryEntities(*(int*) (src + 0x14), 1, 5);
	while (p != 0) {
		for (i = 0, key = *p; i < 16; i++) {
			if (((Watch*) d2_StockUiSlots)[i].item_type_id == key) {
				break;
			}
		}
		if (i >= 16) {
			for (i = 0; i < 16; i++) {
				if (((Watch*) d2_StockUiSlots)[i].item_type_id == 0) {
					break;
				}
			}
			if (i < 16) {
				((Watch*) d2_StockUiSlots)[i].item_type_id = key;
				((Watch*) d2_StockUiSlots)[i].f2c = 0;
				((Watch*) d2_StockUiSlots)[i].item_quantity = 0;
				((Watch*) d2_StockUiSlots)[i].storage_capacity = 0;
			}
		}
		else {
			((Watch*) d2_StockUiSlots)[i].item_quantity = 0;
		}
		p = gm_NextEntityQueryMatch();
	}
	for (i = 0; i < 16; i++) {
		q = gm_QueryEntities(*(int*) (msg + 0x14), 1, 0, ((Watch*) d2_StockUiSlots)[i].item_type_id);
		if (q != 0) {
			((Watch*) d2_StockUiSlots)[i].item_quantity = gm_GetMsgField(msg, q);
			((Watch*) d2_StockUiSlots)[i].storage_capacity = gm_GetStorageSlotCapacity(msg, *q);
		}
	}
	result = 0;
	for (i = 0; result == 0 && i < 16; i++) {
		id = ((Watch*) d2_StockUiSlots)[i].ent;
		if (id != -1 && ((D2_CONTROL_TL*) d2_Controls)[id].kind == 0x41 && d2_GetControlValue(id) != 0) {
			result = 1;
		}
	}
	return result;
}
#endif
