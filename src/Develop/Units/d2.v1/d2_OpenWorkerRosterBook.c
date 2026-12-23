/* Native extent 0x005aacd0..0x005ac260 (5520 bytes; code ends with the tail
 * jmp at 0x005ac252 plus 9 filler bytes). chkstk frame 0x1a4c, no frame
 * pointer. Frame offsets below are from the bottom of the chkstk allocation:
 * [esp+N] with the four saved registers pushed is frame offset N-0x10. */

/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d2.v1/d2_book_record.h"
extern char* txt_TextEntries[];
/* clang-format on */

D2_BOOK_RECORD* d2_OpenJournalBook(int, int, int, int, int, int, int);
void d2_UpdatePagedPanel(int);
void d2_DispatchTutorialInput(int, int, int, int);
int gm_FormatEntityTitleAndName(int, int, int, void*);
int gm_FindBuildingOwner(void*);
void d2_SetForm(int, int);
int d2_GetWindowListItem(int, int, int);
void d2_SetElementValue(int, int, int, int);
void d2_SetValueGaugeStepLabels(int, int, int, int, int, int, int);
int io_AppendText(int, ...);

typedef struct {
	int id;
	char type;
	char pad05[3];
	int f08;
	int f0c;
	int f10;
	char pad14[0x28 - 0x14];
	int f28;
	int f2c;
	int f30;
	short w34;
	char b36;
	short w38;
	char b3a;
	char pad3b[0x58 - 0x3b];
	int f58;
	int f5c[12];
	int f8c;
	char pad90[0xf8 - 0x90];
} MSG;

typedef struct {
	int type;
	int a04;
	int a08;
	int a0c;
	short a10;
	short a12;
	int a14;
	int a18;
	short a1c;
	short a1e;
	char a20;
	char pad21[3];
	int a24;
	char pad28[0x3c - 0x28];
	int a3c;
	char pad40[0x58 - 0x40];
	int a58;
} SEL;

typedef struct {
	int v00;
	int book;
	int v08;
	int v0c;
	int v10;
	char* row;
	int v18;
	int v1c;
	int v20;
	int v24;
	int v28;
	int v2c;
	int v30;
	int v34;
	int v38;
	int v3c;
	int v40;
	int v44;
	int v48;
	MSG msg;
	SEL sel;
	char rec2[0x54];
	char txt204[0x60];
	SEL rows[12];
	char gap6a4[0xbc];
	char txt760[0x50];
	char txt7b0[0x50];
	char txt800[0x1fc];
	char txt9fc[0x400];
	SEL rows2[12];
	char txt124c[0x400];
	char txt164c[0x400];
} FRAME;

extern unsigned int g_entity_type_table;

/* ADDRESS: GOLD 0x005aacd0 */
/* ADDRESS: GOLDDE 0x005aab80 */
int d2_ShowPersonalbuch(unsigned char* buildingRec, int modelId, int a3)
{
	FRAME f;
	unsigned char* brec;
	D2_BOOK_RECORD* book;
	int* forms;
	SEL* rp;
	char* r;
	char* rowp;
	char* src = 0;
	char* dst;
	char c;
	int t;
	int i;
	int rowType;
	int item;
	int slot;
	int ext1;
	int ext2;

	brec = buildingRec;
	t = *brec;
	f.sel.type = 0;
	memset(&f.sel.a04, 0, 0x58);
	f.v28 = 0;
	rowp = (char*) (t + g_entity_type_table + t * 0x24c);
	f.v24 = -1;
	f.v38 = -1;
	f.v18 = -1;
	f.v0c = -1;
	f.v10 = -1;
	f.v34 = -1;
	f.v08 = -1;
	f.v30 = -1;
	f.v3c = -1;
	f.row = rowp;

	if (rowp[0] != 4 && rowp[0] != 0x13 && rowp[0] != 0x10) {
		book = d2_OpenJournalBook(
			modelId,
			(int) "Buch",
			4,
			((int) "Buch\\Personalbuch_1"),
			((int) "Buch\\Personalbuch_2"),
			((int) "Buch\\Personalbuch_3"),
			((int) "Buch\\Personalbuch_4")
		);
	}
	else {
		book = d2_OpenJournalBook(
			modelId,
			(int) "Buch",
			4,
			((int) "Buch\\Personalbuch_1_Diebesgilde"),
			((int) "Buch\\Personalbuch_2"),
			((int) "Buch\\Personalbuch_3"),
			((int) "Buch\\Personalbuch_4")
		);
	}
	f.book = (char*) book;
	d2_UpdatePagedPanel((int) book);
	d2_DispatchTutorialInput(0x21, (int) book, 0, 0);
	ext1 = 0;
	ext1 = *(unsigned short*) (brec + 0x27);
	gm_FormatEntityTitleAndName(ext1, 1, 2, f.txt7b0);
	ext2 = 0;
	ext2 = *(unsigned short*) (brec + 0x25);
	gm_FormatEntityTitleAndName(ext2, 1, 2, f.txt760);
	r = (char*) gm_FindBuildingOwner(brec);
	if (r == 0) {
		src = *(char**) ((char*) txt_TextEntries + 0x6908);
		dst = f.txt204;
		t = (int) dst - (int) src;
		do {
			c = *src;
			*(char*) (t + (int) src) = c;
			src = src + 1;
		} while (c != 0);
	}
	else {
		ext2 = 0;
		ext2 = *(unsigned short*) r;
		gm_FormatEntityTitleAndName(ext2, 1, 1, f.txt204);
	}
	forms = &book->f_228;
	d2_SetForm(book->f_228, 3);
	f.v40 = d2_GetWindowListItem(book->f_228, 3, 2);
	d2_SetElementValue(f.v40, 0x32, 0x96, *(int*) (brec + 0x3d));
	if (rowp[0] != 4 && rowp[0] != 0x13 && rowp[0] != 0x10) {
		f.v44 = d2_GetWindowListItem(book->f_228, 3, 3);
		d2_SetElementValue(f.v44, 0, 4, *(int*) (brec + 0x41));
		d2_SetValueGaugeStepLabels(
			f.v44,
			5,
			*(int*) ((char*) txt_TextEntries + 0x68b8),
			*(int*) ((char*) txt_TextEntries + 0x68bc),
			*(int*) ((char*) txt_TextEntries + 0x68c0),
			*(int*) ((char*) txt_TextEntries + 0x68c4),
			*(int*) ((char*) txt_TextEntries + 0x68c8)
		);
	}
	d2_SetForm(book->f_228, 3);
	io_AppendText((int) "$8A");
	io_AppendText((int) "$8A");
	f.msg.f0c = d2_GetWindowListItem(book->f_228, 3, io_AppendText(0x1a20));

	if (rowp[0] != 5 && rowp[0] != 9) {
		d2_SetForm(book->f_228, 3);
		d2_DispatchTutorialInput(0x20, 0, 0, 0);
	}

	f.v30 = 0;
	i = 0;
L_2d4:
	d2_SetForm(forms[i], 1);
	io_AppendText(0x1a1d);
	if (i == 0) {
		d2_SetForm(forms[i], 5);
	}
	else {
		d2_SetForm(forms[i], 4);
	}
	io_AppendText(0x1a37, i);
	i = i + 1;
	if (i < 4) {
		goto L_2d4;
	}

	if (rowp[0] == 4 || rowp[0] == 0x13 || rowp[0] == 0x10) {
		item = d2_GetWindowListItem(book->f_228, 3, 3);
		slot = d2_GetWindowListItem(book->f_228, 3, 1);
		d2_SetElementValue(item, 0, 0, 0);
		d2_SetElementValue(slot, 0, 0, 0);
		f.v44 = -1;
	}

	d2_SetForm(forms[1], 3);
	rp = f.rows;
	i = 12;
	do {
		rp->a04 = -1;
		rp->type = 0;
		rp = rp + 1;
		i = i - 1;
	} while (i != 0);

	f.v30 = 1;
	for (i = 0; i < 12; i++) {
		rowType = (int) (unsigned char) f.row[i * 0x232 + 0x231] + (int) (unsigned char) f.row[i * 0x232 + 0x232];
		if (rowType <= f.v30) {
			break;
		}
		if (((i + 1) & 0x80000001) == 0) {
			f.v30 = f.v30 + 1;
			continue;
		}
		f.v30 = f.v30 + 1;
		if (f.v30 > 3) {
			continue;
		}
		d2_SetForm(book->f_228, 3);
		f.rows[i].a08 = f.v20;
		f.rows[i].type = f.v18;
		f.rows[i].a0c = f.v24;
		f.rows[i].a04 = f.v1c;
		f.rows[i].a18 = f.v2c;
		f.rows[i].a14 = f.v28;
		f.rows[i].a24 = f.v30;
		f.rows[i].a3c = f.v34;
		f.rows[i].a58 = f.v40;
	}

	return 0;
}
