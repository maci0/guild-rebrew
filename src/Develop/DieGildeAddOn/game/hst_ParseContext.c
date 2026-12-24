/* clang-format off */
#include "client_table_names.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* clang-format on */

/* The handlers read their arguments through views of their own. */
typedef int (*HST_HANDLER)();

extern char hst_ContextSelectors[3][5];
extern HST_HANDLER hst_ContextHandlers[15];

/* Attested name: hst_ParseContext (its log strings) */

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
	int i;
	int index;
	char* text;

	text = line;
	id = -1;
	sel = 4;
	if (text == 0 || arg == 0) {
		return 0;
	}
	for (i = 0; i < 3; i++) {
		if (*(int*) text == *(int*) hst_ContextSelectors[i]) {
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
			sprintf(buf, "hst_ParseContext() failed: Wrong group reference");
			return 0;
		}
		buf[0] = text[5];
		id = atoi(buf);
		text += 6;
		if (id < 0 || id >= 8) {
			sprintf(buf, "hst_ParseContext() failed: Wrong slot reference %i", id);
			return 0;
		}
	}
	if (sel == 1) {
		index = out[id * 2 + 2];
	}
	else {
		text += 1;
		for (index = 0; index < 15; index++) {
			if (memcmp(text, hst_ContextNames[index], strlen(hst_ContextNames[index])) == 0) {
				text += strlen(hst_ContextNames[index]);
				if (sel == 0) {
					out[id * 2 + 2] = index;
				}
				break;
			}
		}
	}
	if (index >= 15) {
		sprintf(buf, "hst_ParseContext() failed: Unknown Replacement");
		return 0;
	}
	index = hst_ContextHandlers[index](sel, out, id, text, arg);
	if (index == 0 && out != 0) {
		*out = index;
	}
	return index;
}

int hst_HandleBuergermeister(int, int*, int, char*, void*);
int hst_HandleBischof(int, int*, int, char*, void*);
int hst_HandleRndGildenmeister(int, int*, int, char*, void*);
int hst_HandleRndAmtstraegerin(int, int*, int, char*, void*);
int hst_HandleRndAmtstraeger(int, int*, int, char*, void*);
int hst_HandleRndAmtsperson(int, int*, int, char*, void*);
int hst_SelectRichestPerson(int, int*, int, char*, void*);
int hst_HandleBestesWirtshaus(int, int, int, char*, int);
int hst_HandleGeld(int, int, int, char*, int);
int hst_HandleStadtkasse(int, int, int, char*, int);
int hst_HandleRndKirchenberuf(int, int*, int, char*, void*);
int hst_HandleRndReich(int, int*, int, char*, void*);
int hst_HandleRndNpcEinwohner(int, int, int, char*, int);
int hst_HandleRndHandelsherr(int, int*, int, char*, void*);
int hst_HandleRndSpieler(int, int*, int, char*, void*);

/* ADDRESS: GOLDTL 0x00680738 */
/* ADDRESS: GOLDDETL 0x0062ad88 */
/* ADDRESS: GOLD 0x00601ad0 */
/* ADDRESS: GOLDDE 0x00601af0 */
char hst_ContextSelectors[3][5] = {"_NEW", "_USE", "_REL"};

/* In the order of hst_ContextNames. */
/* ADDRESS: GOLDTL 0x00680758 */
/* ADDRESS: GOLDDETL 0x0062ada8 */
/* ADDRESS: GOLD 0x00601af0 */
/* ADDRESS: GOLDDE 0x00601b10 */
HST_HANDLER hst_ContextHandlers[15] = {
	hst_HandleBuergermeister,
	hst_HandleBischof,
	hst_HandleRndGildenmeister,
	hst_HandleRndAmtstraegerin,
	hst_HandleRndAmtstraeger,
	hst_HandleRndAmtsperson,
	hst_SelectRichestPerson,
	hst_HandleBestesWirtshaus,
	hst_HandleGeld,
	hst_HandleStadtkasse,
	hst_HandleRndKirchenberuf,
	hst_HandleRndReich,
	hst_HandleRndNpcEinwohner,
	hst_HandleRndHandelsherr,
	hst_HandleRndSpieler,
};
