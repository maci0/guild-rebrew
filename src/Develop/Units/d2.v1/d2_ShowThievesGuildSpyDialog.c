/* entity record, 0x21c stride, table g_7f4ca0 (768 entries) */
typedef struct Ent {
	unsigned short id;      /* +0x00 */
	char pad2[2];           /* +0x02 */
	int field4;             /* +0x04 */
	char pad8[0x180];       /* +0x08 .. +0x187 */
	unsigned char flag188;  /* +0x188 */
	char pad189[0x21c - 0x189];
} Ent;
/* SIZE 0x21c */

/* unit type record, 0x24d stride, table g_868050 */
typedef struct TypeRec {
	char pad[0x247];
	unsigned char maxcount;  /* +0x247 */
	char pad248[0x24d - 0x248];
} TypeRec;
/* SIZE 0x24d */

/* message handed to cm_SendCopyEntityData; the trailing object list is filled first and
   scanned before the message is posted, so it is modelled as part of the same
   stack object (the split between +0x60 and +0xf8 has no native evidence). */
typedef struct ObjMsg {
	char pad0[4];            /* +0x00 */
	unsigned char type;      /* +0x04: 0x40 */
	char pad5[3];            /* +0x05 */
	int value;               /* +0x08 */
	char pad0c[0x2a];        /* +0x0c */
	unsigned char flag;      /* +0x36: 1 */
	char pad37[1];           /* +0x37 */
	int ids[8];              /* +0x38 */
	int owner;               /* +0x58 */
	int owner2;              /* +0x5c */
	char pad60[0x98];        /* +0x60 */
	unsigned char* objs[16]; /* +0xf8 */
} ObjMsg;
/* SIZE 0x138 */

extern unsigned char* d2_VisitedBuilding;
extern unsigned char* d2_InteriorBuilding;
extern unsigned char* lpGebaeudePROT;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern Ent gm_EntitySlotTable[];
extern int d2_DialogButtonAction;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int io_RightButtonReleased;
extern int d2_CurrentElementId;
extern int g_14abc98;
extern char s_6ab1b8[];

int __cdecl he_HasNoActiveAction0x62(void*);
void __cdecl io_FormatTextBuffer(char* buf, int id, ...);
int __cdecl d2_ShowModalMessageBox(char* buf, int zero);
int __cdecl gm_QueryEntities(int val, int a, int b, int c);
int __cdecl gm_NextEntityQueryMatch(void);
int __cdecl he_StartHandlungSearch(int a, int b, int idx, int c, int d);
int __cdecl he_fn_Handlung(void);
void* __cdecl d2_LoadForm(short a, short b, char* name);
void __cdecl d2_CenterDialogWindows(int h);
void __cdecl d2_SetOverlayAnimation(int a, int b);
void __cdecl d2_SetForm(int h, int stage);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_GetWindowListItem(int h, int a, int b);
void __cdecl cm_SendCopyEntityData(void* p);
void __cdecl d3snd_PlayWorkerOrderVoice(void);
int __cdecl main_RunFrameLoop(void* fn, int msg);
void __cdecl d2_DestroyForm(int h);
void __cdecl sv_ClearObjectSelection(void);

/* ADDRESS: GOLDTL 0x005ad640 */
/* ADDRESS: GOLDDE 0x00592150 */
int __cdecl d2_ShowThievesGuildSpyDialog(void* a0, char* obj)
{
	int cnt;
	int ret;
	ObjMsg msg;
	char buf_a[0x100];
	char buf_b[0x400];
	unsigned char* rec;
	TypeRec* typerec;
	int item;
	int n;
	int i;
	int k;
	void* dlg;
	int r1;
	unsigned int* p;
	char* t;
	Ent* ent;

	cnt = 0;
	ret = 0;
	if (obj != 0 && *(unsigned short*) (obj + 0x27) != 0xffff) {
		if (he_HasNoActiveAction0x62(obj) == 0) {
			io_FormatTextBuffer(buf_b, 0x1a92, *(unsigned short*) (obj + 0x27), obj);
			d2_ShowModalMessageBox(buf_b, 0);
		} else {
			rec = 0;
			n = 0;
			if (d2_VisitedBuilding) {
				rec = d2_VisitedBuilding;
			} else if (d2_InteriorBuilding) {
				rec = d2_InteriorBuilding;
			}
			typerec = &((TypeRec*) lpGebaeudePROT)[d2_VisitedBuilding[0]];
			if (rec) {
				item = gm_QueryEntities(*((int*) (rec + 0x5d)), 1, 0, 0xca);
				while (item) {
					if (*((int*) (item + 0x2a)) != *((int*) (obj + 1))) {
						msg.objs[n] = (unsigned char*) item;
						n = n + 1;
					}
					item = gm_NextEntityQueryMatch();
				}
			}
			for (item = he_StartHandlungSearch(2, 2, gm_LocalPlayerSlot, 0, 0x40); item; item = he_fn_Handlung()) {
				for (k = 0; k < n; k++) {
					if (*((int*) (item + 0xac)) == *((int*) (msg.objs[k] + 0x2a))) {
						break;
					}
				}
				if (k >= n) {
					cnt = cnt + 1;
				}
			}
			n = n + cnt;
			if (n >= (int) (typerec->maxcount * 2)) {
				io_FormatTextBuffer(buf_a, 0x19fa, n, d2_VisitedBuilding);
				d2_ShowModalMessageBox(buf_a, 0);
			} else {
				ent = &gm_EntitySlotTable[*(unsigned short*) (obj + 0x27)];
				dlg = d2_LoadForm(0, 0, s_6ab1b8);
				d2_CenterDialogWindows((int) dlg);
				d2_SetOverlayAnimation(0, 0);
				d2_SetForm((int) dlg, 1);
				r1 = io_AppendText((char*) (0x19f7), (int) ent->id, obj);
				cnt = d2_GetWindowListItem((int) dlg, 1, r1);
				r1 = d2_GetWindowListItem((int) dlg, 1, r1 + 1);
				d2_DialogButtonAction = -1;
				do {
					if (io_RightButtonReleased) {
						d2_DialogCloseRequested = 1;
					}
					if (d2_DialogButtonAction != -1) {
						if (d2_CurrentElementId == cnt) {
							for (i = 0; i < 8; i = i + 1) {
								msg.ids[i] = -1;
							}
							msg.type = 0x40;
							msg.flag = 1;
							msg.owner = *((int*) (obj + 1));
							msg.value = gm_EntitySlotTable[gm_LocalPlayerSlot].field4;
							msg.owner2 = *((int*) (d2_VisitedBuilding + 1));
							t = (char*) &gm_EntitySlotTable[0].field4;
							i = 0;
							do {
								if (i >= 8) {
									break;
								}
								if (*((unsigned char*) (t + 0x184))) {
									msg.ids[i] = *((int*) t);
									i = i + 1;
								}
								t = t + 0x21c;
							} while ((int) t < (int) &gm_EntitySlotTable[768].field4);
							if (i) {
								cm_SendCopyEntityData(&msg);
								ret = 1;
								d3snd_PlayWorkerOrderVoice();
								d2_DialogCloseRequested = 1;
							} else {
								d2_ShowModalMessageBox((char*) g_14abc98, 0);
								d2_DialogCloseRequested = 1;
							}
						} else if (d2_CurrentElementId == r1) {
							d2_DialogCloseRequested = 1;
						}
					}
				} while (main_RunFrameLoop(d2_ShowThievesGuildSpyDialog, 0x677c7));
				d2_DestroyForm((int) dlg);
				sv_ClearObjectSelection();
				return ret;
			}
		}
	}
	return 0;
}
