#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/gold_client_globals.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include <stdio.h>

int main_InitComMovieState(void);
void msx_FadeMasterVolumeIfTrackActive(float, int);
unsigned char* d2_StartScreenFade(int, int, int, int, char*, int, int);
void main_RunFrameLoop(int, int);
void main_PumpWindowMessages(void);
void io_AcquireKeyboard(int);
void io_AcquireMouse(int);
void d2_ReleaseOverlaySprite(unsigned char*);

__declspec(dllimport) void __stdcall Sleep(unsigned long);
extern void(__stdcall* imp_SetFocus)(int);
typedef void* HWND;
extern HWND main_GameWindow;
extern float msx_MasterFadeTarget;

#ifdef REBREW_GOLD
extern unsigned char msx_AudioVolumeSettings[];
#define EFFECT_VOLUME msx_AudioVolumeSettings[2]
#else
/* Both TL editions place msx_AudioVolumeSettings[2] at this displacement. */
#define EFFECT_VOLUME_FROM_GAME_WINDOW_OFFSET 0x1d62
#define EFFECT_VOLUME *(unsigned char*) ((int) &main_GameWindow + EFFECT_VOLUME_FROM_GAME_WINDOW_OFFSET)
#endif

/* ADDRESS: GOLDTL 0x005448e0 */
/* ADDRESS: GOLD 0x0053cda0 */
/* ADDRESS: GOLDDE 0x0053cb40 */
/* ADDRESS: GOLDDETL 0x0052b170 */
void main_PlayOutroMovie(void)
{
	char movie_path_buffer[0x104];
	unsigned char* fade_overlay;
	char* movie_path;
	int saved_ambient_enabled;
	float effect_volume_setting;

	if (main_ShowIntroFlag == 0) {
		main_InitComMovieState();
	}
	msx_FadeMasterVolumeIfTrackActive(0.0f, 0x3e8);
	fade_overlay = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, (char*) &str_BLACK, 0x5a, 1);
	for (;;) {
		if ((*fade_overlay & 4) && !(msx_MasterFadeTarget >= 0.0f)) {
			break;
		}
		main_RunFrameLoop(0, main_LoopFlags);
	}
	movie_path = movie_path_buffer;
	saved_ambient_enabled = d3snd_AmbientEnabled;
	d3snd_AmbientEnabled = 0;
	sprintf(movie_path, "%soutro.mpg", (char*) &main_MoviePath);
	*(int*) &io_InputSuspended = 1;
	io_PollKeyboardInput();
	*(int*) &io_InputSuspended = 0;
	io_AcquireKeyboard(0);
	io_AcquireMouse(0);
	main_PumpWindowMessages();
	Sleep(0x1f4);
	main_IntroMovieHandle = OpenMovieWindow(movie_path, 0, (void*) main_Instance, 0, 0, 0, 0, 0x8a);
	Sleep(0xc8);
	PlayVideo(main_IntroMovieHandle);
	d2_ReleaseOverlaySprite(fade_overlay);
	main_PumpWindowMessages();
	imp_SetFocus((int) main_GameWindow);
	io_AcquireKeyboard(1);
	io_AcquireMouse(1);
	*(int*) &io_InputSuspended = 1;
	io_PollKeyboardInput();
	effect_volume_setting = EFFECT_VOLUME;
	*(int*) &io_InputSuspended = 0;
	io_LastKeyScancode = 0;
	msx_FadeMasterVolumeIfTrackActive(effect_volume_setting * (1.0f / 127.0f), 0x3e8);
	if (main_ShowIntroFlag == 0) {
		d3snd_AmbientEnabled = saved_ambient_enabled;
		ShutdownVideo();
	}
	else {
		d3snd_AmbientEnabled = saved_ambient_enabled;
	}
}
