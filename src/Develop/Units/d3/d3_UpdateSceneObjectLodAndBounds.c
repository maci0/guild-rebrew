/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_draw_part_tl.h"
/* clang-format on */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* Object flag byte at +0x214. */
typedef struct {
	unsigned char b0 : 1;
	unsigned char b1 : 1;
	unsigned char moved : 1;
	unsigned char moved_last : 1;
	unsigned char force : 1;
	unsigned char rest : 3;
} ObjFlags214;

int d3_SelectObjectLod(unsigned int a0);
void d3_UpdateObjectCameraTransform(unsigned int a0, char* a1, int a2);
char d3_TestObjectFrustum(unsigned int a0, int a1, int a2);

/* ADDRESS: GOLDTL 0x00438450 */
/* ADDRESS: GOLDDETL 0x004316a0 */
unsigned char d3_UpdateSceneObjectLodAndBounds(char* o)
{
	unsigned char result;
	unsigned char sel;
	unsigned char tickFlags;
	int transformObject;
	int p;
	int i;

	/* result is never initialized: the native ORs 0x40 into the low byte of
	   the argument slot the compiler homes it in. */
	result |= 0x40;
	d3_FrameUpdatedObjectCount = d3_FrameUpdatedObjectCount + 1;
	transformObject = d3_SelectObjectLod((unsigned int) o);
	if (transformObject != 0) {
		p = *(int*) (o + 0x1ec);
		d3_FrameFaceCount = d3_FrameFaceCount + ((D3_DRAW_PART_TL*) transformObject)->f_314;
		d3_FrameVertexCount = d3_FrameVertexCount + ((D3_DRAW_PART_TL*) transformObject)->f_310;
		sel = ((ObjFlags214*) (o + 0x214))->moved;
		*(int*) (o + 0x1cc) = transformObject;
		((ObjFlags214*) (o + 0x214))->moved_last = sel;
		((ObjFlags214*) (o + 0x214))->moved = 0;
		if (*(int*) (p + 0xb0) == d3_CurrentTick) {
			tickFlags = *(unsigned char*) (p + 0x163d) | 0x40;
			*(unsigned char*) (p + 0x163d) = tickFlags;
			return tickFlags;
		}
		if (sel != 0 || ((ObjFlags214*) (o + 0x214))->force != 0) {
			d3_UpdateObjectCameraTransform((unsigned int) o, d3_ActiveCamera, 0);
			*(unsigned char*) (p + 0x163d) =
				d3_TestObjectFrustum((unsigned int) o, transformObject, *(int*) (o + 0x1ec) + 0x48);
			((D3_DRAW_PART_TL*) transformObject)->f_300.s32 = 0;
			((D3_DRAW_PART_TL*) transformObject)->f_304.s32 = 0;
			((D3_DRAW_PART_TL*) transformObject)->f_308.s32 = 0;
			for (i = 0; i < 8; i++) {
				((float*) (transformObject + 0x284))[i * 4] = ((float*) (transformObject + 4))[i * 20];
				((float*) (transformObject + 0x280))[i * 4] = ((float*) transformObject)[i * 20];
				((float*) (transformObject + 0x288))[i * 4] = ((float*) (transformObject + 8))[i * 20];
				((D3_DRAW_PART_TL*) transformObject)->f_300.f32 += ((float*) (transformObject + 0x280))[i * 4];
				((D3_DRAW_PART_TL*) transformObject)->f_304.f32 += ((float*) (transformObject + 0x284))[i * 4];
				((D3_DRAW_PART_TL*) transformObject)->f_308.f32 += ((float*) (transformObject + 0x288))[i * 4];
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
