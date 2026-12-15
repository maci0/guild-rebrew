#include <string.h>
#pragma intrinsic(memset, memcpy, strcpy)
#pragma optimize("y", off)
#include "Develop/Units/dd_vesa/dd_vesa.h"
#include "Develop/Units/d3/d3_d3d.h"
#include "Develop/Units/d3/d3_object.h"

#include <windows.h>

char dd_SelectDirectDrawDriver(int, int, HWND, int);
int dd_GetBitDepthFlag(int param);
void dd_ExtractDeviceCaps(unsigned char* caps, unsigned char* device);

extern char str_D_develop_Units_dd_vesa_Dd_vesa_c[];
extern char str_dd_DD_EnumDisplayModes_bpp[];
extern int dd_DeviceCount;
extern unsigned char dd_Devices[];
extern unsigned int g_1463568;
extern unsigned int g_146357c;
extern unsigned int g_1463588;
extern unsigned int g_1464fa0;
extern unsigned int g_1464fb4;
extern unsigned int g_14661a0;

/* ADDRESS: GOLD 0x00418ce0 */
void dd_BuildGlyphIndexTable(unsigned char* table)
{
	unsigned char* p;
	int size;

	if (!table) {
		return;
	}
	size = 256;
	p = table;
	{
		unsigned int n = (unsigned int) size;
		unsigned int head = n & 3;
		unsigned int body = (n - head) >> 2;
		unsigned int tail = n - head - (body << 2);
		unsigned int zero = 0;

		while (head--) {
			*p++ = 0;
		}
		while (body--) {
			*(unsigned int*) p = zero;
			p += 4;
		}
		while (tail--) {
			*p++ = 0;
		}
	}
	table[0x20] = 0x01;
	table['A'] = 0x02;
	table['B'] = 0x03;
	table['C'] = 0x04;
	table['D'] = 0x05;
	table['E'] = 0x06;
	table['F'] = 0x07;
	table['G'] = 0x08;
	table['H'] = 0x09;
	table['I'] = 0x0a;
	table['J'] = 0x0b;
	table['K'] = 0x0c;
	table['L'] = 0x0d;
	table['M'] = 0x0e;
	table['N'] = 0x0f;
	table['O'] = 0x10;
	table['P'] = 0x11;
	table['Q'] = 0x12;
	table['R'] = 0x13;
	table['S'] = 0x14;
	table['T'] = 0x15;
	table['U'] = 0x16;
	table['V'] = 0x17;
	table['W'] = 0x18;
	table['X'] = 0x19;
	table['Y'] = 0x1a;
	table['Z'] = 0x1b;
	table['a'] = 0x1c;
	table['b'] = 0x1d;
	table['c'] = 0x1e;
	table['d'] = 0x1f;
	table['e'] = 0x20;
	table['f'] = 0x21;
	table['g'] = 0x22;
	table['h'] = 0x23;
	table['i'] = 0x24;
	table['j'] = 0x25;
	table['k'] = 0x26;
	table['l'] = 0x27;
	table['m'] = 0x28;
	table['n'] = 0x29;
	table['o'] = 0x2a;
	table['p'] = 0x2b;
	table['q'] = 0x2c;
	table['r'] = 0x2d;
	table['s'] = 0x2e;
	table['t'] = 0x2f;
	table['u'] = 0x30;
	table['v'] = 0x31;
	table['w'] = 0x32;
	table['x'] = 0x33;
	table['y'] = 0x34;
	table['z'] = 0x35;
	table['/'] = 0x36;
	table['\\'] = 0x37;
	table['\''] = 0x38;
	table['.'] = 0x39;
	table[','] = 0x3a;
	table['-'] = 0x3b;
	table['+'] = 0x3c;
	table[':'] = 0x3d;
	table['('] = 0x3e;
	table[')'] = 0x3f;
	table['['] = 0x40;
	table[']'] = 0x41;
	table['&'] = 0x42;
	table['<'] = 0x43;
	table['>'] = 0x44;
	table['!'] = 0x45;
	table['?'] = 0x46;
	table[';'] = 0x47;
	table['"'] = 0x48;
	table['#'] = 0x49;
	table['$'] = 0x4a;
	table['%'] = 0x4b;
	table['*'] = 0x4c;
	table['='] = 0x4d;
	table['@'] = 0x4e;
	table['_'] = 0x4f;
	table['0'] = 0x50;
	table['1'] = 0x51;
	table['2'] = 0x52;
	table['3'] = 0x53;
	table['4'] = 0x54;
	table['5'] = 0x55;
	table['6'] = 0x56;
	table['7'] = 0x57;
	table['8'] = 0x58;
	table['9'] = 0x59;
	table['~'] = 0x5a;
}

/* ADDRESS: GOLD 0x0041c460 */
int __stdcall dd_EnumDevicesCallback(void* guid, char* description, char* name, unsigned char* capsA, unsigned char* capsB, int depth)
{
	unsigned int flags;
	unsigned int kind;
	unsigned char* caps;
	unsigned char* device;
	unsigned char* volatile dest[1];
	volatile int size;

	flags = dd_GetBitDepthFlag(depth);
	kind = *(unsigned int*) (capsA + 8);
	if (kind != 0) {
		if ((*(unsigned int*) (capsA + 0x9c) & flags) == 0) {
			return 1;
		}
		if (kind == 1) {
			return 1;
		}
		if ((capsA[4] & 0x40) == 0) {
			return 1;
		}
		caps = capsA;
		device = &dd_Devices[dd_DeviceCount * 0x338];
		depth = 0x10;
		size = depth;
		dest[0] = device;
		memcpy(dest[0], guid, size);
		strcpy((char*) (device + 0x10), description);
		strcpy((char*) (device + 0x110), name);
		dest[0] = device + 0x210;
		size = 0xfc;
		memcpy(dest[0], caps, size);
		device[0x30d] &= 0xfb;
		dd_ExtractDeviceCaps(device + 0x210, device);
		dd_DeviceCount++;
		return dd_DeviceCount != 8;
	}
	if ((*(unsigned int*) (capsB + 0x9c) & flags) == 0) {
		return 1;
	}
	if (*(unsigned int*) (capsB + 8) == 1) {
		return 1;
	}
	if ((capsB[4] & 0x40) == 0) {
		return 1;
	}
	caps = capsB;
	depth = 0x10;
	device = &dd_Devices[dd_DeviceCount * 0x338];
	size = depth;
	dest[0] = device;
	memcpy(dest[0], guid, size);
	strcpy((char*) (device + 0x10), description);
	strcpy((char*) (device + 0x110), name);
	dest[0] = device + 0x210;
	size = 0xfc;
	memcpy(dest[0], caps, size);
	device[0x30d] |= 4;
	dd_ExtractDeviceCaps(device + 0x210, device);
	dd_DeviceCount++;
	return dd_DeviceCount != 8;
}

/* Inferred from the DirectDraw4 enumeration and resolution-flag callback. */
/* ADDRESS: GOLD 0x0041d230 */
char dd_EnumerateDisplayModes(int mode, int depth, HWND owner, int dialogOption)
{
	char temporary;
	void* object;

	object = dd_DD;
	temporary = 0;
	dd_HasMode800x600 = 0;
	dd_HasMode1024x768 = 0;
	dd_HasMode1152x864 = 0;
	if (object == 0) {
		dd_SelectDirectDrawDriver(mode, depth, owner, dialogOption);
		object = dd_DD;
		temporary = 1;
	}
	if (object != 0) {
		d3d_LastResult = ((int(__stdcall*)(void*, int, void*, int, int(__stdcall*)(int, int)))(*(void***) object
		)[8])(object, 2, 0, depth, dd_CollectSupportedDisplayModes);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(str_D_develop_Units_dd_vesa_Dd_vesa_c, 0x4b9, str_dd_DD_EnumDisplayModes_bpp);
		}
		object = dd_DD;
		if (object != 0 && temporary) {
			dd_ComResult = ((int(__stdcall*)(void*))(*(void***) object)[2])(object);
			dd_DD = 0;
		}
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLD 0x0041ddb0 */
void* dd_LockPrimarySurface(void* surface)
{
	unsigned int desc[31];
	unsigned int bits;
	unsigned int pitch;
	unsigned long quotient;
	int result;

	desc[0] = 124;
	do {
		result = ((int(__stdcall*)(void*, void*, void*, unsigned int, void*))(*(void***) surface
		)[25])(surface, 0, desc, 1, 0);
		if (result == 0) {
			goto locked;
		}
	} while (result == (int) 0x887601c2 && ((int(__stdcall*)(void*))(*(void***) surface)[27])(surface) == 0);
	return 0;
locked:
	bits = desc[21];
	pitch = desc[4];
	g_1464fb4 = bits;
	g_146357c = pitch;
	g_1463588 = pitch;
	quotient = pitch / g_1463568;
	bits = bits >> 3;
	g_1464fa0 = bits;
	g_14661a0 = quotient;
	return (void*) desc[9];
}
