#include <string.h>
#include "Develop/Units/d3/d3_animation.h"
typedef struct D3_ANIM_KEYFRAME {
	unsigned int parameter;
	float position[3];
	char unknown_010[4];
	float rotation[3];
	char unknown_020[0x58 - 0x20];
} D3_ANIM_KEYFRAME;
extern int d3_ActiveCamera;
int* __cdecl d3_CreateObjectAnimation(char* a0, D3_ANIMATION_OPTIONS flags, int count, void* frames);
void __cdecl d3_WrapEulerAnglesPi(void* a0, void* a1, void* a2, void* a3);
void __cdecl d3_SetObjectRotation(void* a0, void* a1);

#if defined(REBREW_GOLD)
#define D3_ANIMATION_ADDRESS(tl, de, gold) gold
#elif defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4113a0: addresses read from its body (D18) */
#define D3_ANIMATION_ADDRESS(tl, de, gold) de
#else
#define D3_ANIMATION_ADDRESS(tl, de, gold) tl
#endif

typedef struct D3_ANIM_OPTS_BITS {
	unsigned char mode;
	unsigned char b0 : 1;
	unsigned char b1 : 1;
	unsigned char b2 : 1;
	unsigned char b3 : 1;
	unsigned char b4 : 1;
	unsigned char pad2[2];
	unsigned int flags4;
	unsigned char blend : 1;
	unsigned char queue : 1;
	unsigned char pad8[3];
} D3_ANIM_OPTS_BITS;

/* The native body keeps an EBP frame (/Oy-, non-frame-omitted build). */
#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x00412b10 */
/* ADDRESS: GOLDDE 0x004113a0 */
/* ADDRESS: GOLD 0x00411680 */
unsigned int __cdecl d3_AnimateObjectToTransform(
	char* object, float targetX, float targetY, float targetZ,
	float targetRotX, float targetRotY, float targetRotZ,
	unsigned int duration, unsigned char flags)
{
	D3_ANIM_OPTS_BITS z;
	float rotation[3];
	char v6[12];
	float delta[4];
	D3_ANIM_KEYFRAME frames[2];
	int* v3;
	void* fill_dst;
	int fill_size;

	if (*(int*) D3_ANIMATION_ADDRESS(0x6b5cbc, 0x65efdc, 0x6310e4) != 0 && (char*) d3_ActiveCamera == object) {
		return 0;
	}
	fill_dst = &z;
	fill_size = sizeof(z);
	__asm {
		mov edi, fill_dst
		mov ebx, fill_size
		xor eax, eax
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short L412b10fill
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	L412b10fill:
		add ecx, ebx
		rep stosb
	}
	z.b4 = 1;
	z.b2 = 1;
	z.queue = 1;
	z.b3 = 0;
	frames[0].rotation[0] = 0.0f;
	frames[0].rotation[1] = 0.0f;
	frames[0].rotation[2] = 0.0f;
	frames[0].position[0] = 0.0f;
	frames[0].position[1] = 0.0f;
	frames[0].position[2] = 0.0f;
	rotation[0] = targetRotX;
	rotation[1] = targetRotY;
	rotation[2] = targetRotZ;
	if ((flags & 8) != 0) {
		d3_WrapEulerAnglesPi(object + 0x84, rotation, v6, rotation);
		d3_SetObjectRotation(object, v6);
	}
	if (object == (char*) d3_ActiveCamera) {
		*(float*) D3_ANIMATION_ADDRESS(0x14ce890, 0x1473790, 0x1466630) = rotation[0];
		*(float*) D3_ANIMATION_ADDRESS(0x14ce894, 0x1473794, 0x1466634) = rotation[1];
		*(float*) D3_ANIMATION_ADDRESS(0x14ce898, 0x1473798, 0x1466638) = rotation[2];
		*(float*) D3_ANIMATION_ADDRESS(0x14ce880, 0x1473780, 0x1466620) = targetX;
		*(float*) D3_ANIMATION_ADDRESS(0x14ce884, 0x1473784, 0x1466624) = targetY;
		*(float*) D3_ANIMATION_ADDRESS(0x14ce888, 0x1473788, 0x1466628) = targetZ;
	}
	delta[0] = targetX - *(float*) (object + 0x4c);
	delta[1] = targetY - *(float*) (object + 0x50);
	delta[2] = targetZ - *(float*) (object + 0x54);
	frames[0].parameter = duration;
	frames[1].position[0] = delta[0];
	frames[1].position[1] = delta[1];
	frames[1].position[2] = delta[2];
	rotation[0] -= *(float*) (object + 0x84);
	rotation[1] -= *(float*) (object + 0x88);
	rotation[2] -= *(float*) (object + 0x8c);
	frames[1].rotation[0] = rotation[0];
	frames[1].rotation[1] = rotation[1];
	frames[1].rotation[2] = rotation[2];
	v3 = d3_CreateObjectAnimation(object, *(D3_ANIMATION_OPTIONS*) &z, 2, frames);
	if (object != (char*) d3_ActiveCamera) {
		return 1;
	}
	*(int*) D3_ANIMATION_ADDRESS(0x6b5cbc, 0x65efdc, 0x6310e4) = 1;
	*(int**) D3_ANIMATION_ADDRESS(0x6b5cc0, 0x65efe0, 0x6310e8) = v3;
	*(unsigned char*) ((char*) v3 + 0x2d) |= 8;
	return 1;
}
