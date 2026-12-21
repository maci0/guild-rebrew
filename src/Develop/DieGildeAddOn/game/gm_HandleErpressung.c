/* clang-format off */
#include <string.h>
/* clang-format on */

/* SIZE 0xf8 */
/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
struct msg {
	int f0;
	char b4;
	char pad5[3];
	int f8;
	int fc;
	char pad10[0x18];
	pos14_7f4c00 pos;
	char b36;
	char pad37[0x21];
	int f58;
	int f5c;
	char pad60[0x98];
};

extern pos14_7f4c00 gm_GameTime;
extern char s_6acc74[];
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
unsigned short gm_RandomMod(int);
void gm_AddTime(pos14_7f4c00*, int, int, int);
int cm_SendCopyEntityData(struct msg*);
char* cm_GetCommandResult(int);
void cm_StepCommandQueue(void);
void io_FormatTextBuffer(char*, int, ...);
void d2_ShowModalMessageBox(char*, int);
void cm_RequestCopyEntityData(int, int, int, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

#if defined(REBREW_GOLD)
#define ERPRESSUNG_ACCEPT 0
#define s_6acc74 "privillegien\\erpressung2"
#else
#define ERPRESSUNG_ACCEPT 2
#endif

/* ADDRESS: GOLDDETL 0x005b6ed0 */
/* ADDRESS: GOLDDE 0x005c9290 */
int gm_HandleErpressung(unsigned char* e, ENTITY_SLOT* o)
{
	int chance;
	int dlg;
	pos14_7f4c00 pos;
	struct msg m;
	char text[0x100];
	char buf[0x80];
	int result;
	int h;
	char* p;

	if (e == 0 || o == 0) {
		return 0;
	}
	if (e[2] != 6 && e[2] != 7) {
		return 0;
	}
	chance = gs_CollectEvidenceForTarget(o->entity_id.s32, buf, *(unsigned short*) e);
	dlg = d2_LoadForm(0, 0, s_6acc74);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText(
		(char*) (0x1d57),
		o->entity_index.u16,
		o->entity_index.u16,
		o->entity_index.u16,
		o->entity_index.u16,
		2
	);
	io_AppendText((char*) (0x1d58));
	d2_DialogButtonAction = -1;
	result = 0;
	do {
		if (d2_DialogButtonAction != -1) {
			if (d2_DialogButtonAction == ERPRESSUNG_ACCEPT) {
				if (chance >= gm_RandomMod(8)) {
					pos = gm_GameTime;
					gm_AddTime(&pos, 0x60, 0, 0);
					memset(&m, 0, sizeof(m));
					m.b4 = 0x45;
					m.b36 = 2;
					m.f8 = *(int*) (e + 4);
					m.pos = gm_GameTime;
					m.fc = *(int*) (e + 4);
					m.f58 = *(int*) (e + 4);
					m.f5c = o->entity_id.s32;
					h = cm_SendCopyEntityData(&m);
					while (h != -1 && cm_GetCommandStatus(h) == 0) {
						cm_StepCommandQueue();
					}
					p = cm_GetCommandResult(h);
					while (!(*(int*) (e + 0x1c8) & 0x100) && *(int*) (p + 0x70) != -1) {
						cm_StepCommandQueue();
					}
					if (*(int*) (e + 0x1c8) & 0x100) {
						io_FormatTextBuffer(text, 0x1d5a, o->entity_index.u16, &pos);
						d2_ShowModalMessageBox(text, 0);
					}
					result = 1;
					d2_DialogCloseRequested = 1;
				}
				else {
					cm_RequestCopyEntityData(*(int*) (e + 4), o->entity_id.s32, -0x1a, 1);
					cm_RequestModifyHealth(*(int*) (e + 4), -2);
					io_FormatTextBuffer(text, 0x1d59, o->entity_index.u16);
					d2_ShowModalMessageBox(text, 0);
					result = 0;
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_DialogButtonAction == 1) {
				result = 0;
				d2_DialogCloseRequested = 1;
			}
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) gm_HandleErpressung, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return result;
}
