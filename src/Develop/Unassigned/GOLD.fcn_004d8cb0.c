extern int g_6ed938;
extern int g_6f0d6c;
extern int g_6f0d68;
extern int g_6f0d70;

void __cdecl d2_ClearWindowChildren(int, int);
void __cdecl io_FormatTextBuffer(void*, int, ...);
#include "Develop/Units/d2.v1/d2_gui.h"
void __cdecl d2_AssignElementFont(int, int);
void __cdecl d2_AddElementToWindow(int, int, int, int);

/* ADDRESS: GOLD 0x004d8cb0 */
/* Twin of GOLDTL 0x4da510 without its (short) truncation of the x argument. */

void __cdecl d2_UpdateVoteTallyMarkers(int a1, int a2, int a3)
{
	char buf[0x40];
	int h;

	if (a2 != 0) {
		d2_ClearWindowChildren(g_6ed938, 1);
		io_FormatTextBuffer(buf, 0x12d3);
		h = d2_ShowTxt(0, 0x20, buf, g_6ed938);
		d2_AssignElementFont(h, 0x54);
		io_FormatTextBuffer(buf, 0x12d4);
		h = d2_ShowTxt(0, 0x3e, buf, g_6ed938);
		d2_AssignElementFont(h, 0x54);
		io_FormatTextBuffer(buf, 0x12d5);
		h = d2_ShowTxt(0, 0x2f, buf, g_6ed938);
		d2_AssignElementFont(h, 0x54);
		g_6f0d6c = 0;
		g_6f0d68 = 0;
		g_6f0d70 = 0;
		return;
	}
	if (a3 == 0) {
		d2_AddElementToWindow((g_6f0d6c * 5 + 40) * 2, 0x20, 0x4df, g_6ed938);
		g_6f0d6c++;
		return;
	}
	if (a3 == 1) {
		d2_AddElementToWindow((g_6f0d68 * 5 + 40) * 2, 0x3e, 0x4df, g_6ed938);
		g_6f0d68++;
		return;
	}
	if (a3 == 2) {
		d2_AddElementToWindow((g_6f0d70 * 5 + 40) * 2, 0x2f, 0x4df, g_6ed938);
		g_6f0d70++;
	}
}
