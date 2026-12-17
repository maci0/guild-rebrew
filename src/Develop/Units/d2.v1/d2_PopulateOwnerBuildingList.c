/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

typedef struct {
	char pad0[0x5c];
	int x5c;
	char pad60[0x170];
	int x1d0;
	char pad1d4[0x11c];
	char* x2f0;
} Slot;
/* SIZE 0x2f4 */

#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern char s_6ac948[];
extern char s_68be7c[];

char* gm_StartFilteredEntitySearch(int, int, int);
char* gm_AddObjekt(void);
char* gm_FindNextFilteredEntity(void);
int gm_CalculateGebaeudeValue(char*, int);
#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short, short, int, int);
#else
int d2_AddElementToWindow(int, int, int, int);
#endif
void io_FormatTextBuffer(char*, char*, ...);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x005ab2b0 */
int d2_PopulateOwnerBuildingList(unsigned short* who, int n, int* arr)
{
	int cnt;
	int flag;
	char buf[0x100];
	char* e;
	int v;
	int h;

	flag = 0;
	if (n > 0 && arr != 0) {
		flag = 1;
		memset(arr, 0xff, n * 4);
	}
	h = 0;
	cnt = 0;
	for (e = gm_StartFilteredEntitySearch(1, 4, *who); e != 0; e = gm_FindNextFilteredEntity()) {
		if (e[0x5a] & 1) {
			continue;
		}
		v = gm_CalculateGebaeudeValue(e, e[0x5c]);
		h = d2_AddElementToWindow(0x20, cnt * 0x40, (unsigned char) e[0] + 0x427, d2_CurrentWindowId);
		io_FormatTextBuffer(buf, s_6ac948, e);
		d2_ShowTxt(0x80, cnt * 0x40, buf, d2_CurrentWindowId);
		io_FormatTextBuffer(buf, s_68be7c, v);
		d2_ShowTxt(0x80, cnt * 0x40 + 0x1b, buf, d2_CurrentWindowId);
		if (flag == 1 && cnt < n) {
#if defined(REBREW_GOLD)
			((D2_CONTROL_GOLD*) d2_Controls)[h].value_04c = 1;
			((D2_CONTROL_GOLD*) d2_Controls)[h].flags_1c0 = 3;
			*(char**) ((D2_CONTROL_GOLD*) d2_Controls)[h].unknown_2e8 = e;
#else
			((D2_CONTROL_TL*) d2_Controls)[h].value_05c = 1;
			((D2_CONTROL_TL*) d2_Controls)[h].flags_1d0 = 3;
			((D2_CONTROL_TL*) d2_Controls)[h].associated_object = e;
#endif
			arr[cnt] = h;
		}
		cnt++;
	}
	return cnt;
}
