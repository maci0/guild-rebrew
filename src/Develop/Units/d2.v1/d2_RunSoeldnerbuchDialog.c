#include "Develop/Units/d3/d3_object.h"

#include <string.h>
extern char str_7A[4];
extern char str_6A[4];
extern char str_s_i[6];
extern char str_empty[];
extern unsigned short gm_LocalPlayerSlot;
extern char str_dollar_C[];

/*
 * Personnel book window controller.  Native extent 0x005b7880..0x005b8752
 * (3794 bytes), chkstk frame 0x110c, no frame pointer, saved registers
 * ebx/ebp/esi/edi.  Native order:
 *
 * 1. Building record and book window (d2_OpenJournalBook / d2_UpdatePagedPanel), id
 *    buffers through gm_FormatEntityTitleAndName, header labels and the four slot buttons.
 * 2. Twelve 0x5c-byte row records laid out over three pages, four rows per
 *    page; each row carries a radio button (d2_CreateRadioGroup / d2_AddToRadioGroup), a
 *    d2 icon, a label and a value control.
 * 3. Dialog loop: broadcast gating, per-row packet builds (types 6, 0x31,
 *    0x32), row refresh from the entity table at 0x7f4ca0 (0x21c-byte
 *    entities), the old-area diff and the label/value repaint.
 *
 * The frame is one aggregate at chkstk offset 0.  Frame layout (native esp
 * offsets; four saved registers sit below it):
 *   0x000 15 scalar slots
 *   0x03c message packet, 0xf8 bytes (f28/f2c/f30/w34, flag at +0x36,
 *         handle at +0x58, per-row flags at +0x5c, trailing value at +0x8c)
 *   0x134 twelve row records, 0x5c each
 *   0x584 0x60 name buffer
 *   0x5e4 0x80 worker buffer
 *   0x664 0x80 default buffer
 *   0x6e4 0x80 number buffer
 *   0x764 slot table, 0x26 ints
 *   0x7fc 0x60 number buffer
 *   0x85c 0x60 number buffer
 *   0x8bc 0x400 text buffer
 *   0xcbc second twelve-row block
 */

typedef struct {
	int id;    /* +0x00 */
	char type; /* +0x04 */
	char pad05[3];
	int owner_entity_id;    /* +0x08 */
	int building_entity_id; /* +0x0c */
	int f10;                /* +0x10 */
	char pad14[0x28 - 0x14];
	int f28;   /* +0x28 */
	int f2c;   /* +0x2c */
	int f30;   /* +0x30 */
	short w34; /* +0x34 */
	char b36;  /* +0x36 */
	char pad37[0x58 - 0x37];
	char b58; /* +0x58 */
	char b59; /* +0x59 */
	char pad5a[0x5c - 0x5a];
	int row_action_flags[12]; /* +0x5c */
	int f8c;                  /* +0x8c */
	char pad90[0xf8 - 0x90];
} MSG;
/* SIZE 0xf8 */

typedef struct {
	int row_x;                    /* +0x00 */
	int row_y;                    /* +0x04 */
	unsigned char* entity_record; /* +0x08 */
	int selection_element;        /* +0x0c */
	int relation_gauge;           /* +0x10 */
	int name_label;               /* +0x14 */
	int value_label;              /* +0x18 */
	int portrait_element;         /* +0x1c */
	unsigned char row_state;      /* +0x20 */
	char pad21[0x28 - 0x21];
	int extra_element_ids[6]; /* +0x28 */
	char pad40[0x58 - 0x40];
	int window_id; /* +0x58 */
} Row;
/* SIZE 0x5c */

typedef struct {
	char pad0[0x18];
	int w; /* +0x18 */
	int h; /* +0x1c */
	char pad20[0x4c - 0x20];
	int f4c; /* +0x4c */
	char pad50[0x5c - 0x50];
	int f5c; /* +0x5c */
	char pad60[0x6c - 0x60];
	int f6c; /* +0x6c */
	char pad70[0x2f4 - 0x70];
} Ctl;
/* SIZE 0x2f4 */

typedef struct {
	int* pIt;
	int pg;
	int cnt;
	int hA;
	char* win;
	int tv;
	int hB;
	int hC;
	int tv3;
	int hD;
	unsigned char* ent;
	int hRadio;
	int nSlots;
	int tv2;
	int hE;
	MSG msg;
	Row rows[12];
	char txtName[0x60];
	char txtWorker[0x80];
	char txtDefault[0x80];
	char txtNum[0x80];
	int slots[0x26];
	char numB[0x60];
	char numA[0x60];
	char text[0x400];
	Row old[12];
} FRAME;
/* SIZE 0x110c */

#define GUI(i) (((D2_CONTROL_TL*) d2_Controls)[i])

extern int lpGebaeudePROT;
extern unsigned char gm_ActiveTownIndex;
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/Units/d2.v1/d2_gui.h"
void* d2_OpenJournalBook(unsigned int, int, int, ...);
void d2_UpdatePagedPanel(char*);
void d2_HandleBookPageButton(char*);
int gm_FormatEntityTitleAndName(int, int, int, char*);
char* gm_FindBuildingOwner(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
void d2_SetOverlayAnimation(int, int);
int main_RunFrameLoop(void*, int);
void d2_TurnBookPagesForward(char*);
void d2_TurnBookPagesBack(char*);
int gm_ConvertUnitsToAmount(int, int);
int gm_CheckEntityStock(void*, int, int);
void cm_SendLogAction(int);
void cm_RequestMoveCredits(int, int, int, int);
void cm_RequestCopyEntityData(int, int, int, int);
void cm_SendTraceEnd(int);
void cm_SendCopyEntityData(void*);
void d2_DestroyElement(int);
int gm_CollectBuildingObjectSlots(unsigned char*, int*);
int d2_AddElementToWindow(int, int, int, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
int d2_SetLabelText(int, char*);
int d2_EqualizeWindowButtonWidths(int, int, char*, int);
int he_StartHandlungSearch(int, int, int, int, int);
float gm_GetHireWage(unsigned char*, int, int, int);
int d2_ShowModalMessageBox(char*, int);
int io_FormatTextBuffer(char*, char*, ...);
int gm_GetEntityRelation(int, int);
void d2_CreateGuiWindow(int, int, int, int);
int d2_CreateRadioGroup(int, int);
void d3_CloseBookPagerDialog(char*);
int gm_CheckEntityType(char*);
#include "Develop/DieGildeAddOn/game/entity_record.h"
extern char str_Buch[5];
extern char str_Buch_Personalbuch_2[20];
extern char str_Buch_Personalbuch_3[20];
extern char str_Buch_Personalbuch_4[20];
extern char str_Buch_Soeldnerbuch_1[20];
extern char str_pay_worker[];
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern int sv_SelectedBuilding;
extern int d2_DialogCloseRequested;
extern int d2_DialogButtonAction;
extern int io_RightButtonReleased;
extern unsigned char io_LastKeyScancode;
#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x59a080: paired native operands (D18) */
#define ADDR_1015F4C 0xfbb3ac
#define ADDR_1015F50 0xfbb3b0 /* window-table delta 0x5aba0, as 0x1015f4c */
#define ADDR_14ABBB0 0x1450b10
#define ADDR_14ABBF8 0x1450b58
#define ADDR_14ABC28 0x1450b88
#else
#define ADDR_1015F4C 0x1015f4c
#define ADDR_1015F50 0x1015f50
#define ADDR_14ABBB0 0x14abbb0
#define ADDR_14ABBF8 0x14abbf8
#define ADDR_14ABC28 0x14abc28
#endif
/* ADDRESS: GOLDTL 0x005b7880 */
/* ADDRESS: GOLDDE 0x0059a080 */
void d2_RunSoeldnerbuchDialog(unsigned char* building, int buildingId)
{
	FRAME f;
	char* p;
	Row* r;
	int i = 0;
	int n;
	int y;
	int perRow;
	int entityId;
	char* winp;
	double percent;

	f.hC = -1;
	f.hB = -1;
	f.hD = -1;
	f.hA = -1;
	f.hRadio = -1;
	f.nSlots = 0;
	f.ent = (unsigned char*) ((int) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[building[0]]);
	f.win = d2_OpenJournalBook(
		buildingId,
		(int) str_Buch,
		4,
		(int) str_Buch_Soeldnerbuch_1,
		(int) str_Buch_Personalbuch_2,
		(int) str_Buch_Personalbuch_3,
		(int) str_Buch_Personalbuch_4
	);
	winp = f.win;
	d2_UpdatePagedPanel(winp);
	gm_FormatEntityTitleAndName(*(unsigned short*) (building + 0x27), 1, 2, f.numA);
	gm_FormatEntityTitleAndName(*(unsigned short*) (building + 0x25), 1, 2, f.numB);
	p = gm_FindBuildingOwner((int) building);
	if (p == 0) {
		char* src;
		int k;
		src = *(char**) ADDR_14ABC28;
		for (k = 0;; k++) {
			f.txtName[k] = src[k];
			if (src[k] == 0) {
				break;
			}
		}
	}
	else {
		gm_FormatEntityTitleAndName(*(unsigned short*) p, 1, 1, f.txtName);
	}
	d2_SetForm(*(int*) (winp + 0x228), 3);
	io_AppendText(str_7A);
	io_AppendText(str_6A);
	f.hE = d2_GetWindowListItem(*(int*) (winp + 0x228), 3, io_AppendText((char*) 0x1a20));
	d2_SetForm(*(int*) (winp + 0x228), 3);
	for (i = 0; i < 4; i++) {
		d2_SetForm(*(int*) (winp + 0x228 + i * 4), 1);
		io_AppendText((char*) 0x1a1d);
		if (i == 0) {
			d2_SetForm(*(int*) (winp + 0x228), 5);
		}
		else {
			d2_SetForm(*(int*) (winp + 0x228 + i * 4), 4);
		}
		io_AppendText(str_s_i, (char*) 0x1a37, i + 1);
	}
	d2_SetForm(*(int*) (winp + 0x230), 3);

	n = *(int*) ((int) &d2_CurrentWindowId) * 0x3cc;
	f.tv3 = *(int*) (ADDR_1015F4C + n) / 2;
	f.tv2 = *(int*) (ADDR_1015F50 + n) / 2;
	for (i = 0; i < 12; i++) {
		f.rows[i].entity_record = 0;
		f.rows[i].selection_element = -1;
	}

	f.pIt = (int*) (winp + 0x22c);
	f.cnt = 0;
	f.pg = 1;
	i = 0;
	while (1) {
		if (i >= (f.ent[0x232] + f.ent[0x231])) {
			break;
		}
		if (f.cnt / 2 >= 2) {
			f.cnt = 0;
			f.pg++;
			f.pIt++;
			if (f.pg > 3) {
				break;
			}
		}
		d2_SetForm(*f.pIt, 3);
		f.rows[i].window_id = *f.pIt;
		f.tv = f.cnt % 2 * f.tv3 + 0x10;
		f.rows[i].row_x = f.tv;
		f.rows[i].row_y = f.cnt / 2 * f.tv2 + 0x11;
		f.tv = f.tv + 0x18;
		f.rows[i].selection_element =
			d2_AddElementToWindow(f.tv, f.rows[i].row_y, 0x5db, *(int*) ((int) &d2_CurrentWindowId));
		if (i == 0) {
			f.hRadio = d2_CreateRadioGroup(1, f.rows[i].selection_element);
		}
		else {
			d2_AddToRadioGroup(f.hRadio, f.rows[i].selection_element);
		}
		f.tv -= 0x36;
		f.rows[i].name_label = d2_EqualizeWindowButtonWidths(
			f.tv,
			f.rows[i].row_y - 0x11,
			*(char**) ADDR_14ABC28,
			*(int*) ((int) &d2_CurrentWindowId)
		);
		GUI(f.rows[i].selection_element).value_05c = 1;
		GUI(f.rows[i].name_label).width = 0xa0;
		GUI(f.rows[i].name_label).value_06c = 1;
		f.rows[i].value_label =
			d2_EqualizeWindowButtonWidths(f.tv, f.rows[i].row_y + 0x44, str_empty, *(int*) ((int) &d2_CurrentWindowId));
		f.rows[i].entity_record = 0;
		GUI(f.rows[i].value_label).width = 0xa0;
		GUI(f.rows[i].value_label).value_06c = 1;
		f.rows[i].portrait_element = -1;
		f.rows[i].relation_gauge = -1;
		for (n = 0; n < 6; n++) {
			((int*) f.rows[i].extra_element_ids)[n] = -1;
		}
		i++;
		f.cnt++;
		if (i >= 12) {
			break;
		}
	}
	f.cnt = i;

	d2_SetOverlayAnimation(0, 0);
	while (main_RunFrameLoop((void*) d2_RunSoeldnerbuchDialog, 0x677c7)) {
		if (*(int*) ((int) &io_RightButtonReleased)) {
			*(int*) ((int) &d2_DialogCloseRequested) = 1;
		}
		d2_UpdatePagedPanel(f.win);
		d2_HandleBookPageButton(f.win);
		if (*(unsigned char*) ((int) &io_LastKeyScancode) == 0xcd) {
			d2_TurnBookPagesForward(f.win);
		}
		if (*(unsigned char*) ((int) &io_LastKeyScancode) == 0xcb) {
			d2_TurnBookPagesBack(f.win);
		}
		if (*(f.win + 0x270)) {
			goto L7e3d;
		}
		if (*(int*) ((int) &d2_DialogButtonAction) != -1 && *(int*) ((int) &d2_CurrentElementId) == f.hE &&
			f.nSlots != 0) {
			n = d2_PromptSoeldnerAmountDialog();
			if (n == 0) {
				goto L7e3d;
			}
			perRow = n / f.nSlots;
			y = perRow / 3;
			if (gm_CheckEntityStock(
					(void*) ((int) &(
						(ENTITY_RECORD*) ((int) gm_EntitySlotTable)
					)[*(unsigned short*) ((int) &gm_LocalPlayerSlot)]),
					gm_ConvertUnitsToAmount(n, gm_ActiveTownIndex),
					gm_ActiveTownIndex
				)) {
				f.pIt = (int*) &f.rows[0].entity_record;
				f.pg = f.cnt;
				if (f.pg > 0) {
					do {
						p = (char*) *f.pIt;
						if (p != 0) {
							cm_SendLogAction(((int) str_pay_worker));
							cm_RequestMoveCredits(
								*(int*) (p + 4),
								-1,
								gm_ActiveTownIndex,
								gm_ConvertUnitsToAmount(perRow, gm_ActiveTownIndex)
							);
							cm_RequestCopyEntityData(
								*(int*) ((int) &(
											 (ENTITY_RECORD*) ((int) gm_EntitySlotTable)
										 )[*(unsigned short*) (int) &gm_LocalPlayerSlot

							] + 4),
								*(int*) (p + 4),
								y,
								0
							);
							cm_SendTraceEnd(((int) str_pay_worker));
						}
						f.pIt = (int*) ((char*) f.pIt + 0x5c);
						f.pg--;
					} while (f.pg != 0);
				}
			}
			cm_RequestMoveCredits(
				-1,
				*(int*) ((int) &(
							 (ENTITY_RECORD*) ((int) gm_EntitySlotTable)
						 )[*(unsigned short*) ((int) &gm_LocalPlayerSlot)] +
						 4),
				gm_ActiveTownIndex,
				gm_ConvertUnitsToAmount(n, gm_ActiveTownIndex)
			);
		}
	L7e3d:
		n = f.cnt;
		{
			int* dst;
			int* src;
			dst = (int*) f.rows;
			src = (int*) f.old;
			for (i = 0x114; i != 0; i--) {
				*src = *dst;
				dst++;
				src++;
			}
		}
		if (n > 0) {
			for (i = 0; i < n; i++) {
				f.rows[i].entity_record = 0;
			}
		}
		f.nSlots = gm_CollectBuildingObjectSlots(building, f.slots);
		for (i = 0; i < 12; i++) {
			entityId = f.slots[0x19 + i];
			if (entityId == 0xffff) {
				continue;
			}
			p = (char*) ((int) &((ENTITY_RECORD*) ((int) gm_EntitySlotTable))[entityId]);
			if (*(char*) ((int) &((ENTITY_RECORD*) ((int) gm_EntitySlotTable))[entityId] + 0x164) != 0) {
				continue;
			}
			for (y = 0;; y++) {
				if (y >= n) {
					break;
				}
				if (f.rows[y].entity_record == (unsigned char*) p) {
					break;
				}
			}
			if (y < n) {
				continue;
			}
			for (y = 0;; y++) {
				if (y >= n) {
					break;
				}
				if (f.rows[y].entity_record == 0) {
					f.rows[y].entity_record = (unsigned char*) p;
					break;
				}
			}
			if (y >= n) {
				continue;
			}
		}
		if (f.cnt > 0) {
			f.pg = f.cnt;
			i = 0;
			while (f.pg > 0) {
				if (f.rows[i].entity_record != f.old[i].entity_record) {
					if (f.rows[i].portrait_element != -1) {
						d2_DestroyElement(f.rows[i].portrait_element);
						f.rows[i].portrait_element = -1;
					}
					if (f.rows[i].relation_gauge != -1) {
						d2_DestroyElement(f.rows[i].relation_gauge);
						f.rows[i].relation_gauge = -1;
					}
					for (y = 0; y < 6; y++) {
						if (f.rows[i].extra_element_ids[y] != -1) {
							d2_DestroyElement(f.rows[i].extra_element_ids[y]);
							f.rows[i].extra_element_ids[y] = -1;
						}
					}
				}
				i++;
				f.pg--;
			}
		}

		f.pg = he_StartHandlungSearch(2, 0, 6, 3, *(int*) (building + 1));
		f.pIt = (int*) (f.pg + 0xb0);
		f.tv3 = n;
		i = 0;
		if (n > 0) {
			r = f.rows;
			do {
				if (r->entity_record != 0) {
					if (r->portrait_element == -1) {
						d2_SetForm(r->window_id, 3);
						r->portrait_element = d2_AddElementToWindow(
							r->row_x + 0x1a,
							r->row_y,
							*(int*) (r->entity_record + 0x18c),
							*(int*) ((int) &d2_CurrentWindowId)
						);
						gm_FormatEntityTitleAndName(*(unsigned short*) r->entity_record, 1, 1, f.txtNum);
						d2_SetLabelText(r->name_label, f.txtNum);
						GUI(r->name_label).value_06c = 1;
						GUI(r->name_label).width = 0xa0;
						r->relation_gauge = d2_AddWindowValueGauge(
							r->row_x + 0xc,
							r->row_y + 0x32,
							0x40,
							0,
							0x64,
							0x75,
							0x42,
							*(int*) ((int) &d2_CurrentWindowId)
						);
						r->row_state = 1;
						GUI(r->relation_gauge).disabled = 1;
					}
					if (r->relation_gauge != -1) {
						f.tv = gm_GetEntityRelation(
							*(unsigned short*) ((int) &gm_LocalPlayerSlot),
							*(unsigned short*) r->entity_record
						);
						percent = (f.tv + 128.0) * 100.0;
						d2_CreateGuiWindow(r->relation_gauge, 0, 0x64, (percent * 0.00392156862745098));
					}
				}
				else if (f.pg != 0 && ((char*) f.pg)[0xac] == 0x13 && *f.pIt != 0) {
					{
						char* src;
						int k;
						src = *(char**) ADDR_14ABBB0;
						for (k = 0;; k++) {
							f.txtWorker[k] = src[k];
							if (src[k] == 0) {
								break;
							}
						}
					}
					r->row_state = 2;
					d2_SetLabelText(r->name_label, f.txtWorker);
					GUI(r->name_label).width = 0xa0;
					GUI(r->name_label).height = 0x28;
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
					for (y = 0; y < 6; y++) {
						if (r->extra_element_ids[y] != -1) {
							d2_DestroyElement(r->extra_element_ids[y]);
							r->extra_element_ids[y] = -1;
						}
					}
					{
						char* src;
						int k;
						src = *(char**) ADDR_14ABC28;
						for (k = 0;; k++) {
							f.txtDefault[k] = src[k];
							if (src[k] == 0) {
								break;
							}
						}
					}
					r->row_state = 0;
					d2_SetLabelText(r->name_label, f.txtDefault);
					GUI(r->name_label).width = 0xa0;
					GUI(r->name_label).height = 0x28;
					d2_SetLabelText(r->value_label, str_empty);
				}
				r++;
				f.pIt++;
				f.tv3--;
			} while (f.tv3 != 0);
		}

		if (f.hB != -1 && f.hA != -1 && f.rows[f.hA].entity_record == 0) {
			f.hA = -1;
			f.hB = -1;
			f.hC = -1;
			f.hD = -1;
			for (i = 0; i < 3; i++) {
				d2_SetForm(*(int*) (f.win + 0x228 + i * 4), 2);
				io_AppendText(str_dollar_C);
			}
		}
		if (*(int*) ((int) &d2_DialogButtonAction) == -1) {
			goto L870d;
		}
		for (i = 0; i < 12; i++) {
			if (f.rows[i].selection_element != *(int*) ((int) &d2_CurrentElementId)) {
				continue;
			}
			for (y = 0; y < 3; y++) {
				d2_SetForm(*(int*) (f.win + 0x228 + y * 4), 2);
				io_AppendText(str_dollar_C);
			}
			f.hA = i;
			f.hB = -1;
			f.hC = -1;
			f.hD = -1;
			if (f.rows[i].entity_record == 0) {
				n = gm_GetHireWage(
					(unsigned char*) ((int) &(
						(ENTITY_RECORD*) ((int) gm_EntitySlotTable)
					)[*(unsigned short*) (building + 0x27)

				]),
					building[0],
					-1,
					1
				);
				d2_SetForm(f.rows[i].window_id, 2);
				f.hC = d2_GetWindowListItem(f.rows[i].window_id, 2, io_AppendText((char*) 0x1a22, n, (char*) 0x220));
			}
			else if (f.rows[i].row_state == 1) {
				d2_SetForm(f.rows[i].window_id, 2);
				io_AppendText(str_dollar_C);
				f.hB = d2_GetWindowListItem(
					f.rows[i].window_id,
					2,
					io_AppendText((char*) 0x1a21, *(unsigned short*) f.rows[i].entity_record)
				);
				if (*(f.rows[i].entity_record + 0x165) == f.ent[0x230]) {
					f.hD = d2_GetWindowListItem(
						f.rows[i].window_id,
						2,
						io_AppendText((char*) 0x1a25, *(unsigned short*) f.rows[i].entity_record)
					);
				}
			}
		}
		if (*(int*) ((int) &d2_CurrentElementId) == f.hC && f.hA != -1) {
			p = (char*) he_StartHandlungSearch(2, 0, 6, 3, *(int*) (building + 1));
			if (p != 0) {
				*(int*) (p + 0xb0 + f.hA * 4) = 1;
			}
			else {
				memset(&f.msg, 0, 0xf8);
				f.msg.building_entity_id = *(int*) (building + 1);
				f.msg.type = 6;
				f.msg.b36 = 1;
				f.msg.f30 = *(int*) ((int) &gm_GameTimeSliceDword);
				f.msg.owner_entity_id = *(int*) ((int) &(
													 (ENTITY_RECORD*) ((int) gm_EntitySlotTable)
												 )[*(unsigned short*) ((int) &gm_LocalPlayerSlot)

				] + 4);
				f.msg.f28 = *(int*) ((int) &gm_GameTime);
				f.msg.f2c = *(int*) ((int) &gm_GameTimeHour);
				f.msg.w34 = *(short*) ((int) &gm_GameTimeTailWord);
				f.msg.row_action_flags[f.hA] = 1;
				if (gm_CheckEntityType((char*) building) != 0) {
					f.msg.f8c = -1;
				}
				else {
					f.msg.f8c = *(int*) (*(int*) ((int) &sv_SelectedBuilding) + 2);
				}
				f.msg.b59 = 0;
				f.msg.b58 = 0x13;
				cm_SendCopyEntityData(&f.msg);
			}
			f.hA = -1;
			for (i = 0; i < 3; i++) {
				d2_SetForm(*(int*) (f.win + 0x228 + i * 4), 2);
				io_AppendText(str_dollar_C);
			}
			goto L870d;
		}
		if (*(int*) ((int) &d2_CurrentElementId) == f.hB && f.hA != -1) {
			if (d2_ShowModalMessageBox(*(char**) ADDR_14ABBF8, 1) != 0) {
				for (i = 0; i < 3; i++) {
					d2_SetForm(*(int*) (f.win + 0x228 + i * 4), 2);
					io_AppendText(str_dollar_C);
				}
				memset(&f.msg, 0, 0xf8);
				f.msg.type = 0x31;
				f.msg.b36 = 1;
				f.msg.owner_entity_id = *(int*) ((int) &(
													 (ENTITY_RECORD*) ((int) gm_EntitySlotTable)
												 )[*(unsigned short*) ((int) &gm_LocalPlayerSlot)

				] + 4);
				f.msg.building_entity_id = *(int*) (building + 1);
				f.msg.f28 = *(int*) ((int) &gm_GameTime);
				f.msg.f2c = *(int*) ((int) &gm_GameTimeHour);
				f.msg.f30 = *(int*) ((int) &gm_GameTimeSliceDword);
				f.msg.w34 = *(short*) ((int) &gm_GameTimeTailWord);
				*(int*) &f.msg.b58 = *(int*) (f.rows[f.hA].entity_record + 4);
				cm_SendCopyEntityData(&f.msg);
				f.hA = -1;
			}
			goto L870d;
		}
		if (*(int*) ((int) &d2_CurrentElementId) == f.hD && f.hA != -1) {
			p = (char*) f.rows[f.hA].entity_record;
			if (*(int*) (p + 0x174) < 4) {
				io_FormatTextBuffer(f.text, (char*) 0x1a27, 4);
				d2_ShowModalMessageBox(f.text, 0);
			}
			else {
				memset(&f.msg, 0, 0xf8);
				f.msg.type = 0x32;
				f.msg.b36 = 2;
				f.msg.owner_entity_id = *(int*) ((int) &(
													 (ENTITY_RECORD*) ((int) gm_EntitySlotTable)
												 )[*(unsigned short*) ((int) &gm_LocalPlayerSlot)

				] + 4);
				f.msg.building_entity_id = *(int*) (building + 1);
				f.msg.f28 = *(int*) ((int) &gm_GameTime);
				f.msg.f2c = *(int*) ((int) &gm_GameTimeHour);
				f.msg.f30 = *(int*) ((int) &gm_GameTimeSliceDword);
				f.msg.w34 = *(short*) ((int) &gm_GameTimeTailWord);
				*(int*) &f.msg.b58 = *(int*) (p + 4);
				cm_SendCopyEntityData(&f.msg);
				f.hA = -1;
			}
		}
	L870d:;
	}

	if (f.hRadio != -1) {
		d2_ClearRadioGroup(f.hRadio);
	}
	d3_CloseBookPagerDialog(f.win);
	d3_EndCameraAndUiMode();
}
