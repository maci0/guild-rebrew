/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/vfs/txt_text_entries.h"
#include <stdio.h>
#include <string.h>
/* clang-format on */

void io_FormatTextBuffer(int, int, ...);

/* ADDRESS: GOLDTL 0x004b2e20 */
/* ADDRESS: GOLD 0x004b2ce0 */
/* ADDRESS: GOLDDETL 0x004a1140 */
/* ADDRESS: GOLDDE 0x004b2ce0 */
void hst_ParseText_Real(int out, int src)
{
	char buf[0x17d0];
	char msg[0x100];
	char* open;
	char* hash;
	char* scan;
	char* p;
	char c;
	void* fill_dst;
	int fill_size;

	open = 0;
	hash = 0;
	if (hst_CommandlineErrorFlag == 0) {
		return;
	}
	fill_size = sizeof(buf);
	fill_dst = buf;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (fill_dst);
		int fill_len_ = (int) (fill_size);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: zero (or, for the value variant, fill with the low byte of
	 * eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
	 * dwords, then the tail. Inputs: edi destination, ebx byte count. Clobbers
	 * eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees used.
	 * Asm because the original likely used an inline asm fill macro, and no
	 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, fill_dst     ; edi = destination
		mov ebx, fill_size    ; ebx = byte count
		xor eax, eax          ; fill value 0
		lea ecx, [edi+edi*2]  ; ecx = 3 * destination
		and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx          ; bytes left after the head
		jle short L4b2e20fill ; too short for the aligned path: do it all bytewise
		rep stosb             ; fill one byte at a time
		mov ecx, ebx          ; ecx = bytes after the head
		and ebx, 3            ; ebx = tail bytes
		shr ecx, 2            ; ecx = whole dwords
		rep stosd             ; fill four bytes at a time
	L4b2e20fill:
		add ecx, ebx          ; ecx = remaining bytes
		rep stosb             ; fill one byte at a time
	}
	/* clang-format on */
#endif
	if (src < 0x4800) {
		p = *(char**) (src * 4 + (int) &txt_TextEntries);
		if (p == 0) {
			return;
		}
		if (strlen(p) > 0x17c0) {
			return;
		}
		strncpy(buf, p, 0x17c0);
	}
	else {
		strcpy(buf, (char*) src);
	}
	scan = buf;
	while (*scan) {
		c = *scan;
		if (c == '[') {
			if (open != 0) {
				sprintf(msg, "hst_ParseText_Real() failed: Syntax Error in Label %i", src - hst_HistoryTextBase);
				return;
			}
			open = scan;
			scan++;
		}
		else if (c == '#') {
			if (open == 0 || hash != 0) {
				sprintf(msg, "hst_ParseText_Real() failed: Syntax Error in Label %i", src - hst_HistoryTextBase);
				return;
			}
			hash = scan;
			scan++;
		}
		else if (c == ']') {
			if (open == 0 || hash == 0) {
				sprintf(msg, "hst_ParseText_Real() failed: Syntax Error in Label %i", src - hst_HistoryTextBase);
				return;
			}
			memmove(hash, scan + 1, strlen(scan + 1) + 1);
			memmove(open, open + 1, strlen(open + 1) + 1);
			scan = hash - 1;
			hash = 0;
			open = 0;
		}
		else {
			scan++;
		}
	}
	if (open != 0) {
		return;
	}
	if (hash != 0) {
		return;
	}
	io_FormatTextBuffer(out, (int) &str_fmt_s, buf);
}
