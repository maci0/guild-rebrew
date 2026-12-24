/* clang-format off */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/vfs/vfs.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

unsigned char* d2_StartScreenFade(int, int, int, int, char*, int, int);
int main_RunFrameLoop(void*, int);
void d2_SetBackdropResource(int);
void d2_ReleaseOverlaySprite(unsigned char*);
/* clang-format off */
#include <string.h>
/* clang-format on */

typedef struct {
	int type;
	char name[0x78];
} SaveReq;

#include "Develop/Units/vfs/txt_text_ids.h"
extern char ls_SaveSlotIndex;
extern char str_empty[];

void d2_ShowStatusBanner(char*);
int cm_RequestSysMessage(int, void*);
void cm_StepCommandQueue(void);
void ls_CaptureSavePreview(void);

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x005e3b70 */
/* ADDRESS: GOLDDETL 0x005c50c0 */
void d2_EnterMenuScreen(void)
{
	int flags;
	unsigned char* p;

	flags = (main_LoopFlags & ~0x2000) | 0x100000;
	p = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x1e, 1);
	while (!(*p & 4)) {
		main_RunFrameLoop(0, flags);
	}
	d2_DirtyMinX = 0;
	d2_DirtyMaxX = d2_ViewportWidth;
	d2_DirtyMaxY = 0;
	d2_DirtyMinY = d2_ScreenHeight;
	main_LoopFlags = 0x24087;
	d2_MarkDialogFormControls(1);
	d2_ClearScreen();
	d2_SetBackdropResource(0x794);
	d2_ReleaseOverlaySprite(p);
	d2_UpdateHudVisibility(0);
	d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x32, 0xa);
}
#endif

/* ADDRESS: GOLD 0x005d7580 */
/* ADDRESS: GOLDTL 0x005e40b0 */
/* ADDRESS: GOLDDETL 0x005c54c0 */
/* ADDRESS: GOLDDE 0x005d7430 */
void ls_QuickSave(void)
{
	SaveReq s;
	int r;

	if (gm_ClientModeFlags & 4) {
		if (!(gm_ClientModeFlags & 0x10)) {
			d2_ShowStatusBanner(txt_TextEntries[7354]);
			return;
		}
		if (ls_CanSaveGame() == 0) {
			d2_ShowStatusBanner((char*) ((int) txt_TextEntries[7353]));
			return;
		}
		memset(&s, 0, sizeof(s));
		s.type = 1;
		strcpy(s.name, "QUICKSAVE");
		r = cm_RequestSysMessage(0xf, &s);
		while (cm_GetCommandStatus(r) == 0) {
			cm_StepCommandQueue();
		}
	}
	else if (!(gm_ClientModeFlags & 0x80)) {
		d2_ShowStatusBanner("Quicksave");
		main_RunFrameLoop(0, 0x657c7);
		ls_CaptureSavePreview();
		ls_SaveSlotIndex = 1;
		ls_SaveGame("Gamedata\\Saves\\Quicksave.SAV", "Quicksave", 1);
		d2_ShowStatusBanner(str_empty);
	}
}
