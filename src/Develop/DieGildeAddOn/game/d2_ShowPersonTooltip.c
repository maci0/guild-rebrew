

// SIZE 0x38
struct sel {
	char* who;
	char pad4[0x34];
};

#include "Develop/DieGildeAddOn/game/game_data.h"

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_BuildPersonStatusDesc(struct sel*);
float __cdecl gm_GetEntityAge(unsigned short);
int __cdecl gm_GetOppositeStatIndex(int);
#include "Develop/DieGildeAddOn/game/spiel.h"
char* __cdecl gm_LookupEntityRecordById(int);
char* __cdecl he_StartHandlungSearch(int, int, int);
char* __cdecl he_fn_Handlung(void);
void __cdecl io_FormatTextBuffer(char*, char*, ...);
#include "Develop/Units/d2.v1/d2_gui.h"
void __cdecl d2_DrawSkillBar(int, int, char*, int, int);
void __cdecl d2_DispatchTutorialInput(int, char*, int, int);

/* ADDRESS: GOLDDE 0x00577140 */
int __cdecl d2_ShowPersonTooltip(char* w)
{
	int h;
	struct sel info;
	char buf[0x100];
	char* q;
	char* e;
	int any;
	int i;
	int y;
	int t;

	h = d2_LoadForm(0, 0, "ToolTip\\ToolTip_Personen");
	d2_CenterDialogWindows(h);
	d2_SetForm(0, 1);
	io_AppendText("$Z$[%1N3$]", *(unsigned short*) w);
	d2_SetForm(0, 4);
	info.who = w;
	if (d2_BuildPersonStatusDesc(&info) != 0) {
		d2_DrawPersonTile(0xa6, 5, d2_CurrentWindowId, &info);
	}
	d2_SetForm(0, 2);
	if (w[2] != 0x14) {
		io_AppendText((char*) (0x2b), (int) gm_GetEntityAge(*(unsigned short*) w));
	}
	if (w[0x166] == 0 && w[0x169] == 0 && (*(int*) (w + 0x1cc) & 0xe00) == 0) {
		if ((*(int*) (w + 0x1cc) & 0x3000) != 0) {
			if ((*(int*) (w + 0x1cc) & 0x1000) != 0) {
				t = 0x26;
			} else if ((*(int*) (w + 0x1cc) & 0x2000) != 0) {
				t = 0x27;
			} else if ((*(int*) (w + 0x1cc) & 0x800) != 0) {
				t = 0x25;
			} else if ((*(int*) (w + 0x1cc) & 0x400) != 0) {
				t = 0x24;
			} else {
				t = (*(int*) (w + 0x1cc) & 0x200) != 0 ? 0x23 : 0;
			}
			io_AppendText((char*) (0x2d));
			io_AppendText("$3>%s$A", (w[9] != 0 ? 0x27b : 0x253) + t);
			io_AppendText("$A");
		} else {
			io_AppendText((char*) (0x2c), (w[9] != 0 ? 0x18f : 0x130) + *(unsigned char*) (w + 0x164),
			    gm_GetOppositeStatIndex(*(unsigned char*) (w + 0x164)));
		}
	} else {
		if ((*(int*) (w + 0x1cc) & 0x1000) != 0) {
			t = 0x26;
		} else if ((*(int*) (w + 0x1cc) & 0x2000) != 0) {
			t = 0x27;
		} else if ((*(int*) (w + 0x1cc) & 0x800) != 0) {
			t = 0x25;
		} else if ((*(int*) (w + 0x1cc) & 0x400) != 0) {
			t = 0x24;
		} else {
			t = (*(int*) (w + 0x1cc) & 0x200) != 0 ? 0x23 : 0;
		}
		io_AppendText((char*) (0x2c), (w[9] != 0 ? 0x18f : 0x130) + *(unsigned char*) (w + 0x164),
		    gm_GetOppositeStatIndex(*(unsigned char*) (w + 0x164)));
		io_AppendText((char*) (0x2d));
		if ((*(int*) (w + 0x1cc) & 0xe00) != 0) {
			io_AppendText("$3>%s$A", (w[9] != 0 ? 0x27b : 0x253) + t);
		}
		if (w[0x166] != 0) {
			io_AppendText("$3>%s$A", (w[9] != 0 ? 0x27b : 0x253) + *(unsigned char*) (w + 0x166));
		}
		if (w[0x169] != 0) {
			io_AppendText("$3>%s$A", (w[9] != 0 ? 0x27b : 0x253) + *(unsigned char*) (w + 0x169));
		}
	}
	if ((*(int*) (w + 0x1cc) & 0x3000) == 0) {
		io_AppendText((char*) (0x37), (w[9] != 0 ? 0x11e : 0x114) + *(unsigned char*) (w + 0xd));
	}
	io_AppendText((char*) (0x2e), gm_CalcPersonWealth(*(unsigned short*) w));
	if ((*(int*) (w + 0x1cc) & 0x3000) == 0) {
		io_AppendText((char*) (0x2f));
		q = gm_LookupEntityRecordById(*(int*) (w + 0x5c));
		if (q != 0 && *(unsigned char*) (q + 8) > 0) {
			io_AppendText((char*) (0x30), *(unsigned short*) q);
		} else {
			for (e = he_StartHandlungSearch(1, 0, 0x41); e != 0; e = he_fn_Handlung()) {
				if (*(int*) (e + 0xac) == *(int*) (w + 4)) {
					break;
				}
			}
			if (e != 0 && (q = gm_LookupEntityRecordById(*(int*) (e + 0xb0))) != 0) {
				io_AppendText((char*) (0x31), *(unsigned short*) q);
			} else {
				io_AppendText((char*) (0x32));
			}
		}
	}
	io_AppendText((char*) (0x33), *(unsigned char*) (w + 0xc) + 0x486);
	if ((*(int*) (w + 0x1cc) & 0x3000) == 0) {
		any = 0;
		io_AppendText((char*) (0x34));
		for (i = 0; i < 5; i++) {
			q = gm_LookupEntityRecordById(((int*) (w + 0x68))[i]);
			if (q != 0) {
				io_AppendText("$3>%1N1$A", *(unsigned short*) q);
				any = 1;
			}
		}
		if (any == 0) {
			io_AppendText("$3>%s$A", 0x35);
		}
	}
	d2_SetForm(0, 3);
	for (i = 0, y = 0; y < 0x4b; i++, y += 0xf) {
		io_FormatTextBuffer(buf, "%s:", i + 0x16b7);
		d2_ShowTxt(0, y, buf, d2_CurrentWindowId);
		d2_DrawSkillBar(0x64, y + 2, w, i, 0x4df);
	}
	d2_DispatchTutorialInput(7, w, 0, 0);
	return h;
}
