#include "Develop/Units/d3/d3_anim.h"
extern char* d3_AnimListHead;
#if defined(REBREW_GOLD)
extern char d3_AnimListSentinel[356];
#include <stdlib.h>
#include <string.h>

/* ADDRESS: GOLD 0x00433f40 */
/* ADDRESS: GOLDDE 0x00433f40 */
char* d3_FindAnimByName(const char* name)
{
	char* node;

	node = d3_AnimListHead;
	while (node != (char*) d3_AnimListSentinel) {
		if (stricmp(name, node) == 0) {
			return node;
		}
		node = *(char**) (node + 0x160);
	}
	return 0;
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_animation.h"

/* ADDRESS: GOLDTL 0x00433ba0 */
/* ADDRESS: GOLDDETL 0x0042d160 */
char* d3_FindAnimByName(const char* name)
{
	char* p;

	for (p = d3_AnimListHead; p != d3_AnimListSentinel; p = *(char**) (p + 0x160)) {
		if (strcmpi(name, p) == 0) {
			return p;
		}
	}
	return 0;
}
#endif

#if defined(REBREW_GOLD)
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>

extern char* d3_AnimListTail;

#define MORPH_MIN(a, b) ((a) < (b) ? (a) : (b))
#define MORPH_MAX(a, b) ((a) > (b) ? (a) : (b))

/* Inferred name; C-only recovery of the native morph transition builder. */
/* ADDRESS: GOLD 0x00433f80 */
/* ADDRESS: GOLDDE 0x00433f80 */
char* d3_CreateMorphAnimation(
	char* source_mesh,
	char* source_attachment_animation,
	char* source_frame,
	char* target_attachment_animation,
	char* target_frame,
	char* target_mesh,
	char* name,
	int transition_ticks
)
{
	char* animation;
	float* points;
	int i;
	int j;
	float min_v[4];
	float max_v[4];
	float range[4];

	animation = 0;
	if (source_frame != 0 && source_mesh != 0 &&
		(target_mesh != 0 || (target_attachment_animation != 0 && target_frame != 0)) && transition_ticks > 1) {
		animation = m_alloc(0x16c, "d3_anim:CreateMorphAnim");
		*(int*) (animation + 0x140) = *(int*) (source_mesh + 0x44);
		*(int*) (animation + 0x148) = 2;
		strcpy(animation, name);

		*(char**) (animation + 0x15c) = m_alloc(*(int*) (animation + 0x148) * 0xc0, "d3_anim:CreateMorphAnimFrame");
		**(int**) (animation + 0x15c) = 0;
		*(int*) (*(int*) (animation + 0x15c) + 4) = transition_ticks * 3;
		*(int*) (*(int*) (animation + 0x15c) + 0x20) = *(int*) (source_frame + 0x20);
		*(int*) (*(int*) (animation + 0x15c) + 0x24) = *(int*) (source_frame + 0x24);
		*(int*) (*(int*) (animation + 0x15c) + 0x28) = *(int*) (source_frame + 0x28);
		*(int*) (*(int*) (animation + 0x15c) + 0x2c) = *(int*) (source_frame + 0x2c);
		*(int*) (*(int*) (animation + 0x15c) + 0x30) = *(int*) (source_frame + 0x30);
		*(int*) (*(int*) (animation + 0x15c) + 0x34) = *(int*) (source_frame + 0x34);
		if (*(int*) (source_frame + 0xbc) != 0) {
			int n;
			char* src;
			char* dst;
			*(char**) (*(int*) (animation + 0x15c) + 0xbc) =
				m_alloc(*(int*) (animation + 0x140) * 0xc, "d3_anim:CreateMorphAnimPoints0");
			n = *(int*) (animation + 0x140) * 0xc;
			src = *(char**) (source_frame + 0xbc);
			dst = *(char**) (*(int*) (animation + 0x15c) + 0xbc);
#ifdef NOASM
			{
				char* copy_dst_ = (char*) dst;
				const char* copy_src_ = (const char*) src;
				int copy_len_ = (int) n;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
			 * destination boundary, then dwords, then the tail. Inputs: edi
			 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
			 * edi. Asm because the original likely used an inline asm copy macro, and
			 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, dst         ; edi = destination
				mov esi, src         ; esi = source
				mov ebx, n           ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L1         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L1:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
			/* clang-format on */
#endif
			*(char**) (*(int*) (animation + 0x15c) + 0x17c) =
				m_alloc(*(int*) (animation + 0x140) * 0xc, "d3_anim:CreateMorphAnimPoints1");
		}
		if (*(int*) (source_frame + 0xb4) != 0) {
			int n;
			char* src;
			char* dst;
			*(char**) (*(int*) (animation + 0x15c) + 0xb4) =
				m_alloc(*(int*) (animation + 0x140) * 3, "d3_anim:CreateMorphAnimWPoints0");
			n = *(int*) (animation + 0x140) * 3;
			src = *(char**) (source_frame + 0xb4);
			dst = *(char**) (*(int*) (animation + 0x15c) + 0xb4);
#ifdef NOASM
			{
				char* copy_dst_ = (char*) dst;
				const char* copy_src_ = (const char*) src;
				int copy_len_ = (int) n;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
			 * destination boundary, then dwords, then the tail. Inputs: edi
			 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
			 * edi. Asm because the original likely used an inline asm copy macro, and
			 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, dst         ; edi = destination
				mov esi, src         ; esi = source
				mov ebx, n           ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L2         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L2:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
			/* clang-format on */
#endif
			*(int*) (*(int*) (animation + 0x15c) + 8) = *(int*) (source_frame + 8);
			*(int*) (*(int*) (animation + 0x15c) + 0xc) = *(int*) (source_frame + 0xc);
			*(int*) (*(int*) (animation + 0x15c) + 0x10) = *(int*) (source_frame + 0x10);
			*(int*) (*(int*) (animation + 0x15c) + 0x14) = *(int*) (source_frame + 0x14);
			*(int*) (*(int*) (animation + 0x15c) + 0x18) = *(int*) (source_frame + 0x18);
			*(int*) (*(int*) (animation + 0x15c) + 0x1c) = *(int*) (source_frame + 0x1c);
			*(char**) (*(int*) (animation + 0x15c) + 0x174) =
				m_alloc(*(int*) (animation + 0x140) * 3, "d3_anim:CreateMorphAnimWPoints1");
		}
		*(int*) (*(int*) (animation + 0x15c) + 0xc0) = transition_ticks;
		*(int*) (*(int*) (animation + 0x15c) + 0xc4) = transition_ticks * 3;
		*(int*) (animation + 0x144) = *(int*) (source_attachment_animation + 0x144);
		for (i = 0; i < *(int*) (animation + 0x144); i++) {
			strcpy(animation + 0x40 + i * 0x40, source_attachment_animation + 0x40 + i * 0x40);
			*(int*) (*(int*) (animation + 0x15c) + 0x54 + i * 0x18) = *(int*) (source_frame + 0x54 + i * 0x18);
			*(int*) (*(int*) (animation + 0x15c) + 0x58 + i * 0x18) = *(int*) (source_frame + 0x58 + i * 0x18);
			*(int*) (*(int*) (animation + 0x15c) + 0x5c + i * 0x18) = *(int*) (source_frame + 0x5c + i * 0x18);
			*(int*) (*(int*) (animation + 0x15c) + 0x60 + i * 0x18) = *(int*) (source_frame + 0x60 + i * 0x18);
			*(int*) (*(int*) (animation + 0x15c) + 0x64 + i * 0x18) = *(int*) (source_frame + 0x64 + i * 0x18);
			*(int*) (*(int*) (animation + 0x15c) + 0x68 + i * 0x18) = *(int*) (source_frame + 0x68 + i * 0x18);
		}
		if (target_mesh != 0) {
			for (i = 0; i < *(int*) (animation + 0x144); i++) {
				for (j = 0; j < 4; j++) {
					if (strcmp(animation + 0x40 + i * 0x40, target_mesh + 0x74 + j * 0x58) == 0) {
						char* anim = animation;
						*(int*) (*(int*) (anim + 0x15c) + 0x114 + i * 0x18) = *(int*) (target_mesh + 0xb4 + j * 0x58);
						*(int*) (*(int*) (anim + 0x15c) + 0x118 + i * 0x18) = *(int*) (target_mesh + 0xb8 + j * 0x58);
						*(int*) (*(int*) (anim + 0x15c) + 0x11c + i * 0x18) = *(int*) (target_mesh + 0xbc + j * 0x58);
						*(int*) (*(int*) (anim + 0x15c) + 0x120 + i * 0x18) = *(int*) (target_mesh + 0xc0 + j * 0x58);
						*(int*) (*(int*) (anim + 0x15c) + 0x124 + i * 0x18) = *(int*) (target_mesh + 0xc4 + j * 0x58);
						*(int*) (*(int*) (anim + 0x15c) + 0x128 + i * 0x18) = *(int*) (target_mesh + 0xc8 + j * 0x58);
					}
				}
			}
			*(float*) (*(int*) (animation + 0x15c) + 0xe0) =
				*(float*) (target_mesh + 0x50) - *(float*) (source_mesh + 0x50);
			*(float*) (*(int*) (animation + 0x15c) + 0xe4) =
				*(float*) (target_mesh + 0x54) - *(float*) (source_mesh + 0x54);
			*(float*) (*(int*) (animation + 0x15c) + 0xe8) =
				*(float*) (target_mesh + 0x58) - *(float*) (source_mesh + 0x58);
			*(int*) (*(int*) (animation + 0x15c) + 0xe4) = 0;
			*(float*) (*(int*) (animation + 0x15c) + 0xec) =
				*(float*) (target_mesh + 0x5c) - *(float*) (source_mesh + 0x5c);
			*(float*) (*(int*) (animation + 0x15c) + 0xf0) =
				*(float*) (target_mesh + 0x60) - *(float*) (source_mesh + 0x60);
			*(float*) (*(int*) (animation + 0x15c) + 0xf4) =
				*(float*) (target_mesh + 0x64) - *(float*) (source_mesh + 0x64);
			if (*(int*) (source_frame + 0xbc) != 0) {
				for (i = 0; i < *(int*) (animation + 0x140); i++) {
					*(float*) (*(int*) (*(int*) (animation + 0x15c) + 0x17c) + i * 0xc) =
						*(float*) (*(int*) (target_mesh + 0x40) + i * 0x18) -
						*(float*) (*(int*) (source_mesh + 0x40) + i * 0x18);
					*(float*) (*(int*) (*(int*) (animation + 0x15c) + 0x17c) + i * 0xc + 4) =
						*(float*) (*(int*) (target_mesh + 0x40) + i * 0x18 + 4) -
						*(float*) (*(int*) (source_mesh + 0x40) + i * 0x18 + 4);
					*(float*) (*(int*) (*(int*) (animation + 0x15c) + 0x17c) + i * 0xc + 8) =
						*(float*) (*(int*) (target_mesh + 0x40) + i * 0x18 + 8) -
						*(float*) (*(int*) (source_mesh + 0x40) + i * 0x18 + 8);
				}
			}
			if (*(int*) (source_frame + 0xb4) != 0) {
				points = (float*) m_alloc(*(int*) (animation + 0x140) << 4, "d3_anim:CreateMorph(TempWPoints)");
				min_v[0] = 1e10f;
				min_v[1] = 1e10f;
				min_v[2] = 1e10f;
				max_v[0] = -1e10f;
				max_v[1] = -1e10f;
				max_v[2] = -1e10f;
				for (i = 0; i < *(int*) (animation + 0x140); i++) {
					points[i * 4 + 0] = *(float*) (*(int*) (target_mesh + 0x40) + i * 0x18) -
										*(float*) (*(int*) (source_mesh + 0x40) + i * 0x18);
					points[i * 4 + 1] = *(float*) (*(int*) (target_mesh + 0x40) + i * 0x18 + 4) -
										*(float*) (*(int*) (source_mesh + 0x40) + i * 0x18 + 4);
					points[i * 4 + 2] = *(float*) (*(int*) (target_mesh + 0x40) + i * 0x18 + 8) -
										*(float*) (*(int*) (source_mesh + 0x40) + i * 0x18 + 8);
					min_v[0] = MORPH_MIN(min_v[0], points[i * 4 + 0]);
					min_v[1] = MORPH_MIN(min_v[1], points[i * 4 + 1]);
					min_v[2] = MORPH_MIN(min_v[2], points[i * 4 + 2]);
					max_v[0] = MORPH_MAX(max_v[0], points[i * 4 + 0]);
					max_v[1] = MORPH_MAX(max_v[1], points[i * 4 + 1]);
					max_v[2] = MORPH_MAX(max_v[2], points[i * 4 + 2]);
				}
				*(float*) (*(int*) (animation + 0x15c) + 0xc8) = min_v[0];
				*(float*) (*(int*) (animation + 0x15c) + 0xcc) = min_v[1];
				*(float*) (*(int*) (animation + 0x15c) + 0xd0) = min_v[2];
				range[0] = max_v[0] - min_v[0];
				range[1] = max_v[1] - min_v[1];
				range[2] = max_v[2] - min_v[2];
				*(float*) (*(int*) (animation + 0x15c) + 0xd4) = range[0] * 0.003921568859368563f;
				*(float*) (*(int*) (animation + 0x15c) + 0xd8) = range[1] * 0.003921568859368563f;
				*(float*) (*(int*) (animation + 0x15c) + 0xdc) = range[2] * 0.003921568859368563f;
				for (i = 0; i < *(int*) (animation + 0x140); i++) {
					float delta[4];
					float scaled;
					delta[0] = points[i * 4 + 0] - min_v[0];
					delta[1] = points[i * 4 + 1] - min_v[1];
					delta[2] = points[i * 4 + 2] - min_v[2];
					scaled = delta[0] * 255.0f;
					scaled /= range[0];
					*(unsigned char*) (*(int*) (*(int*) (animation + 0x15c) + 0x174) + i * 3) = scaled;
					scaled = delta[1] * 255.0f;
					scaled /= range[1];
					*(unsigned char*) (*(int*) (*(int*) (animation + 0x15c) + 0x174) + i * 3 + 1) = scaled;
					scaled = delta[2] * 255.0f;
					scaled /= range[2];
					*(unsigned char*) (*(int*) (*(int*) (animation + 0x15c) + 0x174) + i * 3 + 2) = scaled;
				}
				m_FreeTracked(points);
			}
		}
		else {
			for (i = 0; i < *(int*) (animation + 0x144); i++) {
				for (j = 0; j < 4; j++) {
					if (strcmp(animation + 0x40 + i * 0x40, target_attachment_animation + 0x40 + j * 0x40) == 0) {
						*(int*) (*(int*) (animation + 0x15c) + 0x114 + i * 0x18) =
							*(int*) (target_frame + 0x54 + j * 0x18);
						*(int*) (*(int*) (animation + 0x15c) + 0x118 + i * 0x18) =
							*(int*) (target_frame + 0x58 + j * 0x18);
						*(int*) (*(int*) (animation + 0x15c) + 0x11c + i * 0x18) =
							*(int*) (target_frame + 0x5c + j * 0x18);
						*(int*) (*(int*) (animation + 0x15c) + 0x120 + i * 0x18) =
							*(int*) (target_frame + 0x60 + j * 0x18);
						*(int*) (*(int*) (animation + 0x15c) + 0x124 + i * 0x18) =
							*(int*) (target_frame + 0x64 + j * 0x18);
						*(int*) (*(int*) (animation + 0x15c) + 0x128 + i * 0x18) =
							*(int*) (target_frame + 0x68 + j * 0x18);
					}
				}
			}
			*(int*) (*(int*) (animation + 0x15c) + 0xe0) = *(int*) (target_frame + 0x20);
			*(int*) (*(int*) (animation + 0x15c) + 0xe4) = *(int*) (target_frame + 0x24);
			*(int*) (*(int*) (animation + 0x15c) + 0xe8) = *(int*) (target_frame + 0x28);
			*(int*) (*(int*) (animation + 0x15c) + 0xec) = *(int*) (target_frame + 0x2c);
			*(int*) (*(int*) (animation + 0x15c) + 0xf0) = *(int*) (target_frame + 0x30);
			*(int*) (*(int*) (animation + 0x15c) + 0xf4) = *(int*) (target_frame + 0x34);
			if (*(int*) (source_frame + 0xbc) != 0) {
				int n;
				char* src;
				char* dst;
				n = *(int*) (animation + 0x140) * 0xc;
				src = *(char**) (target_frame + 0xbc);
				dst = *(char**) (*(int*) (animation + 0x15c) + 0x17c);
#ifdef NOASM
				{
					char* copy_dst_ = (char*) dst;
					const char* copy_src_ = (const char*) src;
					int copy_len_ = (int) n;

					while (copy_len_-- > 0) {
						*copy_dst_++ = *copy_src_++;
					}
				}
#else
				/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
				 * destination boundary, then dwords, then the tail. Inputs: edi
				 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
				 * edi. Asm because the original likely used an inline asm copy macro, and
				 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, dst         ; edi = destination
					mov esi, src         ; esi = source
					mov ebx, n           ; ebx = byte count
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L3         ; too short for the aligned path: do it all bytewise
					rep movsb            ; copy one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep movsd            ; copy four bytes at a time
				L3:
					add ecx, ebx         ; ecx = remaining bytes
					rep movsb            ; copy one byte at a time
				}
				/* clang-format on */
#endif
			}
			if (*(int*) (source_frame + 0xb4) != 0) {
				int n;
				char* src;
				char* dst;
				n = *(int*) (animation + 0x140) * 3;
				src = *(char**) (target_frame + 0xb4);
				dst = *(char**) (*(int*) (animation + 0x15c) + 0x174);
#ifdef NOASM
				{
					char* copy_dst_ = (char*) dst;
					const char* copy_src_ = (const char*) src;
					int copy_len_ = (int) n;

					while (copy_len_-- > 0) {
						*copy_dst_++ = *copy_src_++;
					}
				}
#else
				/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
				 * destination boundary, then dwords, then the tail. Inputs: edi
				 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
				 * edi. Asm because the original likely used an inline asm copy macro, and
				 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, dst         ; edi = destination
					mov esi, src         ; esi = source
					mov ebx, n           ; ebx = byte count
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L4         ; too short for the aligned path: do it all bytewise
					rep movsb            ; copy one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep movsd            ; copy four bytes at a time
				L4:
					add ecx, ebx         ; ecx = remaining bytes
					rep movsb            ; copy one byte at a time
				}
				/* clang-format on */
#endif
				*(int*) (*(int*) (animation + 0x15c) + 0xc8) = *(int*) (target_frame + 8);
				*(int*) (*(int*) (animation + 0x15c) + 0xcc) = *(int*) (target_frame + 0xc);
				*(int*) (*(int*) (animation + 0x15c) + 0xd0) = *(int*) (target_frame + 0x10);
				*(int*) (*(int*) (animation + 0x15c) + 0xd4) = *(int*) (target_frame + 0x14);
				*(int*) (*(int*) (animation + 0x15c) + 0xd8) = *(int*) (target_frame + 0x18);
				*(int*) (*(int*) (animation + 0x15c) + 0xdc) = *(int*) (target_frame + 0x1c);
			}
		}
		((D3_ANIM*) animation)->previous = d3_AnimListTail;
		d3_AnimListTail = animation;
		((D3_ANIM*) animation)->next = d3_AnimListSentinel;
		*(char**) (((D3_ANIM*) animation)->previous + 0x160) = animation;
	}
	return animation;
}

#endif
