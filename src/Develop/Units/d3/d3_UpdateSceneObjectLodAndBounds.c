#include "Develop/Units/d3/d3_draw_part_tl.h"
extern int g_6b8050;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* d3_ActiveCamera;
extern float g_662a34;
extern int d3_FrameFaceCount;
extern int d3_FrameVertexCount;

D3_DRAW_PART_TL* __cdecl d3_SelectObjectLod(unsigned int a0);
void __cdecl d3_UpdateObjectCameraTransform(unsigned int a0, char* a1, int a2);
char __cdecl d3_TestObjectFrustum(unsigned int a0, int a1, int a2);

/* ADDRESS: GOLDTL 0x00438450 */
/* ADDRESS: GOLDDE 0x004316a0 */
unsigned char __cdecl d3_UpdateSceneObjectLodAndBounds(char* o)
{
	unsigned char result;
	unsigned char sel;
	unsigned char flags;
	unsigned char anim;
	int transformObject;
	int p;
	float* dst;
	float* src;
	int i;

	result = *(unsigned char*) &o | 0x40;
	g_6b8050 = g_6b8050 + 1;
	transformObject = d3_SelectObjectLod((unsigned int) o);
	if (transformObject != 0) {
		d3_FrameFaceCount = d3_FrameFaceCount + ((D3_DRAW_PART_TL*) transformObject)->f_314;
		d3_FrameVertexCount = d3_FrameVertexCount + ((D3_DRAW_PART_TL*) transformObject)->f_310;
		p = *(int*) (o + 0x1ec);
		*(int*) (o + 0x1cc) = transformObject;
		sel = (*(unsigned char*) (o + 0x214) >> 2) & 1;
		flags = (((sel & 1) << 3) ^ (*(unsigned char*) (o + 0x214) & 0xf3));
		*(unsigned char*) (o + 0x214) = flags;
		if (*(int*) (p + 0xb0) == g_6b8008) {
			anim = (*(unsigned char*) (p + 0x163d) | 0x40);
			*(unsigned char*) (p + 0x163d) = anim;
			return anim;
		}
		if (sel != 0 || (flags & 0x10) != 0) {
			d3_UpdateObjectCameraTransform((unsigned int) o, d3_ActiveCamera, 0);
			*(unsigned char*) (p + 0x163d) = d3_TestObjectFrustum((unsigned int) o, transformObject, *(int*) (o + 0x1ec) + 0x48);
			((D3_DRAW_PART_TL*) transformObject)->f_300.s32 = 0;
			((D3_DRAW_PART_TL*) transformObject)->f_304.s32 = 0;
			((D3_DRAW_PART_TL*) transformObject)->f_308.s32 = 0;
			dst = (float*) (transformObject + 0x284);
			src = (float*) (transformObject + 8);
			for (i = 8; i != 0; i--) {
				dst[-1] = src[-2];
				dst[0] = src[-1];
				dst[1] = src[0];
				((D3_DRAW_PART_TL*) transformObject)->f_300.f32 = src[-2] + ((D3_DRAW_PART_TL*) transformObject)->f_300.f32;
				src += 20;
                dst += 4;
                ((D3_DRAW_PART_TL*) transformObject)->f_304.f32 = dst[-4] + ((D3_DRAW_PART_TL*) transformObject)->f_304.f32;
                ((D3_DRAW_PART_TL*) transformObject)->f_308.f32 = ((D3_DRAW_PART_TL*) transformObject)->f_308.f32 + dst[-3];
			}
			((D3_DRAW_PART_TL*) transformObject)->f_300.f32 = ((D3_DRAW_PART_TL*) transformObject)->f_300.f32 * 0.125f;
			((D3_DRAW_PART_TL*) transformObject)->f_304.f32 = ((D3_DRAW_PART_TL*) transformObject)->f_304.f32 * 0.125f;
			((D3_DRAW_PART_TL*) transformObject)->f_308.f32 = ((D3_DRAW_PART_TL*) transformObject)->f_308.f32 * 0.125f;
		}
		return *(unsigned char*) (p + 0x163d);
	}
	return result;
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_10421a0[2148];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_10421a4[28];
unsigned char _dpad_10421c4[348];
unsigned char _dpad_1042328[24];
unsigned char _dpad_1042344[500];
unsigned char _dpad_104253c[27];
unsigned char _dpad_104255b[21];
unsigned char _dpad_1042590[16];
unsigned char _dpad_10425ec[4];
unsigned char _dpad_10425f4[8];
unsigned char _dpad_1042600[1028];
#endif
