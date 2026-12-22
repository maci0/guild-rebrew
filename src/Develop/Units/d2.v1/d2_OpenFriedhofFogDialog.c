/* Open the arena betting page: query the match, build the layout and poll
 * input until the page is closed. */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
void io_FormatTextBuffer(char*, int, int);
int he_StartHandlungSearch(int, int, int, int, int);
void d3snd_QueueSound(int, int, char*, int, int);
void d2_ShowModalMessageBox(char*, int);
int d2_RunCityScrollMapDialog(int, int*, int, int, int);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_gold_gauge_calls.h"
#else
void d2_SetValueGaugeLabel(int, int);
void d2_SetValueGaugeStepLabels(int slot, int labelCount, int label1, int label2, int label3);
#endif
int d2_GetWindowListItem(int, int, int);
int d2_GetControlValue(int);
int d2_CheckActionBlocker(int, int);
void cm_SendCopyEntityData(int*);
int main_RunFrameLoop(int, int);
void d2_DestroyForm(int);
extern int g_14b55f8;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* txt_TextEntries[];
/* The reference frame keeps EBP; /O2 /Gd omits the frame pointer, so restore
 * it here instead of overriding the locked CFLAGS. */
#if defined(REBREW_GOLD)
#define ADDR_6A9780 "_NACHRICHTEN_FRIEDHOF_14"
#define ADDR_6A9768 "Locations\\Friedhof\\Fog"
#elif defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x5738a0: addresses read from its body (D18) */
#define ADDR_6A9780 "_NACHRICHTEN_FRIEDHOF_14"
#define ADDR_6A9768 "Locations\\Friedhof\\Fog"
#else
#define ADDR_6A9780 "_NACHRICHTEN_FRIEDHOF_14"
#define ADDR_6A9768 "Locations\\Friedhof\\Fog"
#endif
#if defined(REBREW_GOLD)
#define FOG_14B55F8 0x144a498
#define FOG_14B561C ((int) txt_TextEntries + 0x102fc)
#define FOG_14B5620 ((int) txt_TextEntries + 0x10300)
#define FOG_14B5624 ((int) txt_TextEntries + 0x10304)
#define FOG_14B5628 ((int) txt_TextEntries + 0x10308)
#define FOG_14B562C ((int) txt_TextEntries + 0x1030c)
#define FOG_14B5630 ((int) txt_TextEntries + 0x10310)
#define FOG_14B5634 ((int) txt_TextEntries + 0x10314)
#define FOG_14B5638 ((int) txt_TextEntries + 0x10318)
#define FOG_58DBE0 ((int) d2_OpenFriedhofFogDialog)
#elif defined(REBREW_GOLDDETL)
#define FOG_14B55F8 0x145a558
#define FOG_14B561C ((int) txt_TextEntries + 0x102fc)
#define FOG_14B5620 ((int) txt_TextEntries + 0x10300)
#define FOG_14B5624 ((int) txt_TextEntries + 0x10304)
#define FOG_14B5628 ((int) txt_TextEntries + 0x10308)
#define FOG_14B562C ((int) txt_TextEntries + 0x1030c)
#define FOG_14B5630 ((int) txt_TextEntries + 0x10310)
#define FOG_14B5634 ((int) txt_TextEntries + 0x10314)
#define FOG_14B5638 ((int) txt_TextEntries + 0x10318)
#define FOG_58DBE0 ((int) d2_OpenFriedhofFogDialog)
#else
#define FOG_14B55F8 0x14b55f8
#define FOG_14B561C ((int) txt_TextEntries + 0x102fc)
#define FOG_14B5620 ((int) txt_TextEntries + 0x10300)
#define FOG_14B5624 ((int) txt_TextEntries + 0x10304)
#define FOG_14B5628 ((int) txt_TextEntries + 0x10308)
#define FOG_14B562C ((int) txt_TextEntries + 0x1030c)
#define FOG_14B5630 ((int) txt_TextEntries + 0x10310)
#define FOG_14B5634 ((int) txt_TextEntries + 0x10314)
#define FOG_14B5638 ((int) txt_TextEntries + 0x10318)
#define FOG_58DBE0 ((int) d2_OpenFriedhofFogDialog)
#endif
/* ADDRESS: GOLDTL 0x0058dbe0 */
/* ADDRESS: GOLDDETL 0x005738a0 */
/* ADDRESS: GOLDDE 0x00585380 */
void d2_OpenFriedhofFogDialog(int building)
{
	int query[0x14];
	char text[1024];
	int req[0x3e];
	int dialogId;
	int firstControl;
	int secondControl;
	int v5;
	int v6;
	int v9;
	int v27;
	int rec;
	int v30;
	int fill_n;
	char* fill;

	io_FormatTextBuffer(text, 0x40c8, 0x40b6);
	if (he_StartHandlungSearch(2, 0, 0x90, 3, *(int*) (building + 1))) {
		d3snd_QueueSound(0xffffffff, 0, (char*) ADDR_6A9780, 0, 100);
		d2_ShowModalMessageBox(text, 0);
		return;
	}
	fill_n = 0x50;
	fill = (char*) query;
	/*
	 * The reference zero-fills with the hand-written block-fill prelude no
	 * msvc6 C spelling emits (archived docs/codegen-walls.md 6b).
	 */
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (fill);
		int fill_len_ = (int) (fill_n);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: zero (or, for the value variant, fill with the low byte of
	 * eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
	 * dwords, then the tail. Inputs: edi destination, ebx byte count. Clobbers
	 * eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees used.
	 * Asm because the original likely used an inline asm fill macro, and no
	 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, fill        ; edi = destination
		mov ebx, fill_n      ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L1         ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	L1:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
	/* clang-format on */
#endif
	query[0] = 1;
	query[1] = -1;
	query[4] = 6;
	query[2] = 0xa07c43b4;
	query[3] = 1;
	query[0x13] = 0x727;
	rec = d2_RunCityScrollMapDialog(1, query, g_14b55f8, 0, 0);
	if (!rec) {
		d3_EndCameraAndUiMode();
		return;
	}
	dialogId = d2_LoadForm(0, 0, (char*) ADDR_6A9768);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dialogId);
	d2_SetForm(dialogId, 0);
	d2_InitWindowBounds(*&d2_CurrentWindowId);
	d2_SetForm(dialogId, 1);
	io_AppendText((char*) (0x40b7), 0x40b6, ((BUILDING_RECORD*) rec)->slot_index.u16, rec);
	firstControl = d2_AddWindowValueGauge(100, 0xa0, 200, 0, 2, 0x7b, 0x82, *&d2_CurrentWindowId);
	d2_SetElementValue(firstControl, 0, 2, 0);
	d2_SetValueGaugeFlags(firstControl, 0x82);
	d2_SetValueGaugeLabel(firstControl, *(int*) FOG_14B561C);
	d2_SetValueGaugeStepLabels(firstControl, 3, *(int*) FOG_14B5620, *(int*) FOG_14B5624, *(int*) FOG_14B5628);
	secondControl = d2_AddWindowValueGauge(100, 0xbe, 200, 0, 2, 0x7b, 0x82, *&d2_CurrentWindowId);
	d2_SetElementValue(secondControl, 0, 2, 0);
	d2_SetValueGaugeFlags(secondControl, 0x82);
	d2_SetValueGaugeLabel(secondControl, *(int*) FOG_14B562C);
	d2_SetValueGaugeStepLabels(secondControl, 3, *(int*) FOG_14B5630, *(int*) FOG_14B5634, *(int*) FOG_14B5638);
	d2_SetForm(dialogId, 2);
	v30 = io_AppendText((char*) (0x40be));
	v27 = d2_GetWindowListItem(dialogId, 2, v30);
	v30 = d2_GetWindowListItem(dialogId, 2, v30 + 1);
	d2_DialogButtonAction = -1;
	do {
		d2_SetForm(dialogId, 3);
		io_AppendText((char*) ((int) str_dollar_C));
		v6 = (d2_GetControlValue(secondControl) + 2) * (d2_GetControlValue(firstControl) + 2);
		io_AppendText((char*) (0x40b9));
		io_AppendText((char*) (0x40ba), v6);
		if (io_RightButtonReleased) {
			goto request_dialog_close;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == v27) {
				v5 = gm_LocalPlayerSlot;
				if (d2_CheckActionBlocker((int) (gm_EntitySlotTable + v5 * 0x21c), v6) == 1) {
					for (v9 = 0; v9 < 0x3e; v9++) {
						req[v9] = 0;
					}
					((char*) req)[4] = 0x90;
					((char*) req)[0x36] = 2;
					((HE_MESSAGE_HEADER*) req)->f_8.s32 =
						*(int*) (gm_LocalPlayerSlot * 0x21c + (unsigned long) &gm_EntityIdField);
					((HE_MESSAGE_HEADER*) req)->f_c.s32 = *(int*) (building + 1);
					*(pos14_7f4c00*) ((char*) req + 0x28) = gm_GameTime;
					*(int*) ((char*) req + 0x5c) = d2_GetControlValue(firstControl);
					*(int*) ((char*) req + 0x60) = d2_GetControlValue(secondControl);
					*(int*) ((char*) req + 0x58) = ((BUILDING_RECORD*) rec)->entity_id.s32;
					cm_SendCopyEntityData(req);
				request_dialog_close:
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == v30) {
				goto request_dialog_close;
			}
		}
	} while (main_RunFrameLoop(FOG_58DBE0, 0x677c7));
	d2_DestroyForm(dialogId);
	d3_EndCameraAndUiMode();
}
