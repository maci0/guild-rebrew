#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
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

typedef struct {
	int row_x;
	int row_y;
	unsigned char* entity_record;
	int selection_element;
	int relation_gauge;
	int name_label;
	int value_label;
	int portrait_element;
	unsigned char row_state;
	char pad21[0x28 - 0x21];
	int extra_element_ids[6];
	int b[6];
	int window_id;
} Row;
/* SIZE 0x5c */

typedef struct {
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

#define GUI(i) (((Ctl*) d2_Controls)[i])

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

extern char str_pay_worker[];
extern unsigned short gm_GameTimeHour;
extern int d2_CurrentElementId;
extern char str_dollar_C[];
extern char str_7A[];
extern char str_s_i[];
extern char str_6A[];
extern char str_empty[];
extern char* d2_CurrentWindow;
extern int d2_DialogCloseRequested;
extern int gm_GameTime;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern unsigned char g_entity_type_bytes[];
extern char d2_WindowMetricsView[];
extern char d2_WindowVerticalMetricsView[];
extern char* txt_FireWorkerConfirmMsg;
extern char* txt_NoEntityName;
extern int io_RightButtonReleased;
#define ADDR_100F1DC ((int) &d2_DialogButtonAction)
#define ADDR_6AC2BC ((int) str_pay_worker)
#define ADDR_7F4C04 ((int) &gm_GameTimeHour)
#define ADDR_67D370 ((int) &d2_CurrentElementId)
#define ADDR_6811B0 ((int) str_dollar_C)
#define ADDR_68BEAC ((int) str_7A)
#define ADDR_6A2310 ((int) str_s_i)
#define ADDR_6AC33C ((int) str_6A)
#define ADDR_6B5C60 ((int) str_empty)
#define ADDR_772514 ((int) &d2_CurrentWindowId)
#define ADDR_77255C ((int) &d2_CurrentWindow)
#define ADDR_773D75 ((int) &gm_ActiveTownIndex)
#define ADDR_774654 ((int) &d2_DialogCloseRequested)
#define ADDR_7746CC ((int) &sv_SelectedBuilding)
#define ADDR_774970 ((int) &gm_LocalPlayerSlot)
#define ADDR_7F4C00 ((int) &gm_GameTime)
#define ADDR_7F4C08 ((int) &gm_GameTimeSliceDword)
#define ADDR_7F4C0C ((int) &gm_GameTimeTailWord)
#define ADDR_7F4CA0 ((int) gm_EntitySlotTable)
#define ADDR_7F4CA4 ((int) gm_EntityIdField)
#define ADDR_7F4E04 ((int) g_entity_type_bytes)
#define ADDR_1015F4C ((int) d2_WindowMetricsView)
#define ADDR_1015F50 ((int) d2_WindowVerticalMetricsView)
#define ADDR_14ABBF8 ((int) &txt_FireWorkerConfirmMsg)
#define ADDR_14ABC28 ((int) &txt_NoEntityName)
#define ADDR_14CE8E0 ((int) &io_RightButtonReleased)
#define ADDR_14CF950 ((int) &io_LastKeyScancode)
void d2_RunPersonalbuchDialog(char* building, char* winCtx);
#define PERSONAL_CALLBACK ((int) d2_RunPersonalbuchDialog)
#if defined(REBREW_GOLDDE)
#define ADDR_14ABBB0 0x1450b10
#define ADDR_14ABBD4 0x1450b34
#else
#define ADDR_14ABBB0 0x14abbb0
#define ADDR_14ABBD4 0x14abbd4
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
	int tv3;
	int thirds;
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
	int slots[0x2e];
	char numA[0x70];
	char numB[0x30];
	char textA[0x200];
	char textB[0x400];
	Row old[12];
	int i;
	int ret;
	char* p;
	Row* r;

	cnt = 0;
	ent = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) building];
	nSlots = 0;
	hA = -1;
	sel = -1;
	hB = -1;
	hC = -1;
	hD = -1;

	win = d2_OpenJournalBook(
		(unsigned int) winCtx,
		(int) str_Buch,
		4,
		(int) str_Buch_Soeldnerbuch_1,
		(int) str_Buch_Personalbuch_2,
		(int) str_Buch_Personalbuch_3,
		(int) str_Buch_Personalbuch_4
	);
	d2_UpdatePagedPanel(win);
	gm_FormatEntityTitleAndName(*(unsigned short*) (building + 0x27), 1, 2, numA);
	gm_FormatEntityTitleAndName(*(unsigned short*) (building + 0x25), 1, 2, numB);
	p = gm_FindBuildingOwner((int) building);
	if (p == 0) {
		strcpy(txtName, *(char**) ADDR_14ABC28);
	}
	else {
		gm_FormatEntityTitleAndName(*(unsigned short*) p, 1, 1, txtName);
	}

	d2_SetForm(*(int*) (win + 0x228), 3);
	io_AppendText((char*) ADDR_68BEAC);
	io_AppendText((char*) ADDR_6AC33C);
	hE = d2_GetWindowListItem(*(int*) (win + 0x228), 3, io_AppendText((char*) 0x413e));
	d2_SetForm(*(int*) (win + 0x228), 3);
	for (i = 0; i < 4;) {
		d2_SetForm(*(int*) (win + 0x228 + i * 4), 1);
		io_AppendText((char*) 0x413d);
		if (i == 0) {
			d2_SetForm(*(int*) (win + 0x228), 5);
		}
		else {
			d2_SetForm(*(int*) (win + 0x228 + i * 4), 4);
		}
		io_AppendText((char*) ADDR_6A2310, (char*) 0x4143, ++i);
	}
	d2_SetForm(*(int*) (win + 0x230), 3);

	cnt = *(int*) ADDR_772514;
	pIt = (int*) (ADDR_1015F4C + cnt * 0x3cc);
	tv3 = *pIt / 2;
	tv2 = *(int*) ((char*) pIt + 0x10) / 2;

	for (i = 0; i < 12; i++) {
		rows[i].entity_record = 0;
		rows[i].selection_element = -1;
	}

	pIt = (int*) (win + 0x22c);
	cnt = 0;
	pg = 1;
	i = 0;
	while (1) {
		if (i >= (((BUILDING_PROTOTYPE*) ent)->capacity_232 + ((BUILDING_PROTOTYPE*) ent)->capacity_231)) {
			break;
		}
		tv = cnt / 2;
		if (tv >= 2) {
			cnt = 0;
			tv = 0;
			pg++;
			pIt++;
			if (pg > 3) {
				break;
			}
		}
		d2_SetForm(*pIt, 3);
		rows[i].window_id = *pIt;
		rows[i].row_x = cnt % 2 * tv3 + 0x10;
		tv = tv * tv2 + 0x11;
		rows[i].row_y = tv;
		sel = rows[i].row_x + 0x18;
		rows[i].selection_element = d2_AddElementToWindow(sel, tv, 0x5db, *(int*) ADDR_772514);
		if (i == 0) {
			hB = d2_CreateRadioGroup(1, rows[i].selection_element);
		}
		else {
			d2_AddToRadioGroup(hB, rows[i].selection_element);
		}
		rows[i].name_label = d2_ShowTxt(sel - 0x36, tv - 0x11, *(char**) ADDR_14ABC28, *(int*) ADDR_772514);
		GUI(rows[i].selection_element).f5c = 1;
		GUI(rows[i].name_label).w = 0xa0;
		GUI(rows[i].name_label).f6c = 1;
		rows[i].value_label = d2_ShowTxt(sel - 0x36, tv + 0x44, (char*) ADDR_6B5C60, *(int*) ADDR_772514);
		rows[i].entity_record = 0;
		GUI(rows[i].value_label).w = 0xa0;
		GUI(rows[i].value_label).f6c = 1;
		rows[i].portrait_element = -1;
		rows[i].relation_gauge = -1;
		for (tv = 0; tv < 6; tv++) {
			rows[i].extra_element_ids[tv] = -1;
		}
		cnt++;
		i++;
		if (i < 12) {
			continue;
		}
		break;
	}

	tv2 = i;
	d2_SetForm(*(int*) (win + 0x228), 3);
	d2_CreateGauge(*(int*) (*(int*) ADDR_77255C + 0xc) / 2 - 0x18, 0x20, &gage);
	cnt = d2_ShowTxt(gage.row_x, gage.row_y - 0x20, *(char**) ADDR_14ABBD4, *(int*) ADDR_772514);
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
		if (*(int*) ADDR_100F1DC != -1 && *(int*) ADDR_67D370 == hE && nSlots != 0 &&
			(ret = d2_RunBonusAmountDialog()) != 0) {
			tv = ret / nSlots;
			thirds = tv / 3;
			pg = *(unsigned char*) ADDR_773D75;
			tv3 = gm_ConvertUnitsToAmount(ret, pg);
			if (gm_CheckEntityStock(
					(void*) (ADDR_7F4CA0 + *(unsigned short*) ADDR_774970 * 0x21c),
					tv3,
					*(unsigned char*) ADDR_773D75
				)) {
				r = rows;
				i = tv2;
				if (tv2 > 0) {
					do {
						if (r->entity_record != 0) {
							cm_SendLogAction(ADDR_6AC2BC);
							tv3 = gm_ConvertUnitsToAmount(tv, *(unsigned char*) ADDR_773D75);
							cm_RequestMoveCredits(
								*(int*) (r->entity_record + 4),
								-1,
								*(unsigned char*) ADDR_773D75,
								tv3
							);
							cm_RequestCopyEntityData(
								*(int*) (ADDR_7F4CA4 + *(unsigned short*) ADDR_774970 * 0x21c),
								*(int*) (r->entity_record + 4),
								thirds,
								0
							);
							cm_SendTraceEnd(ADDR_6AC2BC);
						}
						r++;
					} while (--i);
				}
				cm_RequestMoveCredits(
					-1,
					*(int*) (ADDR_7F4CA4 + *(unsigned short*) ADDR_774970 * 0x21c),
					*(unsigned char*) ADDR_773D75,
					gm_ConvertUnitsToAmount(ret, *(unsigned char*) ADDR_773D75)
				);
			}
		}
		p = gm_FindBuildingOwner((int) building);
		if (p != 0 && *(unsigned short*) p != *(unsigned short*) ADDR_774970 && p[8] != 0) {
			if (gage.portrait_element == -1) {
				gage.entity_record = (unsigned char*) p;
				d2_UpdateGauge((int) p, (int) &gage, 0);
			}
			goto owner_done;
		}
		if (p == 0 || p[8] == 0) {
			if (gage.portrait_element != -1) {
				gage.entity_record = 0;
				d2_ClearGauge((int*) &gage);
				hA = -1;
			}
		}
	owner_done:
		if (*(int*) ADDR_100F1DC != -1 && *(int*) ADDR_67D370 == gage.selection_element &&
			gage.selection_element != -1) {
			pIt = (int*) (win + 0x228);
			for (i = 3; i; i--) {
				d2_SetForm(*pIt, 2);
				io_AppendText((char*) ADDR_6811B0);
				pIt++;
			}
			hA = -1;
			sel = cnt;
			if (gage.entity_record == 0 && gage.row_state != 2) {
				tv = (int) gm_GetHireWage(
					(unsigned char*) (ADDR_7F4CA0 + *(unsigned short*) (building + 0x27) * 0x21c),
					*(unsigned char*) building,
					(int) gage.entity_record,
					-1
				);
				d2_SetForm(gage.window_id, 2);
				hD = d2_GetWindowListItem(
					gage.window_id,
					2,
					io_AppendText((char*) 0x1a22, tv, (((BUILDING_PROTOTYPE*) ent)->worker_kind[0]) + 0x130)
				);
			}
			else if (gage.row_state == 1) {
				d2_SetForm(gage.window_id, 2);
				io_AppendText((char*) ADDR_6811B0);
				hB = d2_GetWindowListItem(
					gage.window_id,
					2,
					io_AppendText((char*) 0x1a21, *(unsigned short*) gage.entity_record)
				);
			}
		}
		if (*(int*) ADDR_100F1DC == -1) {
			goto after2;
		}
		if (*(int*) ADDR_67D370 != hD || p != 0) {
			goto packet2;
		}
		p = he_StartHandlungSearch(2, (int) p, 7, 3, *(int*) (building + 1));
		if (p != 0) {
			do {
				if (p[0xac] == 0) {
					goto packet2;
				}
				p = he_fn_Handlung();
			} while (p != 0);
		}
		memset(pkt, 0, 0xf8);
		((HE_MESSAGE_HEADER*) pkt)->f_c.s32 = *(int*) (building + 1);
		((HE_MESSAGE_HEADER*) pkt)->f_4.u8 = 7;
		((HE_MESSAGE_HEADER*) pkt)->f_36.u8 = 1;
		((HE_MESSAGE_HEADER*) pkt)->game_time_slice = *(int*) ADDR_7F4C08;
		*(int*) (pkt + 0x5c) = 1;
		((HE_MESSAGE_HEADER*) pkt)->f_8.s32 = *(int*) (ADDR_7F4CA4 + *(unsigned short*) ADDR_774970 * 0x21c);
		((HE_MESSAGE_HEADER*) pkt)->game_time = *(int*) ADDR_7F4C00;
		((HE_MESSAGE_HEADER*) pkt)->game_time_hour.s32 = *(int*) ADDR_7F4C04;
		((HE_MESSAGE_HEADER*) pkt)->game_time_tail.u16 = *(unsigned short*) ADDR_7F4C0C;
		if (gm_CheckEntityType((int) building)) {
			*(int*) (pkt + 0x5c) = -1;
		}
		else {
			*(int*) (pkt + 0x5c) = *(int*) (*(int*) ADDR_7746CC + 2);
		}
		*(unsigned char*) (pkt + 0x58) = 0;
		cm_SendCopyEntityData(pkt);
		io_FormatTextBuffer(textA, (char*) 0x1939, (((BUILDING_PROTOTYPE*) ent)->worker_kind[0]) + 0x130);
		d2_ShowModalMessageBox(textA, 0);

	packet2:
		if (*(int*) ADDR_100F1DC == -1) {
			goto after2;
		}
		if (*(int*) ADDR_67D370 != hE) {
			goto after2;
		}
		if (gage.entity_record == 0) {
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
		((HE_MESSAGE_HEADER*) pkt)->f_8.s32 = *(int*) (ADDR_7F4CA4 + *(unsigned short*) ADDR_774970 * 0x21c);
		((HE_MESSAGE_HEADER*) pkt)->game_time = *(int*) ADDR_7F4C00;
		((HE_MESSAGE_HEADER*) pkt)->game_time_hour.s32 = *(int*) ADDR_7F4C04;
		((HE_MESSAGE_HEADER*) pkt)->game_time_tail.u16 = *(unsigned short*) ADDR_7F4C0C;
		((HE_MESSAGE_HEADER*) pkt)->game_time_slice = *(int*) ADDR_7F4C08;
		*(int*) (pkt + 0x5c) = *(int*) (gage.entity_record + 4);
		cm_SendCopyEntityData(pkt);
		for (i = 0; i < 3; i++) {
			d2_SetForm(*(int*) (win + 0x228 + i * 4), 2);
			io_AppendText((char*) ADDR_6811B0);
		}
		hA = -1;
		hB = -1;
		sel = -1;

	after2:
		for (i = 0; i < 0x114; i++) {
			((int*) old)[i] = ((int*) rows)[i];
		}
		for (i = 0; i < tv2; i++) {
			rows[i].entity_record = 0;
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
				if (rows[tv].entity_record == (unsigned char*) r) {
					break;
				}
			}
			if (tv < tv2) {
				continue;
			}
			for (tv = 0; tv < tv2; tv++) {
				if (rows[tv].entity_record == 0) {
					rows[tv].entity_record = (unsigned char*) r;
					break;
				}
			}
		}
		for (i = 0; i < tv2; i++) {
			if (rows[i].entity_record == old[i].entity_record) {
				continue;
			}
			if (rows[i].portrait_element != -1) {
				d2_DestroyElement(rows[i].portrait_element);
				rows[i].portrait_element = -1;
			}
			if (rows[i].relation_gauge != -1) {
				d2_DestroyElement(rows[i].relation_gauge);
				rows[i].relation_gauge = -1;
			}
			for (tv = 0; tv < 6; tv++) {
				if (rows[i].extra_element_ids[tv] != -1) {
					d2_DestroyElement(rows[i].extra_element_ids[tv]);
					rows[i].extra_element_ids[tv] = -1;
				}
			}
		}
		p = he_StartHandlungSearch(2, 0, 6, 3, *(int*) (building + 1));
		pIt = (int*) (p + 0xb0);
		hC = tv2;
		i = 0;
		if (tv2 > 0) {
			r = rows;
			do {
				if (r->entity_record != 0) {
					if (r->portrait_element == -1) {
						d2_SetForm(r->window_id, 3);
						r->portrait_element = d2_AddElementToWindow(
							r->row_x + 0x1a,
							r->row_y,
							*(int*) (r->entity_record + 0x18c),
							*(int*) ADDR_772514
						);
						gm_FormatEntityTitleAndName(*(unsigned short*) r->entity_record, 1, 1, txtNum);
						d2_SetLabelText(r->name_label, txtNum);
						GUI(r->name_label).f6c = 1;
						GUI(r->name_label).w = 0xa0;
						r->relation_gauge = d2_AddWindowValueGauge(
							r->row_x + 0xc,
							r->row_y + 0x32,
							0x40,
							0,
							0x64,
							0x75,
							0x42,
							*(int*) ADDR_772514
						);
						r->row_state = 1;
						GUI(r->relation_gauge).f4c = 1;
					}
					if (r->relation_gauge != -1) {
						tv = gm_GetEntityRelation(*(unsigned short*) ADDR_774970, *(unsigned short*) r->entity_record);
						d2_SetElementValue(
							r->relation_gauge,
							0,
							0x64,
							(int) ((tv + dbl_128_0) * dbl_100_0 * dbl_0_00392156862745098)
						);
					}
				}
				else if (p != 0 && p[0xac] == 0x13 && *pIt != 0) {
					strcpy(txtWorker, *(char**) ADDR_14ABBB0);
					r->row_state = 2;
					d2_SetLabelText(r->name_label, txtWorker);
					GUI(r->name_label).w = 0xa0;
					GUI(r->name_label).h = 0x28;
				}
				else {
					if (r->portrait_element != -1) {
						d2_DestroyElement(r->portrait_element);
						r->portrait_element = -1;
					}
					if (r->relation_gauge != -1) {
						d2_DestroyElement(r->relation_gauge);
						r->relation_gauge = -1;
					}
					for (tv = 0; tv < 6; tv++) {
						if (r->extra_element_ids[tv] != -1) {
							d2_DestroyElement(r->extra_element_ids[tv]);
							r->extra_element_ids[tv] = -1;
						}
					}
					strcpy(txtDefault, *(char**) ADDR_14ABC28);
					r->row_state = 0;
					d2_SetLabelText(r->name_label, txtDefault);
					GUI(r->name_label).w = 0xa0;
					GUI(r->name_label).h = 0x28;
					d2_SetLabelText(r->value_label, (char*) ADDR_6B5C60);
				}
				r++;
				pIt++;
			} while (--hC);
		}
		if (hA != -1 && sel != -1 && rows[sel].entity_record == 0) {
			hA = -1;
			sel = -1;
			for (i = 0; i < 3; i++) {
				d2_SetForm(*(int*) (win + 0x228 + i * 4), 2);
				io_AppendText((char*) ADDR_6811B0);
			}
		}
		if (*(int*) ADDR_100F1DC != -1) {
			for (i = 0; i < 12; i++) {
				if (rows[i].selection_element != *(int*) ADDR_67D370) {
					continue;
				}
				for (tv = 0; tv < 3; tv++) {
					d2_SetForm(*(int*) (win + 0x228 + tv * 4), 2);
					io_AppendText((char*) ADDR_6811B0);
				}
				hA = -1;
				sel = i;
				if (rows[i].entity_record != 0 && rows[i].row_state == 1) {
					d2_SetForm(rows[i].window_id, 2);
					io_AppendText((char*) ADDR_6811B0);
					hA = d2_GetWindowListItem(
						rows[i].window_id,
						2,
						io_AppendText((char*) 0x413f, *(unsigned short*) rows[i].entity_record)
					);
				}
			}
			if (*(int*) ADDR_67D370 == hA && sel != -1) {
				io_FormatTextBuffer(textB, (char*) 0x4140, *(unsigned short*) rows[sel].entity_record);
				if (d2_ShowModalMessageBox(textB, 1) != 0) {
					for (i = 0; i < 3; i++) {
						d2_SetForm(*(int*) (win + 0x228 + i * 4), 2);
						io_AppendText((char*) ADDR_6811B0);
					}
					gm_ApplyEntityHealthDelta(*(unsigned short*) rows[sel].entity_record, -1000);
					sel = -1;
				}
			}
		}
	}

	if (hB != -1) {
		d2_ClearRadioGroup(hB);
	}
	d3_CloseBookPagerDialog(win);
	d3_EndCameraAndUiMode();
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Generated by the text lead pass. */
#pragma data_seg(".text")
