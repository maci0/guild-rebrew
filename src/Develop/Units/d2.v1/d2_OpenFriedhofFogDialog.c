/* Open the arena betting page: query the match, build the layout and poll
 * input until the page is closed. */
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern int d2_DialogCloseRequested;
void __cdecl io_FormatTextBuffer(char*, int, int);
HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, int, int, int, int);
void __cdecl d3snd_QueueSound(int, int, char*, int, int);
void __cdecl d2_ShowModalMessageBox(char*, int);
int __cdecl d2_RunCityScrollMapDialog(int, int*, int, int, int);
int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_SetOverlayAnimation(int, int);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
void __cdecl d2_InitWindowBounds(int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_AddWindowValueGauge(int, int, int, int, int, int, int, int);
void __cdecl d2_CreateGuiWindow(int, int, int, int);
void __cdecl d2_SetValueGaugeFlags(int, int);
void __cdecl d2_SetValueGaugeLabel(int, int);
void __cdecl d2_SetValueGaugeStepLabels(int, int, int, int, int);
int __cdecl d2_GetWindowListItem(int, int, int);
int __cdecl d2_GetControlValue(int);
int __cdecl d2_CheckActionBlocker(int, int);
void __cdecl cm_SendCopyEntityData(int*);
int __cdecl main_RunFrameLoop(int, int);
void __cdecl d2_DestroyForm(int);
void __cdecl d3_EndCameraAndUiMode(void);
#include "Develop/DieGildeAddOn/game/game_data.h"
/* The reference frame keeps EBP; /O2 /Gd omits the frame pointer, so restore
 * it here instead of overriding the locked CFLAGS. */
#pragma optimize("y", off)
#if defined(REBREW_GOLD)
#define ADDR_6A9780 0x62a664
#define ADDR_6A9768 0x62a64c
#elif defined(REBREW_GOLDDE) /* German twin GOLDDE 0x5738a0: addresses read from its body (D18) */
#define ADDR_6A9780 0x653924
#define ADDR_6A9768 0x65390c
#else
#define ADDR_6A9780 0x6a9780
#define ADDR_6A9768 0x6a9768
#endif
#if defined(REBREW_GOLD)
#define FOG_14B55F8 0x144a498
#define FOG_14B561C 0x144a4bc
#define FOG_14B5620 0x144a4c0
#define FOG_14B5624 0x144a4c4
#define FOG_14B5628 0x144a4c8
#define FOG_14B562C 0x144a4cc
#define FOG_14B5630 0x144a4d0
#define FOG_14B5634 0x144a4d4
#define FOG_14B5638 0x144a4d8
#define FOG_58DBE0 0x585640
#elif defined(REBREW_GOLDDE)
#define FOG_14B55F8 0x145a558
#define FOG_14B561C 0x145a57c
#define FOG_14B5620 0x145a580
#define FOG_14B5624 0x145a584
#define FOG_14B5628 0x145a588
#define FOG_14B562C 0x145a58c
#define FOG_14B5630 0x145a590
#define FOG_14B5634 0x145a594
#define FOG_14B5638 0x145a598
#define FOG_58DBE0 0x5738a0
#else
#define FOG_14B55F8 0x14b55f8
#define FOG_14B561C 0x14b561c
#define FOG_14B5620 0x14b5620
#define FOG_14B5624 0x14b5624
#define FOG_14B5628 0x14b5628
#define FOG_14B562C 0x14b562c
#define FOG_14B5630 0x14b5630
#define FOG_14B5634 0x14b5634
#define FOG_14B5638 0x14b5638
#define FOG_58DBE0 0x58dbe0
#endif
/* ADDRESS: GOLDTL 0x0058dbe0 */
/* ADDRESS: GOLDDE 0x005738a0 */
void __cdecl d2_OpenFriedhofFogDialog(int building)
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
	__asm {
		mov edi, fill
		mov ebx, fill_n
		xor eax, eax
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short L1
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	L1:
		add ecx, ebx
		rep stosb
	}
	query[0] = 1;
	query[1] = -1;
	query[2] = 0xa07c43b4;
	query[3] = 1;
	query[4] = 6;
	query[0x13] = 0x727;
	rec = d2_RunCityScrollMapDialog(1, query, *(int*) FOG_14B55F8, 0, 0);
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
	firstControl = d2_AddWindowValueGauge(100, 0xa0, 200, 0, 2, 0x7b, 0x82,
	                  *&d2_CurrentWindowId);
	d2_CreateGuiWindow(firstControl, 0, 2, 0);
	d2_SetValueGaugeFlags(firstControl, 0x82);
	d2_SetValueGaugeLabel(firstControl, *(int*) FOG_14B561C);
	d2_SetValueGaugeStepLabels(firstControl, 3, *(int*) FOG_14B5620, *(int*) FOG_14B5624,
	             *(int*) FOG_14B5628);
	secondControl = d2_AddWindowValueGauge(100, 0xbe, 200, 0, 2, 0x7b, 0x82,
	                  *&d2_CurrentWindowId);
	d2_CreateGuiWindow(secondControl, 0, 2, 0);
	d2_SetValueGaugeFlags(secondControl, 0x82);
	d2_SetValueGaugeLabel(secondControl, *(int*) FOG_14B562C);
	d2_SetValueGaugeStepLabels(secondControl, 3, *(int*) FOG_14B5630, *(int*) FOG_14B5634,
	             *(int*) FOG_14B5638);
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
			goto label_58df76;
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
					((HE_MESSAGE_HEADER*) req)->f_8.s32 = *(int*) (gm_LocalPlayerSlot * 0x21c + (unsigned long)&gm_EntityIdField);
					((HE_MESSAGE_HEADER*) req)->f_c = *(int*) (building + 1);
					*(pos14_7f4c00*) ((char*) req + 0x28) = gm_GameTime;
					*(int*) ((char*) req + 0x5c) = d2_GetControlValue(firstControl);
					*(int*) ((char*) req + 0x60) = d2_GetControlValue(secondControl);
					*(int*) ((char*) req + 0x58) = ((BUILDING_RECORD*) rec)->entity_id.s32;
					cm_SendCopyEntityData(req);
				label_58df76:
					d2_DialogCloseRequested = 1;
				}
			} else if (d2_CurrentElementId == v30) {
				goto label_58df76;
			}
		}
	} while (main_RunFrameLoop(FOG_58DBE0, 0x677c7));
	d2_DestroyForm(dialogId);
	d3_EndCameraAndUiMode();
}
#pragma optimize("", on)
