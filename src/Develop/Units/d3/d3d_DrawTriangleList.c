#include "Develop/Units/d3/d3_d3d.h"
#include "Develop/Units/d3/d3_object.h"
extern float flt_1;

/* ADDRESS: GOLD 0x00436510 */
void d3d_DrawTriangleList(int a, int b, unsigned int c)
{
	void* obj;
	int result;

	(void) a;
	if (c > 2) {
		obj = d3d_Device;
		result = ((int(__stdcall*)(void*, int, int, int, unsigned int, int))(
			*(void***) obj
		)[0x70 / 4])(obj, 4, 0x1c4, b, c, 0x1c);
		d3d_LastResult = result;
		if (result) {
			d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x1f0, (char*) 0x5f98c8);
		}
	}
}

#include <string.h>
typedef int(__stdcall* D3D_OPTION_STATE)(void*, unsigned int, unsigned int);
typedef int(__stdcall* D3D_OPTION_STAGE)(void*, unsigned int, unsigned int, unsigned int);
#define OPTION_STATE(state, value, line, expression)                                                                   \
	do {                                                                                                               \
		d3d_LastResult = ((D3D_OPTION_STATE) (*(void***) d3d_Device)[22])(d3d_Device, (state), (value));               \
		if (d3d_LastResult != 0)                                                                                       \
			d3d_LogResultError((char*) 0x5f944c, (line), (char*) (expression));                                        \
	} while (0)
#define OPTION_STAGE(state, value, line, expression)                                                                   \
	do {                                                                                                               \
		d3d_LastResult = ((D3D_OPTION_STAGE) (*(void***) d3d_Device)[40])(d3d_Device, 0, (state), (value));            \
		if (d3d_LastResult != 0)                                                                                       \
			d3d_LogResultError((char*) 0x5f944c, (line), (char*) (expression));                                        \
	} while (0)

/* Inferred name: initializes or updates the native 12-byte render-option cache. */
/* ADDRESS: GOLD 0x00436560 */
void d3d_ApplyRenderOptions(unsigned char* options)
{
	int level;
	int one;
	volatile int copySize;
	unsigned char* opt8;
	unsigned char* cache;
	unsigned char al, cl;

	opt8 = options;
	if (*(unsigned char*) 0x633433) {
		OPTION_STATE(7, *(unsigned int*) 0xfe79a0, 0x203, 0x5fa1b8);
		if (*(int*) 0xfe7674 != *(int*) (opt8 + 4)) {
			OPTION_STATE(8, *(int*) (opt8 + 4), 0x205, 0x5fa160);
		}
		if (*(int*) 0xfe7678 != *(int*) (opt8 + 8)) {
			level = *(int*) 0xfe79b4;
			if (*(int*) (opt8 + 8) < level) {
				level = *(int*) (opt8 + 8);
			}
			OPTION_STAGE(0x12, level, 0x20c, 0x5fa108);
		}
		copySize = 1;
		one = copySize;
		al = (unsigned char) ((*opt8 >> 3) & one);
		cl = (unsigned char) ((*(unsigned char*) 0xfe7670 >> 3) & one);
		if (cl != al) {
			if ((*(unsigned char*) 0xfe798c & 4) && al) {
				OPTION_STATE(4, one, 0x212, 0x5fa0b0);
			}
			else {
				OPTION_STATE(4, 0, 0x214, 0x5fa050);
			}
		}
		al = (unsigned char) ((*opt8 >> 1) & one);
		cl = (unsigned char) ((*(unsigned char*) 0xfe7670 >> 1) & one);
		if (cl != al && (*(unsigned char*) 0xfe798c & 0x10)) {
			if (al) {
				OPTION_STAGE(0x10, 2, 0x21b, 0x5f9ff0);
				OPTION_STAGE(0x11, 2, 0x21c, 0x5f9f90);
			}
			else {
				OPTION_STAGE(0x10, one, 0x220, 0x5f9f38);
				OPTION_STAGE(0x11, one, 0x221, 0x5f9ee0);
			}
		}
		al = (unsigned char) (*opt8 & one);
		cl = (unsigned char) (*(unsigned char*) 0xfe7670 & one);
		if (cl != al && (*(unsigned char*) 0xfe798c & 0x40)) {
			if (al) {
				OPTION_STATE(2, 2, 0x228, 0x5f9e78);
			}
			else {
				OPTION_STATE(2, 0, 0x22a, 0x5f9e18);
			}
		}
		if (((*(unsigned char*) 0xfe7670 ^ *opt8) & 4) && (*(unsigned char*) 0xfe798c & 0x80)) {
			OPTION_STATE(0x1a, ((unsigned int) *opt8 >> 2) & one, 0x22e, 0x5f9dc0);
		}
		if (((*(unsigned char*) 0xfe7670 ^ *opt8) & 0x10) && (*(unsigned char*) 0xfe798d & one)) {
			OPTION_STATE(0x1f, ((unsigned int) *opt8 >> 4) & one, 0x231, 0x5f9d68);
		}
	}
	else {
		OPTION_STATE(7, *(unsigned int*) 0xfe79a0, 0x238, 0x5fa1b8);
		OPTION_STATE(0x17, 4, 0x239, 0x5f9d10);
		copySize = 1;
		one = copySize;
		OPTION_STATE(0x16, one, 0x23a, 0x5f9cb8);
		OPTION_STAGE(one, 4, 0x23b, 0x5f9c58);
		OPTION_STATE(8, *(int*) (opt8 + 4), 0x23c, 0x5fa160);
		OPTION_STAGE(one, 4, 0x23e, 0x5f9c58);
		OPTION_STAGE(2, 2, 0x23f, 0x5f9bf8);
		OPTION_STAGE(3, 0, 0x240, 0x5f9b98);
		OPTION_STAGE(4, 4, 0x242, 0x5f9b38);
		OPTION_STAGE(5, 2, 0x243, 0x5f9ad8);
		OPTION_STAGE(6, 0, 0x244, 0x5f9a78);
		if ((*(unsigned char*) 0xfe798c & 4) && (*opt8 & 8)) {
			OPTION_STATE(4, one, 0x249, 0x5fa0b0);
		}
		else {
			OPTION_STATE(4, 0, 0x24b, 0x5fa050);
		}
		level = *(int*) 0xfe79b4;
		if (*(int*) (opt8 + 8) < level) {
			level = *(int*) (opt8 + 8);
		}
		OPTION_STAGE(0x12, level, 0x250, 0x5fa108);
		if ((*(unsigned char*) 0xfe798c & 0x10) && (*opt8 & 2)) {
			OPTION_STAGE(0x11, 2, 0x254, 0x5f9f90);
			OPTION_STAGE(0x10, 2, 0x255, 0x5f9ff0);
		}
		else {
			OPTION_STAGE(0x11, one, 0x259, 0x5f9ee0);
			OPTION_STAGE(0x10, one, 0x25a, 0x5f9f38);
		}
		d3d_LastResult = ((D3D_OPTION_STATE) (*(void***) d3d_Device)[24])(d3d_Device, 4, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x25d, (char*) 0x5f9a20);
		}
		OPTION_STATE(0x23, 0, 0x25e, 0x5f99c0);
		if ((*opt8 & one) && (*(unsigned char*) 0xfe798c & 0x40)) {
			OPTION_STATE(2, 2, 0x261, 0x5f9e78);
		}
		else {
			OPTION_STATE(2, 0, 0x263, 0x5f9e18);
		}
		if ((*opt8 & 4) && (*(unsigned char*) 0xfe798c & 0x80)) {
			OPTION_STATE(0x1a, one, 0x266, 0x5f9968);
		}
		if ((*opt8 & 0x10) && (*(unsigned char*) 0xfe798d & one)) {
			OPTION_STATE(0x1f, ((*opt8 & 0x10) >> 4) & one, 0x269, 0x5f9d68);
		}
		*(unsigned char*) 0x633433 = (unsigned char) one;
	}
	cache = (unsigned char*) 0xfe7670;
	copySize = 12;
	memcpy(cache, options, copySize);
}
#undef OPTION_STATE
#undef OPTION_STAGE

/* Inferred name: updates the native viewport and cached projection transforms. */
/* ADDRESS: GOLD 0x00436de0 */
void d3d_SetViewportProjection(float width, float height, float x, float y, float nearClip, float farClip)
{
	__try {
		volatile int copySize;

		if (d3d_Device == 0 || *(void**) 0x63341c == 0) {
			return;
		}
		if (width != *(float*) 0x5f9430 || height != *(float*) 0x5f9434 || x != *(float*) 0x5f9438 ||
			y != *(float*) 0x5f943c) {
			unsigned int viewport[11];
			void* volatile vp;
			void* object;

			copySize = 44;
			vp = viewport;
			memset((void*) vp, 0, copySize);
			viewport[0] = 44;
			viewport[1] = x;
			viewport[2] = y;
			viewport[3] = width;
			viewport[4] = height;
			object = *(void**) 0x63341c;
			((float*) viewport)[5] = -1.0f;
			((float*) viewport)[6] = height / width;
			((float*) viewport)[7] = 2.0f;
			((float*) viewport)[8] = ((float*) viewport)[6] + ((float*) viewport)[6];
			viewport[9] = 0;
			((float*) viewport)[10] = 1.0f;
			d3d_LastResult = ((int(__stdcall*)(void*, void*))(*(void***) object)[17])(object, viewport);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x294, (char*) 0x5fa30c);
			}
			*(float*) 0x5f9430 = width;
			*(float*) 0x5f9434 = height;
			*(float*) 0x5f9438 = x;
			*(float*) 0x5f943c = y;
		}
		if (nearClip != *(float*) 0x5f9440 || farClip != *(float*) 0x5f9444) {
			float matrix[16];
			void* volatile mp;

			copySize = 64;
			mp = matrix;
			memset((void*) mp, 0, copySize);
			matrix[15] = 1.0f;
			matrix[10] = 1.0f;
			matrix[5] = 1.0f;
			matrix[0] = 1.0f;
			d3d_LastResult = ((int(__stdcall*)(void*, int, void*))(*(void***) d3d_Device)[25])(d3d_Device, 1, matrix);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x2a1, (char*) 0x5fa2c0);
			}
			d3d_LastResult = ((int(__stdcall*)(void*, int, void*))(*(void***) d3d_Device)[25])(d3d_Device, 2, matrix);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x2a2, (char*) 0x5fa270);
			}
			matrix[15] = nearClip;
			matrix[11] = 1.0f;
			matrix[10] = nearClip / (farClip - nearClip) + 1.0f;
			d3d_LastResult = ((int(__stdcall*)(void*, int, void*))(*(void***) d3d_Device)[25])(d3d_Device, 3, matrix);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x2a6, (char*) 0x5fa218);
			}
			*(float*) 0x5f9440 = nearClip;
			*(float*) 0x5f9444 = farClip;
		}
	}
	__except (0) {
	}
}
