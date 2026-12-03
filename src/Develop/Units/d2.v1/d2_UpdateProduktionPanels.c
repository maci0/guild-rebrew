#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
/* Panel table entry. The 0x58 entry stride comes from the entry addressing in
 * this body (index * 0x58). The named fields are the offsets this body reads
 * or writes; bytes that no access reaches stay padding. */
typedef struct
{
	int x0;
	int a[4];
	char pad14[0x24 - 0x14];
	int x24;
	int x28;
	int c[4];
	int d[4];
	int x4c;
	char pad50[0x58 - 0x50];
} Panel;

extern char d2_ProductionPanels[];
extern char* d2_VisitedBuilding;
extern unsigned char* d2_InteriorBuilding;
extern char* d2_Controls;
extern char* lpObjektePROT;
extern int d2_CurrentWindowId;
extern char gm_GameTime[];

int __cdecl d2_SetForm(int k, int i);
int __cdecl gm_CollectBuildingStock(char* o, void* out, int producers);
int __cdecl d2_CreateChildWindow(int x, int y, int cx, int cy, int a5, int win);
int __cdecl d2_AddElementToWindow(int x, int y, int a3, int win);
int __cdecl d2_AddWindowImage(int x, int y, int a3, int win, int a5);
void __cdecl d2_DestroyElement(int id);
int __cdecl gm_GetElapsedMinutes(void* a, void* b);
void* __cdecl he_StartHandlungSearch(int n, ...);
void* __cdecl he_fn_Handlung(void);
int __cdecl io_AppendText(char*, ...);
#include "Develop/Units/d2.v1/d2_gui.h"
#if defined(REBREW_GOLD)
void __cdecl d2_DestroyGuiElement(int id);
#define D2_WIN_FONT(w) (*(short*) (0xf8f39c + (w) * 0x3c4))
#define D2_CTL_V05C(i) (((D2_CONTROL_GOLD*) (g_00f8f080))[(i)].value_04c)
#define D2_CTL_V1E4(i) (((D2_CONTROL_GOLD*) (g_00f8f080))[(i)].value_1d4)
#define D2_CTL_V1E8(i) (((D2_CONTROL_GOLD*) (g_00f8f080))[(i)].value_1d8)
#define D2_CTL_V1EC(i) (((D2_CONTROL_GOLD*) (g_00f8f080))[(i)].value_1dc)
#define D2_CTL_V1F4(i) (((D2_CONTROL_GOLD*) (g_00f8f080))[(i)].value_1e4.real)
#define D2_DESTROY_ELEM d2_DestroyGuiElement
#else
#define D2_WIN_FONT(w) (*(int*) (0x10161cc + (w) * 0x3cc))
#define D2_CTL_V05C(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_05c)
#define D2_CTL_V1E4(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_1e4)
#define D2_CTL_V1E8(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_1e8)
#define D2_CTL_V1EC(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_1ec)
#define D2_CTL_V1F4(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_1f4.real)
#define D2_DESTROY_ELEM d2_DestroyElement
#endif
/* ADDRESS: GOLDTL 0x00594de0 */
/* ADDRESS: GOLDDE 0x0057a8a0 */
void __cdecl d2_UpdateProduktionPanels(int formIdArg, int formTabArg, int panelCountArg)
{
	Panel* p;
	int stock[0xb8 / 4];
	unsigned char* obj;
	void* row;
	int i;
	int k;
	int y;
	int n;
	int status;
	int off;
	int span;
	int w;
	int t1;
	int t2;

	/* List record buffer: gm_CollectBuildingStock fills 0xb8 bytes. Only the count at
	 * +4, the item ids at +0x48 and the values at +0x68 are read here. */
	obj = 0;
	if (d2_VisitedBuilding != 0) {
		obj = (unsigned char*) d2_VisitedBuilding;
	} else if (d2_InteriorBuilding != 0) {
		obj = d2_InteriorBuilding;
	}
	d2_SetForm(formIdArg, 0);
	d2_SetForm(formIdArg, formTabArg);
	gm_CollectBuildingStock((char*) obj, stock, 1);

	for (i = 0; i < panelCountArg; i++) {
		p = (Panel*) (d2_ProductionPanels + i * 0x58);
		if (p->c[1] < 0) {
			w = d2_CreateChildWindow(p->x24, p->x28, 0xcd, 0x57, 0x10, d2_CurrentWindowId);
			p->c[1] = w;
			D2_WIN_FONT(w) = 0x54;
			d2_AddElementToWindow(0, 0, 0x749, w);
			if (i == 0) {
				((Panel*) d2_ProductionPanels)->c[2] = d2_AddElementToWindow(0xd, 5, 0x74a, ((Panel*) d2_ProductionPanels)->c[1]);
			} else {
				p->c[2] = d2_AddElementToWindow(0xd, 5, p->x0 + 0xdf, p->c[1]);
			}
			D2_CTL_V05C(p->c[2]) = 1;
			D2_CTL_V1E8(p->c[2]) = -1;
			D2_CTL_V1EC(p->c[2]) = -1;
			for (y = 0x11, k = 0; y < 0xd5; y += 0x31, k++) {
				if (p->a[k] != 0) {
					w = d2_AddWindowImage(y, 0x3a, p->a[k] + 0xdf, p->c[1], -2);
					p->d[k] = w;
					D2_CTL_V05C(w) = 1;
					D2_CTL_V1E8(w) = -1;
					D2_CTL_V1EC(w) = -1;
				}
			}
			w = d2_CreateChildWindow(0x43, 4, 0x88, 0x32, 0x10, p->c[1]);
			p->x4c = w;
			D2_WIN_FONT(w) = 0x54;
		}

		status = 0;
		off = 0x26;
		for (k = 0; k < 4; k++, off += 2) {
			if (p->a[k] == 0) {
				continue;
			}
			for (n = 0; n < stock[1]; n++) {
				if ((int) *(unsigned short*) ((unsigned char*) stock + 0x48 + n * 2) == p->a[k]) {
					break;
				}
			}
			if (n >= stock[1]) {
				status = 2;
				D2_CTL_V1E4(p->d[k]) = 0x74f;
			} else {
				if (!((int) *(unsigned short*) (((char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[p->x0]) + off) <= *(int*) ((unsigned char*) stock + 0x68 + n * 4))) {
					D2_CTL_V1E4(p->d[k]) = 0x74e;
					if (status <= 1) {
						status = 1;
					}
				} else {
					D2_CTL_V1E4(p->d[k]) = 0x74d;
				}
			}
		}
		D2_CTL_V1E4(p->c[2]) = status + 0x750;

		span = 0;
		if (i == 0) {
			row = he_StartHandlungSearch(2, 0, 9, 3, *(int*) (obj + 1));
		} else {
			row = he_StartHandlungSearch(2, 0, 8, 3, *(int*) (obj + 1));
			while (row != 0 && (int) *(unsigned short*) ((char*) row + 0xac) != p->x0) {
				row = he_fn_Handlung();
			}
		}
		if (row != 0 && (*(int*) ((char*) row + 0x14) != 0 || *(int*) ((char*) row + 0x18) != 0)) {
			if (p->c[3] < 0) {
				p->c[3] = d2_AddElementToWindow(0xd, 5, 0x4fd, p->c[1]);
			}
			span = *(int*) ((char*) row + 0x18) + *(int*) ((char*) row + 0x14);
			t1 = gm_GetElapsedMinutes(((char*) row + 0x44), ((char*) row + 0x52));
			t2 = gm_GetElapsedMinutes(((char*) row + 0x44), gm_GameTime);
			D2_CTL_V1F4(p->c[2]) = (float) t2 / (float) t1;
		} else {
			if (p->c[3] != -1) {
				D2_DESTROY_ELEM(p->c[3]);
				p->c[3] = -1;
			}
			if (p->c[2] != -1) {
				D2_CTL_V1F4(p->c[2]) = 0.0f;
			}
		}

		if (i == 0) {
			d2_CurrentWindowId = p->x4c;
			io_AppendText((char*) (0xc8), span, 0x51e);
		} else {
			d2_CurrentWindowId = p->x4c;
			io_AppendText((char*) (0xc9), span, 0x51e, p->x0 * 2 + 0x9a8);
		}
		d2_SetForm(formIdArg, formTabArg);
	}

	/* Tear down the remaining entries. The reference stops when the c[1]
	 * field address reaches 0x779710, which is 16 entries of 0x58 from
	 * 0x779160, so the index bound is 16. */
	if (i < 0x10) {
		for (k = i; k < 0x10; k++) {
			p = (Panel*) (d2_ProductionPanels + k * 0x58);
			if (p->c[1] >= 0) {
				p->c[0] = -1;
				D2_DESTROY_ELEM(p->c[1]);
				p->c[1] = -1;
				p->c[2] = -1;
				p->c[3] = -1;
				p->d[0] = -1;
				p->d[1] = -1;
				p->d[2] = -1;
				p->d[3] = -1;
				p->x4c = -1;
			}
		}
	}
}
