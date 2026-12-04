#include <string.h>

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern int main_LoopFlags;

int __cdecl d2_LoadForm(int, int, char*);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_GetWindowListItem(int, int, int);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_DestroyForm(int);
int __cdecl main_RunFrameLoop(void*, int);
float __cdecl gm_ApplyEntityHealthDelta(unsigned short, int);
void __cdecl d2_SetFormVisibility(int, int);
void* __cdecl d2_OpenTargetPicker(void*, char*, int, int);
void __cdecl cm_SendLogAction(char*);
void __cdecl cm_SendTraceEnd(char*);
void __cdecl cm_BeginPacketFieldDelta(void*, int);
void __cdecl cm_AppendPacketFieldDelta(int, int, int, void*);
void __cdecl cm_RequestChangeAttribute(void);
void __cdecl cm_RequestAllocSpieler(char, int, int, short, int, char, char, char);

/* ADDRESS: GOLDTL 0x005b4660 */
void __cdecl d2_RunCharacterDebugDialog(ENTITY_SLOT* e)
{
	int flags;
	int hKill;
	int hChild;
	int hMarriage;
	int hShow;
	char names[15][0x20] = { "DUMMY_NPC", "MEISTER_NPC",
		"POLITICIAN_NPC", "AI_NPC", "NPC", "PLAYER", "REMOTE_PLAYER",
		"RELATIVE_PLAYER", "USED_PLAYER", "INVISIBLE_NPC", "ESKORTE",
		"RICHTER", "TMP_NPC", "PEST", "DEAD_PLAYER" };
	char buf[0x50];
	int dialog;
	int i;
	int a;
	int b;
	int d;
	void* p;

	flags = main_LoopFlags;
	flags &= 0xffffffc7;
	dialog = d2_LoadForm(0, 0, "misc\\Messagebox_BIG");
	io_AppendText("$Z$[%1N4$]$N$L", e->entity_index.u16);
	io_AppendText("Mode:%s$A", names[e->entity_state.u8]);
	hKill = d2_GetWindowListItem(dialog, 0, io_AppendText("%it[Kill player]$A"));
	hShow = d2_GetWindowListItem(dialog, 0, io_AppendText("%it[Show He]$A"));
	hMarriage = d2_GetWindowListItem(dialog, 0, io_AppendText("%it[Marriage]$A"));
	hChild = d2_GetWindowListItem(dialog, 0, io_AppendText("%it[Get Child]$A"));
	d2_CenterDialogWindows(dialog);
	while (main_RunFrameLoop((void*) d2_RunCharacterDebugDialog, flags) != 0) {
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == hKill) {
				gm_ApplyEntityHealthDelta(e->entity_index.u16, -2000);
				d2_DialogCloseRequested = 1;
			} else if (d2_CurrentElementId == hShow) {
				d2_SetFormVisibility(dialog, 0);
				d2_SetFormVisibility(dialog, 1);
			} else if (d2_CurrentElementId == hMarriage) {
				d2_SetFormVisibility(dialog, 0);
				if (e->f_5c == -1) {
					memset(buf, 0, 0x50);
					*(int*) (buf + 4) = e->gender.u8 ?
						0x5409 : 0x540a;
					p = d2_OpenTargetPicker(buf, 0, 0, 0);
					if (p != 0) {
						cm_SendLogAction("marriage");
						cm_BeginPacketFieldDelta(p, ((ENTITY_SLOT*) p)->entity_id.s32);
						cm_AppendPacketFieldDelta(4, 1, 0x5c, ((char *) e) + 4);
						cm_RequestChangeAttribute();
						cm_BeginPacketFieldDelta(e, e->entity_id.s32);
						cm_AppendPacketFieldDelta(4, 1, 0x5c,
							(char*) p + 4);
						cm_RequestChangeAttribute();
						cm_SendTraceEnd("marriage");
					}
				}
				d2_SetFormVisibility(dialog, 1);
			} else if (d2_CurrentElementId == hChild) {
				d2_SetFormVisibility(dialog, 0);
				if (e->f_5c != -1) {
					for (i = 3; i < 8; i++) {
						if (*(int*) (((char *) e) + 0x5c + i * 4) ==
							-1) {
							if (e->gender.u8 ==
								0) {
								a = e->entity_id.s32;
								b = e->f_5c;
							} else {
								b = e->entity_id.s32;
								a = e->f_5c;
							}
							d = e->current_building.s32 ?
								*(int*) (e->current_building.s32 + 1) : -1;
							cm_RequestAllocSpieler(8, a, b, 0, d, 0, 0, 2);
							break;
						}
					}
				}
				d2_SetFormVisibility(dialog, 1);
			}
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(dialog);
}
