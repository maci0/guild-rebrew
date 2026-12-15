#include "Develop/Units/d2.v1/gold_window.h"

/* ADDRESS: GOLD 0x004713b0 */
int d2_RenderFormRecord(void)
{
	int* stk;
	unsigned char* rec;
	int surf;
	int x1;
	int y1;
	int x2;
	int y2;
	int flags;
	int a;
	int b;
	int c;
	int d;
	int i;
	int j;
	int w;
	int h;
	int t;
	double u;
	double v;
	void* tex;
	void* obj;
	int* p;
	rec = (unsigned char*) ((int*) &stk)[21];
	surf = ((int*) &stk)[22];
	flags = *(int*) (rec + 0xc);
	if ((flags & 0x400) != 0) {
		((
			void(__cdecl*)(int, int, int, int, int)
		) 0x408410)(*(short*) (rec + 4), *(short*) (rec + 6), *(short*) (rec + 8), *(short*) (rec + 0xa), surf);
	}
	flags = *(int*) (rec + 0xc);
	if ((flags & 0x400) == 0 && (flags & 1) == 0 && *(unsigned char*) 0x5fe71c != 1 && *(int*) (rec + 0x270) < 2 &&
		(flags & 0x1000) != 0) {
		((void(__cdecl*)(int, int, int, int, int, int, int, int)) 0x4080c0)(
			0,
			0,
			*(short*) (rec + 8),
			*(short*) (rec + 0xa),
			*(int*) (rec + 0x20),
			*(short*) (rec + 4),
			*(short*) (rec + 6),
			surf
		);
	}
	if (*(int*) (rec + 0x270) == 2 && (*(int*) (rec + 0xc) & 0x1000) != 0 && *(unsigned char*) 0x5fe71c != 1) {
		((void(__cdecl*)(int, int, int, int, int, int, int, int)) 0x4080c0)(
			*(short*) (rec + 4),
			*(short*) (rec + 6),
			*(short*) (rec + 8),
			*(short*) (rec + 0xa),
			surf,
			0,
			0,
			*(int*) (rec + 0x20)
		);
	}
	a = *(int*) (rec + 0x398) + *(short*) (rec + 4);
	b = *(int*) (rec + 0x39c) + *(short*) (rec + 6);
	c = *(short*) (rec + 8) - *(int*) (rec + 0x398) - *(int*) (rec + 0x3a0);
	d = *(short*) (rec + 0xa) - *(int*) (rec + 0x39c) - *(int*) (rec + 0x3a4);
	if ((*(unsigned char*) (rec + 0xc) & 1) != 0 && *(int*) (rec + 0x270) == 2 && *(unsigned char*) 0x5fe71c != 1) {
		if (*(int*) 0x9fe71c != 0 && surf == *(int*) 0x9fe720) {
			((void(__cdecl*)(int)) 0x407d20)(*(int*) 0x9fe720);
			((void(__cdecl*)(int, int, int, int, float, float, int)) 0x44e410)(
				*(int*) 0x9fe71c,
				a + c / 2,
				b + d / 2,
				0,
				(float) c / (float) *(int*) (rec + 0x394),
				(float) d / (float) *(int*) (rec + 0x394),
				*(int*) (*(int*) 0x9fe71c + 0x74)
			);
			((void(__cdecl*)(int)) 0x407c60)(*(int*) 0x9fe720);
		}
		else {
			((
				void(__cdecl*)(int, int, int, int, int)
			) 0x40baa0)(*(short*) (rec + 4), *(short*) (rec + 6), *(short*) (rec + 8), *(short*) (rec + 0xa), surf);
		}
		if ((*(int*) (rec + 0xc) & 0x1000) != 0) {
			((void(__cdecl*)(int, int, int, int, int, int, int, int)) 0x4080c0)(
				*(short*) (rec + 4),
				*(short*) (rec + 6),
				*(short*) (rec + 8),
				*(short*) (rec + 0xa),
				surf,
				0,
				0,
				*(int*) (rec + 0x24)
			);
		}
	}
	if ((*(unsigned char*) (rec + 0xc) & 1) != 0 && *(unsigned char*) 0x5fe71c == 1) {
		if (*(int*) 0x9fe71c != 0 && surf == *(int*) 0x9fe720) {
			((void(__cdecl*)(int)) 0x407d20)(*(int*) 0x9fe720);
			((void(__cdecl*)(int, int, int, int, float, float, int)) 0x44e410)(
				*(int*) 0x9fe71c,
				a + c / 2,
				b + d / 2,
				0,
				(float) c / (float) *(int*) (rec + 0x394),
				(float) d / (float) *(int*) (rec + 0x394),
				*(int*) (*(int*) 0x9fe71c + 0x74)
			);
			((void(__cdecl*)(int)) 0x407c60)(*(int*) 0x9fe720);
		}
		else {
			((
				void(__cdecl*)(int, int, int, int, int)
			) 0x40baa0)(*(short*) (rec + 4), *(short*) (rec + 6), *(short*) (rec + 8), *(short*) (rec + 0xa), surf);
		}
	}
	t = surf;
	if ((int) ((GOLD_GUI_WINDOW*) rec)->background_texture != 0 && t == *(int*) 0x9fe720) {
		((void(__cdecl*)(int)) 0x407d20)(*(int*) 0x9fe720);
		((void(__cdecl*)(int, int, int, int, float, float, int)) 0x44e410)(
			(int) ((GOLD_GUI_WINDOW*) rec)->background_texture,
			a + c / 2,
			b + d / 2,
			0,
			(float) c / (float) *(int*) (rec + 0x394),
			(float) d / (float) *(int*) (rec + 0x394),
			*(int*) ((int) ((GOLD_GUI_WINDOW*) rec)->background_texture + 0x74)
		);
		((void(__cdecl*)(int)) 0x407c60)(*(int*) 0x9fe720);
	}
	if ((*(unsigned char*) (rec + 0xc) & 2) != 0) {
		((void(__cdecl*)(int, int, int, int, int, int, int, int)) 0x408830)(
			*(short*) (rec + 4),
			*(short*) (rec + 6),
			*(short*) (rec + 8) - 1,
			*(short*) (rec + 0xa) - 1,
			-1,
			-1,
			-1,
			t
		);
	}
	if (*(int*) (rec + 0x388) != -1) {
		tex = (void*) ((int(__cdecl*)(int)) 0x46ef30)(*(int*) (rec + 0x388));
		if (tex != 0) {
			w = 0;
			h = 0;
			if ((*(unsigned char*) (rec + 0xc) & 4) != 0) {
				obj = (void*) ((int(__cdecl*)(int)) 0x46ef30)(*(int*) (rec + 0x278));
				h = *(unsigned short*) ((char*) ((int(__cdecl*)(int, int)) 0x40b7b0)(obj, 4) + 0xa);
				w = *(unsigned short*) ((char*) ((int(__cdecl*)(int, int)) 0x40b7b0)(obj, 6) + 6);
			}
			c = *(int*) 0x9fed60;
			b = *(int*) 0x9fed64;
			a = *(int*) 0x9fed68;
			t = *(int*) 0x9fed6c;
			((void(__cdecl*)(int, int, int, int)) 0x40b780)(
				*(short*) (rec + 4) + w,
				*(short*) (rec + 6) + h,
				*(short*) (rec + 8) - w + *(short*) (rec + 4),
				*(short*) (rec + 0xa) - h + *(short*) (rec + 6)
			);
			p = (int*) ((unsigned char*) 0xa03fb0 + *(int*) (rec + 0x388) * 84);
			if (*(int*) (rec + 0x248) >= 0) {
				a = *(short*) (rec + 6) - *(int*) (rec + 0x248) % *(short*) ((char*) p + 0x52);
			}
			else {
				a = *(short*) (rec + 6) - *(int*) (rec + 0x248) % *(short*) ((char*) p + 0x52) -
					*(short*) ((char*) p + 0x52);
			}
			for (i = 0; (float) i < (float) (*(short*) (rec + 0xa) / *(short*) ((char*) p + 0x52)) + 1.5f; i++) {
				for (j = 0; (float) j < (float) (*(short*) (rec + 8) / *(short*) ((char*) p + 0x50)) + 1.5f; j++) {
					((void(__cdecl*)(int, int, int, int, int)) 0x40b330)(
						*(short*) (rec + 4) + w + j * *(short*) ((char*) p + 0x50),
						*(short*) (rec + 6) + h + i * *(short*) ((char*) p + 0x52),
						surf,
						(int) tex,
						0
					);
				}
			}
			((void(__cdecl*)(int, int, int, int)) 0x40b780)(c, b, a, t);
		}
	}
	if (((GOLD_GUI_WINDOW*) rec)->map_preview_enabled != 0) {
		p = (int*) 0x6ed930;
		w = p[2];
		h = p[1];
		((
			void(__cdecl*)(int, int, int, int, int)
		) 0x408910)(*(short*) (rec + 4), *(short*) (rec + 6), *(short*) (rec + 8), *(short*) (rec + 0xa), surf);
		if (*(int*) (rec + 0x248) >= 0) {
			a = *(short*) (rec + 6) - *(int*) (rec + 0x248) % w;
		}
		else {
			a = *(short*) (rec + 6) - *(int*) (rec + 0x248) % w - w;
		}
		if (*(int*) (rec + 0x258) >= 0) {
			b = *(short*) (rec + 4) - *(int*) (rec + 0x258) % h;
		}
		else {
			b = *(short*) (rec + 4) - *(int*) (rec + 0x258) % h - h;
		}
		i = *(short*) (rec + 0xa) / w + 2;
		j = *(short*) (rec + 8) / h + 2;
		while (i > 0) {
			t = j;
			while (t > 0) {
				((
					void(__cdecl*)(int, int, int, int, int, int, int, int)
				) 0x4080c0)(b, a, b + h, a + w, 0, 0, *(int*) (*(int*) 0x6ed930 + 8), surf);
				b += h;
				t--;
			}
			a += w;
			i--;
		}
		((void(__cdecl*)(int, int, int, int, int)) 0x408910)(0, 0, *(short*) 0xa03fb0, *(short*) 0xa03fb2, surf);
	}
	if (*(int*) (rec + 0x28) != 0) {
		p = (int*) (*(int*) (rec + 0x28));
		((void(__cdecl*)(int, int, int, int, int, int, int, int, int)) 0x407d90)(
			0,
			0,
			*(int*) ((char*) p + 4),
			*(int*) ((char*) p + 8),
			(int) p,
			*(short*) (rec + 4),
			*(short*) (rec + 6),
			surf,
			1
		);
	}
	return 0;
}
