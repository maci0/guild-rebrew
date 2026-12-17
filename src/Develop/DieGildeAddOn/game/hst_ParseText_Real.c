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
	/* clang-format off */
	__asm {
		mov edi, fill_dst
		mov ebx, fill_size
		xor eax, eax
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short L4b2e20fill
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	L4b2e20fill:
		add ecx, ebx
		rep stosb
	}
	/* clang-format on */
	if (src < 0x4800)
	{
		p = *(char**) (src * 4 + (int) &txt_TextEntries);
		if (p == 0) {
			return;
		}
		if (strlen(p) > 0x17c0) {
			return;
		}
		strncpy(buf, p, 0x17c0);
	}
	else
	{
		strcpy(buf, (char*) src);
	}
	scan = buf;
	while (*scan) {
		c = *scan;
		if (c == '[') {
			if (open != 0) {
				sprintf(msg, (char*) ((int) &hst_HistoryTextBase + 0xe88), src - hst_HistoryTextBase);
				return;
			}
			open = scan;
			scan++;
		}
		else if (c == '#') {
			if (open == 0 || hash != 0) {
				sprintf(msg, (char*) ((int) &hst_HistoryTextBase + 0xe88), src - hst_HistoryTextBase);
				return;
			}
			hash = scan;
			scan++;
		}
		else if (c == ']') {
			if (open == 0 || hash == 0) {
				sprintf(msg, (char*) ((int) &hst_HistoryTextBase + 0xe88), src - hst_HistoryTextBase);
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
