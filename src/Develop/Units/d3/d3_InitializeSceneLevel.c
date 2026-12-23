/* clang-format off */
#include <string.h>
#include "Develop/Units/d3/d3_universe_view_gold.h"
#include "Develop/Units/d3/d3_object.h"
extern char d3_SceneRenderListHeadSentinel[788];
extern unsigned char g_633450;
/* clang-format on */
void d3_SetNodePosition(char*, float*);
void d3_SetObjectRotation(char*, float*);

extern char d3_SceneRootSentinel[];
extern char d3_SceneRenderListTailSentinel[];
/* Inferred Gold level initialization; object and effect lists start at
 * sentinels. */
/* ADDRESS: GOLD 0x004475f0 */
/* ADDRESS: GOLDDE 0x004475f0 */
char d3_InitializeSceneLevel(D3_UNIVERSE_VIEW_GOLD* level)
{
	char *slot, *camera, *dst;
	char* src;
	int n;
	int i;
	char flags, glow;
	if (!level || level->f_80 || level->f_a4) {
		return 0;
	}
	camera = d3_SpawnObject(3, "MegaCam");
	*(char**) (((char*) level) + 0x8c) = 0;
	*(char**) (((char*) level) + 0x90) = 0;
	*(char**) (((char*) level) + 0x94) = (char*) 0xc3800000;
	d3_SetNodePosition(camera, (float*) (((char*) level) + 0x8c));
	*(char**) (((char*) level) + 0x9c) = 0;
	*(char**) (((char*) level) + 0x98) = 0;
	*(char**) (((char*) level) + 0xa0) = 0;
	d3_SetObjectRotation(camera, (float*) (((char*) level) + 0x98));
	flags = camera[0x210];
	*(char**) (camera + 0x208) = (char*) level;
	*(void**) (camera + 0x1f0) = ((void*) d3_SceneRootSentinel);
	*(void**) (camera + 0x1f4) = (void*) &d3_SceneObjectHeadSentinel;
	camera[0x210] = flags | 3;
	level->f_80 = level->f_84 = level->f_88 = camera;
	level->f_a4 = ((void*) d3_SceneRenderListTailSentinel);
	level->f_a8 = (void*) d3_SceneRenderListHeadSentinel;
	glow = *(char*) &g_633450;
	level->f_3d8 = 0;
	level->f_3dc = glow;
	*(int*) (((char*) level) + 0xbc) = 0x43480000;
	*(int*) (((char*) level) + 0xc0) = 0x43480000;
	*(int*) (((char*) level) + 0xc4) = 0x43480000;
	level->f_ac = 0;
	level->f_b8 = 0;
	level->f_b4 = 0;
	level->f_b0 = 0;
	level->f_c8 = 0;
	level->f_cc = 0;
	level->f_d0 = 0;
	level->f_d4 = 0;
	level->f_dc = 0;
	level->f_d8 = 0;
	slot = ((char*) level) + 0xe4;
	for (i = 0; i < 6; ++i) {
		*(int*) (slot - 4) = *(int*) (((char*) level) + 0xd4);
		*(int*) slot = *(int*) (((char*) level) + 0xd8);
		*(int*) (slot + 4) = *(int*) (((char*) level) + 0xdc);
		slot += 12;
	}
	n = 0x48;
	src = ((char*) level) + 0xe0;
	slot = ((char*) level) + 0x12c;
	for (i = 0; i < 7; ++i) {
		*(int*) (slot - 4) = *(int*) (((char*) level) + 0xbc);
		*(int*) slot = *(int*) (((char*) level) + 0xc0);
		*(int*) (slot + 4) = *(int*) (((char*) level) + 0xc4);
		*(int*) (slot + 8) = *(int*) (((char*) level) + 0xc8);
		*(int*) (slot + 0xc) = *(int*) (((char*) level) + 0xcc);
		*(int*) (slot + 0x10) = *(int*) (((char*) level) + 0xd0);
		dst = slot + 0x14;
		{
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
		slot += 0x60;
	}
	level->f_3cc = 4;
	level->f_3d0 = 15;
	return 1;
}
