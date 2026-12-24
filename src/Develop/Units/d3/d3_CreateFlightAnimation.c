/* clang-format off */
#include <string.h>
#include "Develop/Units/d3/d3_animation.h"
/* clang-format on */

#if defined(REBREW_GOLD)
/* Native keyframe stride is0x58; this builder leaves the tail fields zero. */
typedef struct D3_FLIGHT_KEYFRAME {
	int duration;
	float position[3];
	float unknown_10;
	float rotation[3];
	unsigned char unknown_20[0x38];
} D3_FLIGHT_KEYFRAME;

void d3_TransformPoint(char*, const float*, float*);
int d3_CreateObjectAnimation(char*, D3_ANIMATION_OPTIONS, int, D3_FLIGHT_KEYFRAME*);
#else
/* SIZE 0x58 */
typedef struct {
	int type;
	float pos[3];
	float f10;
	float rot[3];
	char pad20[0x38];
} FRAME;

/* SIZE 0xc */
typedef struct {
	unsigned char b[12];
} FLAGS;

void d3_TransformPoint(char* object, float* in, float* out);
int d3_CreateObjectAnimation(char* obj, FLAGS fl, int n, FRAME* frames);
#endif

#if defined(REBREW_GOLD)
/* Gold C recovery; the other editions retain their separate assembly body. */
/* ADDRESS: GOLD 0x00413960 */
/* ADDRESS: GOLDDE 0x00413960 */
int d3_CreateFlightAnimation(int* object, int duration, int count, void** waypoints)
{
	D3_FLIGHT_KEYFRAME frames[64];
	D3_ANIMATION_OPTIONS options;
	int stepTicks;
	int i;
	int used;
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
	options.layer = 0x1c;
	i = 0;
	options.queue = 1;
	stepTicks = duration / count;
	frames[0].duration = stepTicks;
	used = 1;
	for (; i < count; i++) {
		waypoint = waypoints[i];
		if (waypoint != 0) {
			d3_TransformPoint(waypoint, (float*) (waypoint + 0x4c), frames[used].position);
			frames[used].rotation[0] -= *(float*) (obj + 0x84);
			frames[used].rotation[1] -= *(float*) (obj + 0x88);
			frames[used].rotation[2] -= *(float*) (obj + 0x8c);
			frames[used].position[0] -= *(float*) (obj + 0x4c);
			frames[used].position[1] -= *(float*) (obj + 0x50);
			frames[used].position[2] -= *(float*) (obj + 0x54);
			/* Native413a54 skips the output advance when a waypoint is null. */
			frames[used - 1].duration = stepTicks;
			used++;
		}
	}
	frames[used].duration = 0;
	return d3_CreateObjectAnimation(obj, options, count + 1, frames);
}
#else
#pragma optimize("y", off)

/* ADDRESS: GOLDTL 0x00414fb0 */
/* ADDRESS: GOLDDETL 0x00413560 */
int d3_CreateFlightAnimation(int* obj, int duration, int count, void** list)
{
	FRAME frames[64];
	FLAGS fl;
	int stepTicks;
	int i;
	int cnt;
	void* waypoint;

	{
		int fn;
		char* fp;

		fn = 0x1600;
		fp = (char*) frames;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (fp);
			int fill_len_ = (int) (fn);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, fp          ; edi = destination
			mov ebx, fn          ; ebx = byte count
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
		char* fp;
		int fn;

		fn = 0xc;
		fp = (char*) &fl;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (fp);
			int fill_len_ = (int) (fn);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, fp          ; edi = destination
			mov ebx, fn          ; ebx = byte count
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
	fl.b[1] |= 0x14;
	fl.b[8] |= 2;
	fl.b[1] |= 8;
	stepTicks = duration / count;
	frames[0].rot[0] = 0.0f;
	frames[0].rot[1] = 0.0f;
	frames[0].rot[2] = 0.0f;
	frames[0].pos[0] = 0.0f;
	frames[0].pos[1] = 0.0f;
	frames[0].pos[2] = 0.0f;
	frames[0].type = stepTicks;
	cnt = 1;
	for (i = 0; i < count; i++) {
		waypoint = list[i];
		if (waypoint != 0) {
			d3_TransformPoint(waypoint, (float*) ((char*) waypoint + 0x4c), frames[i + 1].pos);
			frames[i].type = stepTicks;
			cnt++;
			frames[i + 1].rot[0] -= *(float*) ((char*) obj + 0x84);
			frames[i + 1].rot[1] -= *(float*) ((char*) obj + 0x88);
			frames[i + 1].rot[2] -= *(float*) ((char*) obj + 0x8c);
			frames[i + 1].pos[0] -= *(float*) ((char*) obj + 0x4c);
			frames[i + 1].pos[1] -= *(float*) ((char*) obj + 0x50);
			frames[i + 1].pos[2] -= *(float*) ((char*) obj + 0x54);
		}
	}
	frames[cnt].type = 0;
	return d3_CreateObjectAnimation((char*) obj, fl, count + 1, frames);
}
#endif
