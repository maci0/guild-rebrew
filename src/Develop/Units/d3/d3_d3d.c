#include "d3_d3d.h"
extern char str_D_develop_Units_d3_d3_d3d_c[];

#ifdef REBREW_GOLD
typedef struct Vec4Words {
	int a;
	int b;
	int c;
	int d;
} Vec4Words;

typedef int (__stdcall* ObjFn)(void*, int, Vec4Words*, int, int, float, int);

extern unsigned char g_631222;
extern unsigned char g_631223;
extern int g_631208;
extern void *g_633420;
extern int g_fc2930;
extern int g_fc2934;
extern int g_fc2938;
extern int g_fc293c;
extern void *g_63341c;
extern int g_6334a0;
extern int g_14661a4;
/* ADDRESS: GOLD 0x00435fb0 */
void __cdecl d3_ClearViewport(void)
{
    int mr[4];
    unsigned char first;
    unsigned char second;
    unsigned int flags;

    first = g_631223;
    second = g_631222;
    if (first != 0 && second != 0)
        return;

    flags = 0;
    if (g_633420 != 0 && first == 0)
        flags = 2;
    if (g_631208 != 0 && second == 0)
        flags |= 1;

    if (flags != 0) {
        mr[0] = g_fc2930;
        mr[1] = g_fc2934;
        mr[2] = g_fc2938;
        mr[3] = g_fc293c;

        if ((g_14661a4 =
             ((int (__stdcall *)(void *, int, int *, int, int, float, int))
              (*(void ***)g_63341c)[20])
             (g_63341c, 1, mr, flags, g_6334a0, 1.0f, 0)) != 0) {
            d3d_LogResultError("D:\\develop\\Units\\d3\\d3_d3d.c", 0x145,
                "d3d_Viewport->lpVtbl->Clear2(d3d_Viewport, 1, &mr, fl, d3_fog_color.col, 1.0f, 0)");
        }
    }

    g_631222 = 1;
    g_631223 = 1;
}

/* Inferred function name; native unit and buffer name are attested. */
void __cdecl d3d_PrecacheTexture(void* t)
{
    int result;
    void* device;

    if (t == 0) return;
    device = d3d_Device;
    result = ((int (__stdcall*)(void*, int, void*)) (*(void***) device)[38])(
        device, 0, t);
    d3d_LastResult = result;
    if (result != 0) {
        d3d_LogResultError("D:\\develop\\Units\\d3\\d3_d3d.c", 0x167,
            "d3d_Device->lpVtbl->SetTexture(d3d_Device, 0, t)");
    }
    device = d3d_Device;
    result = ((int (__stdcall*)(void*, int, int, void*, int, int)) (*(void***) device)[28])(
        device, 4, 0x1c4, d3d_PrecacheBuffer, 3, 0);
    d3d_LastResult = result;
    if (result != 0) {
        d3d_LogResultError("D:\\develop\\Units\\d3\\d3_d3d.c", 0x168,
            "d3d_Device->lpVtbl->DrawPrimitive(d3d_Device, D3DPT_TRIANGLELIST, D3D_VERTEX_STRUCT, (void*)d3d_PrecacheBuffer, 3, 0)");
    }
}

/* ADDRESS: GOLD 0x004360e0 */
void __cdecl d3_PrecacheTexture(void* texture)
{
	if (texture != 0) {
		d3d_LastResult = ((int (__stdcall*)(void*, int, void*)) (*(int**) d3d_Device)[0x98 / 4])(d3d_Device, 0, texture);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x167, (char*) 0x5f9640);
		}
		d3d_LastResult = ((int (__stdcall*)(void*, int, int, void*, int, int)) (*(int**) d3d_Device)[0x70 / 4])(d3d_Device, 4, 0x1c4, d3d_PrecacheBuffer, 3, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x168, (char*) 0x5f95c8);
		}
	}
}
#endif

void __cdecl d3d_EndScene(void)
{
    int result;
    void* device;

    device = d3d_Device;
    result = ((int (__stdcall*)(void*)) (*(void***) device)[10])(device);
    d3d_LastResult = result;
    if (result != 0) {
        d3d_LogResultError("D:\\develop\\Units\\d3\\d3_d3d.c", 0x4f0,
            "d3d_Device->lpVtbl->EndScene(d3d_Device)");
    }
}
unsigned char _dpad_fc28f4[151852];

#if defined(REBREW_GOLD)
typedef int (__stdcall* D3D_BLEND_METHOD)(void*, unsigned int, unsigned int);
#define SET_BLEND_STATE(state, value, line, expression) do { \
    d3d_LastResult = ((D3D_BLEND_METHOD)(*(void***)d3d_Device)[22])( \
        d3d_Device, (state), (value)); \
    if (d3d_LastResult != 0) \
        d3d_LogResultError((char*)0x5f944c, (line), (char*)(expression)); \
} while (0)

/* Inferred name: preserves Gold's cached blending and alpha-test transitions. */
/* ADDRESS: GOLD 0x004387b0 */
void __cdecl d3d_SetBlendAndAlphaState(char blend, char additive, unsigned int test)
{
    unsigned char key;
    int enabled;

    key = test;
    if (blend || additive) {
        if (*(unsigned char*)0x63342e == 0) {
            SET_BLEND_STATE(0x2f, 0x10, 0x505, 0x5fb360);
            if (*(unsigned char*)0x5f9448)
                SET_BLEND_STATE(0xe, 0, 0x507, 0x5fb308);
            SET_BLEND_STATE(0x1b, 1, 0x508, 0x5fb2b0);
            if (*(unsigned char*)0xfe798d & 8)
                SET_BLEND_STATE(0x21, 1, 0x50a, 0x5fb258);
            *(unsigned char*)0x63342e = 1;
        }
        if (additive) {
            if (*(unsigned char*)0x63342f == 0) {
                SET_BLEND_STATE(0x14, *(unsigned int*)0xfe79ac, 0x50f, 0x5fb1e8);
                SET_BLEND_STATE(0x13, *(unsigned int*)0xfe79b0, 0x510, 0x5fb178);
                if (*(unsigned char*)0x633432)
                    SET_BLEND_STATE(0x1c, 0, 0x512, 0x5fb128);
                *(unsigned char*)0x63342f = 1;
            }
        } else {
            SET_BLEND_STATE(0x14, *(unsigned int*)0xfe79a4, 0x517, 0x5fb0b8);
            SET_BLEND_STATE(0x13, *(unsigned int*)0xfe79a8, 0x518, 0x5fb048);
            if (*(unsigned char*)0x633432)
                SET_BLEND_STATE(0x1c, 1, 0x51a, 0x5faff8);
            *(unsigned char*)0x63342f = 0;
        }
    } else if (*(unsigned char*)0x63342e != 0) {
        SET_BLEND_STATE(0x2f, 0, 0x520, 0x5fb568);
        if (*(unsigned char*)0x5f9448)
            SET_BLEND_STATE(0xe, 1, 0x522, 0x5fb510);
        SET_BLEND_STATE(0x1b, 0, 0x523, 0x5fb4b8);
        if (*(unsigned char*)0xfe798d & 8)
            SET_BLEND_STATE(0x21, 0, 0x525, 0x5fb460);
        SET_BLEND_STATE(0x14, 1, 0x526, 0x5fb408);
        SET_BLEND_STATE(0x13, 2, 0x527, 0x5fb3b0);
        *(unsigned char*)0x63342e = 0;
        *(unsigned char*)0x63342f = 0;
    }
    if (key != *(unsigned char*)0x633430) {
        SET_BLEND_STATE(0x29, key, 0x52c, 0x5fafa0);
        *(unsigned char*)0x633430 = key;
    }
    enabled = key != 0 && *(unsigned char*)0x63342e == 0;
    if (enabled != *(unsigned char*)0x633431) {
        SET_BLEND_STATE(0xf, key != 0 && *(unsigned char*)0x63342e == 0, 0x531, 0x5faf38);
        if (key != 0) {
            unsigned char blending;

            blending = *(unsigned char*)0x63342e;
            *(unsigned char*)0x633431 = 1;
            if (blending != 0)
                *(unsigned char*)0x633431 = 0;
        } else {
            *(unsigned char*)0x633431 = 0;
        }
    }
}
#undef SET_BLEND_STATE
#endif
