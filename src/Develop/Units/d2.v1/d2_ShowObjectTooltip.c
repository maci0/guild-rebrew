#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#if defined(REBREW_GOLD)
typedef struct D2_WIN {
	char pad00[4];
	short left;
	short top;
	short width;
	short height;
	char pad0c[0x26c - 0x0c];
	int slot;
	char pad270[0x3c4 - 0x270];
} D2_WIN;
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#define D2_FORM_WIN0(w) (*(int*) ((char*) d2_FormPageWindows + (w) * 0x2ac))
#define ADDR_7F4CA0 0x770b80
#define ADDR_699058 0x61a328
#define ADDR_699059 0x61a329
#else
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"          /* 0x01040494 */
#define D2_FORM_WIN0(w) (d2_FormPageWindows[(w)].i[0])
#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x576830: paired native operands (D18) */
#define ADDR_7F4CA0 0x79cd40
#define ADDR_699058 0x6435d8
#define ADDR_699059 0x6435d9
#else
#define ADDR_7F4CA0 0x7f4ca0
#define ADDR_699058 0x699058
#define ADDR_699059 0x699059
#endif
#endif
/*
 * Rebuild the trade-goods tooltip list for object a0: item name, weight,
 * quality bar and the "contains" product rows, then place the window.
 */

extern char* g_item_def_table; /* 0x0099ec10 */
extern unsigned char gm_ActiveTownIndex; /* 0x00773d75 */
extern int d2_VisitedBuilding;           /* 0x007746c4 */
extern int d2_InteriorBuilding;           /* 0x007746c8 */
extern int d2_SelectedBuilding;           /* 0x007e2aa0 */

extern char s_6811b0[]; /* "$C" */
extern char s_6a9a28[]; /* "%s$N" */
extern char s_6a9a30[]; /* "%i %s$N" */
extern char s_6a9a38[]; /* "ToolTip\\ToolTip_Objekte_Handelsgut" */
extern char s_6a9a5c[]; /* "ToolTip\\ToolTip_Objekte_Waffen" */

int* gm_LookupWeaponSpec(int);
void d2_PositionControl(int, int, int);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int d2_AddElementToWindow(int, int, int, int);
int io_AppendText(char*, ...);
float eval_ObjektPreis2Credits(int, int);
float gm_GetSeasonPrice(int, unsigned char);
int gm_GetBuildingTechEffect(int, int, int);
int gm_FindBuildingOwner(int);
float gm_CalcBuildingProductivity(int, int, int*);

/* ADDRESS: GOLDTL 0x00590b80 */
/* ADDRESS: GOLDDE 0x00576830 */
int d2_ShowObjectTooltip(int itemId)
{
	int arr[32];
	float quality;
	char* def;
	int* rec;
	int* ent;
	int win;
	int slot;
	int count;
	int i;
	int n;
	int item;
	char* p;
	int v;
	int val;

	rec = gm_LookupWeaponSpec(itemId);
	def = g_item_def_table + itemId * 0x41;
	if (rec != 0 && *rec != 0) {
		win = d2_LoadForm(0, 0, s_6a9a5c);
	}
	else {
		win = d2_LoadForm(0, 0, s_6a9a38);
	}
	d2_CenterDialogWindows(win);
	n = D2_FORM_WIN0(win);
	if (((D2_WIN*) d2_Windows)[n].left + ((D2_WIN*) d2_Windows)[n].width > d2_ViewportWidth - 0x10) {
		d2_PositionControl(
			d2_ViewportWidth - 0x10 - ((D2_WIN*) d2_Windows)[n].width,
			((D2_WIN*) d2_Windows)[n].top,
			((D2_WIN*) d2_Windows)[n].slot
		);
	}
	d2_SetForm(0, 2);
	d2_AddElementToWindow(0, 0, itemId + 0xdf, d2_CurrentWindowId);
	io_AppendText((char*) (itemId * 2 + 0x9a9));
	d2_SetForm(0, 1);
	io_AppendText((char*) (itemId * 2 + 0x9a8));
	d2_SetForm(0, 3);
	if (def[0x40] != 0) {
		io_AppendText((char*) (0x21), (unsigned char) def[0x40]);
	}
	else {
		io_AppendText(
			(char*) (0x1f),
			(int) gm_GetSeasonPrice(itemId, gm_ActiveTownIndex),
			(int) eval_ObjektPreis2Credits(itemId, 100)
		);
	}
	ent = (int*) d2_VisitedBuilding;
	if (ent == 0) {
		ent = (int*) d2_InteriorBuilding;
		if (ent == 0) {
			ent = (int*) d2_SelectedBuilding;
		}
	}
	d2_SetForm(win, 4);
	if (ent == 0) {
		io_AppendText((char*) (0x20), *(int*) (def + 0x22));
	}
	else {
		slot = 0;
		gm_GetBuildingTechEffect((int) ent, 1, 1);
		p = (char*) gm_FindBuildingOwner((int) ent);
		count = ADDR_7F4CA0 - 4;
		for (i = 0x300; i != 0; i--) {
			if (*(int*) (count + 0x170) == (int) ent && count + 4 != (int) p) {
				arr[slot] = *(int*) (count + 8);
				slot++;
			}
			count += 0x21c;
		}
		quality = gm_CalcBuildingProductivity((int) ent, slot, arr);
		p = (char*) gm_FindBuildingOwner((int) ent);
		if (p == 0) {
			p = (char*) (ADDR_7F4CA0 + *(unsigned short*) ((char*) ent + 0x27) * 0x21c);
		}
		io_AppendText(
			(char*) (0x22),
			(int) ((double) *(unsigned int*) (def + 0x22) /
				   ((double) *(unsigned char*) (p + 0x81) * 0.000992063492063492 + quality)),
			*(int*) (def + 0x22)
		);
	}
	d2_SetForm(0, 4);
	io_AppendText((char*) (0x25));
	item = 0x28;
	p = def + 0x26;
	for (i = 4; i != 0; i--) {
		v = *(unsigned short*) p;
		val = *(unsigned short*) (p + 8);
		if (val != 0) {
			d2_AddWindowImage(0, item, val + 0xdf, d2_CurrentWindowId, -2);
			io_AppendText((char*) ((int) s_6a9a30), v, val * 2 + 0x9a8);
			item += 0x16;
		}
		p += 2;
	}
	d2_SetForm(0, 3);
	io_AppendText((char*) (0x26));
	slot = 0;
	n = slot;
	for (i = 0; i < 0x309; i += 0x15) {
		val = slot * 0x16 + 0x28;
		p = (char*) (ADDR_699059 + i);
		for (n = 10; n != 0; n--) {
			if (*(unsigned short*) p == itemId && itemId != 0x1cd) {
				v = *(volatile unsigned char*) (ADDR_699058 + i);
				d2_AddWindowImage(6, val, v + 0x427, d2_CurrentWindowId, -2);
				v = *(volatile unsigned char*) (ADDR_699058 + i);
				io_AppendText((char*) ((int) s_6a9a28), v * 0xe + 0x48e);
				slot++;
				val += 0x16;
			}
			p += 2;
		}
	}
	n = slot;
	i = 0;
	if (def[0] == 0x17 || def[0] == 0x25) {
		if (itemId == 0x225) {
			goto set48;
		}
		if (itemId == 0x226) {
			goto set48;
		}
		if (itemId == 0x227) {
			goto check226;
		}
		if (itemId == 0x293) {
			goto check226;
		}
		if (itemId == 0x294) {
			goto check226;
		}
		if (itemId == 0x295) {
			goto check226;
		}
		goto check1c1;
	check226:
		if (itemId == 0x226) {
			goto set48;
		}
		if (itemId == 0x227) {
			goto set48;
		}
		goto check293;
	set48:
		arr[0] = 0x48;
		arr[1] = 0x49;
		arr[2] = 0x4a;
		i = 3;
		goto extraDone;
	check293:
		if (itemId == 0x293) {
			goto set4e;
		}
		if (itemId == 0x294) {
			goto set4e;
		}
		if (itemId == 0x295) {
			goto set4e;
		}
		goto extraDone;
	set4e:
		arr[0] = 0x4e;
		arr[1] = 0x4f;
		arr[2] = 0x50;
		i = 3;
		goto extraDone;
	check1c1:
		if (itemId == 0x1c1) {
			goto set18;
		}
		if (itemId == 0x1c2) {
			goto set18;
		}
		if (itemId == 0x1c3) {
			goto set18;
		}
		goto check1c7;
	set18:
		arr[0] = 0x18;
		arr[1] = 0x19;
		i = 2;
		goto extraDone;
	check1c7:
		if (itemId == 0x1c7) {
			goto ranges;
		}
		if (itemId == 0x1c4) {
			goto set1e1;
		}
		if (itemId == 0x1c5) {
			goto set1e1;
		}
		if (itemId == 0x1c6) {
			goto set1e1;
		}
		if (itemId == 0x2af) {
			goto set1e1;
		}
		if (itemId == 0x2b0) {
			goto set1e1;
		}
		goto ranges;
	set1e1:
		arr[0] = 0x1e;
		goto set1;
	ranges:
		if ((0x1d0 <= itemId && itemId <= 0x1d2) || (0x1bd <= itemId && itemId <= 0x1c0)) {
			arr[0] = 0x20;
			goto set1;
		}
		else if ((0x1b7 <= itemId && itemId <= 0x1b9) || (0x1ca <= itemId && itemId <= 0x1cc)) {
			arr[0] = 0x1e;
			goto set1;
		}
		else if ((0x1cd <= itemId && itemId <= 0x1cf) || itemId == 0x1ba || (0x1bb <= itemId && itemId <= 0x1bc)) {
			arr[0] = 0x1f;
			goto set1;
		}
		goto extraDone;
	set1:
		i = 1;
	extraDone:;
	}
	count = 0;
	if (i > 0) {
		n = slot + i;
		val = slot * 0x16 + 0x28;
		for (; count < i; count++) {
			item = arr[count];
			d2_AddWindowImage(6, val, item + 0x427, d2_CurrentWindowId, -2);
			io_AppendText((char*) ((int) s_6a9a28), item * 0xe + 0x48e);
			val += 0x16;
		}
	}
	if (itemId == 0x1c1) {
		goto excluded;
	}
	if (itemId == 0x1c2) {
		goto excluded;
	}
	if (itemId == 0x1c3) {
		goto excluded;
	}
	if (itemId == 0x1c7) {
		goto checkdef;
	}
	if (itemId == 0x1c4) {
		goto excluded;
	}
	if (itemId == 0x1c5) {
		goto excluded;
	}
	if (itemId == 0x1c6) {
		goto excluded;
	}
	if (itemId == 0x2af) {
		goto excluded;
	}
	if (itemId != 0x2b0) {
		goto checkdef;
	}
	goto excluded;
excluded:
	if (itemId != 0x1c7) {
		goto done;
	}
checkdef:
	if (def[0] == 0x17 || def[0] == 0x25) {
		d2_AddWindowImage(6, n * 0x16 + 0x28, 0x444, d2_CurrentWindowId, -2);
		io_AppendText((char*) ((int) s_6a9a28), 0x624);
		n++;
	}
done:
	if (n == 0) {
		io_AppendText((char*) ((int) s_6811b0));
	}
	return win;
}
