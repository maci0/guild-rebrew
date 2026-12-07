#if defined(REBREW_GOLD)
typedef struct Row {
    char *who;
    int id;
    char pad8[8];
    int x;
    int y;
    char pad18[0x14];
    int a;
    int shown;
    int b;
} Row;

typedef struct WindowMetrics {
    short width;
    char pad[0x3c2];
} WindowMetrics;

extern char g_62cda8[];
extern char g_62cd9c[];
extern short g_f8f128[];
extern int g_6ed938;
extern unsigned short g_6f25b8;
extern int g_f8a668;
extern int g_14673a0;
extern int g_6f22a0;
extern int g_5fe710;

extern char *gm_LookupEntityRecordById(int);
extern int gs_CollectEvidenceIndicesForTarget(int, int *, short);
extern int gs_StartCourtTrial(char *, char *, int, int);
extern int d2_LoadForm(int, int, char *);
extern void d2_CenterTopLevelWindows(int);
extern void d2_SetForm(int, int);
extern int io_AppendText(int, ...);
extern void d2_AddWindowScrollButtons(int, int, int, int, int);
extern int gm_CollectGroupedEntityCrimes(int *, int *, int *, short);
extern int d2_BuildPersonStatusDesc(Row *);
extern void io_FormatTextBuffer(char *, char *, ...);
extern void fcn_005be500(int, int, int, int, Row *, int);
extern void d2_ShowRightAlignedTxt(char *, int, int, int, int);
extern void d2_SetOverlayAnimation(int, int);
extern int d2_RunBeweiseDetailsTrialDialog(char *, char *);
extern int fcn_005cdfe0(char *, char *);
extern int main_RunFrameLoop(int (*)(char *, char *), int);
extern void d2_FreeWindowSlot(int);
#else
/* SIZE 0x38 */
typedef struct Row {
	char* who;
	int id;
	char pad8[8];
	int x;
	int y;
	char pad18[0x14];
	int a;
	int shown;
	int b;
} Row;

/* SIZE 0x3cc */
struct s_1015f4c {
	int x;
	int y;
	char pad[0x3c4];
};

#include "Develop/client_types.h"

extern s_1015f4c d2_WindowMetricsView[];
extern int d2_CurrentWindowId;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern int d2_DialogButtonAction;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"

char* gm_LookupEntityRecordById(int id);
int gs_CollectEvidenceIndicesForTarget(int id, int* ids, short kind);
int gs_StartCourtTrial(char* e, char* who, int n, int a4);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_AddWindowScrollButtons(int, int, int, int, int);
int gm_CollectEntityCrimesByGroup(int* ids, int* b, int* c, short kind);
int d2_BuildPersonStatusDesc(Row* r);
void d2_DrawPersonCard(int, int, int, int, Row*, int);
void io_FormatTextBuffer(char*, char*, ...);
void d2_CreateRightAlignedText(char*, int, int, int, int);
void d2_SetOverlayAnimation(int, int);
int d2_RunBeweiseDetailsTrialDialog(char* e, char* who);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
int d2_RunBeweiseSichtenDialog(char*, char*);

#define EVIDENCE_FORM "privillegien\\Beweise_Sichten"
#define EVIDENCE_WIDTH (((struct s_1015f4c*) d2_WindowMetricsView)[d2_CurrentWindowId].x)
#endif

/* ADDRESS: GOLDTL 0x005da820 */
/* ADDRESS: GOLDDE 0x005bbdc0 */
/* ADDRESS: GOLD 0x005ce2f0 */
int d2_RunBeweiseSichtenAltDialog(char *e, char *request)
{
#if defined(REBREW_GOLD)
    int result;
    int count;
    int n;
    int dlg;
    char text[0x40];
    int b[32];
    int ids[32];
    int c[32];
    Row rows[32];
    char *who;
    int win;
    int i;
    int sel;

    result = 0x20;
    if (e[2] != 6 && e[2] != 7) {
        if (e[0x166] == 0xd) {
            return 0x60;
        }
        who = gm_LookupEntityRecordById(*(int *)(request + 0x214));
        if (who == 0 || who[0x166] == 0xd) {
            return 0x60;
        }
        b[0] = gs_CollectEvidenceIndicesForTarget(
            *(int *)(request + 0x214), ids, *(short *)e);
        if (b[0] == 0) {
            return 0x60;
        }
        return gs_StartCourtTrial(e, who, b[0], 1);
    }
    dlg = d2_LoadForm(0, 0, g_62cda8);
    d2_CenterTopLevelWindows(dlg);
    d2_SetForm(dlg, 1);
    io_AppendText(0x173f);
    d2_SetForm(dlg, 2);
    win = g_6ed938;
    d2_SetForm(dlg, 3);
    d2_AddWindowScrollButtons(-1, -1, g_6ed938, win, 0x767);
    n = gm_CollectGroupedEntityCrimes(ids, b, c, *(short *)e);
    for (i = 0, count = 0; i < n; i++) {
        who = gm_LookupEntityRecordById(ids[i]);
        if (who != 0) {
            rows[count].who = who;
            rows[count].a = c[i];
            rows[count].b = b[i];
            d2_BuildPersonStatusDesc(&rows[count]);
            rows[count].shown = 1;
            count++;
        }
    }
    d2_SetForm(dlg, 2);
    if (count != 0) {
        for (i = 0; i < count; i++) {
            io_FormatTextBuffer(text, g_62cd9c, rows[i].a, rows[i].b,
                                (rows[i].a != 1) + 0x1748);
            rows[i].x = 0x32;
            rows[i].y = i * 0x69 + 10;
            fcn_005be500(0x32, i * 0x69 + 10, g_6ed938, 0x56, &rows[i], 1);
            d2_ShowRightAlignedTxt(text, ((WindowMetrics*) g_f8f128)[g_6ed938].width - 0xf,
                         i * 0x69 + 10 + 0x2d, 0xc8, 0x55);
        }
    } else {
        io_AppendText(0x1741, g_6f25b8);
    }
    d2_SetOverlayAnimation(0, 0);
    g_f8a668 = -1;
    do {
        if (g_14673a0 != 0) {
            g_6f22a0 = 1;
        } else if (g_f8a668 != -1) {
            sel = -1;
            for (i = 0; i < count; i++) {
                if (g_5fe710 == rows[i].id) {
                    sel = i;
                    break;
                }
            }
            if (sel > -1) {
                result = d2_RunBeweiseDetailsTrialDialog(e, rows[sel].who);
            }
        }
    } while (main_RunFrameLoop(fcn_005cdfe0, 0x657c7));
    d2_FreeWindowSlot(dlg);
    return result;
#else
	int result;
	int count;
	int n;
	int dlg;
	char text[0x40];
	int b[32];
	int ids[32];
	int c[32];
	Row rows[32];
	char* who;
	int win;
	int i;
	int sel;

	result = 0x20;
	if (e[2] != 6 && e[2] != 7) {
		if (e[0x166] == 0xd) {
			return 0x60;
		}
		who = gm_LookupEntityRecordById(*(int*) (request + 0x214));
		if (who == 0 || who[0x166] == 0xd) {
			return 0x60;
		}
		b[0] = gs_CollectEvidenceIndicesForTarget(*(int*) (request + 0x214), ids, *(short*) e);
		if (b[0] == 0) {
			return 0x60;
		}
		return gs_StartCourtTrial(e, who, b[0], 1);
	}
	dlg = d2_LoadForm(0, 0, EVIDENCE_FORM);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x173f));
	d2_SetForm(dlg, 2);
	win = d2_CurrentWindowId;
	d2_SetForm(dlg, 3);
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, win, 0x767);
	n = gm_CollectEntityCrimesByGroup(ids, b, c, *(short*) e);
	for (i = 0, count = 0; i < n; i++) {
		who = gm_LookupEntityRecordById(ids[i]);
		if (who != 0) {
			rows[count].who = who;
			rows[count].a = c[i];
			rows[count].b = b[i];
			d2_BuildPersonStatusDesc(&rows[count]);
			rows[count].shown = 1;
			count++;
		}
	}
	d2_SetForm(dlg, 2);
	if (count != 0) {
		for (i = 0; i < count; i++) {
			io_FormatTextBuffer(text, "%i (%i) %s", rows[i].a, rows[i].b, (rows[i].a != 1) + 0x1748);
			rows[i].x = 0x32;
			rows[i].y = i * 0x69 + 10;
			d2_DrawPersonCard(0x32, i * 0x69 + 10, d2_CurrentWindowId, 0x56, &rows[i], 1);
			d2_CreateRightAlignedText(text, EVIDENCE_WIDTH - 0xf, i * 0x69 + 10 + 0x2d, 0xc8, 0x55);
		}
	} else {
		io_AppendText((char*) (0x1741), gm_LocalPlayerSlot);
	}
	d2_SetOverlayAnimation(0, 0);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		} else if (d2_DialogButtonAction != -1) {
			sel = -1;
			for (i = 0; i < count; i++) {
				if (d2_CurrentElementId == rows[i].id) {
					sel = i;
					break;
				}
			}
			if (sel > -1) {
				result = d2_RunBeweiseDetailsTrialDialog(e, rows[sel].who);
			}
		}
	} while (main_RunFrameLoop(d2_RunBeweiseSichtenDialog, 0x657c7));
	d2_DestroyForm(dlg);
	return result;
#endif
}
