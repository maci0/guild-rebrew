#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern unsigned int d2_SelectedEntityUiFlags;
extern unsigned char gm_ActiveTownIndex;
extern char* lpGebaeudePROT;
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* Private layout views inferred from native accesses; they allocate no
 * storage and are visible only to this translation unit. */

/* SIZE 0x38 */
typedef struct {
	int item_type_id;
	int f04;
	int x;
	int y;
	int icon;
	int icon2;
	int text1;
	int text2;
	int title;
	int obj;
	int f28;
	int f2c;
	int item_quantity;
	int storage_capacity;
} PRODUKTION_SLOT_ROW;

#include "Develop/Units/d2.v1/d2_win.h"

/* g_1038144 is the page index table; g_1015f40 the window pool. */
extern int d2_FormPageWindows[];
extern char d2_Windows[];
extern int d2_ObjektNameTable[];
extern char* g_14b52c0;

int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
int d2_AddWindowField(int, int, int, int, int);
#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short, short, int, int);
#else
int d2_AddElementToWindow(int, int, int, int);
#endif
void d2_SetForm(int, int);
void d2_SetElementFont(int, int);
void d2_CloseWindow(int);
void d2_SetLabelText(int, char*);
#if defined(REBREW_GOLD)
int d2_ShowTxt(short, short, char*, int);
#else
int d2_ShowTxt(int, int, char*, int);
#endif
float gm_GetSeasonPrice(int, unsigned char);
void d2_FormatCurrencyString(int, unsigned char, char*);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);
int d2_GetControlValue(int);
void d2_SetElementValue(int, ...);
#if defined(REBREW_GOLD)
void d2_PositionControl(short, short, int);
#else
void d2_PositionControl(int, int, int);
#endif
int sprintf(char*, const char*, ...);
#include "Develop/Units/d2.v1/d2_gui.h"
#if defined(REBREW_GOLD)
int d2_AddWindowValueGauge(
	int x,
	int y,
	int barLength,
	int value,
	int maxValue,
	int resourceId,
	int flags,
	int windowId
);
void d2_SetElementFont(int, int);
void d2_PositionControl(short, short, int);
#define D2_WIN_TYPE GuiWin
#define D2_WIN_LEFT(w) ((w)->x)
#define D2_WIN_TOP(w) ((w)->y)
#define D2_FORM_PAGE_IDX(d, f) ((d) * 171 + (f))
#define D2_WIN_SLOT_ID(obj) (*(int*) (d2_Windows + (obj) * 0x3c4 + 0x26c))
#define D2_ADD_VALUE_GAUGE d2_AddWindowValueGauge
#define D2_SET_ELEM_FONT d2_SetElementFont
#define D2_POS_CONTROL d2_PositionControl
#define D2_DESTROY_ELEM d2_DestroyElement
#define D2_CTL_V05C(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].value_04c)
#define D2_CTL_WIDTH(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].width)
#define D2_CTL_FONT(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].font)
#define D2_CTL_V070(i) (*(int*) &((D2_CONTROL_GOLD*) (d2_Controls))[(i)].unk_060[0])
#define D2_CTL_V060(i) (*(int*) &((D2_CONTROL_GOLD*) (d2_Controls))[(i)].unk_050[0])
#define D2_CTL_V1F4_REAL(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].value_1e4.real)
#define D2_CTL_V1F4_BITS(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].value_1e4.bits)
#define D2_CTL_FLAGS1D0(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].flags_1c0)
#define D2_CTL_V1DC(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].value_1cc)
#define D2_CTL_V1E0(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].value_1d0)
#define D2_CTL_NAME(i) ((char*) &((D2_CONTROL_GOLD*) d2_Controls)[(i)] + 0xbc)
#else
#define D2_WIN_TYPE D2_WIN
#define D2_WIN_LEFT(w) ((w)->left)
#define D2_WIN_TOP(w) ((w)->top)
#define D2_FORM_PAGE_IDX(d, f) ((d) * 175 + (f))
#define D2_WIN_SLOT_ID(obj) (*(int*) (d2_Windows + (obj) * 0x3cc + 0x27c))
#define D2_ADD_VALUE_GAUGE d2_AddWindowValueGauge
#define D2_SET_ELEM_FONT d2_SetElementFont
#define D2_POS_CONTROL d2_PositionControl
#define D2_DESTROY_ELEM d2_DestroyElement
#define D2_CTL_V05C(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_05c)
#define D2_CTL_WIDTH(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].width)
#define D2_CTL_FONT(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].font)
#define D2_CTL_V070(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_070)
#define D2_CTL_V060(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_060)
#define D2_CTL_V1F4_REAL(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_1f4.real)
#define D2_CTL_V1F4_BITS(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_1f4.bits)
#define D2_CTL_FLAGS1D0(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].flags_1d0)
#define D2_CTL_V1DC(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_1dc)
#define D2_CTL_V1E0(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_1e0)
#define D2_CTL_NAME(i) ((char*) &((D2_CONTROL_TL*) d2_Controls)[(i)] + 0xcc)
#endif
/* ADDRESS: GOLDTL 0x00596d70 */
/* ADDRESS: GOLDDE 0x0058e6a0 */
/* ADDRESS: GOLDDETL 0x0057c830 */
/* ADDRESS: GOLD 0x0058e780 */
void d2_UpdateProduktionSlotTile(int dialog, int form, void* rArg, int makeIcon, unsigned char flags, unsigned char* p)
{
	PRODUKTION_SLOT_ROW* r = (PRODUKTION_SLOT_ROW*) rArg;
	D2_WIN_TYPE* w;
	char text[0x20];
	HE_ACTION_RECORD* obj;
	double f;
	int v;
	int n;
	char* proto;

	d2_SetForm(dialog, form);
	w = &((D2_WIN_TYPE*) d2_Windows)[d2_FormPageWindows[D2_FORM_PAGE_IDX(dialog, form)]];
	if (r->item_type_id != 0) {
		if (r->title == -1) {
			r->title = D2_ADD_VALUE_GAUGE(r->x + 6, r->y, 0x30, 0, 100, 0x6a, 0x3d, d2_CurrentWindowId);
		}
		if (r->icon == -1) {
			if (makeIcon) {
				v = 0x8a;
				if (d2_SelectedEntityUiFlags & 0x200) {
					v = 0xca;
				}
				r->icon = d2_AddWindowField(r->x + 0xf, r->y + 6, r->item_type_id + 0xdf, v, d2_CurrentWindowId);
				D2_SET_ELEM_FONT(r->icon, 0x54);
			}
			else {
				r->icon = d2_AddElementToWindow(r->x + 0xf, r->y + 6, r->item_type_id + 0xdf, d2_CurrentWindowId);
				D2_CTL_V05C(r->icon) = 1;
			}
		}
		if (r->icon2 == -1) {
			if (flags & 1) {
				r->icon2 = d2_AddElementToWindow(r->x + 0xf, r->y + 0x3a, 0x747, d2_CurrentWindowId);
			}
			else if (flags & 2) {
				r->icon2 = d2_AddElementToWindow(r->x + 0xf, r->y + 0x3a, 0x746, d2_CurrentWindowId);
			}
		}
		if (flags & 2) {
			proto = (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*p];
			if (*p == 0x47) {
				f = gm_GetSeasonPrice(r->item_type_id, p[0x65]);
			}
			else if (*proto == '\n') {
				f = gm_GetSeasonPrice(r->item_type_id, gm_ActiveTownIndex) * 1.1;
			}
			else {
				f = gm_GetSeasonPrice(r->item_type_id, gm_ActiveTownIndex) * *(float*) (p + 0x49);
			}
			d2_FormatCurrencyString(f, gm_ActiveTownIndex, text);
			if (r->text1 == -1) {
				r->text1 = d2_ShowTxt(r->x + 0x10, r->y + 0x40, text, d2_CurrentWindowId);
			}
			else {
				d2_SetLabelText(r->text1, text);
			}
			D2_CTL_WIDTH(r->text1) = 0x2d;
			D2_CTL_FONT(r->text1) = 0x54;
			D2_CTL_V070(r->text1) = 1;
		}
		if (flags & 1) {
			if (*p == 0x47) {
				f = gm_GetSeasonPrice(r->item_type_id, p[0x65]);
			}
			else {
				f = gm_GetSeasonPrice(r->item_type_id, gm_ActiveTownIndex) * 0.9;
			}
			d2_FormatCurrencyString(f, gm_ActiveTownIndex, text);
			if (r->text2 == -1) {
				r->text2 = d2_ShowTxt(r->x + 0x10, r->y + 0x49, text, d2_CurrentWindowId);
			}
			else {
				d2_SetLabelText(r->text2, text);
			}
			D2_CTL_WIDTH(r->text2) = 0x2d;
			D2_CTL_FONT(r->text2) = 0x54;
			D2_CTL_V070(r->text2) = 1;
		}
		obj = he_StartHandlungSearch(2, 0, 4, 3, *(unsigned int*) (p + 1));
		while (obj != 0) {
			if (obj->f_ac.u16 == r->item_type_id) {
				break;
			}
			obj = he_fn_Handlung();
		}
		if (obj == 0) {
			obj = he_StartHandlungSearch(2, 0, 3, 3, *(unsigned int*) (p + 1));
			while (obj != 0) {
				if (obj->f_ac.u16 == r->item_type_id) {
					break;
				}
				obj = he_fn_Handlung();
			}
		}
		if (obj != 0 && (obj->f_14 != 0 || obj->f_18 != 0)) {
			if (obj->kind.c == 4) {
				f = obj->f_b4.f32 / *(float*) (((char*) obj) + 0xb8);
				D2_CTL_V1F4_REAL(r->icon) = 1.0 - f;
			}
			else if (obj->kind.c == 3) {
				f = obj->f_b0 / obj->f_b4.f32;
				D2_CTL_V1F4_REAL(r->icon) = 1.0 - f;
			}
		}
		else if (r->icon != -1) {
			D2_CTL_V1F4_BITS(r->icon) = 0;
		}
		if (makeIcon) {
			v = d2_GetControlValue(r->icon);
			if (v > r->item_quantity) {
				v = r->item_quantity;
			}
			n = r->item_quantity;
			if (!(d2_SelectedEntityUiFlags & 0x200)) {
				n -= r->f2c;
			}
			d2_SetElementValue(r->icon, 0, n < 0 ? 0 : n, v);
			if (r->item_quantity) {
				D2_CTL_V060(r->icon) = 0;
			}
			else {
				D2_CTL_V060(r->icon) = 1;
			}
			n = r->storage_capacity;
			v = d2_GetControlValue(r->icon);
			d2_SetElementValue(r->title, 0, n, r->item_quantity - (v < 0 ? 0 : v), r->f2c);
		}
		else {
			if (r->item_quantity) {
				D2_CTL_V060(r->icon) = 0;
			}
			else {
				D2_CTL_V060(r->icon) = 1;
			}
			d2_SetElementValue(r->title, 0, r->storage_capacity, r->item_quantity, r->f2c);
		}
		D2_CTL_FLAGS1D0(r->icon) = 0x22;
		D2_CTL_V1DC(r->icon) = 4;
		D2_CTL_V1E0(r->icon) = 0;
		sprintf(
			D2_CTL_NAME(r->icon),
			"%s~ %li %s",
			((unsigned int*) d2_ObjektNameTable)[r->item_type_id * 2],
			r->item_quantity,
			g_14b52c0
		);
		if (r->icon >= 0) {
			D2_POS_CONTROL(D2_WIN_LEFT(w) + r->x + 0xf, D2_WIN_TOP(w) + r->y + 6, r->icon);
		}
		if (r->icon2 >= 0) {
			D2_POS_CONTROL(D2_WIN_LEFT(w) + r->x + 0xf, D2_WIN_TOP(w) + r->y + 0x3a, r->icon2);
		}
		if (r->text1 >= 0) {
			D2_POS_CONTROL(D2_WIN_LEFT(w) + r->x + 0x12, D2_WIN_TOP(w) + r->y + 0x3f, r->text1);
		}
		if (r->text2 >= 0) {
			D2_POS_CONTROL(D2_WIN_LEFT(w) + r->x + 0x12, D2_WIN_TOP(w) + r->y + 0x49, r->text2);
		}
		if (r->title >= 0) {
			D2_POS_CONTROL(D2_WIN_LEFT(w) + r->x + 6, D2_WIN_TOP(w) + r->y, r->title);
		}
		if (r->obj >= 0) {
			D2_POS_CONTROL(D2_WIN_LEFT(w) + r->x + 0xf, D2_WIN_TOP(w) + r->y + 6, D2_WIN_SLOT_ID(r->obj));
		}
		return;
	}
	if (r->icon != -1) {
		D2_DESTROY_ELEM(r->icon);
		r->icon = -1;
	}
	if (r->icon2 != -1) {
		D2_DESTROY_ELEM(r->icon2);
		r->icon2 = -1;
	}
	if (r->text1 != -1) {
		D2_DESTROY_ELEM(r->text1);
		r->text1 = -1;
	}
	if (r->text2 != -1) {
		D2_DESTROY_ELEM(r->text2);
		r->text2 = -1;
	}
	if (r->title != -1) {
		D2_DESTROY_ELEM(r->title);
		r->title = -1;
	}
	if (r->obj != -1) {
		d2_CloseWindow(r->obj);
		r->obj = -1;
	}
}
