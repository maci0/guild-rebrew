extern int main_LoopFlags;
extern int d2_ScreenHeight;
extern int g_1040494;
#include "Develop/DieGildeAddOn/game/game_data.h"

unsigned char* d2_StartScreenFade(int, int, int, int, char*, int, int);
int main_RunFrameLoop(void*, int);
void d2_MarkDialogFormControls(int);
void d2_ClearScreen(void);
void d2_SetBackdropResource(int);
void d2_ReleaseOverlaySprite(unsigned char*);
void d2_UpdateHudVisibility(int);
#include <string.h>

typedef struct {
	int type;
	char name[0x78];
} SaveReq;

extern unsigned char gm_ClientModeFlags;
extern char* g_14ac604;
extern int g_14ac608;
extern char ls_SaveSlotIndex;
extern char str_empty[];

void d2_ShowStatusBanner(char*);
int ls_CanSaveGame(void);
int cm_RequestSysMessage(int, void*);
int cm_GetCommandStatus(int);
void cm_StepCommandQueue(void);
int main_RunFrameLoop(void*, int);
void ls_CaptureSavePreview(void);
int ls_SaveGame(char* name, char* slot, int flags);

/* ADDRESS: GOLDTL 0x005e3b70 */
/* ADDRESS: GOLDDE 0x005c50c0 */
void d2_EnterMenuScreen(void)
{
	int flags;
	unsigned char* p;

	flags = (main_LoopFlags & ~0x2000) | 0x100000;
	p = d2_StartScreenFade(0, 0, g_1040494, d2_ScreenHeight, g_67d67c, 0x1e, 1);
	while (!(*p & 4)) {
		main_RunFrameLoop(0, flags);
	}
	g_1040488 = 0;
	g_1040480 = g_1040494;
	g_1040484 = 0;
	g_104048c = d2_ScreenHeight;
	main_LoopFlags = 0x24087;
	d2_MarkDialogFormControls(1);
	d2_ClearScreen();
	d2_SetBackdropResource(0x794);
	d2_ReleaseOverlaySprite(p);
	d2_UpdateHudVisibility(0);
	d2_StartScreenFade(0, 0, g_1040494, d2_ScreenHeight, g_67d67c, 0x32, 0xa);
}

/* ADDRESS: GOLD 0x005d7580 */
/* ADDRESS: GOLDTL 0x005e40b0 */
/* ADDRESS: GOLDDE 0x005c54c0 */
void ls_QuickSave(void)
{
	SaveReq s;
	int r;

	if (gm_ClientModeFlags & 4) {
		if (!(gm_ClientModeFlags & 0x10)) {
			d2_ShowStatusBanner((char*) g_14ac608);
			return;
		}
		if (ls_CanSaveGame() == 0) {
			d2_ShowStatusBanner((char*) (*(int*)&g_14ac604));
			return;
		}
		memset(&s, 0, sizeof(s));
		s.type = 1;
		strcpy(s.name, "QUICKSAVE");
		r = cm_RequestSysMessage(0xf, &s);
		while (cm_GetCommandStatus(r) == 0) {
			cm_StepCommandQueue();
		}
	} else if (!(gm_ClientModeFlags & 0x80)) {
		d2_ShowStatusBanner("Quicksave");
		main_RunFrameLoop(0, 0x657c7);
		ls_CaptureSavePreview();
		ls_SaveSlotIndex = 1;
		ls_SaveGame("Gamedata\\Saves\\Quicksave.SAV", "Quicksave", 1);
		d2_ShowStatusBanner(str_empty);
	}
}
