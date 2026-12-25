/* clang-format off */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_form_window.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#include <string.h>
#include <stddef.h>
#include "Develop/DieGildeAddOn/game/entity_slot.h"

#if defined(REBREW_GOLD)
#include "Develop/Units/vfs/txt_text_entries.h"
#endif
#include "Develop/client_types.h"
#include <stdio.h>
/* clang-format on */

typedef struct {
	int a;
	int size;
	int c;
	int d;
	int kind;
	int pad[15];
} Req;

typedef struct {
	char* entity;
	int control;
	char unknown[8];
	int x, y;
	char rest[0x20];
} ITEM;

typedef struct {
	int enabled, size, field8, fieldc, kind, field14;
	char field18[4];
	unsigned short excluded[4];
	char remainder[0x2c];
} REQUEST;

typedef char item_size_check[sizeof(ITEM) == 0x38 ? 1 : -1];

typedef char item_control_check[offsetof(ITEM, control) == 4 ? 1 : -1];

typedef char item_position_check[offsetof(ITEM, x) == 0x10 && offsetof(ITEM, y) == 0x14 ? 1 : -1];

typedef char request_size_check[sizeof(REQUEST) == 0x50 ? 1 : -1];

typedef char request_excluded_check[offsetof(REQUEST, excluded) == 0x1c ? 1 : -1];

/* 0xf8-byte message panel record handed to cm_SendCopyEntityData. */
typedef struct {
	int f0;           /* 0x00 */
	unsigned char b4; /* 0x04 */
	char pad5[3];
	int f8;            /* 0x08 */
	int fc;            /* 0x0c */
	char pad10[0x18];  /* 0x10 */
	pos14_7f4c00 pos;  /* 0x28 */
	unsigned char b36; /* 0x36 */
	char pad37[0x21];  /* 0x37 */
	int val;           /* 0x58 */
	int target_id;     /* 0x5c */
	char pad60[0x98];  /* 0x60 */
} BLUTRACHE_PACKET_F8;

/* 0xf8-byte dialog panel record handed to cm_SendCopyEntityData. */
typedef struct {
	int f0;           /* 0x00 */
	unsigned char b4; /* 0x04 */
	char pad5[3];
	int f8;            /* 0x08 */
	int fc;            /* 0x0c */
	char pad10[0x18];  /* 0x10 */
	pos14_7f4c00 pos;  /* 0x28 */
	unsigned char b36; /* 0x36 */
	char pad37[0x21];  /* 0x37 */
	int sel;           /* 0x58 */
	char pad5c[0x9c];  /* 0x5c */
} Panel;

/* SIZE 0xf8 */
/* 0x21c-byte house record indexed by g_774970. */
typedef struct {
	int f0; /* 0x00 */
	int f4; /* 0x04 */
	char pad8[0x180];
	unsigned char b188; /* 0x188 */
	char pad189[0x93];
} House;

struct msg {
	int f0;
	char b4;
	char pad5[3];
	int f8;
	int fc;
	char pad10[0x18];
	pos14_7f4c00 pos;
	char b36;
	char pad37;
	int ids[4];
	char pad48[0xb0];
};

/* SIZE 0x21c */
typedef struct {
	int f0;
	int f4;
	char pad8[0x180];
	char b188;
	char pad189[0x93];
} House_d2_OpenBlutracheDialog;

int d2_LoadForm(int, int, char*);
int gm_FindMostWantedCrimeTarget(ENTITY_RECORD*, int, int*, int*);
int gm_GetBuildingTechEffect(int, int, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int main_RunFrameLoop(void*, int);
void cm_RequestChangeBits(int, int, int, int, int);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, char*);
extern char str_empty[];
void d2_ShowModalMessageBox(int, int);
int d2_CheckActionBlocker(ENTITY_RECORD*, int);
int d2_OpenTargetPicker(Req*, char*, char*, void*);
extern int d2_SelectedEntityUiFlags;
extern int sv_ClickedObjekt;
int RegisterStatusText(char*, int, int);
void d2_ShowLagerOptions(unsigned char* buildingRecord, int ownerEntityId);
unsigned int d2_RunProduktionDialog();
void d2_OpenTransportPanel(char*);
void d2_ShowPersonalbuch(char*, char*);
void d2_OpenMeisterbriefDialog(char*);
void d2_ShowHandelSearch(char*, int);
extern char d2_WindowMetricsView[];
void d2_ShowGreenMessageBox(int, int, int);
void d2_SetOverlayAnimation(int, int);
void d2_CreateButtonRow(int, int, int*, int, ...);
void d2_BuildPersonStatusDesc(ITEM*);
void d2_DrawPersonCard(int, int, int, int, ITEM*, int);
void cm_RequestCopyEntityData(int, int, int, int);
void gm_ModifyHealth(int, int);
void he_ShowZigeunerGroupMessage(unsigned short*, int, char**);
/* SIZE 0xf8 */
int d3snd_PlaySoundEffect(int, int, char*, int);
int d2_AddWindowValueGauge(int, int, int, int, int, int, int, int);
int d2_GetControlValue(int);
int gm_CheckEntityStock(char*, int, unsigned char);
void cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
void cm_SendCopyEntityData(void*);
/* SIZE 0x21c */
extern char* d2_CurrentWindow;
void gm_AddTime(void*, int, int, int);
int gm_RandomMod(int);
int he_HasActiveAction0xa0(char*);
int gm_GetElapsedMinutes(void*, void*);

#if defined(REBREW_GOLD)
extern unsigned char g_slot_table[];
#endif
void d2_InitPlayerBar(char*, int);
void d2_ShowBlutracheDialog(char*);

#if !defined(REBREW_GOLD)
void d2_RunEhrerbietungDialog(char* entity);
#endif

/* ADDRESS: GOLDDETL 0x005c6110 */
/* ADDRESS: GOLDDE 0x005d8080 */
void d2_ShowSchneidereiPlauschDialog(ENTITY_RECORD* other)
{
	int count;
	int yes;
	int found;
	int list[4];
	char text[0x400];
	ENTITY_RECORD* me;
	int form_id;
	int max;
	int i;

	me = &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot];
	form_id = d2_LoadForm(0, 0, "locations\\schneider\\plausch");
	found = gm_FindMostWantedCrimeTarget(&((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot], 4, list, &count);
	if ((*(int*) &d2_VisitedBuilding)) {
		max = gm_GetBuildingTechEffect((*(int*) &d2_VisitedBuilding), 0x24, 1);
	}
	else {
		max = 1;
	}
	if (count >= max + 1) {
		count = max + 1;
	}
	d2_InitWindowBounds(D2_GET_FORM_WINDOW(form_id, 0));
	d2_CenterDialogWindows(form_id);
	d2_ClearStatusTextSlots();
	d2_SetForm(form_id, 1);
	io_AppendText((char*) (0x4227));
	io_AppendText((char*) (0x422b), other->entity_index, count, 0x422c, other->entity_index, 1);
	d2_SetForm(form_id, 2);
	yes = d2_GetWindowListItem(form_id, 2, io_AppendText("%ia[%s]$N", 0x422d));
	io_AppendText("%in[%s]", 0x422e);
	if (found == 0 || count == 0) {
		d2_SetElementEnabled(yes, 0);
	}
	while (main_RunFrameLoop(d2_ShowSchneidereiPlauschDialog, 0x67fff)) {
		if (io_RightButtonReleased || d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1 && d2_CurrentElementId == yes) {
			if (found) {
				for (i = 0; i < count; i++) {
					cm_RequestLinkEvidence(
						list[i],
						((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id
					);
				}
				cm_RequestModifyHealth(((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id, -1);
				cm_RequestModifyHealth(other->entity_id, -1);
				cm_RequestChangeBits(me->entity_id, 0x1cc, 4, 0x20000, 0);
				io_FormatTextBuffer(text, 0x422f, other->entity_index);
				he_PostEntityMessage(
					((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
					-1,
					text,
					0,
					0x5ec,
					0
				);
				if (other->entity_state == 6 || other->entity_state == 7) {
					io_FormatTextBuffer(text, 0x4230, gm_LocalPlayerSlot, 1);
					he_PostEntityMessage(other->entity_id, -1, text, 0, 0x5ec, "_NACHRICHTEN_NEU_15");
				}
				d2_DialogCloseRequested = 3;
			}
			else {
				cm_RequestModifyHealth(other->entity_id, -1);
				d2_DialogCloseRequested = 3;
			}
		}
	}
	d2_DestroyForm(form_id);
}

/* The request's zero-fill is the original's hand-written block-fill
 * prelude; recorded C memset probes did not emit it (archived docs/codegen-walls.md
 * section 6b). */
/* ADDRESS: GOLDDETL 0x005c63f0 */
/* ADDRESS: GOLDDE 0x005d8360 */
void d2_SelectPlauschTarget(void)
{
	Req req;
	Req* p;
	int n;

	if ((*(int*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].flags_1cc) & 0x20000) {
		d2_ShowModalMessageBox((int) txt_TextEntries[16936], 4);
		return;
	}
	if (d2_CheckActionBlocker(((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]), 1)) {
		n = 0x50;
		p = &req;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (n);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, n           ; ebx = byte count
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
		req.a = 1;
		req.size = 0x400;
		req.kind = 6;
		d2_OpenTargetPicker(&req, txt_TextEntries[16938], str_empty, d2_ShowSchneidereiPlauschDialog);
	}
	d3_EndCameraAndUiMode();
}

/* ADDRESS: GOLDDETL 0x005c64b0 */
/* ADDRESS: GOLDDE 0x005d8420 */
void d2_RunSchneiderMenu(char* obj, int arg)
{
	int info;
	int trade;
	int build;
	int stats;
	int family;
	int title;
	int diary;

	info = 0;
	stats = 0;
	family = 0;
	title = 0;
	diary = 0;
	trade = 0;
	build = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunSchneiderMenu, 0x67fff)) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			info = RegisterStatusText("contact_PRODUKTION_SCHNEIDER", (int) txt_TextEntries[16945], 0x13);
			trade = RegisterStatusText("contact_ROHSTOFFE_SUCHEN_SCHNEIDER", (int) txt_TextEntries[6141], 0x16);
			build = RegisterStatusText("contact_PLAUSCH", (int) txt_TextEntries[16934], 0xc);
		}
		if (d2_SelectedEntityUiFlags & 0x400) {
			stats = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
			family = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
			title = RegisterStatusText("ob_PERSONALBUCH", (int) txt_TextEntries[TXT_PERSONALBUCH], 0xc);
			diary = RegisterStatusText("ob_MEISTERBRIEF", (int) txt_TextEntries[TXT_MEISTERBRIEF], 0x16);
		}
		if (sv_ClickedObjekt) {
			if (sv_ClickedObjekt == stats) {
				d2_ShowLagerOptions(obj, *(int*) (obj + 0x5d));
			}
			else if (sv_ClickedObjekt == info) {
				d2_RunProduktionDialog(obj);
			}
			else if (sv_ClickedObjekt == family) {
				d2_OpenTransportPanel(obj);
			}
			else if (sv_ClickedObjekt == title) {
				d2_ShowPersonalbuch(obj, "ob_PERSONALBUCH");
			}
			else if (sv_ClickedObjekt == diary) {
				d2_OpenMeisterbriefDialog(obj);
			}
			else if (sv_ClickedObjekt == trade) {
				d2_ShowHandelSearch(obj, arg);
			}
			else if (sv_ClickedObjekt == build) {
				((void (*)(char*, int)) d2_SelectPlauschTarget)(obj, arg);
			}
		}
		d2_OpenContactEinkaufPanel(obj);
	}
	d2_ClearStatusTextSlots();
}

/* ADDRESS: GOLDTL 0x005e53b0 */
/* ADDRESS: GOLDDETL 0x005c6670 */
/* ADDRESS: GOLD 0x005d8730 */
/* ADDRESS: GOLDDE 0x005d85e0 */
void d2_RunZigeunerBlutracheDialog(void* arg)
{
	ITEM items[5];
	REQUEST request;
	int cache[5], buttons[2];
	char* selected[4];
	char text[0x800];
	char *house, *p;
	int window, cost, count, i, n, j;
	int refresh;
	unsigned int last;

	refresh = 1;
	cost = 0;
	last = 0;
	memset(items, 0, sizeof(items));
	for (i = 0; i < 5; ++i) {
		cache[i] = -1;
	}
	house = (char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot];
	if (house[0x1cc] & 8) {
		d2_ShowGreenMessageBox((int) txt_TextEntries[16818], (int) txt_TextEntries[16819], 0);
		return;
	}
	window = d2_LoadForm(0, 0, "Locations\\zigeuner\\blutrache");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(window);
	d2_SetForm(window, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(window, 1);
#ifdef REBREW_GOLD
#define WINDOW_WIDTH (*(short*) (d2_WindowMetricsView + d2_CurrentWindowId * 964))
#else
#define WINDOW_WIDTH (*(int*) (d2_WindowMetricsView + d2_CurrentWindowId * 972))
#endif
	items[0].x = (WINDOW_WIDTH - *(short*) (d2_FileObjTable + 0x1ebd8)) / 2;
	items[0].y = 30;
	items[1].x = (WINDOW_WIDTH - *(short*) (d2_FileObjTable + 0x1ebd8)) / 3 - 10;
	items[1].y = 125;
	items[2].x = (WINDOW_WIDTH - *(short*) (d2_FileObjTable + 0x1ebd8)) * 2 / 3 + 10;
	items[2].y = 125;
	items[3].x = (WINDOW_WIDTH - *(short*) (d2_FileObjTable + 0x1ebd8)) / 3 - 100;
	items[3].y = 220;
	items[4].x = (WINDOW_WIDTH - *(short*) (d2_FileObjTable + 0x1ebd8)) * 2 / 3 + 100;
#undef WINDOW_WIDTH
	items[4].y = 220;
	d2_SetForm(window, 3);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, buttons, 2, (int) txt_TextEntries[16823], (int) txt_TextEntries[16824]);
	do {
		if (refresh) {
			count = gm_CountBuildingExtensions(arg) + 1;
			last = ((unsigned int) gm_GameTicks);
			refresh = 0;
			d2_SetForm(window, 1);
			io_AppendText((char*) ((int) str_dollar_C));
			io_AppendText((char*) (0x41b2));
			cost = 0;
			for (i = 0; i < 5; ++i) {
				if (i >= count) {
					items[i].entity = 0;
					cache[i] = -1;
				}
				d2_BuildPersonStatusDesc(&items[i]);
				d2_DrawPersonCard(items[i].x, items[i].y, d2_CurrentWindowId, 0x54, &items[i], 1);
				if (i < count) {
					d2_SetElementEnabled(items[i].control, 1);
#ifdef REBREW_GOLD
					d2_Controls[items[i].control].f4c = 1;
					d2_Controls[items[i].control].flags = 3;
					*(char**) ((char*) &d2_Controls[items[i].control] + 0x2e8) = items[i].entity;
					*(int*) ((char*) &d2_Controls[items[i].control] + 0x50) = 0;
				}
				else {
					*(int*) ((char*) &d2_Controls[items[i].control] + 0x50) = 1;
#else
					((D2_CONTROL_TL*) d2_Controls)[items[i].control].value_05c = 1;
					((D2_CONTROL_TL*) d2_Controls)[items[i].control].flags_1d0 = 3;
					*(char**) (&((D2_CONTROL_TL*) d2_Controls)[items[i].control].associated_object) = items[i].entity;
					((D2_CONTROL_TL*) d2_Controls)[items[i].control].value_060 = 0;
				}
				else {
					((D2_CONTROL_TL*) d2_Controls)[items[i].control].value_060 = 1;
#endif
				}
				cost += (items[i].entity && i) ? (amt_GetRoleLevel((unsigned char) items[i].entity[0x166]) / 3 + 2) : 0;
			}
			d2_SetForm(window, 2);
			io_AppendText((char*) ((int) str_dollar_C), cost);
			io_AppendText((char*) (0x41b6), cost);
			d2_SetElementEnabled(buttons[0], items[0].entity != 0 && cost != 0);
		}
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == buttons[0]) {
				if (d2_CheckActionBlocker((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot], cost) ==
					1) {
					p = items[0].entity;
					io_FormatTextBuffer(text, 0x41bf, ((ENTITY_SLOT*) p)->entity_index.u16);
					n = 0;
					for (i = 1; i < 5; ++i) {
						if (items[i].entity) {
							j = 50 - (int) (gm_CalcSkillDuelScore(
												(char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot],
												items[i].entity,
												4
											) *
											-50.0f);
							cm_RequestCopyEntityData(
								*(unsigned short*) items[0].entity,
								*(unsigned short*) items[i].entity,
								-j,
								1
							);
							selected[n++] = items[i].entity;
						}
					}
					gm_ModifyHealth(
						*(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot] + 4),
						-cost
					);
					cm_RequestChangeBits(
						*(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot] + 4),
						0x1cc,
						4,
						8,
						0
					);
					he_ShowZigeunerGroupMessage((unsigned short*) p, n, selected);
					io_FormatTextBuffer(text, 0x41b9, 0x41b2);
					d2_ShowModalMessageBox(text, 0);
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == buttons[1]) {
				d2_DialogCloseRequested = 1;
			}
			else {
				for (i = 0; i < 5; ++i) {
					if (d2_CurrentElementId == items[i].control) {
						memset(&request, 0, sizeof(request));
						n = 0;
						for (j = 0; j < 5; ++j) {
							if (j != i) {
								request.excluded[n++] = items[j].entity ? *(unsigned short*) items[j].entity : 0xffff;
							}
						}
						request.field8 = *(int*) &gm_TargetPersonTypeMask;
						request.fieldc = ((int*) &gm_TargetPersonTypeMask)[1];
						request.field14 = 2;
						request.enabled = 1;
						request.size = 0x400;
						request.kind = 6;
						p = d2_OpenTargetPicker(&request, txt_TextEntries[16820 + (i != 0)], 0, 0);
						items[i].entity = p;
						cache[i] = p ? ((ENTITY_SLOT*) p)->entity_id.s32 : -1;
						refresh = 1;
						break;
					}
				}
			}
		}
		else if (((unsigned int) gm_GameTicks) > last + 140u) {
			for (i = 0; i < 5; ++i) {
				p = items[i].entity;
				if (p &&
					(((ENTITY_SLOT*) p)->entity_index.u16 == 0xffff || ((ENTITY_SLOT*) p)->entity_id.s32 != cache[i])) {
					items[i].entity = 0;
					cache[i] = -1;
				}
			}
			refresh = 1;
		}
	} while (main_RunFrameLoop(d2_RunZigeunerBlutracheDialog, 0x677c7));
	d2_DestroyForm(window);
	d3_EndCameraAndUiMode();
}

/* ADDRESS: GOLDTL 0x005e5a50 */
/* ADDRESS: GOLDDETL 0x005c6d10 */
/* ADDRESS: GOLDDE 0x005d8c90 */
void d2_RunBlutracheDialog(char* entity)
{
	char text[512];
	char buf[100];
	int query[20];
	int ids[2];
	int control;
	int dialog;
	char* target;
	int max_val;
	int val;
	int tid;

	if ((((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_flags & 0x10) != 0) {
		d3snd_PlaySoundEffect(-7, 0, "RAUSWURF", -1);
		d2_ShowGreenMessageBox((int) txt_TextEntries[16833], (int) txt_TextEntries[16834], 0);
		return;
	}
	memset(query, 0, sizeof(query));
	memset(query + 7, -1, 8 * sizeof(int));
	query[0] = 1;
	query[1] = 0x400;
	query[2] = *(int*) &gm_TargetPersonTypeMask;
	query[4] = 6;
	query[3] = ((int*) &gm_TargetPersonTypeMask)[1];
	target = d2_OpenTargetPicker(query, (int) txt_TextEntries[16835], 0, 0);
	if (target == 0) {
		d3_EndCameraAndUiMode();
		return;
	}
	dialog = d2_LoadForm(0, 0, "Locations\\zigeuner\\blutrache");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dialog);
	d2_SetForm(dialog, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dialog, 2);
	control = d2_AddWindowValueGauge(0x57, 7, 200, 0, 100, 0x7b, 2, d2_CurrentWindowId);
	d2_SetElementValue(control, 0, 5, 0, 1);
	d2_SetValueGaugeStepLabels(
		control,
		6,
		(int) txt_TextEntries[16842],
		(int) txt_TextEntries[16843],
		(int) txt_TextEntries[16844],
		(int) txt_TextEntries[16845],
		(int) txt_TextEntries[16846],
		(int) txt_TextEntries[16847]
	);
	d2_SetForm(dialog, 3);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, ids, 2, (int) txt_TextEntries[16856], (int) txt_TextEntries[16857]);
	do {
		max_val = gm_GetBuildingSlotCapacity(entity) - 1;
		val = d2_GetControlValue(control);
		if (val >= max_val) {
			val = max_val;
		}
		d2_SetElementValue(control, 0, max_val, val, 1);
		io_FormatTextBuffer(text, val + 0x41d0, ((ENTITY_SLOT*) target)->entity_index.u16);
		d2_SetForm(dialog, 1);
		io_AppendText(str_dollar_C);
		io_AppendText((char*) 0x41d6, 0x41c1, val + 0x41c4, text);
		if (gm_LocalPlayerSlot != *(unsigned short*) (entity + 0x27)) {
			io_AppendText((char*) 0x41d7, (val > 1 ? val : 1) * 32000);
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			int clicked = d2_CurrentElementId;
			if (clicked == ids[0]) {
				if (gm_CheckEntityStock(
						(char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot],
						val,
						gm_ActiveTownIndex
					) != 0) {
					BLUTRACHE_PACKET_F8 pkt;

					cm_RequestChangeBits(
						((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
						0x1cc,
						4,
						0x10,
						0
					);
					if (gm_LocalPlayerSlot != *(unsigned short*) (entity + 0x27)) {
						cm_RequestTransferCurrencyNoKill(
							-1,
							((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
							gm_ActiveTownIndex,
							(val > 1 ? val : 1) * 32000
						);
					}
					tid = ((ENTITY_SLOT*) target)->entity_id.s32;
					memset(&pkt, 0, sizeof(pkt));
					pkt.b4 = 0x9d;
					pkt.fc = -1;
					pkt.b36 = 2;
					pkt.val = val;
					pkt.f8 = ((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
					pkt.pos = gm_GameTime;
					pkt.target_id = tid;
					cm_SendCopyEntityData(&pkt);
					io_FormatTextBuffer(text, 0x41da, 0x41c1);
					sprintf(buf, "_WAHRSAGERIN_FLUCH_0%d", val);
					d3snd_PlaySoundEffect(-7, 0, buf, -1);
					d2_ShowModalMessageBox(text, 0);
					d2_DialogCloseRequested = 1;
				}
			}
			else if (clicked == ids[1]) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunBlutracheDialog, 0x677c7) != 0);
	d2_DestroyForm(dialog);
	d3_EndCameraAndUiMode();
}

/* ADDRESS: GOLDTL 0x005e5ea0 */
/* ADDRESS: GOLDDETL 0x005c7160 */
/* ADDRESS: GOLDDE 0x005d90e0 */
void d2_ShowBlutracheDialog(char* participant)
{
	GAME_TIMESTAMP st;
	int timer2;
	int stage = 2;
	int idx = 0;
	int timer1;
	int ids[2];
	int n;
	unsigned int last = 0;
	int value;
	Panel msg;
	char* entity;
	int dlg;

	st = *(GAME_TIMESTAMP*) &gm_GameTime;
	gm_AddTime(&st, 0x18, 0, 0);
	st.hour = (gm_RandomMod(stage) + 0x15);
	*(int*) ((char*) &st + 6) = 0;

	dlg = d2_LoadForm(0, 0, "Locations\\zigeuner\\blutrache");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, stage);
#ifdef REBREW_GOLD
	timer1 = d2_AddWindowValueGauge(
		(*(short*) (d2_CurrentWindow + 8) - 300) / 2,
		10,
		300,
		0,
		100,
		0x75,
		0x42,
		d2_CurrentWindowId
	);
#else
	timer1 = d2_AddWindowValueGauge(
		(*(int*) (d2_CurrentWindow + 0xc) - 300) / 2,
		10,
		300,
		0,
		100,
		0x75,
		0x42,
		d2_CurrentWindowId
	);
#endif
	d2_SetElementValue(timer1, 0, 100, 0);
	d2_SetForm(dlg, 2);
	timer2 = d2_AddWindowValueGauge(0x57, 7, 200, 0, 100, 0x7b, 2, d2_CurrentWindowId);
	gm_GetBuildingOptionCount(participant);
	d2_SetElementValue(timer2, 0, gm_GetBuildingOptionCount(participant) - 1, 0, 1);
	d2_SetForm(dlg, 3);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, ids, stage, (int) txt_TextEntries[16886], (int) txt_TextEntries[16887]);

	for (;;) {
		if ((unsigned int) gm_GameTicks > last + 0x8c || d2_GetControlValue(timer2) != idx) {
			last = gm_GameTicks;
			entity = (char*) he_HasActiveAction0xa0(participant);
			if (entity != 0) {
				st = *(GAME_TIMESTAMP*) (entity + 0x52);
				st.hour += *(int*) (entity + 0x70) ? 0 : 2;
				value = gm_GetElapsedMinutes(entity + 0x44, (void*) ((int) &gm_GameTime));
				n = gm_GetElapsedMinutes(entity + 0x44, &st);
				d2_SetElementValue(
					timer1,
					0,
					100,
					(int) ((((float) value / n < 1.0f) ? ((float) value / n) : 1.0f) * 100.0f)
				);
			}
			else {
				st = *(GAME_TIMESTAMP*) &gm_GameTime;
				gm_AddTime(&st, 0x18, 0, 0);
				st.hour = (gm_RandomMod(2) + 0x15);
				*(int*) ((char*) &st + 6) = 0;
				d2_SetElementValue(timer1, 0, 100, 0);
			}
			d2_SetForm(dlg, 1);
			io_AppendText("$C");
			if (entity != 0) {
				if (*(int*) (entity + 0x70) == 0) {
					io_AppendText((char*) (0x41f8), 0x41f4, *(int*) (entity + 0xac) + 0x41fb, &st);
				}
				else {
					io_AppendText((char*) (0x41f9), 0x41f4);
				}
			}
			else {
				idx = d2_GetControlValue(timer2);
				if (idx < 4) {
					stage = 2;
				}
				else {
					stage = (idx >= 7) + 3;
				}
				io_AppendText((char*) (0x41f5), 0x41f4, stage, idx + 0x41fb, &st);
			}
			d2_SetElementEnabled(ids[0], entity == 0);
			d2_SetElementEnabled(ids[1], entity == 0);
			d2_SetForm(dlg, 2);
			d2_SetSlotVisibility(timer1, entity != 0);
			d2_SetSlotVisibility(timer2, entity == 0);
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ids[0]) {
				if (d2_CheckActionBlocker(((House*) gm_EntitySlotTable) + gm_LocalPlayerSlot, stage) == 1) {
					gm_ModifyHealth(((House*) gm_EntitySlotTable)[gm_LocalPlayerSlot].f4, -stage);
					memset(&msg, 0, sizeof(msg));
					msg.b4 = 0xa0;
					msg.b36 = 2;
					msg.f8 = ((House*) gm_EntitySlotTable)[gm_LocalPlayerSlot].f4;
					msg.fc = *(int*) (participant + 1);
					msg.pos = gm_GameTime;
					msg.sel = idx;
					cm_SendCopyEntityData(&msg);
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == ids[1]) {
				d2_DialogCloseRequested = 1;
			}
		}
		if (main_RunFrameLoop((void*) d2_ShowBlutracheDialog, 0x677c7) == 0) {
			break;
		}
	}
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d2_OpenTargetPicker ((char* (*)(void*, int, int, int) ) d2_OpenTargetPicker)
#endif
#if defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(short, short, char*)) d2_LoadForm)
#endif
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if defined(REBREW_GOLD)
#define d2_CheckActionBlocker ((int (*)(void*, int)) d2_CheckActionBlocker)
#endif
#if defined(REBREW_GOLD)
#define he_PostEntityMessage ((int (*)(int, int, char*, unsigned char, int, char*)) he_PostEntityMessage)
#endif
#if defined(REBREW_GOLD)
#define main_RunFrameLoop ((int (*)(void*, unsigned int)) main_RunFrameLoop)
#endif
#if !defined(REBREW_GOLD)
#define d2_OpenTargetPicker ((int (*)(char*, int, int, void*)) d2_OpenTargetPicker)
#endif
#if !defined(REBREW_GOLD)
#define d2_CheckActionBlocker ((int (*)(void*, int)) d2_CheckActionBlocker)
#endif
#if !defined(REBREW_GOLD)
#define he_PostEntityMessage ((int (*)(int, int, char*, int, int, char*)) he_PostEntityMessage)
#endif
/* ADDRESS: GOLD 0x005d96f0 */
/* ADDRESS: GOLDDE 0x005d95a0 */
void d2_RunEhrerbietungDialog(char* entity)
{
	int ids[2];
	struct {
		int kind;
		int flags;
		int mask;
		int filter;
		int type;
		int pad[2];
		int ids[8];
		int tail[5];
	} query;
	char text[1024];
	char* target;
	int dialog;
	int control;
	int amount;

	if (*(unsigned short*) (entity + 0x27) == 0xffff) {
		d3_EndCameraAndUiMode();
		return;
	}
	if (*(unsigned char*) (g_slot_table + (int) gm_LocalPlayerSlot * 0x21c + 0x1cc) & 0x20) {
		d2_ShowGreenMessageBox((int) txt_TextEntries[16903], (int) txt_TextEntries[16904], 0);
		return;
	}
	memset(&query, 0, sizeof(query));
	memset(query.ids, -1, sizeof(query.ids));
	query.mask = *(int*) &gm_TargetPersonTypeMask;
	query.kind = 1;
	query.flags = 0x400;
	query.type = 6;
	query.filter = ((int*) &gm_TargetPersonTypeMask)[1];
	target = d2_OpenTargetPicker(&query, (int) txt_TextEntries[16905], 0, 0);
	if (target == 0) {
		d3_EndCameraAndUiMode();
		return;
	}
	dialog = d2_LoadForm(0, 0, "Locations\\zigeuner\\blutrache");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dialog);
	d2_SetForm(dialog, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dialog, 2);
	control = d2_AddWindowValueGauge(0x57, 7, 0xc8, 0, 0x64, 0x7b, 2, d2_CurrentWindowId);
	d2_SetElementValue(control, 2, 8, 2, 1);
	d2_SetForm(dialog, 3);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, ids, 2, (int) txt_TextEntries[16908], (int) txt_TextEntries[16909]);
	do {
		amount = d2_GetControlValue(control);
		d2_SetForm(dialog, 1);
		io_AppendText(str_dollar_C);
		io_AppendText((char*) 0x420a, 0x4207, *(unsigned short*) target, amount);
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ids[0]) {
				if (d2_CheckActionBlocker((void*) (g_slot_table + (int) gm_LocalPlayerSlot * 0x21c), amount) == 1) {
					cm_RequestChangeBits(
						*(int*) (g_slot_table + (int) gm_LocalPlayerSlot * 0x21c + 4),
						0x1cc,
						4,
						0x20,
						0
					);
					gm_ModifyHealth(*(int*) (g_slot_table + (int) gm_LocalPlayerSlot * 0x21c + 4), -amount);
					cm_RequestCopyEntityData(
						*(int*) (g_slot_table + (int) gm_LocalPlayerSlot * 0x21c + 4),
						*(int*) (target + 4),
						amount * 5,
						1
					);
					if (target[2] == 6 || target[2] == 7) {
						io_FormatTextBuffer(text, 0x420e, gm_LocalPlayerSlot);
						he_PostEntityMessage(*(int*) (target + 4), -1, text, 0, 0x5f0, "_NACHRICHTEN_ZIGEUNER_04");
					}
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == ids[1]) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunEhrerbietungDialog, 0x677c7) != 0);
	d2_DestroyForm(dialog);
	d3_EndCameraAndUiMode();
}
#if !defined(REBREW_GOLD)
#undef he_PostEntityMessage
#endif
#if !defined(REBREW_GOLD)
#undef d2_CheckActionBlocker
#endif
#if !defined(REBREW_GOLD)
#undef d2_OpenTargetPicker
#endif
#if defined(REBREW_GOLD)
#undef main_RunFrameLoop
#endif
#if defined(REBREW_GOLD)
#undef he_PostEntityMessage
#endif
#if defined(REBREW_GOLD)
#undef d2_CheckActionBlocker
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef d2_LoadForm
#endif
#if defined(REBREW_GOLD)
#undef d2_OpenTargetPicker
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d2_OpenTargetPicker ((char* (*)(void*, int, int, int) ) d2_OpenTargetPicker)
#endif
#if defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(short, short, char*)) d2_LoadForm)
#endif
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if defined(REBREW_GOLD)
#define d2_CheckActionBlocker ((int (*)(void*, int)) d2_CheckActionBlocker)
#endif
#if defined(REBREW_GOLD)
#define he_PostEntityMessage ((int (*)(int, int, char*, unsigned char, int, char*)) he_PostEntityMessage)
#endif
#if defined(REBREW_GOLD)
#define main_RunFrameLoop ((int (*)(void*, unsigned int)) main_RunFrameLoop)
#endif
#if !defined(REBREW_GOLD)
#define d2_OpenTargetPicker ((int (*)(char*, int, int, void*)) d2_OpenTargetPicker)
#endif
#if !defined(REBREW_GOLD)
#define d2_CheckActionBlocker ((int (*)(void*, int)) d2_CheckActionBlocker)
#endif
#if !defined(REBREW_GOLD)
#define he_PostEntityMessage ((int (*)(int, int, char*, int, int, char*)) he_PostEntityMessage)
#endif
/* ADDRESS: GOLDTL 0x005e6360 */
/* ADDRESS: GOLDDETL 0x005c7620 */
void d2_RunEhrerbietungDialog(char* entity)
{
	int ids[2];
	struct {
		int kind;
		int flags;
		int mask;
		int filter;
		int type;
		int pad[2];
		int ids[8];
		int tail[5];
	} query;
	char text[1024];
	char* target;
	int dialog;
	int control;
	int amount;

	if (*(unsigned short*) (entity + 0x27) == 0xffff) {
		d3_EndCameraAndUiMode();
		return;
	}
	if (*(unsigned char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_flags & 0x20) {
		d2_ShowGreenMessageBox((int) txt_TextEntries[16903], (int) txt_TextEntries[16904], 0);
		return;
	}
	memset(&query, 0, sizeof(query));
	memset(query.ids, -1, sizeof(query.ids));
	query.mask = *(int*) &gm_TargetPersonTypeMask;
	query.kind = 1;
	query.flags = 0x400;
	query.type = 6;
	query.filter = ((int*) &gm_TargetPersonTypeMask)[1];
	target = (char*) d2_OpenTargetPicker((char*) &query, (int) txt_TextEntries[16905], 0, 0);
	if (target == 0) {
		d3_EndCameraAndUiMode();
		return;
	}
	dialog = d2_LoadForm(0, 0, "Locations\\zigeuner\\blutrache");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dialog);
	d2_SetForm(dialog, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dialog, 2);
	control = d2_AddWindowValueGauge(0x57, 7, 200, 0, 100, 0x7b, 2, d2_CurrentWindowId);
	d2_SetElementValue(control, 2, 8, 2, 1);
	d2_SetForm(dialog, 3);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, ids, 2, (int) txt_TextEntries[16908], (int) txt_TextEntries[16909]);
	do {
		amount = d2_GetControlValue(control);
		d2_SetForm(dialog, 1);
		io_AppendText((char*) ((int) str_dollar_C));
		io_AppendText((char*) (0x420a), 0x4207, ((ENTITY_SLOT*) target)->entity_index.u16, amount);
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ids[0]) {
				if (d2_CheckActionBlocker((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot], amount) ==
					1) {
					cm_RequestChangeBits(
						((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
						0x1cc,
						4,
						0x20,
						0
					);
					gm_ModifyHealth(((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id, -amount);
					cm_RequestCopyEntityData(
						((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
						((ENTITY_SLOT*) target)->entity_id.s32,
						amount * 5,
						1
					);
					if (target[2] == 6 || target[2] == 7) {
						io_FormatTextBuffer(text, 0x420e, gm_LocalPlayerSlot);
						he_PostEntityMessage(
							((ENTITY_SLOT*) target)->entity_id.s32,
							-1,
							text,
							0,
							0x5f0,
							"_NACHRICHTEN_ZIGEUNER_04"
						);
					}
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == ids[1]) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunEhrerbietungDialog, 0x677c7) != 0);
	d2_DestroyForm(dialog);
	d3_EndCameraAndUiMode();
}
#if !defined(REBREW_GOLD)
#undef he_PostEntityMessage
#endif
#if !defined(REBREW_GOLD)
#undef d2_CheckActionBlocker
#endif
#if !defined(REBREW_GOLD)
#undef d2_OpenTargetPicker
#endif
#if defined(REBREW_GOLD)
#undef main_RunFrameLoop
#endif
#if defined(REBREW_GOLD)
#undef he_PostEntityMessage
#endif
#if defined(REBREW_GOLD)
#undef d2_CheckActionBlocker
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef d2_LoadForm
#endif
#if defined(REBREW_GOLD)
#undef d2_OpenTargetPicker
#endif

#endif
/* ADDRESS: GOLDDETL 0x005c7910 */
/* ADDRESS: GOLDDE 0x005d9890 */
void d2_OpenBlutracheDialog(char* e)
{
	int ids[2];
	int list[4];
	struct msg m;
	int dlg;
	int n;
	int i;

	d2_InitPlayerBar(e, 0);
	dlg = d2_LoadForm(0, 0, "Locations\\zigeuner\\blutrache");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	io_AppendText("$C");
	io_AppendText((char*) (0x41e7), 0x41e6, 0xed6);
	d2_SetForm(dlg, 3);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, ids, 2, (int) txt_TextEntries[16872], (int) txt_TextEntries[16873]);
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ids[0]) {
				n = 0;
				for (i = 0; i < 768; i++) {
					if (n >= 4) {
						break;
					}
					if (((House_d2_OpenBlutracheDialog*) gm_EntitySlotTable)[i].b188 != 0) {
						list[n] = i;
						n++;
					}
				}
				if (n != 0) {
					memset(&m, 0, sizeof(m));
					m.b4 = 0xa1;
					m.b36 = 1;
					m.f8 = ((House_d2_OpenBlutracheDialog*) gm_EntitySlotTable)[gm_LocalPlayerSlot].f4;
					m.fc = *(int*) (e + 1);
					m.pos = gm_GameTime;
					for (i = 0; i < n; i++) {
						m.ids[i] = ((House_d2_OpenBlutracheDialog*) gm_EntitySlotTable)[list[i]].f4;
					}
					cm_SendCopyEntityData(&m);
					d2_DialogCloseRequested = 1;
				}
				else {
					d2_ShowModalMessageBox((int) txt_TextEntries[16874], 0);
				}
			}
			else if (d2_CurrentElementId == ids[1]) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_OpenBlutracheDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d2_RestoreHudAfterDialog();
	sv_ClearObjectSelection();
	d3_EndCameraAndUiMode();
}

/* ADDRESS: GOLDTL 0x005e6840 */
/* ADDRESS: GOLDDETL 0x005c7b00 */
/* ADDRESS: GOLDDE 0x005d9a80 */
/* ADDRESS: GOLD 0x005d9bd0 */
void d2_RunContactMenu(void* a)
{
	int x = 0, y = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunContactMenu, 0x67fff)) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			x = RegisterStatusText("contact_BLUTRACHE", (int) txt_TextEntries[16817], 0x16);
			y = RegisterStatusText("contact_EHRERBIETUNG", (int) txt_TextEntries[16902], 0x16);
		}
		if (sv_ClickedObjekt) {
			if (sv_ClickedObjekt == x) {
				d2_RunZigeunerBlutracheDialog(a);
			}
			else if (sv_ClickedObjekt == y) {
				d2_RunEhrerbietungDialog(a);
			}
		}
	}
}

/* ADDRESS: GOLD 0x005d9c70 */
/* ADDRESS: GOLDDETL 0x005c7ba0 */
/* ADDRESS: GOLDDE 0x005d9b20 */
void d2_RunFortuneTellerHud(int a)
{
	int x;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunFortuneTellerHud, 0x67fff) != 0) {
		x = RegisterStatusText("contact_FLUCH_WIRKEN", (int) txt_TextEntries[16832], 0x16);
		if (sv_ClickedObjekt != 0 && sv_ClickedObjekt == x) {
			d2_RunBlutracheDialog((char*) a);
		}
	}
}

/* ADDRESS: GOLDDETL 0x005c7c10 */
/* ADDRESS: GOLDDE 0x005d9b90 */
void d2_RunTheaterInteriorHud(int a)
{
	int x;
	int y;

	x = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunTheaterInteriorHud, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			x = RegisterStatusText("contact_THEATERSTUECK", (int) txt_TextEntries[16883], 0x16);
		}
		y = RegisterStatusText("contact_KARTENSPIEL", (int) txt_TextEntries[16951], 0x16);
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == x) {
				d2_ShowBlutracheDialog((char*) a);
			}
			else if (sv_ClickedObjekt == y) {
				d2_RunCardGameDialog();
			}
		}
	}
}

/* ADDRESS: GOLDDETL 0x005c7cb0 */
/* ADDRESS: GOLDDE 0x005d9c30 */
void d2_RunZigeunerInteriorHud(int a)
{
	int zig;
	int trans;
	int prod;
	int lager;
	int meister;
	int betteln;
	int personal;

	zig = 0;
	trans = 0;
	prod = 0;
	lager = 0;
	personal = 0;
	meister = 0;
	betteln = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunZigeunerInteriorHud, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			zig = RegisterStatusText("contact_ZUTATEN_SUCHEN_ZIGEUNER", (int) txt_TextEntries[16925], 0x16);
			trans = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
			prod = RegisterStatusText("contact_PRODUKTION_ZIGEUNER", (int) txt_TextEntries[8054], 0x13);
			lager = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
			betteln = RegisterStatusText("contact_BETTELN", (int) txt_TextEntries[16869], 0x2c);
		}
		if (d2_SelectedEntityUiFlags & 0x400) {
			personal = RegisterStatusText("contact_PERSONALBUCH", (int) txt_TextEntries[TXT_PERSONALBUCH], 0xc);
			meister = RegisterStatusText("contact_MEISTERBRIEF", (int) txt_TextEntries[TXT_MEISTERBRIEF], 0xc);
		}
		if (sv_ClickedObjekt != 0) {
			if (d2_SelectedEntityUiFlags & 0x200) {
				if (sv_ClickedObjekt == zig) {
					d2_RunRohstoffsuchenDialog((unsigned char*) a);
				}
				else if (sv_ClickedObjekt == trans) {
					d2_OpenTransportPanel(a);
				}
				else if (sv_ClickedObjekt == prod) {
					d2_RunProduktionDialog(a);
				}
				else if (sv_ClickedObjekt == lager) {
					d2_ShowLagerOptions((unsigned char*) a, 0);
				}
				else if (sv_ClickedObjekt == meister) {
					d2_OpenMeisterbriefDialog(a);
				}
				else if (sv_ClickedObjekt == betteln) {
					d2_OpenBlutracheDialog(a);
				}
			}
			if (sv_ClickedObjekt == personal) {
				d2_ShowPersonalbuch(a, "ob_PERSONALBUCH");
			}
		}
		d3_UpdateBuildingInteriorState();
	}
}
