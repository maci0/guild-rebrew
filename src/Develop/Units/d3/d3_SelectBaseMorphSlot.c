extern float flt_0_0;

/* ADDRESS: GOLDTL 0x004356c0 */
/* ADDRESS: GOLDDE 0x0042ec80 */
char* __cdecl d3_SelectBaseMorphSlot(char* a)
{
	float best;
	char* res;
	char* e;
	int i;

	best = flt_0_0;
	res = 0;
#ifdef REBREW_GOLD
	if (a[0x194] != 0) {
		e = a + 0x154;
#else
	if (a[0x4a0] != 0) {
		e = a + 0x460;
#endif
		for (i = 3; i != 0; i--) {
			if (*(int*) (e + 0x28) != 0 && *(float*) e > best) {
				best = *(float*) e;
				res = e - 0x40;
			}
			e -= 0x7c;
		}
	}
	return res;
}

#if defined(REBREW_GOLD)
#include <stdlib.h>
#include <string.h>

/* Inferred name: native Direct3D pixel-format enumeration callback (RET 8). */
/* ADDRESS: GOLD 0x004359f0 */
int __stdcall d3d_SelectTexturePixelFormat(unsigned int* format, unsigned int* selection)
{
    unsigned int bits;
    unsigned int mask;
    unsigned int sum;
    unsigned char redBits;
    unsigned char greenBits;
    unsigned char blueBits;
    int i;

    bits = format[3];
    if (((unsigned char*)selection)[0x4e] == 0 &&
        (format[1] & 4) != 0 && selection[1] != 0 && format[2] == selection[1]) {
        ((unsigned char*)selection)[0x4e] = 1;
        selection[0] = bits;
        memcpy(selection + 2, format, 32);
    }
    if ((format[1] & 3) != 0 || bits < 8)
        return 1;
    if (bits == 8) {
        if ((format[1] & 0x20) == 0)
            return 1;
    } else if (bits >= 9 && (format[1] & 0x40) == 0) {
        return 1;
    }
    sum = format[4] + format[5] + format[6];
    if (((unsigned char*)selection)[0x4e] == 0 &&
        (selection[5] == 0 ||
        (selection[0] <= bits && abs((int)(bits - selection[0])) <
            abs((int)(selection[5] - selection[0]))) ||
        (bits == selection[5] && selection[6] + selection[7] + selection[8] < sum))) {
        memcpy(selection + 2, format, 32);
    }
    redBits = 0;
    mask = format[4];
    for (i = 32; i != 0; --i) {
        if (mask & 1) ++redBits;
        mask >>= 1;
    }
    greenBits = 0;
    mask = format[5];
    for (i = 32; i != 0; --i) {
        if (mask & 1) ++greenBits;
        mask >>= 1;
    }
    blueBits = 0;
    mask = format[6];
    for (i = 32; i != 0; --i) {
        if (mask & 1) ++blueBits;
        mask >>= 1;
    }
    if (selection[14] == 0 ||
        (selection[10] <= bits && abs((int)(bits - selection[10])) <
            abs((int)(selection[14] - selection[10]))) ||
        (bits == selection[14] && selection[15] + selection[16] + selection[17] < sum &&
            *(unsigned char*)0xfe7a0c == 0)) {
        if (redBits == *(unsigned char*)0x1463570 &&
            greenBits == *(unsigned char*)0x1463580 &&
            blueBits == *(unsigned char*)0x1464fbd)
            *(unsigned char*)0xfe7a0c = 1;
        memcpy(selection + 11, format, 32);
    }
    return 1;
}

#include "Develop/Units/d3/d3_d3d.h"

/* Inferred name: enumerates and publishes the selected texture pixel formats. */
/* ADDRESS: GOLD 0x00435c50 */
void __cdecl d3d_ChooseTextureFormats(unsigned int bits, unsigned int fourCC,
    unsigned int secondaryBits)
{
    unsigned int* selection;
    void* device;

    selection = (unsigned int*)0xfe79c0;
    memset(selection, 0, 0x50);
    selection[0] = bits;
    selection[1] = fourCC;
    selection[10] = secondaryBits;
    *(unsigned char*)0xfe7a0e = 0;
    *(unsigned char*)0xfe7a0c = 0;
    device = *(void**)0x633418;
    d3d_LastResult = ((int (__stdcall*)(void*, void*, void*))(*(void***)device)[8])(
        device, (void*)d3d_SelectTexturePixelFormat, selection);
    if (d3d_LastResult != 0)
        d3d_LogResultError((char*)0x5f944c, 0xc3, (char*)0x5f9470);
    if (selection[1] != 0 && *(unsigned char*)0xfe7a0e == 0)
        selection[1] = 0;
    selection[0] = selection[5];
    if (selection[1] == 0x31545844)
        selection[0] = 4;
    selection[10] = selection[14];
    *(unsigned char*)0xfe7a0d = selection[5] == selection[14] &&
        selection[6] == selection[15] && selection[7] == selection[16] &&
        selection[8] == selection[17];
}

#include "Develop/Units/d3/client_d3_dialog.h"

/* Same 16-byte GUID view as d3_ParseGuid.c. */
typedef struct {
    unsigned long d1;
    unsigned short d2;
    unsigned short d3;
    unsigned char d4[8];
} Guid;
int __cdecl io_OpenRegistryKey(const char*, int);
int __cdecl io_ReadRegistryString(HKEY, const char*, char*);
void __cdecl io_CloseRegistryKey(int);
char __cdecl d3_ParseGuid(const char*, Guid*);

/* Inferred name: selects an enumerated Direct3D device and publishes its caps. */
/* ADDRESS: GOLD 0x00435d70 */
char __cdecl d3d_SelectRenderDevice(int bits, HWND owner, int dialogOption)
{
    void* object;
    int selected;
    int i;
    int key;
    char needPrompt;
    char prompted;
    char buffer[256];
    Guid guid;

    object = *(void**)0x631204;
    if (object == 0)
        return 0;
    d3d_LastResult = ((int (__stdcall*)(void*, const void*, void**))
        (*(void***)object)[0])(object, (void*)0x5eeec0, (void**)0x633414);
    if (d3d_LastResult != 0)
        d3d_LogResultError((char*)0x5f944c, 0xe4, (char*)0x5f9530);
    if (d3d_LastResult != 0)
        return 0;
    *(int*)0x1464fa8 = 0;
    object = *(void**)0x633414;
    d3d_LastResult = ((int (__stdcall*)(void*, void*, void*))
        (*(void***)object)[3])(object, (void*)0x41c460, (void*)bits);
    if (d3d_LastResult != 0)
        d3d_LogResultError((char*)0x5f944c, 0xe9, (char*)0x5f94d8);
    if (d3d_LastResult != 0 || *(int*)0x1464fa8 == 0)
        return 0;
    selected = 0;
    for (i = 0; i < *(int*)0x1464fa8; ++i) {
        if ((*(unsigned char*)(0x14638ed + i * 0x338) & 4) == 0) {
            selected = i;
            break;
        }
    }
    if (*(int*)0x1464fa8 > 1) {
        needPrompt = 1;
        prompted = 0;
        for (;;) {
            if (prompted)
                needPrompt = 0;
            key = io_OpenRegistryKey((char*)0x5f66b4, 1);
            if (key != -1) {
                if (io_ReadRegistryString((HKEY)key, (char*)0x5f667c, buffer) &&
                    d3_ParseGuid(buffer, &guid)) {
                    for (i = 0; i < *(int*)0x1464fa8; ++i) {
                        if (memcmp(&guid, (void*)(0x14635e0 + i * 0x338), 16) == 0) {
                            selected = i;
                            needPrompt = 0;
                        }
                    }
                }
                io_CloseRegistryKey(key);
            }
            if (!needPrompt)
                break;
            dd_ShowDeviceSelectionDialog(bits, dialogOption, owner, 1, *(int*)0x633414);
            prompted = 1;
        }
    }
    memcpy((void*)0xfe7680, (void*)(0x14635e0 + selected * 0x338), 0x338);
    *(unsigned char*)0x633434 = *(int*)0xfe79b4 > 1;
    *(int*)0xfe7608 = (*(unsigned char*)0xfe798d & 4) != 0 ? 0x800 : 0x6000;
    return 1;
}
#endif
