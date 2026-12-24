#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/entity_record.h"

#include <string.h>

typedef struct Job {
	int op;
	int id;
	char pad8[0x1c];
} Job;
/* SIZE 0x24 */

typedef struct Spec {
	int op;
	int level;
} Spec;

typedef struct Req {
	int id;
	int x4;
	int x8;
	int xc;
	int x10;
	char pad14[0x68];
} Req;
/* SIZE 0x7c */

#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char gm_MissionJobs[];
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern signed char gm_SelectedMissionIndex;

Spec* gm_LookupMissionSpec(int op);
void d2_RunMissionBriefingDialog(Spec* s, int flags);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
int d2_SetForm(int k, int i);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int main_RunFrameLoop(void*, int);
int cm_RequestSysMessage(int, Req*);
void cm_StepCommandQueue(void);
void d2_DestroyForm(int);
int* gm_AllocRandomMissionJob(int a, int b, int c);

/* ADDRESS: GOLD 0x004b5c20 */
/* ADDRESS: GOLDDE 0x004b5c20 */
void d2_RunMissionDialog(int flags)
{
	int level;
	int b_ok;
	int done;
	int cancel;
	int b_back;
	int mode;
	int b_quit;
	Req m2;
	Req m1;
	ENTITY_RECORD* ent;
	Spec* s;
	int dlg;
	int h;
	int* p;
	int i;

	b_ok = -1;
	level = -1;
	s = 0;
	done = 0;
	cancel = 0;
	ent = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]);
	for (i = 0; i < 128; i++) {
		if (((Job*) gm_MissionJobs)[i].op != 0 && ((Job*) gm_MissionJobs)[i].id == ent->entity_id) {
			s = gm_LookupMissionSpec(((Job*) gm_MissionJobs)[i].op);
			level = s->level + 1;
			memset(&((Job*) gm_MissionJobs)[i], 0, sizeof(Job));
			break;
		}
	}
	flags = (flags & ~9) | 0x100;
	d2_RunMissionBriefingDialog(s, flags);
	dlg = d2_LoadForm(0, 0, "special\\mission");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1b94), ent->entity_index);
	if (level > -1 && level < 4) {
		b_ok = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1b96), 0x1b98));
	}
	b_back = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1b96), 0x1b99));
	b_quit = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1b96), 0x1b9a));
	d2_DialogButtonAction = -1;
	mode = flags | 0x80;
	do {
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == b_ok) {
				done = 1;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == b_back) {
				gm_SelectedMissionIndex = -1;
				m1.id = ent->entity_id;
				m1.x10 = 0;
				h = cm_RequestSysMessage(10, &m1);
				while (cm_GetCommandStatus(h) == 0) {
					cm_StepCommandQueue();
				}
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == b_quit) {
				gm_SelectedMissionIndex = -1;
				m2.id = ent->entity_id;
				cancel = 1;
				m2.x10 = 1;
				h = cm_RequestSysMessage(10, &m2);
				while (cm_GetCommandStatus(h) == 0) {
					cm_StepCommandQueue();
				}
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop(d2_RunMissionDialog, mode) != 0);
	d2_DestroyForm(dlg);
	if (done) {
		p = gm_AllocRandomMissionJob(ent->entity_id, level, 1);
		m2.id = ent->entity_id;
		m2.x10 = 0;
		h = cm_RequestSysMessage(10, &m2);
		while (cm_GetCommandStatus(h) == 0) {
			cm_StepCommandQueue();
		}
		d2_ShowMissionSpecDialog(*p, flags);
		return;
	}
	if (cancel) {
		main_ExitToGameLoop((void*) flags);
	}
}
#else
/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */

typedef struct Job {
	int op;
	int id;
	char pad8[0x1c];
} Job;
/* SIZE 0x24 */

typedef struct Spec {
	int op;
	int level;
} Spec;

typedef struct Req {
	int id;
	int x4;
	int x8;
	int xc;
	int x10;
	char pad14[0x68];
} Req;
/* SIZE 0x7c */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern char gm_MissionJobs[];
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
extern signed char gm_SelectedMissionIndex;

Spec* gm_LookupMissionSpec(int op);
void d2_RunMissionBriefingDialog(Spec* s, int flags);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
int d2_SetForm(int k, int i);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int main_RunFrameLoop(void*, int);
int cm_RequestSysMessage(int, Req*);
void cm_StepCommandQueue(void);
void d2_DestroyForm(int);
int* gm_AllocRandomMissionJob(int a, int b, int c);

/* ADDRESS: GOLDTL 0x004b5df0 */
/* ADDRESS: GOLDDETL 0x004a4080 */
void d2_RunMissionDialog(int flags)
{
	int level;
	int b_ok;
	int done;
	int cancel;
	int b_back;
	int mode;
	int b_quit;
	Req m2;
	Req m1;
	ENTITY_RECORD* ent;
	Spec* s;
	int dlg;
	int h;
	int* p;
	int i;

	b_ok = -1;
	level = -1;
	s = 0;
	done = 0;
	cancel = 0;
	ent = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]);
	for (i = 0; i < 128; i++) {
		if (((Job*) gm_MissionJobs)[i].op != 0 && ((Job*) gm_MissionJobs)[i].id == ent->entity_id) {
			s = gm_LookupMissionSpec(((Job*) gm_MissionJobs)[i].op);
			level = s->level + 1;
			memset(&((Job*) gm_MissionJobs)[i], 0, sizeof(Job));
			break;
		}
	}
	flags = (flags & ~9) | 0x100;
	d2_RunMissionBriefingDialog(s, flags);
	dlg = d2_LoadForm(0, 0, "special\\mission");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1b94), ent->entity_index);
	if (level > -1 && level < 4) {
		b_ok = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1b96), 0x1b98));
	}
	b_back = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1b96), 0x1b99));
	b_quit = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1b96), 0x1b9a));
	d2_DialogButtonAction = -1;
	mode = flags | 0x80;
	do {
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == b_ok) {
				done = 1;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == b_back) {
				gm_SelectedMissionIndex = -1;
				m1.id = ent->entity_id;
				m1.x10 = 0;
				h = cm_RequestSysMessage(10, &m1);
				while (cm_GetCommandStatus(h) == 0) {
					cm_StepCommandQueue();
				}
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == b_quit) {
				gm_SelectedMissionIndex = -1;
				m2.id = ent->entity_id;
				cancel = 1;
				m2.x10 = 1;
				h = cm_RequestSysMessage(10, &m2);
				while (cm_GetCommandStatus(h) == 0) {
					cm_StepCommandQueue();
				}
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop(d2_RunMissionDialog, mode) != 0);
	d2_DestroyForm(dlg);
	if (done) {
		p = gm_AllocRandomMissionJob(ent->entity_id, level, 1);
		m2.id = ent->entity_id;
		m2.x10 = 0;
		h = cm_RequestSysMessage(10, &m2);
		while (cm_GetCommandStatus(h) == 0) {
			cm_StepCommandQueue();
		}
		d2_ShowMissionSpecDialog(*p, flags);
		return;
	}
	if (cancel) {
		main_ExitToGameLoop((void*) flags);
	}
}
#endif
