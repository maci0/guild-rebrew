/* clang-format off */
#include "client_table_names.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* clang-format on */

typedef int (*HST_HANDLER)(int, int*, int, char*, int*);

/* Attested name: hst_ParseContext (log strings at HST_BAD_CONTEXT, HST_WRONG_GROUP, HST_BAD_SLOT) */
#if defined(REBREW_GOLDDETL)
#define HST_SELECTOR_NAMES 0x62ad88
#define HST_SELECTOR_END 0x62ad97
#define HST_BAD_SLOT 0x62afe0
#define HST_BAD_CONTEXT 0x62af7c
#define HST_WRONG_GROUP 0x62afac
#define HST_HANDLERS 0x62ada8
#else
#define HST_SELECTOR_NAMES 0x680738
#define HST_SELECTOR_END 0x680747
#define HST_BAD_SLOT 0x680990
#define HST_BAD_CONTEXT 0x68092c
#define HST_WRONG_GROUP 0x68095c
#define HST_HANDLERS 0x680758
#endif

/* ADDRESS: GOLDTL 0x004b2300 */
/* ADDRESS: GOLD 0x004b21c0 */
/* ADDRESS: GOLDDETL 0x004a0620 */
int hst_ParseContext(char* text, int* arg, int* out)
{
	int id;
	int sel;
	int n;
	char* p;
	char buf[0x100];
	char* t;
	int i;
	int index;

	id = -1;
	sel = 4;
	if (text == 0) {
		return 0;
	}
	if (arg == 0) {
		return 0;
	}
	for (i = 0, t = (char*) HST_SELECTOR_NAMES; (int) t < HST_SELECTOR_END; t += 5, i++) {
		if (*(int*) text == *(int*) t) {
			sel = i;
		}
	}
	n = 0x100;
	p = buf;
	/* clang-format off */
	__asm {
		mov edi, p
		mov ebx, n
		xor eax, eax
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short FillBuf
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	FillBuf:
		add ecx, ebx
		rep stosb
	}
	/* clang-format on */
	if (sel == 4) goto lookup;
	if (out == 0) {
		goto wrong_group;
	}
	if (*out == 0) {
		goto wrong_group;
	}
	buf[0] = text[5];
	id = atoi(buf);
	text += 6;
	if (id < 0 || id > 7) {
		sprintf(buf, (char*) HST_BAD_SLOT, id);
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
				break;
			}
		}
		if ((int) t >= (int) (hst_ContextNames + 15)) {
			p = (char*) HST_BAD_CONTEXT;
			goto error;
		}
		text += strlen(t);
		if (sel == 0) {
			out[id * 2 + 2] = index;
		}
	}
	if (index >= 0xf) {
		p = (char*) HST_BAD_CONTEXT;
		goto error;
	}
	index = ((HST_HANDLER*) HST_HANDLERS)[index](sel, out, id, text, arg);
	if (index != 0) {
		return index;
	}
	if (out != 0) {
		*out = index;
	}
	return 0;
wrong_group:
	p = (char*) HST_WRONG_GROUP;
error:
	sprintf(buf, p);
	return 0;
}
