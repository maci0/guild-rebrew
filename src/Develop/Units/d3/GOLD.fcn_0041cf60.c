#include "client_d3_dialog.h"

/* ADDRESS: GOLD 0x0041cf60 */
void __cdecl dd_ShowDeviceSelectionDialog(int a, int unused, HWND owner, char flag, int context)
{
	HINSTANCE library;

	library = LoadLibraryA("d3_resource.dll");
	DialogArgument4 = flag;
	DialogArgument5 = context;
	DialogArgument1 = a;
	if (library != 0) {
		DialogBoxParamA(library, MAKEINTRESOURCEA(101), owner, dd_SelectDeviceDialogProc, 0);
		FreeLibrary(library);
	}
}

#include <string.h>
#include "Develop/Units/d3/d3_d3d.h"
#include "Develop/Units/Error/error_message.h"

typedef struct DD_DRIVER {
    GUID* guid;
    char gap[16];
    char description[256];
    char name[256];
} DD_DRIVER;
typedef struct IDirectDraw IDirectDraw;
typedef struct {
    unsigned long d1;
    unsigned short d2;
    unsigned short d3;
    unsigned char d4[8];
} Guid;
extern int dd_DriverCount;
extern int dd_ComResult;
extern DD_DRIVER dd_Drivers[];
extern const GUID IID_IDirectDraw4;
int __cdecl io_OpenRegistryKey(const char* sub, int mode);
int __cdecl io_ReadRegistryString(HKEY key, const char* name, char* out);
void __cdecl io_CloseRegistryKey(int key);
char __cdecl d3_ParseGuid(const char* text, Guid* guid);
int __stdcall dd_EnumDriversCallback(GUID*, char*, char*, void*, void*);
int __stdcall DirectDrawEnumerateExA(int (__stdcall* callback)(GUID*, char*, char*, void*, void*),
    void* context, unsigned int flags);
int __stdcall DirectDrawCreate(const GUID* guid, IDirectDraw** out, void* outer);

/* Inferred name; Dd_vesa.c diagnostics and the enumeration/create calls identify it. */
/* ADDRESS: GOLD 0x0041cfb0 */
char __cdecl dd_SelectDirectDrawDriver(int mode, int dialog_argument, HWND owner, int dialog_option)
{
    char buffer[0x100];
    Guid parsed_guid;
    GUID* selected;
    int key;
    int i;
    char need_prompt;
    char prompted;
    void* object;

    dd_DriverCount = 0;
    if (DirectDrawEnumerateExA(dd_EnumDriversCallback, 0, mode == 3 || mode == 4 ? 7 : 0) != 0
        || dd_DriverCount == 0) {
        return 0;
    }
    selected = 0;
    if (dd_DriverCount > 1) {
        need_prompt = 1;
        prompted = 0;
        for (;;) {
            if (prompted) {
                need_prompt = 0;
            }
            key = io_OpenRegistryKey((char*) 0x5f66b4, 1);
            if (key != -1) {
                if (io_ReadRegistryString((HKEY) key, (char*) 0x5f6688, buffer)) {
                    if (strcmp("00000000-0000-0000-0000000000000000", buffer) == 0) {
                        selected = 0;
                        need_prompt = 0;
                    } else if (d3_ParseGuid(buffer, &parsed_guid)) {
                        for (i = 0; i < dd_DriverCount; i++) {
                            if (memcmp(&parsed_guid, dd_Drivers[i].gap, 16) == 0) {
                                selected = dd_Drivers[i].guid;
                                need_prompt = 0;
                            }
                        }
                    }
                }
                io_CloseRegistryKey(key);
            }
            if (!need_prompt) {
                break;
            }
            dd_ShowDeviceSelectionDialog(dialog_argument, dialog_option, owner, 0, 0);
            prompted = 1;
        }
    } else {
        selected = dd_Drivers[0].guid;
    }
    if (DirectDrawCreate(selected, (IDirectDraw**) 0x631200, 0) != 0) {
        ReportClientMessage((char*) 0x5f6850);
        return 0;
    }
    object = *(void**) 0x631200;
    d3d_LastResult = ((int (__stdcall*)(void*, const GUID*, void**)) (*(void***) object)[0])(
        object, &IID_IDirectDraw4, (void**) 0x631204);
    if (d3d_LastResult != 0) {
        d3d_LogResultError((char*) 0x5f65e0, 0x431, (char*) 0x5f6808);
    }
    if (d3d_LastResult == 0) {
        return 1;
    }
    object = *(void**) 0x631200;
    dd_ComResult = ((int (__stdcall*)(void*)) (*(void***) object)[2])(object);
    *(void**) 0x631200 = 0;
    return 0;
}

/* Inferred name: display setup passes 0, 0, width - 1, height - 1. */
/* ADDRESS: GOLD 0x0041d190 */
void __cdecl dd_SetSoftwareClipRect(int left, int top, int right, int bottom)
{
    *(int*) 0x14635c0 = left;
    *(int*) 0x14635c4 = top;
    *(int*) 0x14635c8 = right;
    *(int*) 0x14635cc = bottom;
}
