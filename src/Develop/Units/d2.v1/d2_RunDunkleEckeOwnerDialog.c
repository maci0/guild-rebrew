#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"

#include <string.h>
extern char gm_EntitySlotTable[];

/* Slot row passed to d2_BuildPersonStatusDesc/d2_DrawPersonCard. */
struct sel {
	char* who; /* 0x00 */
	char pad4[0x0c];
	int x10; /* 0x10 */
	int x14; /* 0x14 */
	char pad18[0x18];
	int used; /* 0x30 */
	char pad34[4];
};
/* SIZE 0x38 */

/* Item record passed to cm_SendCopyEntityData. */
typedef struct Rec {
	char pad0[4];
	unsigned char kind; /* 0x04 */
	char pad5[3];
	int x8; /* 0x08 */
	int xc; /* 0x0c */
	char pad10[0x18];
	int x28;           /* 0x28 */
	int x2c;           /* 0x2c */
	int x30;           /* 0x30 */
	short x34;         /* 0x34 */
	unsigned char x36; /* 0x36 */
	char pad37[0x25];
	int x5c; /* 0x5c */
	int x60; /* 0x60 */
	char pad64[0x94];
} Rec;
/* SIZE 0xf8 */

extern char* d2_CurrentWindow;
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern int io_RightButtonReleased;
extern char gm_EntityIdField[];

int d2_LoadForm(int a, int b, char* name);
void d2_CenterDialogWindows(int h);
void d2_SetForm(int h, int page);
void d2_InitWindowBounds(int a);
void d2_SetOverlayAnimation(int a, int b);
int gm_GetStraftatEvidenceOffer(int id, short* referenceId, int* a2, short* outEntityId, int* outCode);
void d2_ClearWindowChildren(int a, int b);
int io_AppendText(char*, ...);
int d2_BuildPersonStatusDesc(struct sel* s);
void d2_DrawPersonCard(int x, int y, int a, int b, struct sel* s, int c);
void io_FormatTextBuffer(char* buf, int id, ...);
void d2_ShowWrappedText(char* buf, int x, int y, int a, int b);
HE_ACTION_RECORD* he_StartHandlungSearch(int a, int b, int c);
HE_ACTION_RECORD* he_fn_Handlung(void);
int d2_GetWindowListItem(int h, int a, int b);
void cm_SendCopyEntityData(Rec* r);
int main_RunFrameLoop(void* handler_fn, int flags);
void d2_DestroyForm(int h);

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x005a2580 */
/* ADDRESS: GOLD 0x005993a0 */
/* ADDRESS: GOLDDE 0x005992c0 */
/* ADDRESS: GOLDDETL 0x00587400 */
void d2_RunDunkleEckeOwnerDialog(char* building, char* context, char* entry)
{
	struct sel sel[3];
	Rec rec;
	char buf[512];
	int seen[3];
	char* fillDst;
	int vals[3];
	int idx[3];
	int h;
	int changed;
	int y;
	int x;
	int rc;
	int line;
	int found;
	int j;
	char* p;
	HE_ACTION_RECORD* e;

	vals[0] = 0;
	vals[1] = 0;
	vals[2] = 0;
	y = -1;
	seen[0] = -1;
	seen[1] = -1;
	seen[2] = -1;
	h = 0;
	memset(sel, 0, sizeof(sel));
	h = d2_LoadForm(0, 0, "locations\\Wirtshaus\\DUNKLEECKE");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	memset(sel, 0, sizeof(sel));
	changed = 1;
	do {
		p = entry + 0x1c;
		for (j = 0; j < 3; j++, p += 4) {
			int out1;
			int out2;
			if (gm_GetStraftatEvidenceOffer(
					*(int*) p,
					(short*) ((*(unsigned short*) (building + 0x27)) * 540 + (char*) gm_EntitySlotTable),
					&out1,
					(short*) &out2,
					&idx[j]
				)) {
				if (seen[j] != *(int*) p) {
					changed = 1;
				}
				sel[j].who = ((out2 & 0xffff) * 540 + gm_EntitySlotTable);
				seen[j] = *(int*) p;
				vals[j] = out1;
			}
			else if (seen[j] != -1) {
				changed = 1;
				sel[j].who = 0;
				seen[j] = -1;
				vals[j] = 0;
			}
		}
		if (changed) {
			d2_SetForm(h, 1);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText((char*) (0x18a3));
			x = ((D2_GUI_WINDOW*) d2_CurrentWindow)->width / 2;
			y = (x - *(short*) (d2_FileObjTable + 0x1ebd8)) - 0x28;
			for (j = 0, line = 0x46; line < 0x181; j++, line += 0x69) {
				sel[j].x10 = y;
				sel[j].x14 = line - 0x1e;
				sel[j].used = (sel[j].who != 0);
				d2_BuildPersonStatusDesc(&sel[j]);
				d2_DrawPersonCard(sel[j].x10, sel[j].x14, d2_CurrentWindowId, 0x54, &sel[j], 1);
				if (seen[j] == -1) {
					io_FormatTextBuffer(buf, 0x18a6);
				}
				else {
					io_FormatTextBuffer(buf, 0x18a5, *(idx + j) * 5 + 0x13fd, vals[j]);
				}
				d2_ShowWrappedText(buf, x, line, 0xf0, 0x54);
			}
			changed = 0;
			found = 0;
			y = -1;
			for (e = he_StartHandlungSearch(1, 0, 0x74); e != 0; e = he_fn_Handlung()) {
				if (e->f_b0 == *(int*) (building + 1)) {
					found = 1;
					break;
				}
			}
			d2_SetForm(h, 2);
			io_AppendText(str_dollar_C);
			if (found) {
				io_AppendText((char*) (0x18a8));
			}
			else if (*(int*) (entry + 0x28) < gm_GameTime) {
				rc = d2_GetWindowListItem(h, 2, io_AppendText((char*) (0x18a7)));
				y = rc;
			}
		}
		if (d2_DialogButtonAction != -1 && d2_CurrentElementId == y) {
			int fillCount;
			fillDst = (char*) &rec;
			fillCount = sizeof(rec);
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (fillDst);
				int fill_len_ = (int) (fillCount);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: zero (or, for the value variant, fill with the low
			 * byte of eax) the ebx bytes at edi: bytewise up to a 4-byte
			 * boundary, then dwords, then the tail. Inputs: edi destination,
			 * ebx byte count. Clobbers eax, ebx, ecx and edi; the compiler
			 * saves the ebx and edi it sees used. Asm because the original
			 * likely used an inline asm fill macro, and no MSVC 6 memset
			 * spelling emits this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, fillDst       ; edi = destination
				mov ebx, fillCount     ; ebx = byte count
				xor eax, eax           ; fill value 0
				lea ecx, [edi+edi*2]   ; ecx = 3 * destination
				and ecx, 3             ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx           ; bytes left after the head
				jle short ItemFillTail ; too short for the aligned path: do it all bytewise
				rep stosb              ; fill one byte at a time
				mov ecx, ebx           ; ecx = bytes after the head
				and ebx, 3             ; ebx = tail bytes
				shr ecx, 2             ; ecx = whole dwords
				rep stosd              ; fill four bytes at a time
			ItemFillTail:
				add ecx, ebx           ; ecx = remaining bytes
				rep stosb              ; fill one byte at a time
			}
			/* clang-format on */
#endif
			rec.kind = 0x74;
			rec.x36 = 2;
			rec.x8 = *(int*) (gm_EntityIdField + (*&gm_LocalPlayerSlot) * 540);
			rec.xc = *(int*) (building + 1);
			rec.x28 = gm_GameTime;
			rec.x2c = gm_GameTimeHour;
			rec.x30 = gm_GameTimeSliceDword;
			rec.x34 = gm_GameTimeTailWord;
			rec.x5c = *(int*) (building + 1);
			rec.x60 = *(int*) (context + 2);
			cm_SendCopyEntityData(&rec);
			d2_DialogCloseRequested = 1;
		}
		else if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(d2_RunDunkleEckeOwnerDialog, 0x677c7) != 0);
	d2_DestroyForm(h);
}
#pragma optimize("", on)
