#include "client_table_names.h"
#include <string.h>
#include <stdlib.h>
extern char hst_HistoryGroups[];

extern int hst_CommandlineErrorFlag;
extern int* txt_TextEntries[];
extern int hst_CommandTagFourcc;
extern int hst_HistoryTextBase;
extern char str_SET_cmd[5];

/* Inferred helper name; the operand-homed fill is the reviewed original
 * inline assembly (see .scratch/sol/RULES.md, inline fill/copy block). */
static __inline void fill0(char* dst, int size)
{
	char* d;
	int n;

	n = size;
	d = dst;
	__asm {
		mov edi, d
		mov ebx, n
		xor eax, eax
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short L1
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	L1:
		add ecx, ebx
		rep stosb
	}
}

/* ADDRESS: GOLDTL 0x004b2670 */
/* ADDRESS: GOLDDE 0x004a0990 */
int __cdecl hst_ParseCommandline_2nd_Pass(int textRef)
{
#if defined(REBREW_GOLDDE)
#define hst_CommandlineErrorFlag (*(int*) 0xff7ce0)
#define txt_TextEntries ((int**) 0x144a280)
#define hst_CommandTagFourcc (*(int*) 0x62ad9d)
#define hst_HistoryTextBase (*(int*) 0x62a2f0)
#define hst_CommandNames ((char (*)[64]) 0x62a308)
#define HST_COMMAND_CALLBACKS 0x62ade8
#else
#define HST_COMMAND_CALLBACKS 0x680798
#endif
	char label[0x17d0];
	char buf[0x100];
	int rec;
	int len;
	char* p;
	char* start;
	char* wp;
	char* end;
	char c;
	int inToken;
	int i;

	rec = 0;
	wp = buf;

	if (hst_CommandlineErrorFlag == 0) {
		return 0;
	}
	fill0(label, 0x17d0);
	fill0(buf, 0x100);

	if (textRef < 0x4800) {
		if (txt_TextEntries[textRef] == 0) {
			return 0;
		}
		len = strlen((char*) txt_TextEntries[textRef]);
		if ((unsigned int) len > 0x17c0) {
			sprintf(buf, "hst_ParseCommandline_2nd_Pass() failed: Label %i is too long", textRef);
			return 0;
		}
		strncpy(label, (char*) txt_TextEntries[textRef], 0x17c0);
	} else {
		strcpy(label, (char*) textRef);
	}

	if (*(int*) (label + 1) != *(int*) str_SET_cmd && *(int*) (label + 1) != hst_CommandTagFourcc) {
		p = label;
	} else {
		buf[0] = label[6];
		i = atoi(buf);
		if (i <= -1 || i >= 4) {
			sprintf(buf, "hst_ParseCommandline_2nd_Pass() failed: Invalid GROUP reference in Label %i", textRef - hst_HistoryTextBase);
			return 0;
		}
		rec = i * 0x44 + (int) hst_HistoryGroups;
		if (*(int*) rec == 0) {
			return 0;
		}
		p = label + 7;
	}

	inToken = 0;
	fill0(buf, 0x100);
	wp = buf;

	while (*p != 0) {
		c = *p;
		if (c == ' ') {
			if (inToken) {
				len = 8;
				if (*(int*) (buf + 1) == hst_CommandTagFourcc) {
					len = atoi(buf);
					start = buf + 8;
				} else {
					start = buf + 2;
				}
				for (i = 0; i < 27; i++) {
					if (memcmp(start, hst_CommandNames[i], strlen(hst_CommandNames[i])) == 0) {
						break;
					}
				}
				if (i < 27 && i < 0x1b) {
					end = start + strlen(hst_CommandNames[i]);
					(*(void (__cdecl**)(int, int, char*)) (HST_COMMAND_CALLBACKS + i * 4))(rec, len, end);
				}
				inToken = 0;
				fill0(buf, 0x100);
				wp = buf;
				continue;
			}
		} else {
			if (!inToken) {
				inToken = 1;
			}
			*wp = c;
			wp++;
		}
		p++;
	}

	if (inToken) {
		textRef = 8;
		if (*(int*) (buf + 1) == hst_CommandTagFourcc) {
			textRef = atoi(buf);
			start = buf + 8;
		} else {
			start = buf + 2;
		}
		for (i = 0; i < 27; i++) {
			if (memcmp(start, hst_CommandNames[i], strlen(hst_CommandNames[i])) == 0) {
				break;
			}
		}
		if (i < 27 && i < 0x1b) {
			end = start + strlen(hst_CommandNames[i]);
			(*(void (__cdecl**)(int, int, char*)) (HST_COMMAND_CALLBACKS + i * 4))(rec, textRef, end);
		}
	}
	return 1;
#undef HST_COMMAND_CALLBACKS
#if defined(REBREW_GOLDDE)
#undef hst_CommandlineErrorFlag
#undef txt_TextEntries
#undef str_SET_cmd
#undef hst_CommandTagFourcc
#undef hst_HistoryTextBase
#undef hst_CommandNames
#endif
}
