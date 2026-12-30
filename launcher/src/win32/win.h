/* What the Windows modules share. Text inside the launcher is UTF-8, text for Windows has the system's code page. */
#ifndef LAUNCHER_WIN_H
#define LAUNCHER_WIN_H

#define WIN32_LEAN_AND_MEAN
#include "../ui.h"

/* The other headers of Windows need theirs first. */
/* clang-format off */
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
/* clang-format on */

/* What came to Windows after the headers of VC6. */
#ifndef IDC_HAND
#define IDC_HAND MAKEINTRESOURCE(32649)
#endif
#define CS_DROPSHADOW 0x00020000
#define WM_DPICHANGED 0x02e0
#define MONITOR_DEFAULTTONEAREST 2
#define SPI_GETCLIENTAREAANIMATION 0x1042
#define BIF_NEWDIALOGSTYLE 0x0040
#define DWMWA_WINDOW_CORNER_PREFERENCE 33
#define DWMWCP_ROUND 2

/* Both return `out`, cut to `size` bytes. */
char* to_utf8(char* out, int size, const char* in, unsigned int page);
char* from_utf8(char* out, int size, const char* in, unsigned int page);
/* Writes folder\name for Windows. Returns 0 if it does not fit. */
int path_join(char* out, const char* folder, const char* name);
int is_folder(const char* path);
int is_file(const char* path);

#endif
