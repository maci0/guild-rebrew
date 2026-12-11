/* Native extent 0x005aacd0..0x005ac260 (5520 bytes; code ends with the tail
 * jmp at 0x005ac252 plus 9 filler bytes). chkstk frame 0x1a4c, no frame
 * pointer. Frame offsets below are from the bottom of the chkstk allocation:
 * [esp+N] with the four saved registers pushed is frame offset N-0x10. */

#include <string.h>
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d2.v1/d2_book_record.h"
extern char str_Buch[5];

D2_BOOK_RECORD* d2_OpenBook(int, int, int, int, int, int, int);
void d2_UpdatePagedPanel(int);
void d2_DispatchTutorialInput(int, int, int, int);
int gm_FormatEntityName(int, int, int, void*);
int gm_FindBuildingOwner(void*);
void d2_SetForm(int, int);
int d2_GetWindowListItem(int, int, int);
void d2_SetElementValue(int, int, int, int);
void d2_SetElementPipeStrings(int, int, int, int, int, int, int);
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

/* ADDRESS: GOLD 0x005aacd0 */
int d2_OpenWorkerRosterBook(unsigned char* buildingRec, int modelId, int a3)
{
	FRAME f;
	char* tbl;
	D2_BOOK_RECORD* book;
	char* r;
	char* src;
	char* dst;
	char c;
	int t;
	int i;
	int rowType;
	int item;
	int slot;
	int ownerIdx;

	t = *buildingRec;
	f.sel.type = 0;
	memset(&f.sel.a04, 0, 0x58);
	f.v38 = 0;
	tbl = (char*) *(unsigned int*) 0x7e3f30 + t;
	f.v34 = -1;
	f.v48 = -1;
	f.v28 = -1;
	f.v1c = -1;
	f.v20 = -1;
	f.v44 = -1;
	f.v18 = -1;
	f.v40 = -1;
	f.v3c = -1;
	f.row = tbl + t * 0x24c;

	if (f.row[0] != 4 && f.row[0] != 0x13 && f.row[0] != 0x10) {
		book = d2_OpenBook(modelId, (int) str_Buch, 4, 0x62cc04, 0x62cc18, 0x62cc2c, 0x62cc40);
	}
	else {
		book = d2_OpenBook(modelId, (int) str_Buch, 4, 0x62cbe4, 0x62cc18, 0x62cc2c, 0x62cc40);
	}
	f.book = (char*) book;
	d2_UpdatePagedPanel((int) book);
	d2_DispatchTutorialInput(0x21, (int) book, 0, 0);
	gm_FormatEntityName(*(unsigned short*) (buildingRec + 0x27), 1, 2, f.txt7b0);
	gm_FormatEntityName(*(unsigned short*) (buildingRec + 0x25), 1, 2, f.txt760);
	r = (char*) gm_FindBuildingOwner(buildingRec);
	if (r == 0) {
		src = *(char**) 0x1440ac8;
		dst = f.txt204;
		do {
			c = *src++;
			*dst++ = c;
		} while (c != 0);
	}
	else {
		ownerIdx = ((ENTITY_SLOT*) r)->entity_index.u16;
		gm_FormatEntityName(ownerIdx, 1, 1, f.txt204);
	}
	d2_SetForm(book->f_228, 3);
	f.v40 = d2_GetWindowListItem(book->f_228, 3, 2);
	d2_SetElementValue(f.v40, 0x32, 0x96, *(int*) (buildingRec + 0x3d));
	if (f.row[0] != 4 && f.row[0] != 0x13 && f.row[0] != 0x10) {
		f.v44 = d2_GetWindowListItem(book->f_228, 3, 3);
		d2_SetElementValue(f.v44, 0, 4, *(int*) (buildingRec + 0x41));
		d2_SetElementPipeStrings(
			f.v44,
			5,
			*(int*) 0x1440a78,
			*(int*) 0x1440a7c,
			*(int*) 0x1440a80,
			*(int*) 0x1440a84,
			*(int*) 0x1440a88
		);
	}
	d2_SetForm(book->f_228, 3);
	io_AppendText(0x62cbe0);
	io_AppendText(0x62cbe0);
	f.msg.f0c = d2_GetWindowListItem(book->f_228, 3, io_AppendText(0x1a20));

	if (f.row[0] != 5 && f.row[0] != 9) {
		d2_SetForm(book->f_228, 3);
		d2_DispatchTutorialInput(0x20, 0, 0, 0);
	}

	f.v30 = 0;
	for (i = 0; i < 4; i++) {
		if (i == 0) {
			d2_SetForm(book->f_228, 5);
		}
		else {
			d2_SetForm(book->f_228, 4);
		}
		io_AppendText(0x1a1d);
		io_AppendText(0x1a37, i);
	}

	if (f.row[0] == 4 || f.row[0] == 0x13 || f.row[0] == 0x10) {
		item = d2_GetWindowListItem(book->f_228, 3, 3);
		slot = d2_GetWindowListItem(book->f_228, 3, 1);
		d2_SetElementValue(item, 0, 0, 0);
		d2_SetElementValue(slot, 0, 0, 0);
		f.v44 = -1;
	}

	d2_SetForm(book->f_228, 3);
	for (i = 0; i < 12; i++) {
		f.rows[i].type = 0;
		f.rows[i].a04 = 0;
		f.rows[i].a08 = 0;
		f.rows[i].a0c = 0;
		f.rows[i].a10 = 0;
		f.rows[i].a12 = 0;
		f.rows[i].a14 = 0;
		f.rows[i].a18 = 0;
		f.rows[i].a1c = 0;
		f.rows[i].a1e = 0;
		f.rows[i].a20 = 0;
		f.rows[i].a24 = 0;
		f.rows[i].a3c = 0;
		f.rows[i].a58 = 0;
	}

	f.v30 = 1;
	for (i = 0; i < 12; i++) {
		rowType = (int) (unsigned char) f.row[i * 0x232 + 0x231] + (int) (unsigned char) f.row[i * 0x232 + 0x232];
		if (f.v30 >= rowType) {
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
		f.rows[i].type = f.v18;
		f.rows[i].a04 = f.v1c;
		f.rows[i].a08 = f.v20;
		f.rows[i].a0c = f.v24;
		f.rows[i].a14 = f.v28;
		f.rows[i].a18 = f.v2c;
		f.rows[i].a24 = f.v30;
		f.rows[i].a3c = f.v34;
		f.rows[i].a58 = f.v40;
	}

	return 0;
}
