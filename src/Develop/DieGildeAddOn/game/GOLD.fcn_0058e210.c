#include "Develop/Units/d2.v1/d2_gui.h"

unsigned short* __cdecl gm_QueryEntities(int, int, ...);
unsigned short* __cdecl gm_NextEntityQueryMatch(void);
int __cdecl gm_GetMsgField(int, int);
int __cdecl gm_GetStorageSlotCapacity(int, int);
int __cdecl d2_GetControlValue(int);

/* ADDRESS: GOLD 0x0058e210 */
int __cdecl fcn_0058e210(char* arg0, char* arg1)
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

	for (i = 0, dst = 0x6f4f0c; dst < 0x6f4f5c; i++, dst += 0x14) {
		*(int*) dst = tbl[(unsigned char) arg0[0x1c]][i];
	}

	ent = gm_QueryEntities(*(int*) (arg1 + 0x14), 1, 5);
	while (ent != 0) {
		for (i = 0, id = (int) *ent; i < 16; i++) {
			if (*(int*) (0x6f4f60 + i * 0x38) == id) {
				break;
			}
		}
		if (i >= 16) {
			for (i = 0; i < 16; i++) {
				if (*(int*) (0x6f4f60 + i * 0x38) == 0) {
					break;
				}
			}
			if (i < 16) {
				*(int*) (0x6f4f60 + i * 0x38) = id;
				*(int*) (0x6f4f8c + i * 0x38) = 0;
				*(int*) (0x6f4f90 + i * 0x38) = 0;
				*(int*) (0x6f4f94 + i * 0x38) = 0;
			}
		} else {
			*(int*) (0x6f4f90 + i * 0x38) = 0;
		}
		ent = gm_NextEntityQueryMatch();
	}

	for (i = 0; i < 16; i++) {
		ent = gm_QueryEntities(*(int*) (arg0 + 0x14), 1, 0, *(int*) (0x6f4f60 + i * 0x38));
		if (ent != 0) {
			*(int*) (0x6f4f90 + i * 0x38) = gm_GetMsgField((int) arg0, (int) ent);
			*(int*) (0x6f4f94 + i * 0x38) = gm_GetStorageSlotCapacity((int) arg0, (int) *ent);
		}
	}

	found = 0;
	for (i = 0; found == 0 && i < 16; i++) {
		idx = *(int*) (0x6f4f70 + i * 0x38);
		if (idx != -1 && g_00f8f080[idx].kind == 0x41 && d2_GetControlValue(idx) != 0) {
			found = 1;
		}
	}
	return found;
}
