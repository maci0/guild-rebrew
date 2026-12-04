

void __cdecl tb_ShutdownTimer(void);
void __cdecl vfs_exit(char);
void __cdecl tr_FreeStartupBuffer(void);
void __cdecl m_ShutdownAllocator(void);
void __cdecl ShutdownClientLogAndErrorHandler(void);
void __cdecl ShutdownVideo(void);

extern short g_00fb9070;
extern short g_00fb9072;
extern unsigned char main_ResolutionIndex;
/* ADDRESS: GOLDDE 0x0051ff90 */
/* ADDRESS: GOLD 0x00531c80 */
void __cdecl main_ShutdownClientSubsystems(void)
{
	tb_ShutdownTimer();
	vfs_exit(1);
	tr_FreeStartupBuffer();
	m_ShutdownAllocator();
	ShutdownClientLogAndErrorHandler();
	ShutdownVideo();
}

#if defined(REBREW_GOLD)
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>

/* Inferred layout from the 96-byte configuration passed at Gold531fc7..532042. */
typedef struct MAIN_GRAPHICS_CONFIG {
    int width, height, depth, mode, buffer_count, unknown14;
    int swap_bytes, depth_bytes, unknown20, flags, pixel_bits, texture_format;
    int unknown30, unknown34, unknown38, device_option, unknown40;
    float viewport_width, viewport_height, offset_x, offset_y;
    float near_z, far_z, scaled_width;
} MAIN_GRAPHICS_CONFIG;

char __cdecl dd_EnumerateDisplayModes(int, int, HWND, int);
void __cdecl main_DrainWindowMessages(void);
void __cdecl d3_CreateSceneCameras(void);
void __cdecl io_InitDirectInputMouse(HWND, int, int);
void __cdecl io_SetMouseSensitivity(int);
void __cdecl gm_ApplyGameSettings(void);
void __cdecl d3_SetTextureDir(int);
void __cdecl d3_SetAnimDir(int);
int __cdecl d2_Open(int, int, int, char*, char*);
void __cdecl d2_InitOverlayState(void);

/* Inferred: initialize the Gold renderer, display window and 2D overlay. */
/* ADDRESS: GOLD 0x00531cb0 */
int __cdecl main_InitGraphicsAndUi(int mode)
{
    MAIN_GRAPHICS_CONFIG config;
    RECT work, rect;
    char text[260];
    unsigned char selected;
    DWORD exstyle;
    LONG style;
    int width, height, dx, dy;

    config.width = 0;
    config.height = 0;
    config.depth = 16;
    config.mode = 1;
    config.buffer_count = 1;
    config.unknown14 = 0;
    config.swap_bytes = 0x10000;
    config.depth_bytes = 0x1000;
    config.unknown20 = 600;
    config.flags = 8;
    config.pixel_bits = 16;
    config.texture_format = 0;
    config.unknown30 = 0;
    config.unknown34 = 0;
    config.unknown38 = 0;
    config.device_option = 32;
    config.unknown40 = 0x284;
    config.viewport_width = 456.0f;
    config.viewport_height = 78.0f;
    config.offset_x = 50.0f;
    config.offset_y = 4.0f;
    config.near_z = 12000.0f;
    config.far_z = 512.0f;
    config.scaled_width = 0.0f;
    ((void (__cdecl*)(void))0x5d5790)();
    if (!dd_EnumerateDisplayModes(mode, 16, *(HWND*)0x6f2588, *(int*)0x75e140)) return 0;
    if (!*(unsigned char*)0x631225 && !*(unsigned char*)0x631226 && !*(unsigned char*)0x631227) return 0;
    selected = main_ResolutionIndex;
    if (selected <= 2 && !((unsigned char*)0x631225)[selected]) {
        if (*(unsigned char*)0x631225) selected = 0;
        else if (*(unsigned char*)0x631226) selected = 1;
        else selected = 2;
        main_ResolutionIndex = selected;
        *(int*)0x62d7d0 = ((int*)0x62d7b8)[selected * 2];
        *(int*)0x62d7d4 = ((int*)0x62d7b8)[selected * 2 + 1];
    }
    *(int*)0x6248ac = 0;
    *(int*)0x6248b0 = 0;
    *(int*)0x6248b4 = *(int*)0x62d7d0 - 0x6a;
    *(int*)0x6248b8 = *(int*)0x62d7d4;
    SystemParametersInfoA(0x30, 0, &work, 0);
    width = work.right - work.left;
    height = work.bottom - work.top;
    rect.left = rect.top = 0;
    rect.right = *(int*)0x62d7d0;
    rect.bottom = *(int*)0x62d7d4;
    exstyle = GetWindowLongA(*(HWND*)0x6f2588, -20);
    style = GetWindowLongA(*(HWND*)0x6f2588, -16);
    /* Native531ecc..531ed0 uses the saved extended style for both failure values. */
    dx = dy = (int)exstyle;
    if (AdjustWindowRectEx(&rect, style, 0, exstyle)) {
        dx = rect.right - rect.left;
        dy = rect.bottom - rect.top;
    }
    SetWindowPos(*(HWND*)0x6f2588, (mode == 3 || mode == 4) ? HWND_TOPMOST : HWND_TOP,
        abs(width - dx) / 2, abs(height - dy) / 2, dx, dy, 0);
    main_DrainWindowMessages();
    config.width = *(int*)0x62d7d0;
    config.height = *(int*)0x62d7d4;
    config.depth = 16;
    config.mode = mode;
    config.buffer_count = 1;
    config.unknown14 = 0;
    config.swap_bytes = 64000;
    config.depth_bytes = 0x1000;
    config.unknown20 = 0;
    config.flags = 4;
    config.pixel_bits = 32;
    config.texture_format = 0x31545844;
    config.unknown30 = 1;
    config.unknown34 = 0;
    config.unknown38 = 0;
    config.device_option = *(int*)0x6f242c;
    config.unknown40 = 32;
    config.viewport_width = *(int*)0x62d7d0;
    config.viewport_height = *(int*)0x62d7d4;
    config.offset_x = 0.0f;
    config.offset_y = 0.0f;
    config.near_z = 4.0f;
    config.far_z = 12000.0f;
    config.scaled_width = (512.0 / (640.0 / (double)*(unsigned int*)0x62d7d0));
    *(unsigned char*)0x5fb5b5 = (*(unsigned char*)0x5fb5b5 & 0xf9) | 1;
    *(int*)0x5fbf78 = 2;
    if (!((char (__cdecl*)(MAIN_GRAPHICS_CONFIG*, HWND, int))0x43bc20)(
        &config, *(HWND*)0x6f2588, *(int*)0x75e140)) return 0;
    d3_CreateSceneCameras();
    while (ShowCursor(0) > 0) { }
    if (config.mode == 3) {
        io_InitDirectInputMouse(*(HWND*)0x6f2588, *(int*)0x75e140, 1);
        io_SetMouseSensitivity(0x50);
    } else io_InitDirectInputMouse(*(HWND*)0x6f2588, *(int*)0x75e140, 6);
    gm_ApplyGameSettings();
    d3_SetTextureDir(0x624a30);
    *(int*)0x5fbf80 = *(int*)0x624a24;
    *(int*)0x5fbf84 = *(int*)0x624a28;
    *(int*)0x5fbf88 = *(int*)0x624a2c;
    d3_SetAnimDir(0x624a18);
    *(int*)0x75dca0 = *(int*)0x624a10;
    *(int*)0x75dca4 = *(int*)0x624a14;
    *(int*)0x5f8330 = *(int*)0x624a04;
    *(int*)0x5f8334 = *(int*)0x624a08;
    *(char*)0x5f8338 = *(char*)0x624a0c;
    sprintf((char*)0x5fe608, (char*)0x6249fc);
    ((void (__cdecl*)(void))0x5d5d90)();
    sprintf(text, (char*)0x6249e8, (char*)0x5f8ad0);
    if (!d2_Open(*(int*)0x6f2588, *(int*)0x62d7d0, *(int*)0x62d7d4, (char*)0x624698, text)) return 0;
    *(int*)0xf8eee0 = *(int*)0x6f2588;
    *(int*)0x5f3238 = g_00fb9072 - 8;
    *(int*)0x5f323c = g_00fb9070;
    d2_InitOverlayState();
    main_DrainWindowMessages();
    return 1;
}
#endif
