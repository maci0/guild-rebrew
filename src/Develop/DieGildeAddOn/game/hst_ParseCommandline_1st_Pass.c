#include <string.h>
extern char hst_HistoryGroups[272];

typedef struct Slot {
	int x0;
	char pad4[0x40];
} Slot;
/* SIZE 0x44 */

#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* txt_TextEntries[];

int sprintf(char* buf, const char* fmt, ...);
int atoi(const char* s);
void hst_ResetHistoryGroup(int n);

/* ADDRESS: GOLD 0x004b2380 */
/* ADDRESS: GOLDTL 0x004b24c0 */
/* ADDRESS: GOLDDE 0x004a07e0 */
Slot* hst_ParseCommandline_1st_Pass(int id)
{
	char buf[0x17d0];
	char msg[0x100];
	char* s;
	int set;
	int n;
	Slot* slot;

	set = 0;
	if (hst_CommandlineErrorFlag == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(buf);
		p = buf;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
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
	{
		char* p;
		int len;

		len = sizeof(msg);
		p = msg;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L2
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L2:
			add ecx, ebx
			rep stosb
		}
	}
	if (id < 0x4800) {
		s = txt_TextEntries[id];
		if (s == 0) {
			return 0;
		}
		if (strlen(s) > 0x17c0) {
			sprintf(msg, "hst_ParseCommandline_1st_Pass() failed: Label %i is too long", id);
			return 0;
		}
		strncpy(buf, s, 0x17c0);
	} else {
		strcpy(buf, (char*) id);
	}
	if (*(int*) (buf + 1) == *(int*) "_SET") {
		msg[0] = buf[6];
		n = atoi(msg);
		set = 1;
	} else if (*(int*) (buf + 1) == *(int*) "_USE") {
		msg[0] = buf[6];
		n = atoi(msg);
	} else {
		return 0;
	}
	if (n > -1 && n < 4) {
		slot = &((Slot*)hst_HistoryGroups)[n];
		if (set) {
			hst_ResetHistoryGroup(n);
		}
		return slot;
	}
	if (n >= 4) {
		sprintf(msg, "hst_ParseCommandline_1st_Pass() failed: Wrong group index in Label %i", id - hst_HistoryTextBase);
	}
	return 0;
}
#if defined(REBREW_GOLD)
#include "client_table_names.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef void (*HST_NATIVE_COMMAND)(int, int, char*);

/* Attested name in the native label and group diagnostics. */
/* ADDRESS: GOLD 0x004b2530 */
int hst_ParseCommandline_2nd_Pass(int textRef)
{
    char label[0x17d0];
    char token[0x100];
    char *p, *write, *start, *name;
    int group, slot, selector, index, in_token;
    char c;

    group = 0;
    if (*(int*)0xfe7c20 == 0) return 0;
    memset(label, 0, sizeof(label));
    memset(token, 0, sizeof(token));
    if (textRef < 0x4800) {
        p = ((char**)0x143a1c0)[textRef];
        if (p == 0) return 0;
        if (strlen(p) > 0x17c0) {
            sprintf(token, (char*)0x601e34, textRef);
            return 0;
        }
        strncpy(label, p, 0x17c0);
    } else strcpy(label, (char*)textRef);
    if (*(int*)(label+1) == *(int*)0x601ae0 || *(int*)(label+1) == *(int*)0x601ae5) {
        token[0] = label[6];
        slot = atoi(token);
        if (slot < 0 || slot >= 4) {
            sprintf(token, (char*)0x601de8, textRef-*(int*)0x601038);
            return 0;
        }
        group = (int) hst_HistoryGroups + slot*0x44;
        if (*(int*)group == 0) return 0;
        p = label+7;
    } else p = label;
    memset(token, 0, sizeof(token));
    write = token;
    in_token = 0;
    for (;;) {
        c = *p;
        if (c == ' ' || c == 0) {
            if (in_token) {
                selector = 8;
                if (*(int*)(token+1) == *(int*)0x601ae5) {
                    selector = atoi(token);
                    start = token+8;
                } else start = token+2;
                for (index = 0; index < 27; ++index) {
                    name = (char*) hst_CommandNames + index*0x40;
                    if (memcmp(start, name, strlen(name)) == 0) break;
                }
                if (index < 27)
                    ((HST_NATIVE_COMMAND*)0x601b30)[index](group, selector, start+strlen(name));
                if (c == 0) return 1;
                memset(token, 0, sizeof(token));
                write = token;
                in_token = 0;
            } else if (c == 0) return 1;
        } else {
            *write++ = c;
            in_token = 1;
        }
        ++p;
    }
}
#endif
#if defined(REBREW_GOLD)
#include <ctype.h>

int hst_ParseContext(char*, int*, int*);

/* Attested name in the native syntax diagnostic at 0x601e78. */
/* ADDRESS: GOLD 0x004b28d0 */
int hst_ParseText_Fake_2nd_Pass(int outRef, int id)
{
    char buf[0x17d0], msg[0x400], label[0x100], expansion[0x100];
    char *out, *s, *d, *p, *q;
    Slot* slot;
    int in_label, dashes;
    char c;

    out = (char*)outRef;
    in_label = 0;
    dashes = 0;
    memset(buf, 0, sizeof(buf));
    memcpy(buf, out, strlen(out));
    slot = hst_ParseCommandline_1st_Pass(id);
    s = buf;
    d = out;
    if (*s != 0) {
        do {
            if (in_label == 0) {
                c = *s;
                if (c == '_') {
                    memset(label, 0, sizeof(label));
                    p = label;
                    *p++ = *s;
                    in_label = 1;
                    dashes = 0;
                } else *d++ = c;
                ++s;
                continue;
            }
            c = *s;
            if (c == ' ') goto syntax_error;
            if (c == '-') {
                ++dashes;
                *p++ = c;
                ++s;
                if (dashes > 2) goto syntax_error;
                continue;
            }
            if (dashes < 2) {
                *p++ = c;
                ++s;
                continue;
            }
            if (dashes == 2) {
                if (isdigit(c) == 0) goto syntax_error;
                while (isdigit(*s) && *s != 0) *p++ = *s++;
                memset(expansion, 0, sizeof(expansion));
                *p = 0;
                if (hst_ParseContext(label, (int*)expansion, (int*)slot) == 0) goto parse_fail;
                q = expansion;
                while (*q != 0) *d++ = *q++;
                *d++ = *s;
                in_label = 0;
                dashes = 0;
                ++s;
            }
        } while (*s != 0);
    }
    if (in_label != 0 && dashes < 2) {
syntax_error:
        sprintf(msg, (char*)0x601e78, id-*(int*)0x601038-1, label);
        return 0;
    }
    if (in_label == 1 && dashes == 2) {
        memset(expansion, 0, sizeof(expansion));
        *p = 0;
        if (hst_ParseContext(label, (int*)expansion, (int*)slot) == 0) goto parse_fail;
        q = expansion;
        while (*q != 0) *d++ = *q++;
    }
    *d = 0;
    return 1;
parse_fail:
    if (slot != 0) slot->x0 = 0;
    return 0;
}
#endif
#if !defined(REBREW_GOLD)
#include "client_table_names.h"
#include "Develop/Units/vfs/txt_text_entries.h"
extern int hst_CommandlineErrorFlag;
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
int hst_ParseCommandline_2nd_Pass(int textRef)
{
#if defined(REBREW_GOLDDE)
#define hst_CommandlineErrorFlag (*(int*) 0xff7ce0)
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
					(*(void (**)(int, int, char*)) (HST_COMMAND_CALLBACKS + i * 4))(rec, len, end);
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
			(*(void (**)(int, int, char*)) (HST_COMMAND_CALLBACKS + i * 4))(rec, textRef, end);
		}
	}
	return 1;
#undef HST_COMMAND_CALLBACKS
#if defined(REBREW_GOLDDE)
#undef hst_CommandlineErrorFlag
#undef str_SET_cmd
#undef hst_CommandTagFourcc
#undef hst_HistoryTextBase
#undef hst_CommandNames
#endif
}
#endif
