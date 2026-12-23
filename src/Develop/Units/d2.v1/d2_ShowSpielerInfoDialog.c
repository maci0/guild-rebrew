#include "Develop/DieGildeAddOn/command/cm_change_player_identity_cmd.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/Units/d2.v1/d2_win.h"
extern int main_LoopFlags;
#include "Develop/DieGildeAddOn/game/game_player.h"

extern int io_RightButtonReleased;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char gm_EntitySlotTable[];

struct d2_daterec {
	char day;
	char month;
	short year;
	short time_lo;
	short time_hi;
	short rest;
};

int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_SetFormVisibility(int, int);
void d2_DestroyForm(int);
int d2_GetWindowListItem(int, int, int);
void d2_SetElementEnabled(int, int);
int gm_HasActiveMission(int);
void cm_SendChangePlayerIdentity(int, int);
char* gm_LookupEntityRecordById(int);
float gm_GetEntityAge(unsigned short);
void gm_GetEntityDate(char*, char*);
int gm_CalcPersonBirthDate(char*, char*);
int gm_AccumulateTyped2(char*);
int gm_CalcPersonWealth(unsigned short);
int io_AppendText(char*, ...);
void io_FormatTextBuffer();
int d2_ShowModalMessageBox(char*, int);
void d2_CreateButtonRow(int, int, int*, int, char*, char*);
int main_RunFrameLoop(int, int);
char* he_StartHandlungSearch(int, ...);
char* he_fn_Handlung(void);
int d2_ShowGiftDialog(void*, void*);
int __ftol(void);
#if defined(REBREW_GOLD)
/* Repeated from d2_gui.h: the Gold match depends on both coming first. */
void d2_DrawSkillBar(int, int, char*, int, int);
int d2_ShowTxt(short, short, char*, int);
#define d2_RunStudiumOfferDialog d2_RunStudiumDialog
#endif
#include "Develop/Units/d2.v1/d2_gui.h"
static char str_minus[] = "-";
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
#define PLAYER_INFO_FLAG(id) (((D2_CONTROL_GOLD*) d2_Controls)[(id)].value_05c)
#define PLAYER_INFO_WIDTH(id) (((D2_CONTROL_GOLD*) d2_Controls)[(id)].width)
#define PLAYER_INFO_WINDOW_WIDTH (d2_Windows[d2_CurrentWindowId].width)
#define PLAYER_INFO_PARTNER_LABEL (*(int*) ((char*) txt_TextEntries + 0x7d64))
#else
#define PLAYER_INFO_FLAG(id) (((D2_CONTROL_TL*) d2_Controls)[(id)].value_06c)
#define PLAYER_INFO_WIDTH(id) (((D2_CONTROL_TL*) d2_Controls)[(id)].width)
#define PLAYER_INFO_WINDOW_WIDTH (((D2_WIN*) d2_Windows)[d2_CurrentWindowId].width)
#define PLAYER_INFO_PARTNER_LABEL ((int) txt_TextEntries[TXT_PLAYER_INFO_PARTNER_LABEL])
#endif

#include "Develop/Units/vfs/txt_text_ids.h"
/* ADDRESS: GOLD 0x005c5460 */
/* ADDRESS: GOLDTL 0x005d1790 */
/* ADDRESS: GOLDDETL 0x005b2ff0 */
/* ADDRESS: GOLDDE 0x005c5310 */
void d2_ShowSpielerInfoDialog(void* raw_person, int read_only)
{
	char bufB[512];
	char bufA[512];
	int msg;
	char buf12[64];
	int r5;
	int r4;
	int r3;
	struct d2_daterec dt;
	int r2;
	int r1;
	int h;
	int ok;
	int t;
#if defined(REBREW_GOLD)
	int y;
#endif
	int inx;
	int i;
	int idx;
	int stamp;
	char* p;
	char* q;
	char* r;
	unsigned short* person;

	person = raw_person;
	r5 = -1;
	r3 = -1;
	r1 = -1;
	r4 = -1;
	ok = 0;
	r2 = -1;
	msg = main_LoopFlags;
	h = d2_LoadForm(0, 0, "panel\\info_spieler");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x1f53), *person);
	d2_SetForm(h, 2);
	gm_GetEntityDate((char*) person, (char*) &dt);
	io_FormatTextBuffer(buf12, "*%i.%i.%i", dt.day, dt.month, dt.year);
	io_AppendText("$3>$L%s$A$0>", buf12);
	if (gm_CalcPersonBirthDate((char*) person, (char*) &dt) != 0) {
		io_FormatTextBuffer(buf12, "+%i.%i.%i", dt.day, dt.month, dt.year);
		io_AppendText("$3>$L%s$A$0>", buf12);
		ok = 1;
	}
	else {
		io_AppendText("$5<$R%s$0<$3>$L%i$A$0>", 0x1f54, (int) gm_GetEntityAge(*person));
	}
	if (*((unsigned char*) person + 0x164) != 0) {
		int title_base;
		if (*((char*) person + 9) != 0) {
			title_base = 0x18f;
		}
		else {
			title_base = 0x130;
		}
		io_AppendText("$5<$R%s$0<$3>$L%s$A$0>", 0x1f55, title_base + *((unsigned char*) person + 0x164));
	}
	else if (*((unsigned char*) person + 0x165) != 0) {
		int title_base;
		if (*((char*) person + 9) != 0) {
			title_base = 0x230;
		}
		else {
			title_base = 0x20d;
		}
		io_AppendText("$5<$R%s$0<$3>$L%s$A$0>", 0x1f56, title_base + *((unsigned char*) person + 0x165));
	}
	t = *((char*) person + 9) != 0 ? 0x27b : 0x253;
	if (*((char*) person + 0x166) == 0 && *((char*) person + 0x169) == 0) {
		io_FormatTextBuffer(buf12, "%s", "-");
		io_AppendText("$5<$R%s$0<$3>$L%s$A$0>", 0x1f57, buf12);
	}
	if (*((char*) person + 0x166) != 0 && *((char*) person + 0x169) != 0) {
		io_AppendText(
			"$5<$R%s$0<$3>$L%s$A%s$A$0>",
			0x1f57,
			*((unsigned char*) person + 0x166) + t,
			*((unsigned char*) person + 0x169) + t
		);
	}
	else if (*((char*) person + 0x166) != 0) {
		io_AppendText("$5<$R%s$0<$3>$L%s$A$0>", 0x1f57, *((unsigned char*) person + 0x166) + t);
	}
	else if (*((char*) person + 0x169) != 0) {
		io_AppendText("$5<$R%s$0<$3>$L%s$A$0>", 0x1f57, *((unsigned char*) person + 0x169) + t);
	}
	if (ok == 0) {
		io_AppendText("$5<$R%s$0<$3>$L%T$A$0>", 0x1f58, gm_CalcPersonWealth(*person));
	}
	else {
		gm_CalcPersonWealth(*person);
		io_AppendText("$5<$R%s$0<$3>$L%s$A$0>", 0x1f58, (int) str_minus);
	}
	p = gm_LookupEntityRecordById(*(int*) ((char*) person + 0x5c));
	if (ok != 0) {
		*(unsigned short*) buf12 = *(unsigned short*) str_minus;
		io_AppendText("$5<$R%s$0<$3>$L%s$A$0>", PLAYER_INFO_PARTNER_LABEL, buf12);
	}
	else if (p != 0 && *((unsigned char*) p + 8) > 0) {
		io_FormatTextBuffer(buf12, 0x1f5f, *(unsigned short*) p);
		io_AppendText("$5<$R%s$0<$3>$L%s$A$0>", 0x1f59, buf12);
	}
	else {
		q = he_StartHandlungSearch(1, 0, 0x41);
		while (q != 0) {
			if (*(int*) (q + 0xac) == *(int*) ((char*) person + 4)) {
				r = gm_LookupEntityRecordById(*(int*) (q + 0xb0));
				if (r != 0) {
					io_FormatTextBuffer(buf12, 0x1f5e, *(unsigned short*) r);
					io_AppendText("$5<$R%s$0<$3>$L%s$A$0>", 0x1f59, buf12);
					goto printed;
				}
				break;
			}
			q = he_fn_Handlung();
		}
		if (p != 0) {
			io_FormatTextBuffer(buf12, 0x1f60, *(unsigned short*) p);
			io_AppendText("$5<$R%s$0<$3>$L%s$A$0>", 0x1f59, buf12);
		}
		else {
			io_AppendText("$5<$R%s$0<$3>$L%s$A$0>", 0x1f59, 0x1f5d);
		}
	printed:;
	}
	io_AppendText(
		"$5<$R%s $0<$3>$L%s$A$0>",
		0x488,
		(gm_GameTime.a < 0x75 ? 0x486 : 0x483) + *((unsigned char*) person + 0xc)
	);
	io_AppendText("$5<$R%s$0<", 0x1f5a);
	ok = 0;
	p = (char*) person + 0x68;
	i = 5;
	do {
		q = gm_LookupEntityRecordById(*(int*) p);
		if (q != 0) {
			ok = 1;
			io_AppendText("$3>$L%1N1$A$0>", *(unsigned short*) q);
		}
		p += 4;
		i--;
	} while (i != 0);
	if (ok == 0) {
		io_AppendText("$3>$L-$A$0>");
	}
#if defined(REBREW_GOLD)
	inx = 0;
#endif
	d2_SetForm(h, 3);
	stamp = PLAYER_INFO_WINDOW_WIDTH;
	io_FormatTextBuffer(buf12, 0x1f61);
#if defined(REBREW_GOLD)
	idx = d2_ShowTxt(inx, 1, buf12, d2_CurrentWindowId);
	PLAYER_INFO_FLAG(idx) = 1;
	PLAYER_INFO_WIDTH(idx) = stamp;
	y = 2;
	for (i = 0; i < 5; i++) {
		inx++;
		y += 0x18;
		io_FormatTextBuffer(buf12, i + 0x16b7);
		d2_ShowTxt(10, inx * 0x18 + 1, buf12, d2_CurrentWindowId);
		d2_DrawSkillBar(0xaf, y, (char*) person, i, 0x4e5);
	}
	inx++;
	io_FormatTextBuffer(buf12, 0x1f63);
	idx = d2_ShowTxt(0, inx * 0x18 + 10, buf12, d2_CurrentWindowId);
	PLAYER_INFO_FLAG(idx) = 1;
	PLAYER_INFO_WIDTH(idx) = stamp;
	inx++;
#else
	idx = d2_ShowTxt(0, 1, buf12, d2_CurrentWindowId);
	PLAYER_INFO_FLAG(idx) = 1;
	PLAYER_INFO_WIDTH(idx) = stamp;
	inx = 2;
	i = 0;
	do {
		inx += 0x18;
		io_FormatTextBuffer(buf12, i + 0x16b7);
		d2_ShowTxt(10, inx - 1, buf12, d2_CurrentWindowId);
		d2_DrawSkillBar(0xaf, inx, (char*) person, i, 0x4e5);
		i++;
	} while (i < 5);
	io_FormatTextBuffer(buf12, 0x1f63);
	idx = d2_ShowTxt(0, 0x9a, buf12, d2_CurrentWindowId);
	inx = 7;
	PLAYER_INFO_FLAG(idx) = 1;
	PLAYER_INFO_WIDTH(idx) = stamp;
#endif
	if (*(int*) ((char*) person + 0x2c) != 0) {
		if (*(int*) ((char*) person + 0x2c) & 0xf) {
			io_FormatTextBuffer(buf12, 0x161e);
			idx = d2_ShowTxt(0, inx * 0x18 + 10, buf12, d2_CurrentWindowId);
			PLAYER_INFO_FLAG(idx) = 1;
			PLAYER_INFO_WIDTH(idx) = stamp;
			inx++;
		}
		if (*(int*) ((char*) person + 0x2c) & 0xf0) {
			io_FormatTextBuffer(buf12, 0x161f);
			idx = d2_ShowTxt(0, inx * 0x18 + 10, buf12, d2_CurrentWindowId);
			PLAYER_INFO_FLAG(idx) = 1;
			PLAYER_INFO_WIDTH(idx) = stamp;
			inx++;
		}
		if (*(int*) ((char*) person + 0x2c) & 0xf00) {
			io_FormatTextBuffer(buf12, 0x1620);
			idx = d2_ShowTxt(0, inx * 0x18 + 10, buf12, d2_CurrentWindowId);
			PLAYER_INFO_FLAG(idx) = 1;
			PLAYER_INFO_WIDTH(idx) = stamp;
			inx++;
		}
		if (*(int*) ((char*) person + 0x2c) & 0x3000) {
			io_FormatTextBuffer(buf12, 0x1621);
			idx = d2_ShowTxt(0, inx * 0x18 + 10, buf12, d2_CurrentWindowId);
			PLAYER_INFO_FLAG(idx) = 1;
			PLAYER_INFO_WIDTH(idx) = stamp;
			inx++;
		}
		if (*(int*) ((char*) person + 0x2c) & 0x1c000) {
			io_FormatTextBuffer(buf12, 0x1622);
			idx = d2_ShowTxt(0, inx * 0x18 + 10, buf12, d2_CurrentWindowId);
			PLAYER_INFO_FLAG(idx) = 1;
			PLAYER_INFO_WIDTH(idx) = stamp;
			inx++;
		}
		if (*(int*) ((char*) person + 0x2c) & 0xe0000) {
			io_FormatTextBuffer(buf12, 0x1623);
			idx = d2_ShowTxt(0, inx * 0x18 + 10, buf12, d2_CurrentWindowId);
			PLAYER_INFO_FLAG(idx) = 1;
			PLAYER_INFO_WIDTH(idx) = stamp;
			inx++;
		}
		if (*(int*) ((char*) person + 0x2c) & 0x700000) {
			io_FormatTextBuffer(buf12, 0x1624);
			idx = d2_ShowTxt(0, inx * 0x18 + 10, buf12, d2_CurrentWindowId);
			PLAYER_INFO_FLAG(idx) = 1;
			PLAYER_INFO_WIDTH(idx) = stamp;
			inx++;
		}
		if (*(int*) ((char*) person + 0x2c) & 0x1800000) {
			io_FormatTextBuffer(buf12, 0x1625);
			idx = d2_ShowTxt(0, inx * 0x18 + 10, buf12, d2_CurrentWindowId);
			PLAYER_INFO_FLAG(idx) = 1;
			PLAYER_INFO_WIDTH(idx) = stamp;
			inx++;
		}
		if (*(int*) ((char*) person + 0x2c) & 0x1e000000) {
			io_FormatTextBuffer(buf12, 0x1626);
			idx = d2_ShowTxt(0, inx * 0x18 + 10, buf12, d2_CurrentWindowId);
			PLAYER_INFO_FLAG(idx) = 1;
			PLAYER_INFO_WIDTH(idx) = stamp;
		}
	}
	if (read_only != 0) {
		d2_SetForm(h, 4);
		r5 = d2_GetWindowListItem(h, 4, io_AppendText((char*) (0x1f50), *person));
	}
	else {
		if ((*(gm_EntitySlotTable + 540 * gm_LocalPlayerSlot + 9) == 0 &&
			 *(int*) ((char*) person + 0x60) == *(int*) (gm_EntitySlotTable + 540 * gm_LocalPlayerSlot + 4)) ||
			(*(gm_EntitySlotTable + 540 * gm_LocalPlayerSlot + 9) == 1 &&
			 *(int*) ((char*) person + 0x64) == *(int*) (gm_EntitySlotTable + 540 * gm_LocalPlayerSlot + 4))) {
			if (!(*((char*) person + 0x164) != 0)) {
				if (he_StartHandlungSearch(2, 2, *person, 0, 0x5e) == 0) {
					if (person[5] + 4 >= *(float*) ((char*) person + 0x20)) {
						if ((*((unsigned char*) gm_EntitySlotTable + 540 * gm_LocalPlayerSlot + 0x1c8) & 0x20) == 0) {
							int buttons[2];
							io_FormatTextBuffer(bufA, 0x1f4b, *person);
							io_FormatTextBuffer(bufB, 0x1a96);
							d2_SetForm(h, 4);
							d2_CreateButtonRow(d2_CurrentWindowId, 0, buttons, 2, bufA, bufB);
							r1 = buttons[0];
							r2 = buttons[1];
						}
						goto run_dialog_event_loop;
					}
				}
				if ((*((unsigned char*) gm_EntitySlotTable + 540 * gm_LocalPlayerSlot + 0x1c8) & 0x20) == 0) {
					io_FormatTextBuffer(bufA, 0x1f4b, *person);
					d2_SetForm(h, 4);
					r1 = d2_GetWindowListItem(h, 4, io_AppendText("%ia[%s]", bufA));
				}
			}
			else {
				if ((*(int*) ((char*) person + 0x1c8) & 0x10000) == 0) {
					if ((*((unsigned char*) gm_EntitySlotTable + 540 * gm_LocalPlayerSlot + 0x1c8) & 0x20) == 0) {
						int buttons[2];
						io_FormatTextBuffer(bufB, 0x1f4b, *person);
						io_FormatTextBuffer(bufA, 0x1a97);
						d2_SetForm(h, 4);
						d2_CreateButtonRow(d2_CurrentWindowId, 0, buttons, 2, bufB, bufA);
						r1 = buttons[0];
						r4 = buttons[1];
					}
				}
				else if ((*((unsigned char*) gm_EntitySlotTable + 540 * gm_LocalPlayerSlot + 0x1c8) & 0x20) == 0) {
					io_FormatTextBuffer(bufA, 0x1f4b, *person);
					d2_SetForm(h, 4);
					r1 = d2_GetWindowListItem(h, 4, io_AppendText("%ia[%s]", bufA));
				}
			}
		}
		else if (
			*(int*) (gm_EntitySlotTable + 540 * gm_LocalPlayerSlot + 4) == *(int*) ((char*) person + 4) &&
			gm_HasActiveMission(*(int*) ((char*) person + 4)) != 0
		) {
			d2_SetForm(h, 4);
			r3 = d2_GetWindowListItem(h, 4, io_AppendText((char*) (0x1f49)));
		}
	}
run_dialog_event_loop:
	d2_DialogButtonAction = -1;
	d2_CurrentElementId = -1;
	do {
		if (r1 != -1) {
			if (gm_AccumulateTyped2(gm_EntitySlotTable + 540 * gm_LocalPlayerSlot) <= 0) {
				d2_SetElementEnabled(r1, 0);
			}
			else {
				d2_SetElementEnabled(r1, 1);
			}
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			d2_SetFormVisibility(h, 0);
			if (d2_CurrentElementId == r5) {
				io_FormatTextBuffer(bufB, 0x1f51, *person, *person);
				if (d2_ShowModalMessageBox(bufB, 1) != 0) {
					cm_SendChangePlayerIdentity(
						*(int*) (gm_EntitySlotTable + 540 * gm_LocalPlayerSlot + 4),
						*(int*) ((char*) person + 4)
					);
					d2_DialogCloseRequested = 2;
				}
			}
			else if (d2_CurrentElementId == r1) {
				if (d2_ShowGiftDialog(gm_EntitySlotTable + 540 * gm_LocalPlayerSlot, person) != 0) {
					d2_SetElementEnabled(r1, 0);
				}
			}
			else if (d2_CurrentElementId == r2) {
				if (d2_ShowChooseProfessionDialog2(gm_EntitySlotTable + 540 * gm_LocalPlayerSlot, person) != 0) {
					d2_SetElementEnabled(r2, 0);
				}
			}
			else if (d2_CurrentElementId == r4) {
				if (d2_RunStudiumOfferDialog((int) gm_EntitySlotTable + 540 * gm_LocalPlayerSlot, person) != 0) {
					d2_SetElementEnabled(r4, 0);
				}
			}
			else if (d2_CurrentElementId == r3) {
				d2_ShowMissionForEntity(*(int*) ((char*) person + 4));
			}
			d2_SetFormVisibility(h, 1);
		}
	} while (main_RunFrameLoop((int) d2_ShowSpielerInfoDialog, msg) != 0);
	d2_DestroyForm(h);
}
