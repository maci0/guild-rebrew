#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern int d2_CurrentWindowId;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
extern int d2_DialogButtonAction;
extern float flt_100_0;
extern float g_664e88;
extern float g_6660d4;

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_ClearWindowChildren(int, int);
int __cdecl amt_FindOfficeSlotsByKind(int, int, char*);
int __cdecl amt_CollectOfficeGroup7(int, int, char*);
int __cdecl gm_LookupEntityRecordById(int);
HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, int, ...);
HE_ACTION_RECORD* __cdecl he_fn_Handlung(void);
int __cdecl CountMatchingStraftatEntries(int, unsigned short);
float __cdecl gm_GetEntityHealth(char*);
int __cdecl d2_DrawOfficeCandidateGrid(int, int, int, int, int, short*);
int __cdecl d2_DrawPersonCardGrid(int, int, int, int, int, int);
void __cdecl d2_SetElementEnabled(int, int);
void __cdecl d2_SetFormVisibility(int, int);
void __cdecl d2_ShowAmtInfo(int, int);
int __cdecl main_RunFrameLoop(int, int);
void __cdecl d2_DestroyForm(int);

typedef struct {
	int ent;
	int h1;
	int h2;
	int text;
	int pad10;
	int pad14;
	int pad18;
	int text1;
	int text2;
	int text3;
	int text4;
	int pad2c;
	int pad30;
	int pad34;
} D2_AMT_CANDIDATE_REC;

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x5af2a0: addresses read from its body (D18) */
#define ADDR_6811B0 0x62b800
#define ADDR_6A9AC4 0x653c68
#define ADDR_7F4CA4 0x79cd44
#else
#define ADDR_6811B0 0x6811b0
#define ADDR_6A9AC4 0x6a9ac4
#define ADDR_7F4CA4 0x7f4ca4
#endif
/* ADDRESS: GOLDTL 0x005cd810 */
/* ADDRESS: GOLDDE 0x005af2a0 */
void __cdecl d2_RunAmtCandidatesDialog(int office)
{
	char src1[0x90];
	char src2[0x90];
	D2_AMT_CANDIDATE_REC rec[8];
	short* sel2;
	int sel;
	int dlg;
	char* ent;
	char* p;
	float f;
	int count;
	int again;
	int i;
	HE_ACTION_RECORD* j;

	count = 0;
	sel2 = 0;
	dlg = d2_LoadForm(0, 0, "special\\amt2");
	d2_CenterDialogWindows(dlg);
	sel = 0;
	again = 1;
	for (;;) {
		if (again) {
			d2_SetForm(dlg, 2);
			io_AppendText((char*) (ADDR_6811B0));
			if (sel)
				io_AppendText((char*) (0xa0), (unsigned short) *sel2);
			else
				io_AppendText((char*) (ADDR_6A9AC4), office + 0x12b2);
			d2_SetForm(dlg, 3);
			io_AppendText((char*) (ADDR_6811B0));
			d2_SetForm(dlg, 1);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			for (i = 0; i < 8; i++) {
				rec[i].ent = 0;
				rec[i].h1 = -1;
				rec[i].text = 0;
			}
			if (((0 < office) && (office < 7)) || (office == 8)) {
				count = amt_FindOfficeSlotsByKind(office, 6, src1);
				for (i = 0; i < count; i++) {
					rec[i].ent = gm_LookupEntityRecordById(*(int*) (src1 + i * 0x18 + 4));
					rec[i].text = *(unsigned char*) (src1 + i * 0x18 + 8);
				}
			} else if (office == 7) {
				count = amt_CollectOfficeGroup7(0, 6, src2);
				for (i = 0; i < count; i++) {
					rec[i].ent = gm_LookupEntityRecordById(*(int*) (src2 + i * 0x18 + 4));
					rec[i].text = *(unsigned char*) (src2 + i * 0x18 + 8);
				}
			} else {
				return;
			}
			if (!count)
				return;
			for (i = 0; i < count; i++) {
				ent = (char*) rec[i].ent;
				if (!ent)
					continue;
				rec[i].text2 = 0;
				rec[i].text1 = *(char*) (ent + 0xc) ? 0x6c9 : 0x6ca;
				if ((*(unsigned char*) (gm_LocalPlayerSlot * 0x21c + 0x7f4ca9) != *(unsigned char*) (ent + 9)) && (*(unsigned int*) (ent + 0x1c8) & 0x800000)) {
					j = he_StartHandlungSearch(1, 0, 0x6f);
					while (j) {
						if ((j->f_ac.s32 == *(int*) (gm_LocalPlayerSlot * 0x21c + ADDR_7F4CA4)) && (*(int*) (ent + 4) == j->f_b0)) {
							rec[i].text2 = 0x6cc;
							break;
						}
						j = he_fn_Handlung();
					}
				}
				rec[i].text3 = 0;
				if (CountMatchingStraftatEntries(*(int*) (ent + 4), gm_LocalPlayerSlot) > 0) {
					rec[i].text3 = 0x6cd;
				} else {
					j = he_StartHandlungSearch(1, 0, 0x18);
					while (j) {
						if ((j->house == gm_LocalPlayerSlot) && (*(int*) (ent + 4) == j->f_c4.s32)) {
							rec[i].text3 = 0x6ce;
							break;
						}
						j = he_fn_Handlung();
					}
				}
				rec[i].text4 = 0;
				j = he_StartHandlungSearch(1, 0, 0x45);
				while (j) {
					if ((j->f_ac.s32 == *(int*) (gm_LocalPlayerSlot * 0x21c + ADDR_7F4CA4)) && (*(int*) (ent + 4) == j->f_b0)) {
						rec[i].text4 = 0x6cb;
						break;
					}
					j = he_fn_Handlung();
				}
				if (!rec[i].text4) {
					f = gm_GetEntityHealth(ent);
					if (f < flt_100_0)
						rec[i].text4 = 0x6d2;
					else if (f < g_664e88)
						rec[i].text4 = 0x6d1;
					else if (f < g_6660d4)
						rec[i].text4 = 0x6d0;
					else
						rec[i].text4 = 0x6cf;
				}
			}
			if (office && (office != 7)) {
				p = (char*) sel2;
				if (!p)
					p = (char*) (gm_LocalPlayerSlot * 0x21c + 0x7f4ca0);
				d2_DrawOfficeCandidateGrid(d2_CurrentWindowId, office, 0, count, (int) rec, (short*) p);
			} else {
				p = (char*) sel2;
				if (!p)
					p = (char*) (gm_LocalPlayerSlot * 0x21c + 0x7f4ca0);
				d2_DrawPersonCardGrid(d2_CurrentWindowId, office, 0, count, (int) rec, (int) p);
			}
			for (i = 0; i < count; i++) {
				d2_SetElementEnabled(rec[i].h1, 1);
				if (rec[i].h2 != -1)
					d2_SetElementEnabled(rec[i].h2, 1);
			}
			again = 0;
		}
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		} else {
			if (g_14ce8e8) {
				if (!sel) {
					sel2 = 0;
					for (i = 0; i < count; i++) {
						if (rec[i].h2 == d2_CurrentElementId)
							break;
					}
					if ((i > -1) && (i < count)) {
						ent = (char*) rec[i].ent;
						if (ent) {
							sel2 = 0;
							again = 1;
							if (*(unsigned short*) ent != 0xffff) {
								sel2 = (short*) ent;
								sel = 1;
							}
						}
					}
					goto loopend;
				}
			} else if (sel) {
				sel = 0;
				sel2 = 0;
				again = 1;
				goto loopend;
			}
			if (g_14ce8d8 && (d2_DialogButtonAction != -1)) {
				for (i = 0; i < count; i++) {
					if (rec[i].h1 == d2_CurrentElementId)
						break;
				}
				if ((i > -1) && (i < count)) {
					ent = (char*) rec[i].ent;
					if (!ent || (*(unsigned short*) ent == 0xffff)) {
						sel2 = 0;
						sel = 0;
					}
					d2_SetFormVisibility(dlg, 0);
					d2_ShowAmtInfo(rec[i].text, (int) ent);
					d2_SetFormVisibility(dlg, 1);
				}
				again = 1;
			}
		}
loopend:
		if (!main_RunFrameLoop((int) d2_RunAmtCandidatesDialog, 0x657c7)) {
			d2_DestroyForm(dlg);
			return;
		}
	}
}
