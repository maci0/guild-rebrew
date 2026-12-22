#include "Develop/Units/d3/d3_anim.h"
#if defined(REBREW_GOLD)
extern char d3_AnimListSentinel[356];
#include <string.h>

/* ADDRESS: GOLD 0x00433f40 */
/* ADDRESS: GOLDDE 0x00433f40 */
char* d3_FindAnimByName(const char* name)
{
	char* node;

	node = *(char**) 0xfc26e0;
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

/* Inferred name; C-only recovery of the native morph transition builder. */
/* ADDRESS: GOLD 0x00433f80 */
/* ADDRESS: GOLDDE 0x00433f80 */
char* d3_CreateMorphTransition(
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
	char* source_frame_local = source_frame;
	char* animation;
	char* name_cursor_or_delta_buffer;
	int attachment_or_vertex_index;
	int target_attachment_index;
	char copied_character;
	float minx;
	float miny;
	float minz;
	float maxx;
	float maxy;
	float maxz;
	float rx;
	float ry;
	float rz;
	float invx;
	float invy;
	float invz;
	int copy_len;
	char* copy_src;
	char* copy_dst;

	if (source_frame_local == 0 || source_mesh == 0 ||
		(target_mesh == 0 && (target_attachment_animation == 0 || target_frame == 0)) || transition_ticks <= 1) {
		return 0;
	}
	animation = m_alloc(0x16c, "d3_anim:CreateMorphAnim");
	((D3_ANIM*) animation)->vertex_count = *(int*) (source_mesh + 0x44);
	((D3_ANIM*) animation)->frame_count = 2;
	name_cursor_or_delta_buffer = name;
	do {
		copied_character = *name_cursor_or_delta_buffer;
		animation[name_cursor_or_delta_buffer - name] = copied_character;
		name_cursor_or_delta_buffer++;
	} while (copied_character != 0);

	((D3_ANIM*) animation)->frame_data =
		m_alloc(((D3_ANIM*) animation)->frame_count * 0xc0, "d3_anim:CreateMorphAnimFrame");
	*(int*) ((D3_ANIM*) animation)->frame_data = 0;
	*(int*) (((D3_ANIM*) animation)->frame_data + 4) = transition_ticks * 3;
	*(int*) (((D3_ANIM*) animation)->frame_data + 0x20) = *(int*) (source_frame_local + 0x20);
	*(int*) (((D3_ANIM*) animation)->frame_data + 0x24) = *(int*) (source_frame_local + 0x24);
	*(int*) (((D3_ANIM*) animation)->frame_data + 0x28) = *(int*) (source_frame_local + 0x28);
	*(int*) (((D3_ANIM*) animation)->frame_data + 0x2c) = *(int*) (source_frame_local + 0x2c);
	*(int*) (((D3_ANIM*) animation)->frame_data + 0x30) = *(int*) (source_frame_local + 0x30);
	*(int*) (((D3_ANIM*) animation)->frame_data + 0x34) = *(int*) (source_frame_local + 0x34);
	if (*(int*) (source_frame_local + 0xbc) != 0) {
		*(char**) (((D3_ANIM*) animation)->frame_data + 0xbc) =
			m_alloc(((D3_ANIM*) animation)->vertex_count * 0xc, "d3_anim:CreateMorphAnimPoints0");
		copy_src = *(char**) (source_frame_local + 0xbc);
		copy_dst = *(char**) (((D3_ANIM*) animation)->frame_data + 0xbc);
		copy_len = ((D3_ANIM*) animation)->vertex_count * 0xc;
		{
			int n;
			char* src;
			char* dst;
			n = (int) copy_len;
			src = (char*) copy_src;
			dst = (char*) copy_dst;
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
		}
		*(char**) (((D3_ANIM*) animation)->frame_data + 0x17c) =
			m_alloc(((D3_ANIM*) animation)->vertex_count * 0xc, "d3_anim:CreateMorphAnimPoints1");
	}
	if (*(int*) (source_frame_local + 0xb4) != 0) {
		*(char**) (((D3_ANIM*) animation)->frame_data + 0xb4) =
			m_alloc(((D3_ANIM*) animation)->vertex_count * 3, "d3_anim:CreateMorphAnimWPoints0");
		copy_dst = *(char**) (((D3_ANIM*) animation)->frame_data + 0xb4);
		copy_src = *(char**) (source_frame_local + 0xb4);
		copy_len = ((D3_ANIM*) animation)->vertex_count * 3;
		{
			int n;
			char* src;
			char* dst;
			n = (int) copy_len;
			src = (char*) copy_src;
			dst = (char*) copy_dst;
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
		}
		*(int*) (((D3_ANIM*) animation)->frame_data + 8) = *(int*) (source_frame_local + 8);
		*(int*) (((D3_ANIM*) animation)->frame_data + 0xc) = *(int*) (source_frame_local + 0xc);
		*(int*) (((D3_ANIM*) animation)->frame_data + 0x10) = *(int*) (source_frame_local + 0x10);
		*(int*) (((D3_ANIM*) animation)->frame_data + 0x14) = *(int*) (source_frame_local + 0x14);
		*(int*) (((D3_ANIM*) animation)->frame_data + 0x18) = *(int*) (source_frame_local + 0x18);
		*(int*) (((D3_ANIM*) animation)->frame_data + 0x1c) = *(int*) (source_frame_local + 0x1c);
		*(char**) (((D3_ANIM*) animation)->frame_data + 0x174) =
			m_alloc(((D3_ANIM*) animation)->vertex_count * 3, "d3_anim:CreateMorphAnimWPoints1");
	}
	*(int*) (((D3_ANIM*) animation)->frame_data + 0xc0) = transition_ticks;
	*(int*) (((D3_ANIM*) animation)->frame_data + 0xc4) = transition_ticks * 3;
	((D3_ANIM*) animation)->attachment_count = *(int*) (source_attachment_animation + 0x144);
	for (attachment_or_vertex_index = 0; attachment_or_vertex_index < ((D3_ANIM*) animation)->attachment_count;
		 attachment_or_vertex_index++) {
		copy_src = source_attachment_animation + 0x40 + attachment_or_vertex_index * 0x40;
		copy_dst = animation + 0x40 + attachment_or_vertex_index * 0x40;
		do {
			copied_character = *copy_src;
			*copy_dst = copied_character;
			copy_src++;
			copy_dst++;
		} while (copied_character != 0);
		*(int*) (((D3_ANIM*) animation)->frame_data + 0x54 + attachment_or_vertex_index * 0x18) =
			*(int*) (source_frame_local + 0x54 + attachment_or_vertex_index * 0x18);
		*(int*) (((D3_ANIM*) animation)->frame_data + 0x58 + attachment_or_vertex_index * 0x18) =
			*(int*) (source_frame_local + 0x58 + attachment_or_vertex_index * 0x18);
		*(int*) (((D3_ANIM*) animation)->frame_data + 0x5c + attachment_or_vertex_index * 0x18) =
			*(int*) (source_frame_local + 0x5c + attachment_or_vertex_index * 0x18);
		*(int*) (((D3_ANIM*) animation)->frame_data + 0x60 + attachment_or_vertex_index * 0x18) =
			*(int*) (source_frame_local + 0x60 + attachment_or_vertex_index * 0x18);
		*(int*) (((D3_ANIM*) animation)->frame_data + 0x64 + attachment_or_vertex_index * 0x18) =
			*(int*) (source_frame_local + 0x64 + attachment_or_vertex_index * 0x18);
		*(int*) (((D3_ANIM*) animation)->frame_data + 0x68 + attachment_or_vertex_index * 0x18) =
			*(int*) (source_frame_local + 0x68 + attachment_or_vertex_index * 0x18);
	}
	if (target_mesh != 0) {
		for (attachment_or_vertex_index = 0; attachment_or_vertex_index < ((D3_ANIM*) animation)->attachment_count;
			 attachment_or_vertex_index++) {
			for (target_attachment_index = 0; target_attachment_index < 4; target_attachment_index++) {
				if (strcmp(
						animation + 0x40 + attachment_or_vertex_index * 0x40,
						target_mesh + 0x74 + target_attachment_index * 0x58
					) == 0) {
					*(int*) (((D3_ANIM*) animation)->frame_data + 0x114 + attachment_or_vertex_index * 0x18) =
						*(int*) (target_mesh + 0xb4 + target_attachment_index * 0x58);
					*(int*) (((D3_ANIM*) animation)->frame_data + 0x118 + attachment_or_vertex_index * 0x18) =
						*(int*) (target_mesh + 0xb8 + target_attachment_index * 0x58);
					*(int*) (((D3_ANIM*) animation)->frame_data + 0x11c + attachment_or_vertex_index * 0x18) =
						*(int*) (target_mesh + 0xbc + target_attachment_index * 0x58);
					*(int*) (((D3_ANIM*) animation)->frame_data + 0x120 + attachment_or_vertex_index * 0x18) =
						*(int*) (target_mesh + 0xc0 + target_attachment_index * 0x58);
					*(int*) (((D3_ANIM*) animation)->frame_data + 0x124 + attachment_or_vertex_index * 0x18) =
						*(int*) (target_mesh + 0xc4 + target_attachment_index * 0x58);
					*(int*) (((D3_ANIM*) animation)->frame_data + 0x128 + attachment_or_vertex_index * 0x18) =
						*(int*) (target_mesh + 0xc8 + target_attachment_index * 0x58);
				}
			}
		}
		*(float*) (((D3_ANIM*) animation)->frame_data + 0xe0) =
			*(float*) (target_mesh + 0x50) - *(float*) (source_mesh + 0x50);
		*(float*) (((D3_ANIM*) animation)->frame_data + 0xe4) =
			*(float*) (target_mesh + 0x54) - *(float*) (source_mesh + 0x54);
		*(float*) (((D3_ANIM*) animation)->frame_data + 0xe8) =
			*(float*) (target_mesh + 0x58) - *(float*) (source_mesh + 0x58);
		*(int*) (((D3_ANIM*) animation)->frame_data + 0xe4) = 0;
		*(float*) (((D3_ANIM*) animation)->frame_data + 0xec) =
			*(float*) (target_mesh + 0x5c) - *(float*) (source_mesh + 0x5c);
		*(float*) (((D3_ANIM*) animation)->frame_data + 0xf0) =
			*(float*) (target_mesh + 0x60) - *(float*) (source_mesh + 0x60);
		*(float*) (((D3_ANIM*) animation)->frame_data + 0xf4) =
			*(float*) (target_mesh + 0x64) - *(float*) (source_mesh + 0x64);
		if (*(int*) (source_frame_local + 0xbc) != 0) {
			for (attachment_or_vertex_index = 0; attachment_or_vertex_index < ((D3_ANIM*) animation)->vertex_count;
				 attachment_or_vertex_index++) {
				*(float*) (*(int*) (((D3_ANIM*) animation)->frame_data + 0x17c) + attachment_or_vertex_index * 0xc) =
					*(float*) (*(int*) (target_mesh + 0x40) + attachment_or_vertex_index * 0xc) -
					*(float*) (*(int*) (source_mesh + 0x40) + attachment_or_vertex_index * 0xc);
				*(float*) (*(int*) (((D3_ANIM*) animation)->frame_data + 0x17c) + attachment_or_vertex_index * 0xc +
						   4) = *(float*) (*(int*) (target_mesh + 0x40) + attachment_or_vertex_index * 0xc + 4) -
								*(float*) (*(int*) (source_mesh + 0x40) + attachment_or_vertex_index * 0xc + 4);
				*(float*) (*(int*) (((D3_ANIM*) animation)->frame_data + 0x17c) + attachment_or_vertex_index * 0xc +
						   8) = *(float*) (*(int*) (target_mesh + 0x40) + attachment_or_vertex_index * 0xc + 8) -
								*(float*) (*(int*) (source_mesh + 0x40) + attachment_or_vertex_index * 0xc + 8);
			}
		}
		if (*(int*) (source_frame_local + 0xb4) != 0) {
			name_cursor_or_delta_buffer =
				m_alloc(((D3_ANIM*) animation)->vertex_count << 4, "d3_anim:CreateMorph(TempWPoints)");
			minx = 1e10f;
			miny = 1e10f;
			minz = 1e10f;
			maxx = -1e10f;
			maxy = -1e10f;
			maxz = -1e10f;
			for (attachment_or_vertex_index = 0; attachment_or_vertex_index < ((D3_ANIM*) animation)->vertex_count;
				 attachment_or_vertex_index++) {
				*(float*) (name_cursor_or_delta_buffer + attachment_or_vertex_index * 0x10) =
					*(float*) (*(int*) (target_mesh + 0x40) + attachment_or_vertex_index * 0xc) -
					*(float*) (*(int*) (source_mesh + 0x40) + attachment_or_vertex_index * 0xc);
				*(float*) (name_cursor_or_delta_buffer + attachment_or_vertex_index * 0x10 + 4) =
					*(float*) (*(int*) (target_mesh + 0x40) + attachment_or_vertex_index * 0xc + 4) -
					*(float*) (*(int*) (source_mesh + 0x40) + attachment_or_vertex_index * 0xc + 4);
				*(float*) (name_cursor_or_delta_buffer + attachment_or_vertex_index * 0x10 + 8) =
					*(float*) (*(int*) (target_mesh + 0x40) + attachment_or_vertex_index * 0xc + 8) -
					*(float*) (*(int*) (source_mesh + 0x40) + attachment_or_vertex_index * 0xc + 8);
				if (!(*(float*) (name_cursor_or_delta_buffer + attachment_or_vertex_index * 0x10) > minx)) {
					minx = *(float*) (name_cursor_or_delta_buffer + attachment_or_vertex_index * 0x10);
				}
				if (!(*(float*) (name_cursor_or_delta_buffer + attachment_or_vertex_index * 0x10 + 4) > miny)) {
					miny = *(float*) (name_cursor_or_delta_buffer + attachment_or_vertex_index * 0x10 + 4);
				}
				if (!(minz < *(float*) (name_cursor_or_delta_buffer + attachment_or_vertex_index * 0x10 + 8))) {
					minz = *(float*) (name_cursor_or_delta_buffer + attachment_or_vertex_index * 0x10 + 8);
				}
				if (!(*(float*) (name_cursor_or_delta_buffer + attachment_or_vertex_index * 0x10) < maxx)) {
					maxx = *(float*) (name_cursor_or_delta_buffer + attachment_or_vertex_index * 0x10);
				}
				if (!(*(float*) (name_cursor_or_delta_buffer + attachment_or_vertex_index * 0x10 + 4) < maxy)) {
					maxy = *(float*) (name_cursor_or_delta_buffer + attachment_or_vertex_index * 0x10 + 4);
				}
				if (!(maxz > *(float*) (name_cursor_or_delta_buffer + attachment_or_vertex_index * 0x10 + 8))) {
					maxz = *(float*) (name_cursor_or_delta_buffer + attachment_or_vertex_index * 0x10 + 8);
				}
			}
			*(float*) (((D3_ANIM*) animation)->frame_data + 0xc8) = minx;
			*(float*) (((D3_ANIM*) animation)->frame_data + 0xcc) = miny;
			*(float*) (((D3_ANIM*) animation)->frame_data + 0xd0) = minz;
			rx = maxx - minx;
			ry = maxy - miny;
			rz = maxz - minz;
			*(float*) (((D3_ANIM*) animation)->frame_data + 0xd4) = rx * 0.003921568859368563f;
			*(float*) (((D3_ANIM*) animation)->frame_data + 0xd8) = ry * 0.003921568859368563f;
			*(float*) (((D3_ANIM*) animation)->frame_data + 0xdc) = rz * 0.003921568859368563f;
			for (attachment_or_vertex_index = 0; attachment_or_vertex_index < ((D3_ANIM*) animation)->vertex_count;
				 attachment_or_vertex_index++) {
				invx = 1.0f / rx;
				invy = 1.0f / ry;
				invz = 1.0f / rz;
				*(unsigned char*) (*(int*) (((D3_ANIM*) animation)->frame_data + 0x174) +
								   attachment_or_vertex_index * 3) =
					((*(float*) (name_cursor_or_delta_buffer + attachment_or_vertex_index * 0x10) - minx) * 255.0f) *
					invx;
				*(unsigned char*) (*(int*) (((D3_ANIM*) animation)->frame_data + 0x174) +
								   attachment_or_vertex_index * 3 + 1) =
					((*(float*) (name_cursor_or_delta_buffer + attachment_or_vertex_index * 0x10 + 4) - miny) *
					 255.0f) *
					invy;
				*(unsigned char*) (*(int*) (((D3_ANIM*) animation)->frame_data + 0x174) +
								   attachment_or_vertex_index * 3 + 2) =
					((*(float*) (name_cursor_or_delta_buffer + attachment_or_vertex_index * 0x10 + 8) - minz) *
					 255.0f) *
					invz;
			}
			m_FreeTracked(name_cursor_or_delta_buffer);
		}
	}
	else {
		for (attachment_or_vertex_index = 0; attachment_or_vertex_index < ((D3_ANIM*) animation)->attachment_count;
			 attachment_or_vertex_index++) {
			for (target_attachment_index = 0; target_attachment_index < 4; target_attachment_index++) {
				if (strcmp(
						animation + 0x40 + attachment_or_vertex_index * 0x40,
						target_attachment_animation + 0x40 + target_attachment_index * 0x40
					) == 0) {
					*(int*) (((D3_ANIM*) animation)->frame_data + 0x114 + attachment_or_vertex_index * 0x18) =
						*(int*) (target_frame + 0x54 + target_attachment_index * 0x18);
					*(int*) (((D3_ANIM*) animation)->frame_data + 0x118 + attachment_or_vertex_index * 0x18) =
						*(int*) (target_frame + 0x58 + target_attachment_index * 0x18);
					*(int*) (((D3_ANIM*) animation)->frame_data + 0x11c + attachment_or_vertex_index * 0x18) =
						*(int*) (target_frame + 0x5c + target_attachment_index * 0x18);
					*(int*) (((D3_ANIM*) animation)->frame_data + 0x120 + attachment_or_vertex_index * 0x18) =
						*(int*) (target_frame + 0x60 + target_attachment_index * 0x18);
					*(int*) (((D3_ANIM*) animation)->frame_data + 0x124 + attachment_or_vertex_index * 0x18) =
						*(int*) (target_frame + 0x64 + target_attachment_index * 0x18);
					*(int*) (((D3_ANIM*) animation)->frame_data + 0x128 + attachment_or_vertex_index * 0x18) =
						*(int*) (target_frame + 0x68 + target_attachment_index * 0x18);
				}
			}
		}
		*(int*) (((D3_ANIM*) animation)->frame_data + 0xe0) = *(int*) (target_frame + 0x20);
		*(int*) (((D3_ANIM*) animation)->frame_data + 0xe4) = *(int*) (target_frame + 0x24);
		*(int*) (((D3_ANIM*) animation)->frame_data + 0xe8) = *(int*) (target_frame + 0x28);
		*(int*) (((D3_ANIM*) animation)->frame_data + 0xec) = *(int*) (target_frame + 0x2c);
		*(int*) (((D3_ANIM*) animation)->frame_data + 0xf0) = *(int*) (target_frame + 0x30);
		*(int*) (((D3_ANIM*) animation)->frame_data + 0xf4) = *(int*) (target_frame + 0x34);
		if (*(int*) (source_frame_local + 0xbc) != 0) {
			copy_dst = *(char**) (((D3_ANIM*) animation)->frame_data + 0x17c);
			copy_src = *(char**) (target_frame + 0xbc);
			copy_len = ((D3_ANIM*) animation)->vertex_count * 0xc;
			{
				int n;
				char* src;
				char* dst;
				n = (int) copy_len;
				src = (char*) copy_src;
				dst = (char*) copy_dst;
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
		}
		if (*(int*) (source_frame_local + 0xb4) != 0) {
			copy_dst = *(char**) (((D3_ANIM*) animation)->frame_data + 0x174);
			copy_src = *(char**) (target_frame + 0xb4);
			copy_len = ((D3_ANIM*) animation)->vertex_count * 3;
			{
				int n;
				char* src;
				char* dst;
				n = (int) copy_len;
				src = (char*) copy_src;
				dst = (char*) copy_dst;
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
			}
			*(int*) (((D3_ANIM*) animation)->frame_data + 0xc8) = *(int*) (target_frame + 8);
			*(int*) (((D3_ANIM*) animation)->frame_data + 0xcc) = *(int*) (target_frame + 0xc);
			*(int*) (((D3_ANIM*) animation)->frame_data + 0xd0) = *(int*) (target_frame + 0x10);
			*(int*) (((D3_ANIM*) animation)->frame_data + 0xd4) = *(int*) (target_frame + 0x14);
			*(int*) (((D3_ANIM*) animation)->frame_data + 0xd8) = *(int*) (target_frame + 0x18);
			*(int*) (((D3_ANIM*) animation)->frame_data + 0xdc) = *(int*) (target_frame + 0x1c);
		}
	}
	((D3_ANIM*) animation)->previous = d3_AnimListTail;
	d3_AnimListTail = animation;
	((D3_ANIM*) animation)->next = d3_AnimListSentinel;
	*(char**) (((D3_ANIM*) animation)->previous + 0x160) = animation;
	return animation;
}

#endif
