#include "Develop/DieGildeAddOn/game/game_data.h"
typedef void* HWND;

extern HWND main_GameWindow;
extern char main_GfxPath[];


int sprintf(char*, const char*, ...);
__declspec(dllimport) int __stdcall CreateDirectoryA(const char*, void*);
void __cdecl InitializeLogAndErrorHandler(void*, void*, int, int);
void __cdecl m_init(int);
int __cdecl tr_AllocTraceBuffer(unsigned short count);
void __cdecl vfs_init(char*, int);
void __cdecl tb_StartTimer(int, int);

/* ADDRESS: GOLDDE 0x0051ff10 */
int __cdecl main_InitRuntime(void)
{
	char path[0x104];

	InitializeLogAndErrorHandler((void*) main_ShutdownEngine, (void*) main_NoopCrashCallback, (int) main_GameWindow, 0x10);
	m_init(0xbb80);
	tr_AllocTraceBuffer(0x80);
	sprintf(path, "%sgamedata\\Screenshots", main_GfxPath);
	CreateDirectoryA(path, 0);
	vfs_init(main_GfxPath, 0);
	tb_StartTimer(0xe, 0);
	return 1;
}
