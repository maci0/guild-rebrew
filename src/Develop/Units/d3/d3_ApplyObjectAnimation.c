/* clang-format off */
#include <string.h>

#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/vfs/vfs.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* Builds the animation stream name from the object name, loads the stream when
 * it is absent and attaches it, falling back to loading a whole object
 * animation named "<prefix><name>.oam" when no stream context is set. */
/* ADDRESS: GOLD 0x00411960 */
/* ADDRESS: GOLDTL 0x00412f10 */
/* ADDRESS: GOLDDETL 0x00411680 */
/* ADDRESS: GOLDDE 0x00411960 */
int d3_ApplyObjectAnimation(char* obj, char* name, int flags)
{
	D3_ANIMATION_OPTIONS opt;
	char* stream;
	char* anim;
	char buf[0x100];
	char path[0x200];

	if (obj == 0 || name == 0) {
		return 0;
	}
	strcpy(buf, name);
	stream = StripPathAndExt(buf);
	if (d3_FindAnimByName(stream) == 0) {
		d3_LoadAnimStream(name, stream, 0);
	}
	{
		void* dst;
		int len;

		dst = &opt;
		len = sizeof(opt);
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (dst);
			int fill_len_ = (int) (len);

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
			mov edi, dst         ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short FillDone   ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		FillDone:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	if ((flags & 2) != 0) {
		opt.layer |= 0x10;
	}
	if ((flags & 1) != 0) {
		opt.layer &= 0xef;
	}
	if ((flags & 4) != 0) {
		opt.layer |= 2;
	}
	if ((flags & 0x10) != 0) {
		opt.layer |= 8;
	}
	if ((flags & 0x20) != 0) {
		opt.layer |= 4;
	}
	opt.queue = 1;
	if (*(int*) (obj + 0x1ec) != 0) {
		if (d3_AttachAnimationToContext(*(char**) (obj + 0x1ec) + 0xf4, stream, opt) != 0) {
			return 1;
		}
	}
	sprintf(path, "%s%s.oam", (char*) d3_ObjectBasePathDir, name);
	anim = d3_LoadObjectAnim(path, obj, 1);
	if (anim == 0) {
		return 0;
	}
	if ((flags & 2) != 0) {
		*(unsigned char*) (anim + 0x2d) |= 0x10;
	}
	if ((flags & 1) != 0) {
		*(unsigned char*) (anim + 0x2d) &= 0xef;
	}
	if ((flags & 4) != 0) {
		*(unsigned char*) (anim + 0x2d) |= 2;
	}
	if ((flags & 0x10) != 0) {
		*(unsigned char*) (anim + 0x2d) |= 8;
	}
	if ((flags & 0x20) != 0) {
		*(unsigned char*) (anim + 0x2d) |= 4;
	}
	return 1;
}
