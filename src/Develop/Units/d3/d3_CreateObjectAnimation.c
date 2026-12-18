#include <string.h>
extern volatile int gm_GameTicks;
#include "Develop/Units/d3/d3_animation.h"
extern char str_d3_int_CrObjAnimFrameData[26];
extern char str_d3_int_CreateObjAnim[21];
void d3_FreeObjectAnimation(char* object);
char* m_alloc(unsigned int size, char* file);
int d3_StepAnimFrame(D3_ANIMATION_OPTIONS flags, int v, int lo, int hi, int max);
void d3_BuildAnimSplineTangents(void* a0);

#pragma optimize("y", off)

/* ADDRESS: GOLDTL 0x004339e0 */
/* ADDRESS: GOLDDETL 0x0042cfa0 */
int* d3_CreateObjectAnimation(char* object, D3_ANIMATION_OPTIONS flags, int frameCount, void* srcFrames)
{
	int* animation;
	int* frame_data;
	int last_frame;
	int i;
	int copy_count;

	animation = 0;
	if (*(int*) (object + 0x1d0) != 0) {
		d3_FreeObjectAnimation(object);
	}
	if (*(int*) (object + 0x218) == 4 || *(int*) (object + 0x218) == 3) {
		animation = (int*) m_alloc(0x44, str_d3_int_CreateObjAnim);
		animation[0] = frameCount;
		*(D3_ANIMATION_OPTIONS*) (animation + 0xb) = flags;
		animation[4] = 100;
		animation[0xe] = 0x3f800000;

		animation[0xf] = 0;

		*(unsigned char*) ((char*) animation + 0x2d) = *(unsigned char*) ((char*) animation + 0x2d) & 0xdf;
		*(unsigned char*) ((char*) animation + 0x34) = *(unsigned char*) ((char*) animation + 0x34) & 0xdf | 0x10;
		frame_data = (int*) m_alloc(frameCount * 0x58, str_d3_int_CrObjAnimFrameData);
		animation[0x10] = (int) frame_data;
		copy_count = *animation * 0x58;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (frame_data);
			const char* copy_src_ = (const char*) (srcFrames);
			int copy_len_ = (int) (copy_count);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
			mov edi, frame_data   ; edi = destination
			mov esi, srcFrames    ; esi = source
			mov ebx, copy_count   ; ebx = byte count
			lea ecx, [edi+edi*2]  ; ecx = 3 * destination
			and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx          ; bytes left after the head
			jle short L_copy_tail ; too short for the aligned path: do it all bytewise
			rep movsb             ; copy one byte at a time
			mov ecx, ebx          ; ecx = bytes after the head
			and ebx, 3            ; ebx = tail bytes
			shr ecx, 2            ; ecx = whole dwords
			rep movsd             ; copy four bytes at a time
		L_copy_tail:
			add ecx, ebx          ; ecx = remaining bytes
			rep movsb             ; copy one byte at a time
		}
		/* clang-format on */
#endif
		*(int*) (animation[0x10] - 0x58 + *animation * 0x58) = *(int*) (animation[0x10] + *animation * 0x58 - 0xb0);
		for (i = 0; i < *animation; i++) {
			int* e;

			e = (int*) (animation[0x10] + i * 0x58);
			*e = *e * 3;
		}
		animation[5] = *(int*) (object + 0x4c);
		animation[6] = *(int*) (object + 0x50);
		animation[7] = *(int*) (object + 0x54);
		animation[8] = *(int*) (object + 0x84);
		animation[9] = *(int*) (object + 0x88);
		animation[10] = *(int*) (object + 0x8c);
		if ((*(unsigned char*) ((char*) animation + 0x2d) & 2) != 0) {
			last_frame = *animation - 1;
			animation[1] = last_frame;
			animation[3] = *(int*) (animation[0x10] + last_frame * 0x58) - 1;
			animation[2] =
				d3_StepAnimFrame(*(D3_ANIMATION_OPTIONS*) (animation + 0xb), last_frame, 0, last_frame, last_frame);
		}
		else {
			animation[1] = 0;
			animation[3] = 0;
			animation[2] = 1;
		}
		d3_BuildAnimSplineTangents(animation);
	}
	*(int**) (object + 0x1d0) = animation;
	*(int*) (object + 0x40) = gm_GameTicks;
	return animation;
}
