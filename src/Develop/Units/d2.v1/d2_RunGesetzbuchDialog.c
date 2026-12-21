/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
typedef struct {
	char f0;
	unsigned char kind;
	char pad2[0x16];
	int text;
	char pad1c[8];
} Law;
/* SIZE 0x24 */

typedef struct {
	char pad0[0x228];
	int left;
	int right;
} Book;
/* SIZE 0x230 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

Book* d2_OpenJournalBook(char*, char*, int, char*, char*);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void gm_FormatLawName(char*, int);
int d2_GetWindowListItem(int, int, int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_law.h"
/* clang-format on */
void d2_UpdatePagedPanel(Book*);
int main_RunFrameLoop(void*, int);
void d3_CloseBookPagerDialog(Book*);

/* ADDRESS: GOLDDETL 0x005afef0 */
/* ADDRESS: GOLDDE 0x005c2160 */
void d2_RunGesetzbuchDialog(int cmd)
{
	int base;
	int first;
	int split;
	int col;
	Law law;
	int items[12];
	char buf[0x200];
	Book* w;
	int last;
	int title;
	int i;
	int n;
	int sel;

	switch (cmd) {
	case 0x111:
		w = d2_OpenJournalBook("ob_GESETZBUCH_STRAFRECHT", "Buch", 2, "Buch\\Gesetzbuch", "Buch\\Gesetzbuch");
		first = 0x11;
		last = 0x1d;
		base = 0x1452;
		title = 0x13f8;
		split = 6;
		break;
	case 0x112:
		w = d2_OpenJournalBook("ob_GESETZBUCH_STEUERN", "Buch", 2, "Buch\\Gesetzbuch", "Buch\\Gesetzbuch");
		first = 9;
		last = 0x11;
		base = 0x142a;
		title = 0x13f7;
		split = 4;
		break;
	case 0x113:
		w = d2_OpenJournalBook("ob_GESETZBUCH_VERFASSUNG", "Buch", 2, "Buch\\Gesetzbuch", "Buch\\Gesetzbuch");
		first = 0;
		last = 9;
		base = 0x13fd;
		title = 0x13f6;
		split = 5;
		break;
	default:
		return;
	}
	d2_SetForm(w->left, 1);
	io_AppendText((char*) (title));
	d2_SetForm(w->left, 2);
	col = w->left;
	for (i = first, n = 0; i < last; i++, n++) {
		if (n == split) {
			d2_SetForm(w->right, 2);
			col = w->right;
		}
		gm_FormatLawName(buf, i);
		items[n] = d2_GetWindowListItem(col, 2, io_AppendText("%it$1>%s$N$0>", buf));
	}
	d2_SetForm(w->left, 3);
	io_AppendText((char*) (0x1a38), 1);
	d2_SetForm(w->right, 3);
	io_AppendText((char*) (0x1a38), 2);
	d2_DialogButtonAction = -1;
	do {
		if (d2_DialogButtonAction != -1) {
			sel = -1;
			for (i = 0; i < 12; i++) {
				if (items[i] == d2_CurrentElementId) {
					sel = i;
					break;
				}
			}
			if (sel != -1) {
				gm_GetLawEntry(sel + first, &law);
				switch (law.kind) {
				case 0:
					d2_RunGesetzbuchInfoDialog(base + sel * 5, law.text);
					break;
				case 1:
					d2_RunGesetzbuchInfoDialog(base + sel * 5, law.text + 0x13dd);
					break;
				case 2:
					d2_RunGesetzbuchInfoDialog(base + sel * 5, law.text + 0x13e6);
					break;
				case 3:
					d2_RunGesetzbuchInfoDialog(base + sel * 5, law.text + 0x13ec);
					break;
				}
			}
		}
		d2_UpdatePagedPanel(w);
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(d2_RunGesetzbuchDialog, 0x677c7) != 0);
	d3_CloseBookPagerDialog(w);
	d3_EndCameraAndUiMode();
}
