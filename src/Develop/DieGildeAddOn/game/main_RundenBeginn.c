#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/net/net.h"
extern unsigned char g_85a0a2[];
extern char str_empty[];
extern int gm_TurnTickCounter;
extern char gm_SlotTableKindView[];
/* Round-begin HUD refresh: walks the entity slot table and attaches the role,
 * action, office and building icons of each visible entity. */

int gm_IsLocalSimEntity(void* slot);
int gm_GetEntityTableEntry(void* slot);
int gm_CheckStatLevel(int id, int index);
int gm_GetOppositeStatIndex(int kind);
int he_RegisterApEvent(int id, char* text, int kind, int arg);
int gm_HasActiveSpecialObject(void* slot, int key);
void cm_RequestChangeBits(int entityId, int offset, int size, int setMask, int clearMask);
void gm_BuildDealSummary(int id, char* out);
int gm_GetBuildingTechEffect(int building, int kind, int flag);
void* gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int filter_argument);
void* gm_FindNextFilteredEntity(void);
int he_SumEventValuesForSubject(int id);
void io_FormatTextBuffer(char* buf, int id, ...);
int sprintf(char* out, char* fmt, ...);

/* ADDRESS: GOLDTL 0x0053fc80 */
/* ADDRESS: GOLDDETL 0x00526790 */
/* ADDRESS: GOLDDE 0x00538140 */
void main_RundenBeginn(void)
{
	char bufA[256];
	char bufB[256];
	char bufC[256];
	char bufD[256];
	char bufE[256];
	char bufF[512];
	char bufG[512];
	char bufH[512];
	char disp[544];
	char* p;
	char* slot;
	char* slot2;
	int n;
	int i;
	int value;
	int eventValue;
	int tmp;

	bufA[0] = *(char*) &str_empty;
	for (i = 1; i < 0x100; i++) {
		bufA[i] = 0;
	}
	nt_FormatPacketStats();
	nt_ResetPacketStats();
	sprintf(bufA, "main_RundenBeginn(): init round no %i", *&gm_TurnTickCounter);
	slot2 = (char*) &gm_SlotTableKindView;
	do {
		if (*(unsigned short*) (slot2 - 2) == 0xffff) {
			goto next;
		}
		slot = slot2 - 2;
		if (*(unsigned char*) slot2 < 1 || *(unsigned char*) slot2 > 8) {
			goto next;
		}
		if (*&nt_ClientSocket != -1) {
			if (gm_IsLocalSimEntity(slot) == 0) {
				goto next;
			}
			if (*&nt_ClientSocket != -1 && *(unsigned char*) slot2 == 7) {
				goto next;
			}
		}
		if (*(unsigned char*) slot2 == 6 || *(unsigned char*) slot2 == 5) {
			value = gm_GetEntityTableEntry(slot);
			n = 0;
			do {
				i = gm_CheckStatLevel(*(unsigned short*) slot, n);
				if (gm_GetOppositeStatIndex(i) == 6) {
					io_FormatTextBuffer(bufF, 0x15c5, *(unsigned char*) (n + 0x74 + value) + 0x130);
					p = (char*) he_RegisterApEvent(*(unsigned short*) slot, bufF, 1, 0);
					if (p) {
						*p -= 1;
					}
				}
				n++;
			} while (n < 0x11);
		}
		if (gm_HasActiveSpecialObject(slot, 0x2c1) != 0) {
			io_FormatTextBuffer(bufE, 0x2052, 0xf2a);
			p = (char*) he_RegisterApEvent(*(unsigned short*) slot, bufE, 6, 0);
			if (p) {
				*p -= 1;
			}
		}
		if (gm_HasActiveSpecialObject(slot, 0x15b) != 0) {
			io_FormatTextBuffer(bufD, 0x2052, 0xc5e);
			p = (char*) he_RegisterApEvent(*(unsigned short*) slot, bufD, 1, 0);
			if (p) {
				*p -= 1;
			}
		}
		value = gm_HasActiveSpecialObject(slot, 0x2c4) != 0;
		if (*(int*) (slot + 0x1cc) & 0x100000) {
			if (value == 0) {
				io_FormatTextBuffer(bufC, 0x2054, 0xf18);
				p = (char*) he_RegisterApEvent(*(unsigned short*) slot, bufC, -3, 0);
				if (p) {
					*p -= 1;
				}
			}
			cm_RequestChangeBits(*(int*) (slot + 4), 0x1cc, 4, 0, 0x100000);
		}
		if (*(int*) (slot + 0x1cc) & 0x200000) {
			if (value == 0) {
				io_FormatTextBuffer(bufB, 0x2054, 0xf2c);
				p = (char*) he_RegisterApEvent(*(unsigned short*) slot, bufB, -8, 0);
				if (p) {
					*p -= 1;
				}
			}
			cm_RequestChangeBits(*(int*) (slot + 4), 0x1cc, 4, 0, 0x200000);
		}
		gm_BuildDealSummary(*(unsigned short*) slot, disp);
		if (*(int*) (slot + 0x170) != 0) {
			value = gm_GetBuildingTechEffect(*(int*) (slot + 0x170), 3, 1);
			if (value != 0) {
				io_FormatTextBuffer(bufH, 0x2053, *(int*) (slot + 0x170));
				p = (char*) he_RegisterApEvent(*(unsigned short*) slot, bufH, value, 0);
				if (p) {
					*p -= 1;
				}
			}
		}
		p = (char*) gm_StartFilteredEntitySearch(2, 4, *(unsigned short*) slot, 5, 5);
		while (p != 0) {
			eventValue = gm_GetBuildingTechEffect((int) p, 3, 1);
			if (eventValue != 0) {
				io_FormatTextBuffer(bufG, 0x3fd7, p);
				n = he_RegisterApEvent(*(unsigned short*) slot, bufG, eventValue, 0);
				if (n != 0) {
					*(char*) n -= 1;
				}
			}
			p = gm_FindNextFilteredEntity();
		}
		tmp = *(int*) (disp + 0x31) + 4;
		tmp += he_SumEventValuesForSubject(*(unsigned short*) slot);
		cm_RequestModifyHealth(*(int*) (slot + 4), tmp);
	next:
		slot2 += 0x21c;
	} while ((int) slot2 < (int) &g_85a0a2);
}
