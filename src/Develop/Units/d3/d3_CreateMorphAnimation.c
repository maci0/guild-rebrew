#include <string.h>

#pragma intrinsic(memcpy, strcpy, strcmp)

char* m_alloc(unsigned int size, char* file);
void m_FreeTracked(void* p);
int _ftol(void);

extern char* d3_AnimListTail;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_d3_anim_CreateMorph_TempWPoints[33];
extern char str_d3_anim_CreateMorphAnim[24];
extern char str_d3_anim_CreateMorphAnimFrame[29];
extern char str_d3_anim_CreateMorphAnimPoints0[31];
extern char str_d3_anim_CreateMorphAnimPoints1[31];
extern char str_d3_anim_CreateMorphAnimWPoints0[32];
extern char str_d3_anim_CreateMorphAnimWPoints1[32];

/* The reference frame keeps EBP; /O2 /Gd omits the frame pointer, so restore
 * it here instead of overriding the locked CFLAGS. */
#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x00433be0 */
/* ADDRESS: GOLDDETL 0x0042d1a0 */
char* d3_CreateMorphAnimation(
	char* source_model,
	char* source_animation,
	char* source_frame,
	char* target_animation,
	char* target_frame,
	char* target_model,
	char* name,
	int end_frame
)
{
	char* p;
	float* points;
	int i;
	int j;
	struct {
		float x, y, z, w;
	} bounds_min;
	struct {
		float x, y, z, w;
	} bounds_max;
	struct {
		float x, y, z, w;
	} size;

	p = 0;
	if (source_frame != 0 && source_model != 0 && (target_model != 0 || (target_animation != 0 && target_frame != 0)) &&
		end_frame > 1) {
		p = m_alloc(0x16c, str_d3_anim_CreateMorphAnim);
		*(int*) (p + 0x140) = *(int*) (source_model + 0x44);
		*(int*) (p + 0x148) = 2;
		strcpy(p, name);

		*(char**) (p + 0x15c) = m_alloc(*(int*) (p + 0x148) * 0xc0, str_d3_anim_CreateMorphAnimFrame);
		**(int**) (p + 0x15c) = 0;
		*(int*) (*(int*) (p + 0x15c) + 4) = end_frame * 3;
		*(int*) (*(int*) (p + 0x15c) + 0x20) = *(int*) (source_frame + 0x20);
		*(int*) (*(int*) (p + 0x15c) + 0x24) = *(int*) (source_frame + 0x24);
		*(int*) (*(int*) (p + 0x15c) + 0x28) = *(int*) (source_frame + 0x28);
		*(int*) (*(int*) (p + 0x15c) + 0x2c) = *(int*) (source_frame + 0x2c);
		*(int*) (*(int*) (p + 0x15c) + 0x30) = *(int*) (source_frame + 0x30);
		*(int*) (*(int*) (p + 0x15c) + 0x34) = *(int*) (source_frame + 0x34);
		if (*(int*) (source_frame + 0xbc) != 0) {
			int copy_len;
			char* copy_src;
			char* copy_dst;
			*(char**) (*(int*) (p + 0x15c) + 0xbc) =
				m_alloc(*(int*) (p + 0x140) * 0xc, str_d3_anim_CreateMorphAnimPoints0);
			copy_len = *(int*) (p + 0x140) * 0xc;
			copy_src = *(char**) (source_frame + 0xbc);
			copy_dst = *(char**) (*(int*) (p + 0x15c) + 0xbc);
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (copy_dst);
				const char* copy_src_ = (const char*) (copy_src);
				int copy_len_ = (int) (copy_len);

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
			mov edi, copy_dst     ; edi = destination
			mov esi, copy_src     ; esi = source
			mov ebx, copy_len     ; ebx = byte count
			lea ecx, [edi+edi*2]  ; ecx = 3 * destination
			and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx          ; bytes left after the head
			jle short copy_done_1 ; too short for the aligned path: do it all bytewise
			rep movsb             ; copy one byte at a time
			mov ecx, ebx          ; ecx = bytes after the head
			and ebx, 3            ; ebx = tail bytes
			shr ecx, 2            ; ecx = whole dwords
			rep movsd             ; copy four bytes at a time
		copy_done_1:
			add ecx, ebx          ; ecx = remaining bytes
			rep movsb             ; copy one byte at a time
		}
		/* clang-format on */
#endif
			*(char**) (*(int*) (p + 0x15c) + 0x17c) =
				m_alloc(*(int*) (p + 0x140) * 0xc, str_d3_anim_CreateMorphAnimPoints1);
		}
		if (*(int*) (source_frame + 0xb4) != 0) {
			int copy_len;
			char* copy_src;
			char* copy_dst;
			*(char**) (*(int*) (p + 0x15c) + 0xb4) =
				m_alloc(*(int*) (p + 0x140) * 3, str_d3_anim_CreateMorphAnimWPoints0);
			copy_len = *(int*) (p + 0x140) * 3;
			copy_src = *(char**) (source_frame + 0xb4);
			copy_dst = *(char**) (*(int*) (p + 0x15c) + 0xb4);
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (copy_dst);
				const char* copy_src_ = (const char*) (copy_src);
				int copy_len_ = (int) (copy_len);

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
			mov edi, copy_dst     ; edi = destination
			mov esi, copy_src     ; esi = source
			mov ebx, copy_len     ; ebx = byte count
			lea ecx, [edi+edi*2]  ; ecx = 3 * destination
			and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx          ; bytes left after the head
			jle short copy_done_2 ; too short for the aligned path: do it all bytewise
			rep movsb             ; copy one byte at a time
			mov ecx, ebx          ; ecx = bytes after the head
			and ebx, 3            ; ebx = tail bytes
			shr ecx, 2            ; ecx = whole dwords
			rep movsd             ; copy four bytes at a time
		copy_done_2:
			add ecx, ebx          ; ecx = remaining bytes
			rep movsb             ; copy one byte at a time
		}
		/* clang-format on */
#endif
			*(int*) (*(int*) (p + 0x15c) + 8) = *(int*) (source_frame + 8);
			*(int*) (*(int*) (p + 0x15c) + 0xc) = *(int*) (source_frame + 0xc);
			*(int*) (*(int*) (p + 0x15c) + 0x10) = *(int*) (source_frame + 0x10);
			*(int*) (*(int*) (p + 0x15c) + 0x14) = *(int*) (source_frame + 0x14);
			*(int*) (*(int*) (p + 0x15c) + 0x18) = *(int*) (source_frame + 0x18);
			*(int*) (*(int*) (p + 0x15c) + 0x1c) = *(int*) (source_frame + 0x1c);
			*(char**) (*(int*) (p + 0x15c) + 0x174) =
				m_alloc(*(int*) (p + 0x140) * 3, str_d3_anim_CreateMorphAnimWPoints1);
		}
		*(int*) (*(int*) (p + 0x15c) + 0xc0) = end_frame;
		*(int*) (*(int*) (p + 0x15c) + 0xc4) = end_frame * 3;
		*(int*) (p + 0x144) = *(int*) (source_animation + 0x144);
		for (i = 0; i < *(int*) (p + 0x144); i++) {
			strcpy(p + 0x40 + i * 0x40, source_animation + 0x40 + i * 0x40);
			*(int*) (*(int*) (p + 0x15c) + 0x54 + i * 0x18) = *(int*) (source_frame + 0x54 + i * 0x18);
			*(int*) (*(int*) (p + 0x15c) + 0x58 + i * 0x18) = *(int*) (source_frame + 0x58 + i * 0x18);
			*(int*) (*(int*) (p + 0x15c) + 0x5c + i * 0x18) = *(int*) (source_frame + 0x5c + i * 0x18);
			*(int*) (*(int*) (p + 0x15c) + 0x60 + i * 0x18) = *(int*) (source_frame + 0x60 + i * 0x18);
			*(int*) (*(int*) (p + 0x15c) + 0x64 + i * 0x18) = *(int*) (source_frame + 0x64 + i * 0x18);
			*(int*) (*(int*) (p + 0x15c) + 0x68 + i * 0x18) = *(int*) (source_frame + 0x68 + i * 0x18);
		}
		if (target_model != 0) {
			for (i = 0; i < *(int*) (p + 0x144); i++) {
				for (j = 0; j < 4; j++) {
					if (strcmp(p + 0x40 + i * 0x40, target_model + 0x74 + j * 0x58) == 0) {
						char* anim = p;
						*(int*) (*(int*) (anim + 0x15c) + 0x114 + i * 0x18) = *(int*) (target_model + 0xb4 + j * 0x58);
						*(int*) (*(int*) (anim + 0x15c) + 0x118 + i * 0x18) = *(int*) (target_model + 0xb8 + j * 0x58);
						*(int*) (*(int*) (anim + 0x15c) + 0x11c + i * 0x18) = *(int*) (target_model + 0xbc + j * 0x58);
						*(int*) (*(int*) (anim + 0x15c) + 0x120 + i * 0x18) = *(int*) (target_model + 0xc0 + j * 0x58);
						*(int*) (*(int*) (anim + 0x15c) + 0x124 + i * 0x18) = *(int*) (target_model + 0xc4 + j * 0x58);
						*(int*) (*(int*) (anim + 0x15c) + 0x128 + i * 0x18) = *(int*) (target_model + 0xc8 + j * 0x58);
					}
				}
			}
			*(float*) (*(int*) (p + 0x15c) + 0xe0) = *(float*) (target_model + 0x50) - *(float*) (source_model + 0x50);
			*(float*) (*(int*) (p + 0x15c) + 0xe4) = *(float*) (target_model + 0x54) - *(float*) (source_model + 0x54);
			*(float*) (*(int*) (p + 0x15c) + 0xe8) = *(float*) (target_model + 0x58) - *(float*) (source_model + 0x58);
			*(int*) (*(int*) (p + 0x15c) + 0xe4) = 0;
			*(float*) (*(int*) (p + 0x15c) + 0xec) = *(float*) (target_model + 0x5c) - *(float*) (source_model + 0x5c);
			*(float*) (*(int*) (p + 0x15c) + 0xf0) = *(float*) (target_model + 0x60) - *(float*) (source_model + 0x60);
			*(float*) (*(int*) (p + 0x15c) + 0xf4) = *(float*) (target_model + 0x64) - *(float*) (source_model + 0x64);
			if (*(int*) (source_frame + 0xbc) != 0) {
				for (i = 0; i < *(int*) (p + 0x140); i++) {
					*(float*) (*(int*) (*(int*) (p + 0x15c) + 0x17c) + i * 0xc) =
						*(float*) (*(int*) (target_model + 0x27c) + i * 0xc) -
						*(float*) (*(int*) (source_model + 0x27c) + i * 0xc);
					*(float*) (*(int*) (*(int*) (p + 0x15c) + 0x17c) + i * 0xc + 4) =
						*(float*) (*(int*) (target_model + 0x27c) + i * 0xc + 4) -
						*(float*) (*(int*) (source_model + 0x27c) + i * 0xc + 4);
					*(float*) (*(int*) (*(int*) (p + 0x15c) + 0x17c) + i * 0xc + 8) =
						*(float*) (*(int*) (target_model + 0x27c) + i * 0xc + 8) -
						*(float*) (*(int*) (source_model + 0x27c) + i * 0xc + 8);
				}
			}
			if (*(int*) (source_frame + 0xb4) != 0) {
				points = (float*) m_alloc(*(int*) (p + 0x140) << 4, str_d3_anim_CreateMorph_TempWPoints);
				bounds_min.x = 1e10f;
				bounds_min.y = 1e10f;
				bounds_min.z = 1e10f;
				bounds_max.x = -1e10f;
				bounds_max.y = -1e10f;
				bounds_max.z = -1e10f;
				for (i = 0; i < *(int*) (p + 0x140); i++) {
					points[i * 4 + 0] = *(float*) (*(int*) (target_model + 0x27c) + i * 0xc) -
										*(float*) (*(int*) (source_model + 0x27c) + i * 0xc);
					points[i * 4 + 1] = *(float*) (*(int*) (target_model + 0x27c) + i * 0xc + 4) -
										*(float*) (*(int*) (source_model + 0x27c) + i * 0xc + 4);
					points[i * 4 + 2] = *(float*) (*(int*) (target_model + 0x27c) + i * 0xc + 8) -
										*(float*) (*(int*) (source_model + 0x27c) + i * 0xc + 8);
					if (!(points[i * 4 + 0] > bounds_min.x)) {
						bounds_min.x = (i, points[i * 4 + 0]);
					}
					if (!(points[i * 4 + 1] > bounds_min.y)) {
						bounds_min.y = (i, points[i * 4 + 1]);
					}
					bounds_min.z = bounds_min.z < points[i * 4 + 2] ? bounds_min.z : points[i * 4 + 2];
					if (!(points[i * 4 + 0] < bounds_max.x)) {
						bounds_max.x = (i, points[i * 4 + 0]);
					}
					if (!(points[i * 4 + 1] < bounds_max.y)) {
						bounds_max.y = (i, points[i * 4 + 1]);
					}
					bounds_max.z = bounds_max.z > points[i * 4 + 2] ? bounds_max.z : points[i * 4 + 2];
				}
				*(float*) (*(int*) (p + 0x15c) + 0xc8) = bounds_min.x;
				*(float*) (*(int*) (p + 0x15c) + 0xcc) = bounds_min.y;
				*(float*) (*(int*) (p + 0x15c) + 0xd0) = bounds_min.z;
				size.x = bounds_max.x - bounds_min.x;
				size.y = bounds_max.y - bounds_min.y;
				size.z = bounds_max.z - bounds_min.z;
				*(float*) (*(int*) (p + 0x15c) + 0xd4) = size.x * 0.003921568859368563f;
				*(float*) (*(int*) (p + 0x15c) + 0xd8) = size.y * 0.003921568859368563f;
				*(float*) (*(int*) (p + 0x15c) + 0xdc) = size.z * 0.003921568859368563f;
				for (i = 0; i < *(int*) (p + 0x140); i++) {
					struct {
						float x, y, z, w;
					} delta;
					delta.x = points[i * 4 + 0] - bounds_min.x;
					delta.y = points[i * 4 + 1] - bounds_min.y;
					delta.z = points[i * 4 + 2] - bounds_min.z;
					*(unsigned char*) (*(int*) (*(int*) (p + 0x15c) + 0x174) + i * 3) =
						((float) (delta.x * 255.0f) / size.x);
					*(unsigned char*) (*(int*) (*(int*) (p + 0x15c) + 0x174) + i * 3 + 1) =
						((float) (delta.y * 255.0f) / size.y);
					*(unsigned char*) (*(int*) (*(int*) (p + 0x15c) + 0x174) + i * 3 + 2) =
						((float) (delta.z * 255.0f) / size.z);
				}
				m_FreeTracked(points);
			}
		}
		else {
			for (i = 0; i < *(int*) (p + 0x144); i++) {
				for (j = 0; j < 4; j++) {
					if (strcmp(p + 0x40 + i * 0x40, target_animation + 0x40 + j * 0x40) == 0) {
						*(int*) (*(int*) (p + 0x15c) + 0x114 + i * 0x18) = *(int*) (target_frame + 0x54 + j * 0x18);
						*(int*) (*(int*) (p + 0x15c) + 0x118 + i * 0x18) = *(int*) (target_frame + 0x58 + j * 0x18);
						*(int*) (*(int*) (p + 0x15c) + 0x11c + i * 0x18) = *(int*) (target_frame + 0x5c + j * 0x18);
						*(int*) (*(int*) (p + 0x15c) + 0x120 + i * 0x18) = *(int*) (target_frame + 0x60 + j * 0x18);
						*(int*) (*(int*) (p + 0x15c) + 0x124 + i * 0x18) = *(int*) (target_frame + 0x64 + j * 0x18);
						*(int*) (*(int*) (p + 0x15c) + 0x128 + i * 0x18) = *(int*) (target_frame + 0x68 + j * 0x18);
					}
				}
			}
			*(int*) (*(int*) (p + 0x15c) + 0xe0) = *(int*) (target_frame + 0x20);
			*(int*) (*(int*) (p + 0x15c) + 0xe4) = *(int*) (target_frame + 0x24);
			*(int*) (*(int*) (p + 0x15c) + 0xe8) = *(int*) (target_frame + 0x28);
			*(int*) (*(int*) (p + 0x15c) + 0xec) = *(int*) (target_frame + 0x2c);
			*(int*) (*(int*) (p + 0x15c) + 0xf0) = *(int*) (target_frame + 0x30);
			*(int*) (*(int*) (p + 0x15c) + 0xf4) = *(int*) (target_frame + 0x34);
			if (*(int*) (source_frame + 0xbc) != 0) {
				int copy_len;
				char* copy_src;
				char* copy_dst;
				copy_len = *(int*) (p + 0x140) * 0xc;
				copy_src = *(char**) (target_frame + 0xbc);
				copy_dst = *(char**) (*(int*) (p + 0x15c) + 0x17c);
#ifdef NOASM
				{
					char* copy_dst_ = (char*) (copy_dst);
					const char* copy_src_ = (const char*) (copy_src);
					int copy_len_ = (int) (copy_len);

					while (copy_len_-- > 0) {
						*copy_dst_++ = *copy_src_++;
					}
				}
#else
				/* Block copy: copy ebx bytes from esi to edi: bytewise up to a
			 * 4-byte destination boundary, then dwords, then the tail. Inputs:
			 * edi destination, esi source, ebx byte count. Clobbers ebx, ecx,
			 * esi and edi; the compiler saves the ebx, esi and edi it sees
			 * used. Asm because the original likely used an inline asm copy
			 * macro, and no MSVC 6 memcpy spelling emits this sequence
			 * (docs/handwritten-asm.md). */
				/* clang-format off */
			__asm {
				mov edi, copy_dst     ; edi = destination
				mov esi, copy_src     ; esi = source
				mov ebx, copy_len     ; ebx = byte count
				lea ecx, [edi+edi*2]  ; ecx = 3 * destination
				and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx          ; bytes left after the head
				jle short copy_done_3 ; too short for the aligned path: do it all bytewise
				rep movsb             ; copy one byte at a time
				mov ecx, ebx          ; ecx = bytes after the head
				and ebx, 3            ; ebx = tail bytes
				shr ecx, 2            ; ecx = whole dwords
				rep movsd             ; copy four bytes at a time
			copy_done_3:
				add ecx, ebx          ; ecx = remaining bytes
				rep movsb             ; copy one byte at a time
			}
			/* clang-format on */
#endif
			}
			if (*(int*) (source_frame + 0xb4) != 0) {
				int copy_len;
				char* copy_src;
				char* copy_dst;
				copy_len = *(int*) (p + 0x140) * 3;
				copy_src = *(char**) (target_frame + 0xb4);
				copy_dst = *(char**) (*(int*) (p + 0x15c) + 0x174);
#ifdef NOASM
				{
					char* copy_dst_ = (char*) (copy_dst);
					const char* copy_src_ = (const char*) (copy_src);
					int copy_len_ = (int) (copy_len);

					while (copy_len_-- > 0) {
						*copy_dst_++ = *copy_src_++;
					}
				}
#else
				/* Block copy: copy ebx bytes from esi to edi: bytewise up to a
			 * 4-byte destination boundary, then dwords, then the tail. Inputs:
			 * edi destination, esi source, ebx byte count. Clobbers ebx, ecx,
			 * esi and edi; the compiler saves the ebx, esi and edi it sees
			 * used. Asm because the original likely used an inline asm copy
			 * macro, and no MSVC 6 memcpy spelling emits this sequence
			 * (docs/handwritten-asm.md). */
				/* clang-format off */
			__asm {
				mov edi, copy_dst     ; edi = destination
				mov esi, copy_src     ; esi = source
				mov ebx, copy_len     ; ebx = byte count
				lea ecx, [edi+edi*2]  ; ecx = 3 * destination
				and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx          ; bytes left after the head
				jle short copy_done_4 ; too short for the aligned path: do it all bytewise
				rep movsb             ; copy one byte at a time
				mov ecx, ebx          ; ecx = bytes after the head
				and ebx, 3            ; ebx = tail bytes
				shr ecx, 2            ; ecx = whole dwords
				rep movsd             ; copy four bytes at a time
			copy_done_4:
				add ecx, ebx          ; ecx = remaining bytes
				rep movsb             ; copy one byte at a time
			}
			/* clang-format on */
#endif
				*(int*) (*(int*) (p + 0x15c) + 0xc8) = *(int*) (target_frame + 8);
				*(int*) (*(int*) (p + 0x15c) + 0xcc) = *(int*) (target_frame + 0xc);
				*(int*) (*(int*) (p + 0x15c) + 0xd0) = *(int*) (target_frame + 0x10);
				*(int*) (*(int*) (p + 0x15c) + 0xd4) = *(int*) (target_frame + 0x14);
				*(int*) (*(int*) (p + 0x15c) + 0xd8) = *(int*) (target_frame + 0x18);
				*(int*) (*(int*) (p + 0x15c) + 0xdc) = *(int*) (target_frame + 0x1c);
			}
		}
		*(char**) (p + 0x164) = d3_AnimListTail;
		d3_AnimListTail = p;
		*(char**) (p + 0x160) = d3_AnimListSentinel;
		*(char**) (*(char**) (p + 0x164) + 0x160) = p;
	}
	return p;
}
#pragma optimize("", on)
