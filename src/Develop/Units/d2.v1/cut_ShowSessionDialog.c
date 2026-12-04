/* Session cutscene command: resolves up to four participant entities, builds
 * the cutscene dialog and runs its message loop until the user leaves it. */

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char* d2_CurrentWindow;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char str_cutscenes_sitzungen[20];
extern char str_ia_1N3_A[12];

int __cdecl amt_FindOfficeSlotByKey(char*, void*);
int __cdecl amt_GetRoleTemplate(int, void*);
int __cdecl amt_CollectOfficeCandidates(int, int, void*);
char* __cdecl gm_LookupEntityRecordById(int);
int __cdecl ai_SelectOfficeCandidate(char*, int, int*, void*);
int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterForm(int, int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_GetWindowListItem(int, int, char*);
int __cdecl d2_AddWindowValueGauge(int, int, int, int, int, int, int, int);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_DestroyForm(int);

#if defined(REBREW_GOLDDE)
#define SESSION_FRAME_CALLBACK ((void*)0x4c8d00)
#else
#define SESSION_FRAME_CALLBACK ((void*)0x4dc230)
#endif

/* ADDRESS: GOLDTL 0x004dc3a0 */
/* ADDRESS: GOLDDE 0x004c8e70 */
int __cdecl cut_ShowSessionDialog(char* a0, ENTITY_SLOT* a1, int* entityIds, int* a3)
{
	char info[0x18];
	char buf[24];
	void* ents[4];
	int handles[4];
	int ret;
	int n;
	int i;
	int found;
	int gui;
	int result;

	*a3 = 0;
	if (amt_FindOfficeSlotByKey(a0, info) == 0) {
		return -1;
	}
	if (amt_GetRoleTemplate(*(int*) (info + 8) & 0xff, buf) == 0) {
		return -1;
	}
	n = amt_CollectOfficeCandidates(*(int*) (info + 8) & 0xff, 2, ents);
	i = 0;
	found = 0;
	for (; i < 4; i++) {
		char* e;

		e = gm_LookupEntityRecordById(entityIds[i]);
		if (e != 0) {
			ents[found] = e;
			found++;
		}
	}
	if (found == 0) {
		return -1;
	}
	result = ai_SelectOfficeCandidate(a0, (int) a1, entityIds, &ret);
	gui = d2_LoadForm(0, 0, str_cutscenes_sitzungen);
	d2_CenterForm(gui, 1);
	d2_SetForm(gui, 0);
	if (n < 2) {
		io_AppendText((char*) (0x12dc), a1->entity_index.u16, a1->entity_index.u16,
		    (*(int*) (info + 8) & 0xff) + 0x253);
	} else {
		io_AppendText((char*) (0x12dd), a1->entity_index.u16, a1->entity_index.u16,
		    (*(int*) (info + 8) & 0xff) + 0x253);
	}
	for (i = 0; i < found; i++) {
		handles[i] = d2_GetWindowListItem(gui, 0,
		    (char*) io_AppendText(str_ia_1N3_A, *(unsigned short*) ents[i]));
	}
	for (i = found; i < 4; i++) {
		handles[i] = -1;
	}
	n = d2_AddWindowValueGauge((*(int*) (d2_CurrentWindow + 0xc) - 300) / 2 - 8, 8, 300, 0, 100,
	    0x75, 0x42, d2_CurrentWindowId);
	d2_UpdateProgressBar(n, 0x5dc, 1);
	d2_DialogButtonAction = -1;
	while (main_RunFrameLoop(SESSION_FRAME_CALLBACK, cut_EventLoopFlags) != 0) {
		if (d2_UpdateProgressBar(n, 0, 0) != 0) {
			if (d2_DialogButtonAction != -1) {
				for (i = 0; i < found; i++) {
					if (d2_CurrentElementId == handles[i]) {
						result = *(int*) ((char*) ents[i] + 4);
						goto setflag;
					}
				}
			}
			goto next;
		}
setflag:
		d2_DialogCloseRequested = 1;
next:
		;
	}
	d2_DestroyForm(gui);
	return result;
}
