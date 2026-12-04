#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Unassigned/unassigned.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char main_MoviePath[];
#include <stdio.h>

int __cdecl main_InitComMovieState(void);
void __cdecl msx_FadeMasterVolumeIfTrackActive(float, int);
unsigned char* __cdecl d2_StartScreenFade(int, int, int, int, char*, int, int);
void __cdecl main_RunFrameLoop(int, int);
void __cdecl main_PumpWindowMessages(void);
void __cdecl io_AcquireKeyboard(int);
void __cdecl io_AcquireMouse(int);
void __cdecl d2_ReleaseOverlaySprite(unsigned char*);


__declspec(dllimport) void __stdcall Sleep(unsigned long);
extern void (__stdcall* imp_SetFocus)(int);
extern int main_IntroMovieHandle;
typedef void* HWND;
extern HWND main_GameWindow;
extern float msx_MasterFadeTarget;

/* ADDRESS: GOLDTL 0x005448e0 */
/* ADDRESS: GOLDDE 0x0052b170 */
void __cdecl main_PlayOutroMovie(void)
{
	char buf[0x104];
	unsigned char* h;
	char* b;
	int saved;
	float vol;

	if (*(int*) ((int) &main_IntroMovieHandle + 0x158) == 0) {
		main_InitComMovieState();
	}
	msx_FadeMasterVolumeIfTrackActive(0.0f, 0x3e8);
	h = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, (char*) &str_BLACK, 0x5a, 1);
	for (;;) {
		if ((*h & 4) && !(msx_MasterFadeTarget >= 0.0f)) {
			break;
		}
		main_RunFrameLoop(0, main_LoopFlags);
	}
	b = buf;
	saved = d3snd_AmbientEnabled;
	d3snd_AmbientEnabled = 0;
	sprintf(b, "%soutro.mpg", (char*) &main_MoviePath);
	*(int*) &io_InputSuspended = 1;
	io_PollKeyboardInput();
	*(int*) &io_InputSuspended = 0;
	io_AcquireKeyboard(0);
	io_AcquireMouse(0);
	main_PumpWindowMessages();
	Sleep(0x1f4);
	main_IntroMovieHandle = OpenMovieWindow(b, 0, (void*) main_Instance, 0, 0, 0, 0, 0x8a);
	Sleep(0xc8);
	PlayVideo(main_IntroMovieHandle);
	d2_ReleaseOverlaySprite(h);
	main_PumpWindowMessages();
	imp_SetFocus((int) main_GameWindow);
	io_AcquireKeyboard(1);
	io_AcquireMouse(1);
	*(int*) &io_InputSuspended = 1;
	io_PollKeyboardInput();
	vol = *(unsigned char*) ((int) &main_GameWindow + 0x1d62);
	*(int*) &io_InputSuspended = 0;
	io_LastKeyScancode = 0;
	msx_FadeMasterVolumeIfTrackActive(vol * (1.0f / 127.0f), 0x3e8);
	if (*(int*) ((int) &main_IntroMovieHandle + 0x158) == 0) {
		d3snd_AmbientEnabled = saved;
		ShutdownVideo();
	} else {
		d3snd_AmbientEnabled = saved;
	}
}
