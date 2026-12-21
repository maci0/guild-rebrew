#if defined(REBREW_GOLD)
extern int d2_CurrentWindowId;
extern char* d2_FileObjTable;
extern char* d2_CurrentWindow;
extern int io_RightButtonReleased;
extern int d2_DialogCloseRequested;

void* memset(void*, int, unsigned int);
void* d2_LoadForm(short x, short y, char* name);
void d2_CenterTopLevelWindows(void* k);
int d2_SetForm(void* k, int i);
void d2_UpdateWindowSpriteBounds(int index);
void d2_SetOverlayAnimation(int unused_arg, int resource_id);
int gm_LookupEntityRecordById(int);
int d2_ClearWindowChildren(int win, int keep);
int io_AppendText(int format_selector, ...);
int d2_BuildPersonStatusDesc(void* s);
void d2_DrawPersonCard(int, int, int, int, void*, int);
int main_RunFrameLoop(void (*handler_fn)(int, int*), unsigned int flags);
void d2_FreeWindowSlot(void* index);

typedef struct PersonCard {
	int entity;
	int unknown_04[3];
	int x;
	int y;
	int unknown_18[6];
	int active;
	int unknown_34;
} PersonCard;

/* ADDRESS: GOLD 0x00598c60 */
/* ADDRESS: GOLDDE 0x00598b80 */
void d2_RunStammtischDialog(int gebaeude, int* objekt)
{
	int changed;
	void* dlg;
	int* src;
	PersonCard sel[4];
	PersonCard* p;
	register int n;
	register int* q;
	int ent;
	int i;

	memset(sel, 0, sizeof(sel));
	dlg = d2_LoadForm(0, 0, "locations\\Wirtshaus\\Stammtisch");
	d2_CenterTopLevelWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_UpdateWindowSpriteBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	src = objekt + 7;
	do {
		q = src;
		n = 0;
		changed = 0;
		p = sel;
		i = 4;
		do {
			ent = gm_LookupEntityRecordById(*q);
			if (ent != p->entity) {
				changed = 1;
			}
			if (ent != 0) {
				p->entity = ent;
				n++;
				p++;
			}
			q++;
		} while (--i);
		if (n < 4) {
			p = &sel[n];
			i = 4 - n;
			do {
				p->entity = 0;
				p++;
			} while (--i);
		}
		if (changed) {
			d2_SetForm(dlg, 1);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText(0x188c, gebaeude);
			if (n == 0) {
				io_AppendText(0x188e);
			}
			else {
				int width = *(short*) (d2_CurrentWindow + 8) - *(short*) (d2_FileObjTable + 0x1ebd8) * 2;
				int remainder_half;
				changed = width / 3;
				remainder_half = (width % 3) / 2;
				for (i = 0; i < n; i++) {
					int col = i % 2;
					int x = (col + 1) * changed +
							(remainder_half + (*(short*) (d2_FileObjTable + 0x1ebd8) + 10) * col) - 10;
					sel[i].active = 1;
					sel[i].x = x;
					sel[i].y = (i / 2) * 130 + 100;
					d2_BuildPersonStatusDesc(&sel[i]);
					d2_DrawPersonCard(sel[i].x, sel[i].y, d2_CurrentWindowId, 0x54, &sel[i], 1);
				}
			}
			d2_SetForm(dlg, 2);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			if (n == 4) {
				io_AppendText(0x1892);
			}
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(d2_RunStammtischDialog, 0x677c7));
	d2_FreeWindowSlot(dlg);
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"

extern char* d2_CurrentWindow;

void* memset(void*, int, unsigned int);
void* d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(void*);
void d2_SetForm(void*, int);
void d2_InitWindowBounds(int);
void d2_SetOverlayAnimation(int, int);
int gm_LookupEntityRecordById(int);
void d2_ClearWindowChildren(int, int);
int io_AppendText(int, ...);
void d2_BuildPersonStatusDesc(void*);
void d2_DrawPersonCard(int, int, int, int, void*, int);
int main_RunFrameLoop(void (*)(int, int*), unsigned int);
void d2_DestroyForm(void*);

typedef struct PersonCard {
	int entity;
	int unknown_04[3];
	int x;
	int y;
	int unknown_18[6];
	int active;
	int unknown_34;
} PersonCard;

/* ADDRESS: GOLDDETL 0x00586cc0 */
/* ADDRESS: GOLDTL 0x005a1e40 */
void d2_RunStammtischDialog(int gebaeude, int* objekt)
{
	int changed;
	void* dlg;
	int* src;
	PersonCard sel[4];
	PersonCard* p;
	register int n;
	register int* q;
	int ent;
	int i;

	memset(sel, 0, sizeof(sel));
	dlg = d2_LoadForm(0, 0, "locations\\Wirtshaus\\Stammtisch");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	src = objekt + 7;
	do {
		q = src;
		n = 0;
		changed = 0;
		p = sel;
		i = 4;
		do {
			ent = gm_LookupEntityRecordById(*q);
			if (ent != p->entity) {
				changed = 1;
			}
			if (ent != 0) {
				p->entity = ent;
				n++;
				p++;
			}
			q++;
		} while (--i);
		if (n < 4) {
			p = &sel[n];
			i = 4 - n;
			do {
				p->entity = 0;
				p++;
			} while (--i);
		}
		if (changed) {
			d2_SetForm(dlg, 1);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText(0x188c, gebaeude);
			if (n == 0) {
				io_AppendText(0x188e);
			}
			else {
				int width = *(int*) (d2_CurrentWindow + 0xc) - *(short*) (d2_FileObjTable + 0x1ebd8) * 2;
				int remainder_half;
				changed = width / 3;
				remainder_half = (width % 3) / 2;
				for (i = 0; i < n; i++) {
					int col = i % 2;
					int x = (col + 1) * changed +
							(remainder_half + (*(short*) (d2_FileObjTable + 0x1ebd8) + 10) * col) - 10;
					sel[i].active = 1;
					sel[i].x = x;
					sel[i].y = (i / 2) * 130 + 100;
					d2_BuildPersonStatusDesc(&sel[i]);
					d2_DrawPersonCard(sel[i].x, sel[i].y, d2_CurrentWindowId, 0x54, &sel[i], 1);
				}
			}
			d2_SetForm(dlg, 2);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			if (n == 4) {
				io_AppendText(0x1892);
			}
		}
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(d2_RunStammtischDialog, 0x677c7));
	d2_DestroyForm(dlg);
}
#endif
