#include "Develop/DieGildeAddOn/game/client_timer.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Error/error.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/vfs/vfs.h"
void m_ShutdownAllocator(void);

#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
extern void d3_ApplyGraphicsOptions(void);

/* ADDRESS: GOLDDETL 0x0051ff90 */
/* ADDRESS: GOLD 0x00531c80 */
/* ADDRESS: GOLDDE 0x00531c20 */
void main_ShutdownClientSubsystems(void)
{
	tb_ShutdownTimer();
	vfs_exit(1);
	tr_FreeStartupBuffer();
	m_ShutdownAllocator();
	ShutdownClientLogAndErrorHandler();
	ShutdownVideo();
}

#if defined(REBREW_GOLD)
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

/* Inferred layout from the 96-byte configuration passed at Gold531fc7..532042. */
typedef struct MAIN_GRAPHICS_CONFIG {
	int width, height, depth, mode, buffer_count, unknown14;
	int swap_bytes, depth_bytes, unknown20, flags, pixel_bits, texture_format;
	int unknown30, unknown34, unknown38, device_option, unknown40;
	float viewport_width, viewport_height, offset_x, offset_y;
	float near_z, far_z, scaled_width;
} MAIN_GRAPHICS_CONFIG;

char dd_EnumerateDisplayModes(int, int, HWND, int);
void main_PumpWindowMessages(void);
void d3_CreateSceneCameras(void);
void io_InitDirectInputMouse(HWND, int, int);
void d3_SetTextureRootPath(int);
void d3_SetAnimDir(int);

extern void io_LoadIniSettings();
#endif
