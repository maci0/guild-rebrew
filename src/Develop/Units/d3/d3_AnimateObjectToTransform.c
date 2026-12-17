#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_animation.h"

#include <string.h>
typedef struct D3_ANIM_KEYFRAME {
	unsigned int parameter;
	float position[3];
	char unknown_010[4];
	float rotation[3];
	char unknown_020[0x58 - 0x20];
} D3_ANIM_KEYFRAME;
extern char* d3_ActiveCamera;
extern int d3_CameraAnimating;
extern float d3_CameraTargetPos[3];
extern float g_14ce890[3];
int* d3_CreateObjectAnimation(char* object, D3_ANIMATION_OPTIONS flags, int count, void* frames);
void d3_WrapEulerAnglesPi(void* first_angles, void* second_angles, void* wrapped_first, void* wrapped_second);
void d3_SetObjectRotation(void* object, void* rotation);

#if defined(REBREW_GOLD)
#define D3_ANIMATION_ADDRESS(tl, de, gold) gold
#elif defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x4113a0: addresses read from its body (D18) */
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

/* ADDRESS: GOLDTL 0x00412b10 */
/* ADDRESS: GOLDDETL 0x004113a0 */
/* ADDRESS: GOLD 0x00411680 */
unsigned int d3_AnimateObjectToTransform(
	char* object,
	float targetX,
	float targetY,
	float targetZ,
	float targetRotX,
	float targetRotY,
	float targetRotZ,
	unsigned int duration,
	unsigned char flags
)
{
	D3_ANIM_OPTS_BITS z;
	float rotation[3];
	char wrapped_rotation[12];
	float delta[4];
	D3_ANIM_KEYFRAME frames[2];
	int* animation_record;
	void* fill_dst;
	int fill_size;

	if (d3_CameraAnimating != 0 && (char*) d3_ActiveCamera == object) {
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
		d3_WrapEulerAnglesPi(object + 0x84, rotation, wrapped_rotation, rotation);
		d3_SetObjectRotation(object, wrapped_rotation);
	}
	if (object == (char*) d3_ActiveCamera) {
		g_14ce890[0] = rotation[0];
		g_14ce890[1] = rotation[1];
		g_14ce890[2] = rotation[2];
		d3_CameraTargetPos[0] = targetX;
		d3_CameraTargetPos[1] = targetY;
		d3_CameraTargetPos[2] = targetZ;
	}
	delta[0] = targetX - *(float*) (object + 0x4c);
	delta[1] = targetY - *(float*) (object + 0x50);
	delta[2] = targetZ - *(float*) (object + 0x54);
	rotation[0] -= *(float*) (object + 0x84);
	rotation[1] -= *(float*) (object + 0x88);
	rotation[2] -= *(float*) (object + 0x8c);
	frames[1].rotation[0] = rotation[0];
	frames[1].rotation[1] = rotation[1];
	frames[1].rotation[2] = rotation[2];
	frames[1].position[0] = delta[0];
	frames[1].position[1] = delta[1];
	frames[1].position[2] = delta[2];
	frames[0].parameter = duration;
	animation_record = d3_CreateObjectAnimation(object, *(D3_ANIMATION_OPTIONS*) &z, 2, frames);
	if (object != (char*) d3_ActiveCamera) {
		return 1;
	}
	d3_CameraAnimating = 1;
	*(int**) &d3_ActiveCameraAnimation = animation_record;
	*(unsigned char*) ((char*) animation_record + 0x2d) |= 8;
	return 1;
}
