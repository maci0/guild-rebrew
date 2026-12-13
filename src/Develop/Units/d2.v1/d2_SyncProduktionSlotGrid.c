#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern char * cm_PacketDeltaBase;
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
#define ADDR_778D4C 0x7210cc
#define ADDR_778D9C 0x72111c
#define ADDR_778DA0 0x721120
#define ADDR_779120 0x7214a0
#else
#define ADDR_778D4C 0x778d4c
#define ADDR_778D9C 0x778d9c
#define ADDR_778DA0 0x778da0
#define ADDR_779120 0x779120
#endif
#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x57cfa0: paired native operands (D18) */
#define ADDR_778DB0 0x721130
#define ADDR_778DC0 0x721140
#define ADDR_778DCC 0x72114c
#define ADDR_778DD0 0x721150
#define ADDR_778DD4 0x721154
#define ADDR_779130 0x7214b0
#define ADDR_779140 0x7214c0
#define ADDR_779150 0x7214d0
#define ADDR_14CE8D8 0x14737d8
#else
#define ADDR_778DB0 0x778db0
#define ADDR_778DC0 0x778dc0
#define ADDR_778DCC 0x778dcc
#define ADDR_778DD0 0x778dd0
#define ADDR_778DD4 0x778dd4
#define ADDR_779130 0x779130
#define ADDR_779140 0x779140
#define ADDR_779150 0x779150
#define ADDR_14CE8D8 0x14ce8d8
#endif
/* ADDRESS: GOLDTL 0x005974e0 */
/* ADDRESS: GOLDDE 0x0057cfa0 */
int d2_SyncProduktionSlotGrid(int ctx, char* panel)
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
	unsigned int* v13;

	register unsigned short* v5;
	unsigned short* v9;
	unsigned int* v6;
	int v8;
	volatile int* v7;
	register int v10;
	int v12;
	short v2;
	char* v3;
	int v12_store;
	_dummy_reg_65 = 0;

	v3 = (unsigned int) panel;

	v12 = 0;
	v13 = (unsigned int*) ADDR_778D4C;
	do {
		v13 += 5;
		v8 = v12 + *(unsigned char*) (v3 + 0x1c) * 4;
		v12 += 1;
		*(v13 - 5) = layoutValues[v8];
	} while ((int) v13 < ADDR_778D9C);

	v5 = gm_QueryEntities(*(unsigned int*) (v3 + 0x14), 1, 5);
_loop_4:
	if (!(v5)) {
		goto _end_4;
	}
	v6 = (unsigned int*) ADDR_778DA0, v10 = 0;
	v12 = *v5;
	while ((int) v6 < ADDR_779120) {
		if (*v6 == (unsigned int) v12) {
			break;
		}
		v6 = &*(v6 + 0xe), v10 += 1;
	}
	if ((int) v6 >= ADDR_779120) {
		goto empty_slot;
	}
	if (v10 >= 0x10) {
	empty_slot:
		v7 = (int*) ADDR_778DA0, v10 = 0;
		while ((int) v7 < ADDR_779120) {
			if (!*v7) {
				break;
			}
			v7 = &*(v7 + 0xe), v10 += 1;
		}
		if (v10 < 0x10) {
			v2 = *(unsigned short*) v3;
			if (v2 == 0x1db || v2 == 0x1dc) {
				v8 = (int) gm_FindSlotById(*(unsigned int*) ((char*) ctx + 0x65), v12);
				if (v8) {
					if (!*(int*) (v8 + 4)) {
						goto next_match;
					}
				}
			}
			v2 = *v5;
			*(unsigned int*) (v10 + ADDR_778DCC) = 0;
			*(unsigned int*) (v10 + ADDR_778DA0) = v2;
			v10 *= 0x38;
			*(unsigned int*) (v10 + ADDR_778DD0) = 0;
			*(unsigned int*) (v10 + ADDR_778DD4) = 0;
		}
	}
	else {
		v10 *= 0x38;
		*(unsigned int*) (v10 + ADDR_778DD0) = gm_GetMsgField(v3, (char*) v5);
	}
next_match:
	v5 = gm_NextEntityQueryMatch();
	goto _loop_4;
_end_4:;

	v13 = (unsigned int*) ADDR_778DD0;
	do {
		v9 = gm_QueryEntities(*(unsigned int*) (v3 + 0x14), 1, 0, *(v13 - 12));
		if (!v9) {
			v13[-12] = 0;
		}
		else {
			v2 = *(unsigned short*) v3;
			if (v2 == 0x1db || v2 == 0x1dc) {
				v8 = (int) gm_FindSlotById(*(unsigned int*) ((char*) ctx + 0x65), *v9);
				if (v8 && *(int*) (v8 + 4)) {
					0 [v13] = gm_GetMsgField(v3, (char*) v9);
					*(v13 + 1) = gm_GetStorageSlotCapacity(v3, *v9);
				}
			}
			else {
				*(v13 - 1) =
					(unsigned int) (gm_GetStorageSlotCapacity(v3, *v9) * ((OBJECT_INSTANCE*) v9)->f_1c.s32) >> 2;
				v13[0] = gm_GetMsgField(v3, (char*) v9);
				*(v13 + 1) = gm_GetStorageSlotCapacity(v3, *v9);
			}
		}
		v13 = &v13[0xe];
	} while ((int) v13 < ADDR_779150);

	if (!CountDisplayCounters() && ((*(unsigned int*) &d2_SelectedEntityUiFlags & 0x200) && *(int*) ADDR_14CE8D8)) {
		v7 = (int*) ADDR_778DC0;
		do {
			if (*v7 != -1) {
				if (!(*v7 == d2_CurrentElementId)) {
					if (0) {
					}
					v8 = v7[-8];
					v10 = (int) gm_QueryEntities(*(volatile unsigned int*) (v3 + 0x14), 1, 0, v8);
					if (!v10) {
						break;
					}
					v12_store = 4 <= *(unsigned int*) (0x1c + v10) ? 0 : *(unsigned int*) (v10 + 0x1c) + 1;
					cm_BeginPacketFieldDelta((void*) v10, *(unsigned int*) (v10 + 2));
					v8 = v10 - *(int*) &cm_PacketDeltaBase + 0x1c;
					cm_AppendCommandSyncField(4, 1, v8, &v12_store);
					cm_SendSetAttribute();
					*(int*) (v10 + 0x1c) = v12_store;
				}
			}
			v7 = &v7[0xe];
		} while ((int) v7 < ADDR_779140);
	}

	v10 &= 0;
	v7 = (int*) ADDR_778DB0;
	do {
		if ((int) v7 >= ADDR_779130) {
			break;
		}
		v8 = *v7;
		if (v8 != -1 && ((D2_CONTROL_TL*) d2_Controls)[v8].kind == 0x41 && d2_GetControlValue(v8)) {
			v10 = 1;
		}
		v7 = &v7[0xe];
	} while (!v10);
	return v10;
}
