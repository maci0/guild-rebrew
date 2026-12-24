/* clang-format off */
#include <string.h>
#include "Develop/Units/d3/d3_object_anim.h"
/* clang-format on */

/* The native keyframe stride is 0x58; this builder leaves the tail fields zero. */
typedef struct D3_FLIGHT_KEYFRAME {
	int duration;
	float position[3];
	float unknown_10;
	float rotation[3];
	unsigned char unknown_20[0x38];
} D3_FLIGHT_KEYFRAME;

void d3_TransformPoint(char*, const float*, float*);

/* Builds an animation that takes object through the waypoints, duration ticks in all. */
/* ADDRESS: GOLDTL 0x00414fb0 */
/* ADDRESS: GOLD 0x00413960 */
/* ADDRESS: GOLDDETL 0x00413560 */
/* ADDRESS: GOLDDE 0x00413960 */
int d3_CreateFlightAnimation(int* object, int duration, int count, void** waypoints)
{
	D3_FLIGHT_KEYFRAME frames[64];
	D3_OBJ_ANIM_FLAGS options;
	int stepTicks;
	int i;
	int used;
	int filled;
	D3_FLIGHT_KEYFRAME* frame;
	char* waypoint;
	char* obj;

	obj = (char*) object;
	{
		int n;
		char* dst;
		n = (int) (sizeof(frames));
		dst = (char*) frames;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) dst;
			int fill_len_ = (int) n;

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero ebx bytes at edi: bytewise up to a 4-byte boundary,
		 * then dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi. Asm because the original likely used an
		 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, dst         ; edi = destination
			mov ebx, n           ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	{
		int n;
		char* dst;
		n = (int) (sizeof(options));
		dst = (char*) (&options);
#ifdef NOASM
		{
			char* fill_dst_ = (char*) dst;
			int fill_len_ = (int) n;

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero ebx bytes at edi: bytewise up to a 4-byte boundary,
		 * then dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi. Asm because the original likely used an
		 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, dst         ; edi = destination
			mov ebx, n           ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L2         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L2:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	options.bit_1_2 = 1;
	options.bit_1_4 = 1;
	options.bit_8_1 = 1;
	options.bit_1_3 = 1;
	stepTicks = duration / count;
	frames[0].duration = stepTicks;
	frames[0].rotation[0] = 0.0f;
	frames[0].rotation[1] = 0.0f;
	frames[0].rotation[2] = 0.0f;
	frames[0].position[0] = 0.0f;
	frames[0].position[1] = 0.0f;
	frames[0].position[2] = 0.0f;
	i = 0;
	used = 1;
	filled = 1;
	frame = &frames[1];
	for (; i < count; i++) {
		waypoint = waypoints[i];
		if (waypoint != 0) {
			d3_TransformPoint(waypoint, (float*) (waypoint + 0x4c), frame->position);
			/* A null waypoint leaves the output frame where it is. The test for a
			 * step and for room in frames is inferred: equal arms leave no compare
			 * behind, but the native registers need the step read first, then the
			 * counter. Its constants are not known. */
			/* NOLINTNEXTLINE(bugprone-branch-clone): both arms count the frame. */
			if (stepTicks > 0 && used < 64) {
				used = filled = used + 1;
			}
			else {
				used = filled = used + 1;
			}
			frame[-1].duration = stepTicks;
			frame->rotation[0] -= *(float*) (obj + 0x84);
			frame->rotation[1] -= *(float*) (obj + 0x88);
			frame->rotation[2] -= *(float*) (obj + 0x8c);
			frame->position[0] -= *(float*) (obj + 0x4c);
			frame->position[1] -= *(float*) (obj + 0x50);
			frame->position[2] -= *(float*) (obj + 0x54);
			frame++;
		}
	}
	frames[filled].duration = 0;
	return d3_CreateObjectAnimation(obj, options, count + 1, (D3_OBJ_ANIM_FRAME*) frames);
}
