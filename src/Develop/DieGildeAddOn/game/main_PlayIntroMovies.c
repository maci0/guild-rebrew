


#include <stdio.h>
#include <windows.h>

extern char main_MoviePath[];
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int main_IntroMovieHandle;

void __cdecl main_InitComMovieState(void);
int __cdecl OpenMovieWindow(char*, int, int, int, int, int, int, int);
int __cdecl PlayVideo(int id);
void __cdecl main_PumpWindowMessages(void);

/* ADDRESS: GOLDDE 0x0052afe0 */
void __cdecl main_PlayIntroMovies(void)
{
	char path[0x104];

	Sleep(400);
	main_InitComMovieState();
	sprintf(path, "%sjowood.mpg", main_MoviePath);
	main_IntroMovieHandle = OpenMovieWindow(path, 0, main_Instance, 10, 10, 0xdc, 0xdc, 0x8a);
	Sleep(100);
	PlayVideo(main_IntroMovieHandle);
	Sleep(400);
	sprintf(path, "%s4head.mpg", main_MoviePath);
	main_IntroMovieHandle = OpenMovieWindow(path, 0, main_Instance, 10, 10, 0xdc, 0xdc, 0x8a);
	main_PumpWindowMessages();
	Sleep(100);
	PlayVideo(main_IntroMovieHandle);
	Sleep(400);
	sprintf(path, "%sintro.mpg", main_MoviePath);
	main_IntroMovieHandle = OpenMovieWindow(path, 0, main_Instance, 10, 10, 0xdc, 0xdc, 0x8a);
	Sleep(100);
	PlayVideo(main_IntroMovieHandle);
	sprintf(path, "%sintro_addon.mpg", main_MoviePath);
	main_IntroMovieHandle = OpenMovieWindow(path, 0, main_Instance, 10, 10, 0xdc, 0xdc, 0x8a);
	Sleep(100);
	PlayVideo(main_IntroMovieHandle);
	main_PumpWindowMessages();
}
