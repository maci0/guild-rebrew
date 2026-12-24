/* SIZE 0x38 */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
typedef struct D2_AMT_TARGET_ROW {
	char* ent;    /* 0x00 */
	int h1;       /* 0x04 */
	int h2;       /* 0x08 */
	int text;     /* 0x0c */
	int pad10;    /* 0x10 */
	int pad14;    /* 0x14 */
	int pad18;    /* 0x18 */
	int text1;    /* 0x1c */
	int text2;    /* 0x20 */
	int text3;    /* 0x24 */
	int text4;    /* 0x28 */
	int pad2c[3]; /* 0x2c */
} D2_AMT_TARGET_ROW;

/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
/* clang-format on */

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_ClearWindowChildren(int, int);
int amt_FindOfficeSlotsByKind(int, int, char*);
int amt_CollectOfficeGroup7(int, int, char*);
int gm_LookupEntityRecordById(int);
char* he_StartHandlungSearch(int, int, int);
char* he_fn_Handlung(void);
int CountMatchingStraftatEntries(int, unsigned short);
float gm_GetEntityHealth(char*);
int d2_DrawOfficeCandidateGrid(int, int, int, int, int, short*);
int d2_DrawPersonCardGrid(int, int, int, int, int, int);
void d2_SetFormVisibility(int, int);
int main_RunFrameLoop(int, int);
void d2_DestroyForm(int);

extern char gm_SlotTableKindView[];

/* ADDRESS: GOLDTL 0x005cadc0 */
/* ADDRESS: GOLD 0x005beba0 */
/* ADDRESS: GOLDDE 0x005bea50 */
/* ADDRESS: GOLDDETL 0x005ac850 */
char* d2_RunOfficeListDialog(int officeKind, int arg1, int titleId, int fallbackTitleId, int (*cb)(char*, int))
{
	D2_AMT_TARGET_ROW rec[8];
	short* p;
	char* res;
	int dlg;
	char* ent;
	register char* q;
	int count = 0;
	int again;
	register int sel;
	int i;
	int j;
	float f;

	res = 0;
	p = 0;
	dlg = d2_LoadForm(0, 0, "special\\amt2");
	d2_CenterDialogWindows(dlg);
	sel = 0;
	again = 1;
	do {
		if (again) {
			d2_SetForm(dlg, 2);
			io_AppendText(str_dollar_C);
			if (sel) {
				io_AppendText((char*) (0xa0), *(unsigned short*) p);
			}
			else {
				io_AppendText("$Z$[%s$]", officeKind + 0x12b2);
			}
			d2_SetForm(dlg, 3);
			io_AppendText(str_dollar_C);
			if (titleId || fallbackTitleId) {
				io_AppendText((char*) (titleId ? titleId : fallbackTitleId));
			}
			d2_SetForm(dlg, 1);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			for (i = 0; i < 8; i++) {
				rec[i].ent = 0;
				rec[i].h1 = -1;
				rec[i].text = 0;
			}
			if (officeKind == 0) {
				count = 0;
				for (i = 0; i < 768 && count < 8; i++) {
					if (gm_EntitySlotTable[i * 0x21c + 2] == 6 || gm_EntitySlotTable[i * 0x21c + 2] == 7 ||
						gm_EntitySlotTable[i * 0x21c + 2] == 5) {
						rec[count].ent = (char*) &gm_EntitySlotTable[i * 0x21c];
						count++;
					}
				}
			}
			else if (officeKind > 0 && officeKind < 7) {
				char buf[0x90];
				count = amt_FindOfficeSlotsByKind(officeKind, 6, buf);
				for (i = 0; i < count; i++) {
					rec[i].ent = (char*) gm_LookupEntityRecordById(*(int*) (buf + i * 0x18 + 4));
					rec[i].text = *(unsigned char*) (buf + i * 0x18 + 8);
				}
			}
			else if (officeKind == 7) {
				char buf[0x90];
				count = amt_CollectOfficeGroup7(0, 6, buf);
				for (i = 0; i < count; i++) {
					rec[i].ent = (char*) gm_LookupEntityRecordById(*(int*) (buf + i * 0x18 + 4));
					rec[i].text = *(unsigned char*) (buf + i * 0x18 + 8);
				}
			}
			else if (officeKind == 8) {
				char buf[0x78];
				count = amt_FindOfficeSlotsByKind(officeKind, 5, buf);
				for (i = 0; i < count; i++) {
					rec[i].ent = (char*) gm_LookupEntityRecordById(*(int*) (buf + i * 0x18 + 4));
					rec[i].text = *(unsigned char*) (buf + i * 0x18 + 8);
				}
			}
			else {
				goto fail;
			}
			if (count == 0) {
				goto fail;
			}
			for (i = 0; i < count; i++) {
				ent = (char*) gm_EntitySlotTable + (rec[i].ent - (char*) gm_EntitySlotTable);
				q = (char*) (rec + i);
				if (!ent) {
					continue;
				}
				*(int*) (q + 0x1c) = *(unsigned char*) (ent + 0xc) != 0 ? 0x6c9 : 0x6ca;
				*(int*) (q + 0x20) = 0;
				if ((*(unsigned char*) (gm_LocalPlayerSlot * 0x21c + ((int) gm_EntitySlotTable + 0x9)) !=
					 *(unsigned char*) (ent + 9)) &&
					(*(unsigned int*) (ent + 0x1c8) & 0x800000)) {
					j = 0;
					for (j = he_StartHandlungSearch(1, 0, 0x6f); j; j = he_fn_Handlung()) {
						if ((*(int*) (j + 0xac) ==
							 *(int*) (gm_LocalPlayerSlot * 0x21c + ((int) gm_EntitySlotTable + 0x4))) &&
							(*(int*) (ent + 4) == *(int*) (j + 0xb0))) {
							*(int*) (q + 0x20) = 0x6cc;
							break;
						}
					}
				}
				rec[i].text3 = 0;
				if (CountMatchingStraftatEntries(*(int*) (ent + 4), gm_LocalPlayerSlot) > 0) {
					*(int*) (q + 0x24) = 0x6cd;
				}
				else {
					for (j = he_StartHandlungSearch(1, 0, 0x18); j; j = he_fn_Handlung()) {
						if ((*(unsigned short*) (j + 8) == gm_LocalPlayerSlot) &&
							(*(int*) (ent + 4) == *(int*) (j + 0xc4))) {
							*(int*) (q + 0x24) = 0x6ce;
							break;
						}
					}
				}
				*(int*) (q + 0x28) = 0;
				for (j = he_StartHandlungSearch(1, 0, 0x45); j; j = he_fn_Handlung()) {
					if ((*(int*) (j + 0xac) ==
						 *(int*) (gm_LocalPlayerSlot * 0x21c + ((int) gm_EntitySlotTable + 0x4))) &&
						(*(int*) (ent + 4) == *(int*) (j + 0xb0))) {
						*(int*) (q + 0x28) = 0x6cb;
						break;
					}
				}
				if (!*(int*) (q + 0x28)) {
					f = gm_GetEntityHealth(ent);
					if (f < 100.0f) {
						*(int*) (q + 0x28) = 0x6d2;
					}
					else if (f < 350.0f) {
						*(int*) (q + 0x28) = 0x6d1;
					}
					else if (f < 650.0f) {
						*(int*) (q + 0x28) = 0x6d0;
					}
					else {
						*(int*) (q + 0x28) = 0x6cf;
					}
				}
			}
			if (officeKind && (officeKind != 7)) {
				d2_DrawOfficeCandidateGrid(
					d2_CurrentWindowId,
					officeKind,
					arg1,
					count,
					(int) rec,
					p ? p : (short*) (gm_LocalPlayerSlot * 0x21c + ((int) gm_EntitySlotTable))
				);
			}
			else {
				d2_DrawPersonCardGrid(
					d2_CurrentWindowId,
					officeKind,
					arg1,
					count,
					(int) rec,
					(int) (p ? p : (short*) (gm_LocalPlayerSlot * 0x21c + ((int) gm_EntitySlotTable)))
				);
			}
			again = 0;
		}
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
		else {
			if (io_MiddleButtonHeld) {
				if (!sel) {
					res = 0;
					p = 0;
					for (i = 0; i < count; i++) {
						if (rec[i].h2 == d2_CurrentElementId) {
							goto found2;
						}
					}
					goto loopend;
				found2:
					if ((i > -1) && (i < count)) {
						ent = rec[i].ent;
						if (ent) {
							p = 0;
							again = 1;
							if (*(unsigned short*) ent != 0xffff) {
								p = (short*) ent;
								sel = 1;
							}
						}
					}
					goto loopend;
				}
			}
			else if (sel) {
				sel = 0;
				p = 0;
				again = 1;
				goto loopend;
			}
			if (io_LeftButtonPressed && (d2_DialogButtonAction != -1)) {
				res = 0;
				for (i = 0; i < count; i++) {
					if (rec[i].h1 == d2_CurrentElementId) {
						goto found1;
					}
				}
				goto setagain1;
			found1:
				if ((i > -1) && (i < count)) {
					ent = rec[i].ent;
					if (*(unsigned short*) ent == 0xffff) {
						p = 0;
						sel = 0;
						again = 1;
						goto loopend;
					}
					else if (!cb) {
						d2_DialogCloseRequested = 1;
						res = ent;
					}
					else {
						d2_SetFormVisibility(dlg, 0);
						res = cb(ent, 0) ? ent : 0;
						d2_SetFormVisibility(dlg, 1);
					}
				}
			setagain1:
				again = 1;
			}
		}
	loopend:;
	} while (main_RunFrameLoop((int) d2_RunOfficeListDialog, 0x657c7));
	d2_DestroyForm(dlg);
	return res;
fail:
	d2_DialogCloseRequested = 1;
	main_RunFrameLoop((int) d2_RunOfficeListDialog, 0x657c7);
	d2_DestroyForm(dlg);
	return 0;
}
