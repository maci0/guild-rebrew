/* clang-format off */
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
extern char* lpObjektePROT;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_win.h"
/* clang-format on */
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
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */
#define D2_FORM_STRIDE 684
#else
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */
#define D2_FORM_STRIDE 700
#endif
extern D2_FORM_RECORD d2_Forms[];
extern Win_1015f40 d2_Windows[0x60];
extern char* d2_SelectedBuilding;

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
#if defined(REBREW_GOLD)
void d2_MoveElement(short, short, int);
#define d2_PositionControl d2_MoveElement
#else
void d2_PositionControl(int, int, int);
#endif
void d2_SetForm(int, int);
void d2_AddElementToWindow(int, int, int, int);
int io_AppendText(char*, ...);
double eval_ObjektPreis2Credits(int, int);

/* ADDRESS: GOLDDETL 0x00576e40 */
/* ADDRESS: GOLDDE 0x00588950 */
int d2_OpenObjektUpgradeTooltip(int id)
{
	int dlg;
	D2_WIN* p;
	char* rec;
	unsigned char* sel;
	char* r;
	int k;
	int a;
	int b;
	float f;

	if ((*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[id].kind) == 0x1d) {
		return -1;
	}
	dlg = d2_LoadForm(0, 0, "ToolTip\\ToolTip_Objekte_Upgrades");
	d2_CenterDialogWindows(dlg);
	p = &((D2_WIN*) d2_Windows)[*(int*) (((char*) d2_Forms) + dlg * D2_FORM_STRIDE + 4)];
	if (p->left + p->width > d2_ViewportWidth - 16) {
		d2_PositionControl(d2_ViewportWidth - p->width - 16, p->top, p->slot);
	}
	d2_SetForm(0, 2);
	d2_AddElementToWindow(0, 0, id + 0xdf, d2_CurrentWindowId);
	io_AppendText((char*) (id * 2 + 0x9a9));
	d2_SetForm(0, 1);
	io_AppendText((char*) (id * 2 + 0x9a8));
	rec = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[id]);
	d2_SetForm(0, 3);
	if (rec[0x40] != 0) {
		io_AppendText((char*) (0x21), (unsigned char) rec[0x40]);
	}
	else {
		f = (gm_DifficultyLevel * 0.25 + 0.5);
		io_AppendText((char*) (0x23), (int) (eval_ObjektPreis2Credits(id, 100) * f));
	}
	io_AppendText((char*) (0x20), *(int*) (rec + 0x22));
	sel = ((unsigned char*) d2_VisitedBuilding);
	if (sel == 0) {
		sel = d2_InteriorBuilding;
	}
	if (sel == 0) {
		sel = ((unsigned char*) d2_SelectedBuilding);
	}
	if (sel != 0 && rec[0] != 2 && rec[0] != 6) {
		r = (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*sel];
		for (k = 0; k < 64; k++) {
			if ((((BUILDING_PROTOTYPE*) r)->components[k] & 0x7fff) == id) {
				a = ((BUILDING_PROTOTYPE*) r)->component_kind[k];
				b = ((BUILDING_PROTOTYPE*) r)->component_value[k];
				if (a != 0 && a != -1 && a != 0xff) {
					io_AppendText((char*) (0x24));
					if (a == 3) {
						io_AppendText((char*) ((int) "+%a %s$N"), b, 0xf9e);
					}
					else if (a == 0x24) {
						io_AppendText((char*) ((int) "+%i %s$N"), b, 0xfe0);
					}
					else {
						io_AppendText((char*) ((int) "%i%% %s$N"), b, a * 2 + 0xf98);
					}
				}
				break;
			}
		}
	}
	return dlg;
}
