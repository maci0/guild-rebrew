/* clang-format off */
#include "client_table_names.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* clang-format on */

typedef int (*HST_HANDLER)(int, int*, int, char*, int*);

extern char str_hst_ParseContext_failed_Wrong_slot_reference_i[];
extern char str_hst_ParseContext_failed_Wrong_group_reference[];
extern char str_hst_ParseContext_failed_Unknown_Replacement[];

/* Attested name: hst_ParseContext (its log strings) */
#if defined(REBREW_GOLDDETL)
#define HST_SELECTOR_NAMES 0x62ad88
#define HST_SELECTOR_END 0x62ad97
#define HST_HANDLERS 0x62ada8
#else
#define HST_SELECTOR_NAMES 0x680738
#define HST_SELECTOR_END 0x680747
#define HST_HANDLERS 0x680758
#endif

/* ADDRESS: GOLDTL 0x004b2300 */
/* ADDRESS: GOLD 0x004b21c0 */
/* ADDRESS: GOLDDETL 0x004a0620 */
/* ADDRESS: GOLDDE 0x004b21c0 */
int hst_ParseContext(char* line, int* arg, int* out)
{
	int id;
	int sel;
	int n;
	char* p;
	char buf[0x100];
	char* t;
	int i;
	int index;
	char* text;

	text = line;
	id = -1;
	sel = 4;
	if (text == 0) {
		goto fail;
	}
	if (arg == 0) {
		goto fail;
	}
	for (i = 0, t = (char*) HST_SELECTOR_NAMES; (int) t < HST_SELECTOR_END; t += 5, i++) {
		if (*(int*) text == *(int*) t) {
			sel = i;
		}
	}
	n = 0x100;
	p = buf;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (p);
		int fill_len_ = (int) (n);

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
		mov edi, p           ; edi = destination
		mov ebx, n           ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short FillBuf    ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	FillBuf:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
	/* clang-format on */
#endif
	if (sel != 4) {
		if (out == 0 || *out == 0) {
			goto wrong_group;
		}
		buf[0] = text[5];
		id = atoi(buf);
		text += 6;
		if (id >= 0 && id < 8) {
			goto lookup;
		}
		sprintf(buf, str_hst_ParseContext_failed_Wrong_slot_reference_i, id);
		return 0;
	wrong_group:
		sprintf(buf, str_hst_ParseContext_failed_Wrong_group_reference);
	fail:
		return 0;
	}
lookup:
	if (sel == 1) {
		index = out[id * 2 + 2];
	}
	else {
		text += 1;
		index = 0;
		for (t = hst_ContextNames[0]; (int) t < (int) (hst_ContextNames + 15); t += 0x40, index++) {
			if (memcmp(text, t, strlen(t)) == 0) {
				goto found;
			}
		}
		sprintf(buf, str_hst_ParseContext_failed_Unknown_Replacement);
		return 0;
	found:
		text += strlen(hst_ContextNames[index]);
		if (sel == 0) {
			out[id * 2 + 2] = index;
		}
	}
	if (index >= 0xf) {
		sprintf(buf, str_hst_ParseContext_failed_Unknown_Replacement);
		return 0;
	}
	index = ((HST_HANDLER*) HST_HANDLERS)[index](sel, out, id, text, arg);
	if (index == 0 && out != 0) {
		*out = index;
	}
	return index;
}
