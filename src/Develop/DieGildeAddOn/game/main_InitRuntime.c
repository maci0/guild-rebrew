#include "Develop/DieGildeAddOn/game/game_data.h"

#include <stdio.h>
#include <windows.h>

extern HWND main_GameWindow;
extern char main_GfxPath[260];

void InitializeLogAndErrorHandler(void*, void*, int, int);
void m_init(int);
void vfs_init(char*, int);
void tb_StartTimer(int, int);

#include "Develop/Units/m_alloc/m_alloc.h"

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
void d2_NoOp(void);
#define main_NoopCrashCallback d2_NoOp
#endif

/* ADDRESS: GOLD 0x00531c00 */
/* ADDRESS: GOLDTL 0x00538710 */
/* ADDRESS: GOLDDETL 0x0051ff10 */
/* ADDRESS: GOLDDE 0x00531ba0 */
int main_InitRuntime(void)
{
	char path[0x104];

	InitializeLogAndErrorHandler(
		(void*) main_ShutdownEngine,
		(void*) main_NoopCrashCallback,
		(int) main_GameWindow,
		0x10
	);
	m_init(0xbb80);
	tr_AllocTraceBuffer(0x80);
	sprintf(path, "%sgamedata\\Screenshots", main_GfxPath);
	CreateDirectoryA(path, 0);
	vfs_init(main_GfxPath, 0);
	tb_StartTimer(0xe, 0);
	return 1;
}
