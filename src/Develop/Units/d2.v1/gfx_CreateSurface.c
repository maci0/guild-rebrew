#include <string.h>

extern int DialogArgument1;
extern int d3d_LastResult;

typedef unsigned int DWORD;

typedef struct DDColorKeyLocal {
	DWORD dwColorSpaceLowValue;
	DWORD dwColorSpaceHighValue;
} DDCOLORKEY;

typedef struct DDPixelFormatLocal {
	DWORD dwSize;
	DWORD dwFlags;
	DWORD dwFourCC;
	DWORD dwRGBBitCount;
	DWORD dwRBitMask;
	DWORD dwGBitMask;
	DWORD dwBBitMask;
	DWORD dwRGBAlphaBitMask;
} DDPIXELFORMAT;

typedef struct DDSurfaceDesc2Local {
	DWORD dwSize;
	DWORD dwFlags;
	DWORD dwHeight;
	DWORD dwWidth;
	DWORD lPitch;
	DWORD dwBackBufferCount;
	DWORD dwMipMapCount;
	DWORD dwAlphaBitDepth;
	DWORD dwReserved;
	void* lpSurface;
	DDCOLORKEY ddckCKDestOverlay;
	DDCOLORKEY ddckCKDestBlt;
	DDCOLORKEY ddckCKSrcOverlay;
	DDCOLORKEY ddckCKSrcBlt;
	DDPIXELFORMAT ddpfPixelFormat;
	DWORD dwCaps;
	DWORD dwCaps2;
	DWORD dwCaps3;
	DWORD dwCaps4;
	DWORD dwTextureStage;
} DDSURFACEDESC2;

typedef struct IDirectDrawSurface IDirectDrawSurface;
typedef struct IDirectDraw IDirectDraw;

typedef struct GFXSurface {
	int f_0;
	int f_4;
	int f_8;
	int f_c;
	int f_10;
	char f_14;
	char pad_15[7];
	void* f_1c;
	IDirectDrawSurface* f_20;
	int f_24;
	int f_28;
	int f_2c;
	int f_30;
	int f_34;
	int f_38;
	int f_3c;
} GFXSurface;

typedef struct IDirectDrawSurfaceVtbl {
	void* slots0[22];
	long (__stdcall* GetSurfaceDesc)(IDirectDrawSurface* self, DDSURFACEDESC2* desc);
	void* slots1[6];
	long (__stdcall* SetColorKey)(IDirectDrawSurface* self, DWORD flags, DDCOLORKEY* key);
} IDirectDrawSurfaceVtbl;

struct IDirectDrawSurface {
	IDirectDrawSurfaceVtbl* lpVtbl;
};

typedef struct IDirectDrawVtbl {
	void* slots[6];
	long (__stdcall* CreateSurface)(IDirectDraw* self, DDSURFACEDESC2* desc, IDirectDrawSurface** surface, void* outer);
} IDirectDrawVtbl;

struct IDirectDraw {
	IDirectDrawVtbl* lpVtbl;
};

typedef struct CreateSurfaceLocals {
	IDirectDrawSurface* dd_DDSOne;
	DDCOLORKEY ddck;
	DDSURFACEDESC2 ddsd;
	DDSURFACEDESC2 ddsd2;
} CreateSurfaceLocals;

extern IDirectDrawSurface* g_631208;
extern IDirectDraw* g_631204;

void* m_alloc(unsigned int size, const char* tag);
void m_FreeTracked(void* ptr);
char dd_SetSurfaceStringTag(void* surface, char* text, unsigned char tag);
int d3d_LogResultError(const char* file, int line, const char* message);
/* ADDRESS: GOLD 0x00478cb0 */
/* ADDRESS: GOLDDE 0x00478cc0 */
int d2_CreateSurface(void* pSrcArg, int flags)
{
	GFXSurface* pSrc = (GFXSurface*) pSrcArg;
	CreateSurfaceLocals loc;
	GFXSurface* s;
	DWORD memory;

	loc.ddck.dwColorSpaceLowValue = 0;
	loc.ddck.dwColorSpaceHighValue = 0;

	s = (GFXSurface*) m_alloc(0x40, "gfx:d2_CreateSurface:s");
	if (s == 0) {
		return 0;
	}

	*s = *pSrc;

	if ((flags & 4) != 0) {
		s->f_38 = 1;
	}
	if ((flags & 1) != 0) {
		s->f_14 = (char) DialogArgument1;
	}

	if (s->f_20 == 0 && s->f_38 == 0 && (flags & 2) == 0) {
		s->f_1c = m_alloc(
			s->f_8 * (s->f_c = ((unsigned char) s->f_14 >> 3) * s->f_4),
			"gfx:d2_CreateSurface:s->data"
		);
	}

	if (s->f_38 != 0 && s->f_20 != 0) {
		loc.ddsd2.dwSize = 0x7c;
		s->f_20->lpVtbl->GetSurfaceDesc(s->f_20, &loc.ddsd2);
		s->f_8 = (int) loc.ddsd2.dwHeight;
		s->f_4 = (int) loc.ddsd2.dwWidth;
		s->f_14 = (char) loc.ddsd2.ddpfPixelFormat.dwRGBBitCount;
		s->f_c = (int) loc.ddsd2.lPitch;
		s->f_1c = 0;
	}

	if ((flags & 2) != 0 && s->f_38 == 0) {
		memset(&loc.ddsd, 0, sizeof(loc.ddsd));
		loc.ddsd.dwSize = 0x7c;

		if ((flags & 1) != 0) {
			g_631208->lpVtbl->GetSurfaceDesc(g_631208, &loc.ddsd);
			loc.ddsd.dwFlags = 0x1007;
			if (flags & 8) {
				loc.ddsd.dwCaps = 0x840;
			}
			else {
				loc.ddsd.dwCaps = 0x40;
			}
			loc.ddsd.dwHeight = (DWORD) s->f_8;
			loc.ddsd.dwWidth = (DWORD) s->f_4;
		}
		else {
			loc.ddsd.dwFlags = 0x1007;
			if (flags & 8) {
				memory = 0x800;
			}
			else {
				memory = 0;
			}
			loc.ddsd.dwCaps = memory | 0x40;
			loc.ddsd.dwHeight = (DWORD) s->f_8;
			loc.ddsd.dwWidth = (DWORD) s->f_4;
			loc.ddsd.ddpfPixelFormat.dwSize = 0x20;
			switch ((unsigned char) s->f_14) {
			case 8:
				loc.ddsd.ddpfPixelFormat.dwFlags = 0x60;
				break;
			case 15:
				loc.ddsd.ddpfPixelFormat.dwFlags = 0x40;
				loc.ddsd.ddpfPixelFormat.dwRBitMask = 0x7c00;
				loc.ddsd.ddpfPixelFormat.dwGBitMask = 0x3e0;
				loc.ddsd.ddpfPixelFormat.dwBBitMask = 0x1f;
				loc.ddsd.ddpfPixelFormat.dwRGBAlphaBitMask = 0;
				break;
			case 16:
				loc.ddsd.ddpfPixelFormat.dwFlags = 0x40;
				loc.ddsd.ddpfPixelFormat.dwRBitMask = 0xf800;
				loc.ddsd.ddpfPixelFormat.dwGBitMask = 0x7e0;
				loc.ddsd.ddpfPixelFormat.dwBBitMask = 0x1f;
				loc.ddsd.ddpfPixelFormat.dwRGBAlphaBitMask = 0;
				break;
			}
			loc.ddsd.ddpfPixelFormat.dwRGBBitCount = (DWORD) (unsigned char) s->f_14;
		}

		d3d_LastResult = (int) g_631204->lpVtbl->CreateSurface(g_631204, &loc.ddsd, &loc.dd_DDSOne, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d2.v1\\GFX.C",
				0x43f,
				"dd_DD->lpVtbl->CreateSurface( dd_DD, &ddsd, &dd_DDSOne, NULL )"
			);
		}

		dd_SetSurfaceStringTag(loc.dd_DDSOne, "d2_CreateSurface", 0);
		s->f_20 = loc.dd_DDSOne;

		loc.dd_DDSOne->lpVtbl->SetColorKey(loc.dd_DDSOne, 8, &loc.ddck);

		if (loc.dd_DDSOne == 0) {
			m_FreeTracked(s);
			return 0;
		}

		loc.ddsd2.dwSize = 0x7c;
		s->f_20->lpVtbl->GetSurfaceDesc(s->f_20, &loc.ddsd2);
		s->f_8 = (int) loc.ddsd2.dwHeight;
		s->f_4 = (int) loc.ddsd2.dwWidth;
		s->f_14 = (char) loc.ddsd2.ddpfPixelFormat.dwRGBBitCount;
		s->f_c = (int) loc.ddsd2.lPitch;
	}

	s->f_24 = 0;
	s->f_10 = s->f_c / (((unsigned char) s->f_14) >> 3);
	s->f_2c = pSrc->f_4;
	s->f_28 = 0;
	s->f_30 = pSrc->f_8;
	return (int) s;
}
