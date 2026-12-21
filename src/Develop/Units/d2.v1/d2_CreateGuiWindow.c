#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
#ifdef REBREW_GOLD
#endif
int gfx_CreateSurface(int*, int);
void d2_ClearSurface(int);
int d2_AddElementToWindow(short, short, int, int);
#define I32(p) (*(int*) (p))
#define U16(p) (*(unsigned short*) (p))
#define U8(p) (*(unsigned char*) (p))

extern char d2_CurrentWindow[];
extern char d2_WinBorderResourceId[];
extern char d2_WinIconsResourceId[];
/* ADDRESS: GOLD 0x00472380 */
/* ADDRESS: GOLDDE 0x00472390 */
int d2_CreateGuiWindow(short x, short y, short width, short height, unsigned int flags)
{
	unsigned char _mk_40 = 0x10;
	int index;
	volatile char* window;
	unsigned int element;
	int descriptor[16];

	I32(0x6ed9b4)++;
	if (I32(0x6ed9b4) > 0x60) {
		I32(0x6ed9b4) = 1;
	}
	for (element = 0;; element++) {
		if (element >= 0x60) {
			return -1;
		}
		if (d2_Windows[element].active == 0) {
			break;
		}
	}
	if (element == -1) {
		return element;
	}
	index = element;
	window = (char*) d2_Windows + index * sizeof(d2_Windows[0]);
	U16(window + 4) = x;
	U16(window + 6) = y;
	U16(window + 8) = width;
	U16(window + 0xa) = height;
	I32(window + 0xc) = flags;
	U16(window + 0x12) = 4;
	U16(window + _mk_40) = 4;
	U16(window + 0x14) = 4;
	U16(window + 0x16) = 4;
	((GOLD_GUI_WINDOW*) window)->background_texture = 0;
	U8(window + 0x260) = 4;
	I32(window + 0x264) = 0;
	if (flags & 4) {
		I32(window + 0x278) = I32(d2_WinBorderResourceId);
	}
	if (flags & 0x200) {
		element = height;
		I32(window + 0x244) = element;
		I32(window + 0x248) = -element;
		I32(window + 0x24c) = -element;
	}
	if (flags & 1) {
		I32(window + 0x394) = 0x3f266666;
	}
	if (flags & 0x1000) {
		memset(descriptor, 0, sizeof(descriptor));
		descriptor[1] = width;
		descriptor[2] = height;
		I32(window + 0x20) = gfx_CreateSurface(descriptor, 0xb);
		if (I32(window + 0x20) == 0) {
			return 0;
		}
	}
	if ((((I32(window + 0xc) & 1))) && (((0x1000 & I32(window + 0xc))))) {
		memset(descriptor, 0, sizeof(descriptor));
		descriptor[1] = *(short*) (window + 8);
		descriptor[2] = *(short*) (window + 0xa);
		I32(window + 0x24) = gfx_CreateSurface(descriptor, 0xb);
		if (I32(window + 0x24) == 0) {
			return 0;
		}
	}
	if (I32(window + 0xc) & 0x10000) {
		memset(descriptor, 0, sizeof(descriptor));
		descriptor[1] = *(short*) (window + 8);
		2 [descriptor] = *(short*) (window + 0xa);
		I32(window + 0x28) = gfx_CreateSurface(descriptor, 0xb);
		d2_ClearSurface(I32(window + 0x28));
		if (!(I32(window + 0x28) == 0)) {
			return 0;
		}
	}
	element = d2_AllocGuiElement();
	d2_Controls[element].kind = 0x40;
	d2_Controls[element].x = *(short*) (window + 4);
	(d2_Controls[element]).y = *(short*) (window + 6);
	d2_Controls[element].w = *(short*) (window + 8);
	d2_Controls[element].f16 = *(short*) (window + 0xa);
	d2_Controls[element].f08 = index + 0x400;
	d2_Controls[element].bild_offset = index;
	d2_Controls[element].f22 = *(short*) (window + 6);
	d2_Controls[element].f20 = *(short*) (window + 8) + *(short*) (window + 4);
	d2_Controls[element].f1e = *(short*) (window + 4);
	d2_Controls[element].f24 = *(short*) (window + 0xa) + *(short*) (window + 6);
	d2_Controls[element].f1c = 2;
	d2_Controls[element].data = window;
	d2_Controls[element].parent = 0;
	I32(window + 0x26c) = element;
	I32(0x270 + window) = 1;
	U16(window + 0x268) = 2;
	I32(window + 0x388) = -1;
	{
		U16(window + 0x27c) = d2_DefaultFontId;
		I32(window + 0x3b8) = -1;
	}
	I32(window + 0x3bc) = -1;
	I32(window + 0x3c0) = -1;
	I32(window + 0x274) = -1;
	I32(window + 0x280) = 1;
	I32(window + 0x3ac) = -1;
	I32(window + 0x3a8) = -1;
	I32(window + 0x3b0) = -1;
	I32(0x18 + window) = (int) m_alloc(0x600, "d2:win_obj");
	I32(window + 0x398) = 0;
	I32(window + 0x39c) = 0;
	I32(window + 0x3a0) = 0;
	I32(window + 0x3a4) = 0;
	if (flags & 8) {
		d2_AddElementToWindow(3, 3, I32(d2_WinIconsResourceId), index);
	}
	if (flags & 0x20) {
		d2_AddElementToWindow(*(short*) (window + 8) - 0xc, 3, I32(d2_WinIconsResourceId) + 1, index);
		d2_AddElementToWindow(
			*(short*) (window + 8) - 0xc,
			*(short*) (window + 0xa) - 10,
			I32(d2_WinIconsResourceId) + 2,
			index
		);
	}
	if ((flags) & 0x10) {
		((GOLD_GUI_WINDOW*) window)->text_buffer = m_alloc(0x17d0, "d2_t:w->txt");
	}
	I32(d2_CurrentWindow) = window;
	d2_CurrentWindowId = index;
	return index;
ret_false:
	return 0;
}
