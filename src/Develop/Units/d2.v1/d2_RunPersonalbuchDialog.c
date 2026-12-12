#include <string.h>
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern char str_Buch[5];
extern char str_Buch_Personalbuch_2[20];
extern char str_Buch_Personalbuch_3[20];
extern char str_Buch_Personalbuch_4[20];
extern char str_Buch_Soeldnerbuch_1[20];
/*
 * Personnel book window builder.
 *
 * Creates the book window, builds the four header labels, up to twelve
 * worker-slot rows (0x5c-byte gauge records) laid out four per page over
 * three pages, refreshes the row controls for the open record, then runs the
 * shared message loop. Every selection sends the packet-builder operations for
 * the clicked slot. Closes the window and hands the tail to d3_EndCameraAndUiMode.
 *
 * Bar scale uses the compiler-literal doubles 0x666088 (128.0), 0x662c38
 * (100.0) and 0x665388 (1.0/255.0) through named externs: the pointer-cast
 * dereference forces an 8-byte aligned EBP frame and breaks the prologue.
 * Frame and local offsets match native (0x1368); the object is over native
 * because one scalar native keeps on the stack stays in a register here, and
 * pkt[0xfc] absorbs that. Evidence: .scratch/row5b88b0/.
 */

typedef struct
{
	int x;
	int y;
	unsigned char* obj;
	int icon;
	int bar;
	int label;
	int value;
	int x1c;
	unsigned char state;
	char pad21[0x28 - 0x21];
	int a[6];
	int b[6];
	int win;
} Row;
/* SIZE 0x5c */

typedef struct
{
	char pad0[0x18];
	int w;
	int h;
	char pad20[0x4c - 0x20];
	int f4c;
	char pad50[0x5c - 0x50];
	int f5c;
	char pad60[0x6c - 0x60];
	int f6c;
	char pad70[0x2f4 - 0x70];
} Ctl;
/* SIZE 0x2f4 */

#define GUI(i) (((Ctl*) *(void**) 0x1015ea0)[i])

void* d2_OpenJournalBook(unsigned int, int, char, ...);
void d2_UpdatePagedPanel(char*);
void d2_HandleBookPageButton(char*);
int gm_FormatEntityTitleAndName(int, int, int, char*);
char* gm_FindBuildingOwner(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
void d2_CreateGauge(int, int, Row*);
void d2_SetOverlayAnimation(int, int);
int main_RunFrameLoop(void*, int);
void d2_TurnBookPagesForward(char*);
void d2_TurnBookPagesBack(char*);
int gm_ConvertUnitsToAmount(int, int);
int gm_CheckEntityStock(void*, int, int);
void cm_RequestMoveCredits(int, int, char, int);
void cm_RequestCopyEntityData(int, int, int, int);
float gm_GetHireWage(unsigned char*, int, int, int);
int d2_ShowModalMessageBox(char*, int);
int gm_CollectBuildingObjectSlots(unsigned char*, int*);
void* he_StartHandlungSearch(int, ...);
void* he_fn_Handlung(void);
int gm_GetEntityRelation(int, int);
void d2_SetLabelText(int, const char*);
extern double dbl_128_0;
extern double dbl_0_00392156862745098;
int d2_AddElementToWindow(int, int, int, int);
int d2_AddWindowValueGauge(int, int, int, int, int, int, int, int);
void d3_CloseBookPagerDialog(char*);
void io_FormatTextBuffer(char*, char*, ...);
int gm_CheckEntityType(int);
int d2_CreateRadioGroup(int, ...);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x59b0b0: addresses read from its body (D18) */
#define ADDR_100F1DC 0xfb66d4
#define ADDR_6AC2BC 0x655e8c
#define ADDR_7F4C04 0x79cca4
#else
#define ADDR_100F1DC 0x100f1dc
#define ADDR_6AC2BC 0x6ac2bc
#define ADDR_7F4C04 0x7f4c04
#endif
#if defined(REBREW_GOLDDE)
#define PERSONAL_CALLBACK 0x59b0b0
#else
#define PERSONAL_CALLBACK 0x5b88b0
#endif

#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x59b0b0: paired native operands (D18) */
#define ADDR_67D370 0x627b78
#define ADDR_6811B0 0x62b800
#define ADDR_68BEAC 0x6364e4
#define ADDR_6A2310 0x64c85c
#define ADDR_6AC33C 0x655f0c
#define ADDR_6B5C60 0x65ef80
#define ADDR_772514 0x71b834
#define ADDR_77255C 0x71b87c
#define ADDR_773D75 0x71d095
#define ADDR_774654 0x71d770
#define ADDR_7746CC 0x71d7e8
#define ADDR_774970 0x71da90
#define ADDR_7F4C00 0x79cca0
#define ADDR_7F4C08 0x79cca8
#define ADDR_7F4C0C 0x79ccac
#define ADDR_7F4CA0 0x79cd40
#define ADDR_7F4CA4 0x79cd44
#define ADDR_7F4E04 0x79cea4
#define ADDR_1015F4C 0xfbb3ac
#define ADDR_1015F50 0xfbb3b0 /* window-table delta 0x5aba0, as 0x1015f4c */
#define ADDR_14ABBB0 0x1450b10
#define ADDR_14ABBD4 0x1450b34
#define ADDR_14ABBF8 0x1450b58
#define ADDR_14ABC28 0x1450b88
#define ADDR_14CE8E0 0x14737e0
#define ADDR_14CF950 0x1474850
#else
#define ADDR_67D370 0x67d370
#define ADDR_6811B0 0x6811b0
#define ADDR_68BEAC 0x68beac
#define ADDR_6A2310 0x6a2310
#define ADDR_6AC33C 0x6ac33c
#define ADDR_6B5C60 0x6b5c60
#define ADDR_772514 0x772514
#define ADDR_77255C 0x77255c
#define ADDR_773D75 0x773d75
#define ADDR_774654 0x774654
#define ADDR_7746CC 0x7746cc
#define ADDR_774970 0x774970
#define ADDR_7F4C00 0x7f4c00
#define ADDR_7F4C08 0x7f4c08
#define ADDR_7F4C0C 0x7f4c0c
#define ADDR_7F4CA0 0x7f4ca0
#define ADDR_7F4CA4 0x7f4ca4
#define ADDR_7F4E04 0x7f4e04
#define ADDR_1015F4C 0x1015f4c
#define ADDR_1015F50 0x1015f50
#define ADDR_14ABBB0 0x14abbb0
#define ADDR_14ABBD4 0x14abbd4
#define ADDR_14ABBF8 0x14abbf8
#define ADDR_14ABC28 0x14abc28
#define ADDR_14CE8E0 0x14ce8e0
#define ADDR_14CF950 0x14cf950
#endif
/* ADDRESS: GOLDTL 0x005b88b0 */
/* ADDRESS: GOLDDE 0x0059b0b0 */
void d2_RunPersonalbuchDialog(char* building, char* winCtx)
{
	int cnt;
	int pg;
	int* pIt;
	char* win;
	int hA;
	int sel;
	int tv;
	int tv2;
	int tv3; int thirds;
	int hB;
	int hC;
	unsigned char* ent;
	int nSlots;
	int hD;
	int hE;
	Row gage;
	char pkt[0xfc];
	Row rows[12];
	char txtName[0x60];
	char txtNum[0x80];
	char txtWorker[0x80];
	char txtDefault[0x80];
	int slots[0x26];
	char numA[0x60];
	char numB[0x60];
	char textA[0x200];
	char textB[0x400];
	Row old[12];
	int i;
	int ret;
	char* p;
	Row* r;

	cnt = 0;
	ent = (unsigned char*)&((BUILDING_PROTOTYPE*)lpGebaeudePROT)[*(unsigned char*) building];
	nSlots = 0;
	hA = -1;
	sel = -1;
	hB = -1;
	hC = -1;
	hD = -1;

	win = d2_OpenJournalBook((unsigned int) winCtx, (int) str_Buch, 4, (int) str_Buch_Soeldnerbuch_1, (int) str_Buch_Personalbuch_2, (int) str_Buch_Personalbuch_3,
	                          (int) str_Buch_Personalbuch_4);
	d2_UpdatePagedPanel(win);
	gm_FormatEntityTitleAndName(*(unsigned short*) (building + 0x27), 1, 2, numA);
	gm_FormatEntityTitleAndName(*(unsigned short*) (building + 0x25), 1, 2, numB);
	p = gm_FindBuildingOwner((int) building);
	if (p == 0) {
		strcpy(txtName, *(char**) ADDR_14ABC28);
	} else {
		gm_FormatEntityTitleAndName(*(unsigned short*) p, 1, 1, txtName);
	}

	d2_SetForm(*(int*) (win + 0x228), 3);
	io_AppendText((char*) ADDR_68BEAC);
	io_AppendText((char*) ADDR_6AC33C);
	hE = d2_GetWindowListItem(*(int*) (win + 0x228), 3,
	                  io_AppendText((char*) 0x413e));
	d2_SetForm(*(int*) (win + 0x228), 3);
	for (i = 0; i < 4; i++) {
		d2_SetForm(*(int*) (win + 0x228 + i * 4), 1);
		io_AppendText((char*) 0x413d);
		if (i == 0) {
			d2_SetForm(*(int*) (win + 0x228), 5);
		} else {
			d2_SetForm(*(int*) (win + 0x228 + i * 4), 4);
		}
		io_AppendText((char*) ADDR_6A2310, (char*) 0x4143, i);
	}
	d2_SetForm(*(int*) (win + 0x230), 3);

	tv3 = *(int*) (ADDR_1015F4C + *(int*) ADDR_772514 * 0x3cc) / 2;
	tv2 = *(int*) (ADDR_1015F50 + *(int*) ADDR_772514 * 0x3cc) / 2;

	for (i = 0; i < 12; i++) {
		rows[i].obj = 0;
		rows[i].icon = -1;
	}

	pIt = (int*) (win + 0x22c);
	cnt = 0;
	pg = 1;
	i = 0;
	while (1) {
		if (((((BUILDING_PROTOTYPE*)ent)->capacity_232) + (((BUILDING_PROTOTYPE*)ent)->capacity_231)) <= i) {
			break;
		}
		if (cnt / 2 >= 2) {
			cnt = 0;
			pg++;
			pIt++;
			if (pg > 3) {
				break;
			}
		}
		d2_SetForm(*pIt, 3);
		tv = cnt % 2 * tv3 + 0x10;
		rows[i].win = *pIt;
		rows[i].x = tv;
		rows[i].y = cnt / 2 * tv2 + 0x11;
		tv = tv + 0x18;
		rows[i].icon = d2_AddElementToWindow(tv, rows[i].y, 0x5db, *(int*) ADDR_772514);
		if (i == 0) {
			hB = d2_CreateRadioGroup(1, rows[i].icon);
		} else {
			d2_AddToRadioGroup(hB, rows[i].icon);
		}
		tv -= 0x36;
		rows[i].label = d2_ShowTxt(tv, rows[i].y - 0x11,
		                           *(char**) ADDR_14ABC28, *(int*) ADDR_772514);
		GUI(rows[i].icon).f5c = 1;
		GUI(rows[i].label).w = 0xa0;
		GUI(rows[i].label).f6c = 1;
		r = &rows[i];
		rows[i].value = d2_ShowTxt(tv, r->y + 0x44, (char*) ADDR_6B5C60,
		                           *(int*) ADDR_772514);
		rows[i].obj = 0;
		GUI(rows[i].value).w = 0xa0;
		GUI(rows[i].value).f6c = 1;
		rows[i].x1c = -1;
		rows[i].bar = -1;
		rows[i].a[0] = -1;
		rows[i].a[1] = -1;
		rows[i].a[2] = -1;
		rows[i].a[3] = -1;
		rows[i].a[4] = -1;
		rows[i].a[5] = -1;
		i++;
		cnt++;
		if (i >= 12) {
			break;
		}
	}

	tv2 = i;
	d2_SetForm(*(int*) (win + 0x228), 3);
	d2_CreateGauge(*(int*) (*(int*) ADDR_77255C + 0xc) / 2 - 0x18, 0x20, &gage);
	cnt = d2_ShowTxt(gage.x, gage.y - 0x20, *(char**) ADDR_14ABBD4,
	                 *(int*) ADDR_772514);
	GUI(cnt).f6c = 1;
	GUI(cnt).w = 0x64;
	d2_InitWorkerOverlaySlots(win, building);
	d2_SetOverlayAnimation(0, 0);

	while (main_RunFrameLoop((void*) PERSONAL_CALLBACK, 0x677c7)) {
		if (*(int*) ADDR_14CE8E0) {
			*(int*) ADDR_774654 = 1;
		}
		d2_UpdatePagedPanel(win);
		d2_HandleBookPageButton(win);
		d2_UpdateWorkerOverlaySlots((int) win, (int) building);
		if (*(unsigned char*) ADDR_14CF950 == 0xcd) {
			d2_TurnBookPagesForward(win);
		}
		if (*(unsigned char*) ADDR_14CF950 == 0xcb) {
			d2_TurnBookPagesBack(win);
		}
		if (win[0x270]) {
			goto packet2;
		}
		if (*(int*) ADDR_100F1DC != -1 && *(int*) ADDR_67D370 == hE && nSlots != 0
		    && (ret = d2_RunBonusAmountDialog()) != 0) {
			tv = ret / nSlots;
			thirds = tv / 3;
			tv3 = gm_ConvertUnitsToAmount(ret, *(unsigned char*) ADDR_773D75);
			if (gm_CheckEntityStock((void*) (ADDR_7F4CA0
			                          + *(unsigned short*) ADDR_774970 * 0x21c),
			                 tv3, *(unsigned char*) ADDR_773D75)) {
				for (i = 0; i < tv2; i++) {
					if (rows[i].obj == 0) {
						continue;
					}
					cm_SendLogAction(ADDR_6AC2BC);
					tv3 = gm_ConvertUnitsToAmount(tv, *(unsigned char*) ADDR_773D75);
					cm_RequestMoveCredits(*(int*) (rows[i].obj + 4), -1,
					             *(unsigned char*) ADDR_773D75, tv3);
					cm_RequestCopyEntityData(*(int*) (ADDR_7F4CA4
					                      + *(unsigned short*) ADDR_774970
					                            * 0x21c),
					             *(int*) (rows[i].obj + 4), thirds, 0);
					cm_SendTraceEnd(ADDR_6AC2BC);
				}
			cm_RequestMoveCredits(-1,
			             *(int*) (ADDR_7F4CA4
			                      + *(unsigned short*) ADDR_774970 * 0x21c),
			             *(unsigned char*) ADDR_773D75,
			             gm_ConvertUnitsToAmount(ret, *(unsigned char*) ADDR_773D75));
			}
		}
		p = gm_FindBuildingOwner((int) building);
		if (p != 0) {
			if (*(unsigned short*) p != *(unsigned short*) ADDR_774970) {
				if (p[8] == 0) {
					goto clear_gage;
				}
				if (gage.x1c != -1) {
					goto keep_gage;
				}
				gage.obj = (unsigned char*) p;
				d2_UpdateGauge((int) p, (int) &gage, 0);
				goto after_gage;
			}
		}
keep_gage:
		if (p != 0 && p[8] != 0) {
			goto after_gage;
		}
clear_gage:
		if (gage.x1c != -1) {
			gage.obj = 0;
			d2_ClearGauge(&gage);
			hA = -1;
		}
after_gage:
		if (*(int*) ADDR_100F1DC != -1 && *(int*) ADDR_67D370 == gage.icon
		    && gage.icon != -1) {
			for (i = 0; i < 3; i++) {
				d2_SetForm(*(int*) (win + 0x228 + i * 4), 2);
				io_AppendText((char*) ADDR_6811B0);
			}
			hA = -1;
			sel = cnt;
			if (gage.obj == 0 && gage.state != 2) {
				d2_SetForm(gage.win, 2);
				hD = d2_GetWindowListItem(gage.win, 2,
				                  io_AppendText((char*) 0x1a22,
				                                (int) gm_GetHireWage(
				                                    (unsigned char*) building, building[0],
				                                    0, -1),
				                                (((BUILDING_PROTOTYPE*)ent)->worker_kind[0]) + 0x130));
			}
			if (gage.state == 1) {
				d2_SetForm(gage.win, 2);
				io_AppendText((char*) ADDR_6811B0);
				hB = d2_GetWindowListItem(gage.win, 2,
				                  io_AppendText((char*) 0x1a21,
				                                *(unsigned short*) gage.obj));
			}
		}
		if (*(int*) ADDR_100F1DC == -1) {
			goto after2;
		}
		if (*(int*) ADDR_67D370 != hD || gage.obj != 0) {
			goto packet2;
		}
		p = he_StartHandlungSearch(2, 0, 7, 3, *(int*) (building + 1));
		if (p != 0) {
			if (p[0xac] == 0) {
				goto packet2;
			}
			for (;;) {
				p = he_fn_Handlung();
				if (p == 0) {
					break;
				}
				if (p[0xac] == 0) {
					goto packet2;
				}
			}
		}
		memset(pkt, 0, 0xf8);
		((HE_MESSAGE_HEADER*) pkt)->f_c.s32 = *(int*) (building + 1);
		((HE_MESSAGE_HEADER*) pkt)->f_4.u8 = 7;
		((HE_MESSAGE_HEADER*) pkt)->f_36.u8 = 1;
		((HE_MESSAGE_HEADER*) pkt)->f_30 = *(int*) ADDR_7F4C08;
		*(int*) (pkt + 0x5c) = 1;
		((HE_MESSAGE_HEADER*) pkt)->f_8.s32 = *(int*) (ADDR_7F4CA4
		                             + *(unsigned short*) ADDR_774970 * 0x21c);
		((HE_MESSAGE_HEADER*) pkt)->f_28 = *(int*) ADDR_7F4C00;
		((HE_MESSAGE_HEADER*) pkt)->f_2c.s32 = *(int*) ADDR_7F4C04;
		((HE_MESSAGE_HEADER*) pkt)->f_34.u16 = *(unsigned short*) ADDR_7F4C0C;
		if (gm_CheckEntityType((int) building)) {
			*(int*) (pkt + 0x5c) = -1;
		} else {
			*(int*) (pkt + 0x5c) = *(int*) (*(int*) ADDR_7746CC + 2);
		}
		*(unsigned char*) (pkt + 0x58) = 0;
		cm_SendCopyEntityData(pkt);
		io_FormatTextBuffer(textA, (char*) 0x1939, (((BUILDING_PROTOTYPE*)ent)->worker_kind[0]) + 0x130);
		d2_ShowModalMessageBox(textA, 0);

packet2:
		if (*(int*) ADDR_100F1DC == -1 || *(int*) ADDR_67D370 != hE) {
			goto after2;
		}
		if (gage.obj == 0) {
			goto after2;
		}
		if (d2_ShowModalMessageBox(*(char**) ADDR_14ABBF8, 1) == 0) {
			goto after2;
		}
		for (i = 0; i < 3; i++) {
			d2_SetForm(*(int*) (win + 0x228 + i * 4), 2);
			io_AppendText((char*) ADDR_6811B0);
		}
		memset(pkt, 0, 0xf8);
		((HE_MESSAGE_HEADER*) pkt)->f_4.u8 = 0x31;
		((HE_MESSAGE_HEADER*) pkt)->f_36.u8 = 1;
		((HE_MESSAGE_HEADER*) pkt)->f_c.s32 = *(int*) (building + 1);
		((HE_MESSAGE_HEADER*) pkt)->f_8.s32 = *(int*) (ADDR_7F4CA4
		                             + *(unsigned short*) ADDR_774970 * 0x21c);
		((HE_MESSAGE_HEADER*) pkt)->f_28 = *(int*) ADDR_7F4C00;
		((HE_MESSAGE_HEADER*) pkt)->f_2c.s32 = *(int*) ADDR_7F4C04;
		((HE_MESSAGE_HEADER*) pkt)->f_34.u16 = *(unsigned short*) ADDR_7F4C0C;
		((HE_MESSAGE_HEADER*) pkt)->f_30 = *(int*) ADDR_7F4C08;
		*(int*) (pkt + 0x5c) = *(int*) (gage.obj + 4);
		cm_SendCopyEntityData(pkt);
		for (i = 0; i < 3; i++) {
			d2_SetForm(*(int*) (win + 0x228 + i * 4), 2);
			io_AppendText((char*) ADDR_6811B0);
		}
		hA = -1;
		hC = -1;
		sel = -1;

after2:
		for (i = 0; i < 0x114; i++) {
			((int*) old)[i] = ((int*) rows)[i];
		}
		for (i = 0; i < tv2; i++) {
			rows[i].obj = 0;
		}
		nSlots = gm_CollectBuildingObjectSlots((unsigned char*) building, slots);
		for (i = 0; i < 12; i++) {
			if (slots[0xd + i] == 0xffff) {
				continue;
			}
			r = (Row*) (ADDR_7F4CA0 + slots[0xd + i] * 0x21c);
			if (*(char*) (ADDR_7F4E04 + slots[0xd + i] * 0x21c) != 0) {
				continue;
			}
			for (tv = 0; tv < tv2; tv++) {
				if (rows[tv].obj == (unsigned char*) r) {
					break;
				}
			}
			if (tv < tv2) {
				continue;
			}
			for (tv = 0; tv < tv2; tv++) {
				if (rows[tv].obj == 0) {
					rows[tv].obj = (unsigned char*) r;
					break;
				}
			}
		}
		for (i = 0; i < tv2; i++) {
			if (rows[i].obj == old[i].obj) {
				continue;
			}
			if (rows[i].x1c != -1) {
				d2_DestroyElement(rows[i].x1c);
				rows[i].x1c = -1;
			}
			if (rows[i].bar != -1) {
				d2_DestroyElement(rows[i].bar);
				rows[i].bar = -1;
			}
			for (tv = 0; tv < 6; tv++) {
				if (rows[i].a[tv] != -1) {
					d2_DestroyElement(rows[i].a[tv]);
					rows[i].a[tv] = -1;
				}
			}
		}
		p = he_StartHandlungSearch(2, 0, 6, 3, *(int*) (building + 1));
		pIt = (int*) (p + 0xb0);
		hC = tv2;
		i = 0;
		if (tv2 > 0) {
			tv3 = tv2;
			r = rows;
			do {
				if (r->obj != 0) {
					if (r->x1c == -1) {
						d2_SetForm(r->win, 3);
						r->x1c = d2_AddElementToWindow(
						    r->x + 0x1a, r->y,
						    *(int*) (r->obj + 0x18c),
						    *(int*) ADDR_772514);
						gm_FormatEntityTitleAndName(*(unsigned short*) r->obj, 1, 1,
						             txtNum);
						d2_SetLabelText(r->label, txtNum);
						GUI(r->label).f6c = 1;
						GUI(r->label).w = 0xa0;
						r->value = d2_AddWindowValueGauge(
						    r->x + 0xc, r->y + 0x32, 0x40, 0, 0x64,
						    0x75, 0x42, *(int*) ADDR_772514);
						r->state = 1;
						GUI(r->value).f4c = 1;
					}
					if (r->bar != -1) {
						tv = gm_GetEntityRelation(
						    *(unsigned short*) r->obj,
						    *(unsigned short*) ADDR_774970);
						d2_SetElementValue(
						    r->bar, 0, 0x64,
						    (int) ((tv + dbl_128_0) * dbl_0_00392156862745098
						           * dbl_100_0));
					}
				} else if (p != 0 && p[0xac] == 0x13
				           && *pIt != 0) {
					strcpy(txtWorker, *(char**) ADDR_14ABBB0);
					r->state = 2;
					d2_SetLabelText(r->label, txtWorker);
					GUI(r->label).w = 0xa0;
					GUI(r->label).h = 0x28;
				} else {
					if (r->x1c != -1) {
						d2_DestroyElement(r->x1c);
						r->x1c = -1;
					}
					if (r->bar != -1) {
						d2_DestroyElement(r->bar);
						r->bar = -1;
					}
					for (tv = 0; tv < 6; tv++) {
						if (r->a[tv] != -1) {
							d2_DestroyElement(r->a[tv]);
							r->a[tv] = -1;
						}
					}
					strcpy(txtDefault, *(char**) ADDR_14ABC28);
					d2_SetLabelText(r->label, txtDefault);
					GUI(r->label).w = 0xa0;
					GUI(r->label).h = 0x28;
					d2_SetLabelText(r->value, (char*) ADDR_6B5C60);
				}
				r++;
				pIt++;
				tv3--;
			} while (tv3);
		}
		if (hA != -1 && sel != -1 && rows[sel].obj == 0) {
			hA = -1;
			sel = -1;
			for (i = 0; i < 3; i++) {
				d2_SetForm(*(int*) (win + 0x228 + i * 4), 2);
				io_AppendText((char*) ADDR_6811B0);
			}
		}
		if (*(int*) ADDR_100F1DC != -1) {
			for (i = 0; i < 12; i++) {
				if (rows[i].icon != *(int*) ADDR_67D370) {
					continue;
				}
				for (tv = 0; tv < 3; tv++) {
					d2_SetForm(*(int*) (win + 0x228 + tv * 4), 2);
					io_AppendText((char*) ADDR_6811B0);
				}
				hA = -1;
				sel = i;
				if (rows[i].obj != 0 && rows[i].state == 1) {
					d2_SetForm(rows[i].win, 2);
					io_AppendText((char*) ADDR_6811B0);
					hA = d2_GetWindowListItem(
					    rows[i].win, 2,
					    io_AppendText((char*) 0x413f,
					                  *(unsigned short*) rows[i].obj));
				}
			}
			if (*(int*) ADDR_67D370 == hA && sel != -1) {
				io_FormatTextBuffer(textB, (char*) 0x4140,
				             *(unsigned short*) rows[sel].obj);
				if (d2_ShowModalMessageBox(textB, 1) != 0) {
					for (i = 0; i < 3; i++) {
						d2_SetForm(*(int*) (win + 0x228 + i * 4), 2);
						io_AppendText((char*) ADDR_6811B0);
					}
					gm_ApplyEntityHealthDelta(*(unsigned short*) rows[sel].obj, -1000);
					sel = -1;
				}
			}
		}
	}

	if (hD != -1) {
		d2_ClearRadioGroup(hD);
	}
	d3_CloseBookPagerDialog(win);
	d3_EndCameraAndUiMode();
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Generated by the text lead pass. */
#pragma data_seg(".text")

