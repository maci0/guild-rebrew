#include <string.h>
extern char g_1007bc0[272];
extern char hst_CommandNames[27][64];

typedef struct Slot {
	int x0;
	char pad4[0x40];
} Slot;
// SIZE 0x44

#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* txt_TextEntries[];

int __cdecl sprintf(char* buf, const char* fmt, ...);
int __cdecl atoi(const char* s);
void __cdecl hst_ResetHistoryGroup(int n);

/* ADDRESS: GOLD 0x004b2380 */
/* ADDRESS: GOLDTL 0x004b24c0 */
/* ADDRESS: GOLDDE 0x004a07e0 */
Slot* __cdecl hst_ParseCommandline_1st_Pass(int id)
{
	char buf[0x17d0];
	char msg[0x100];
	char* s;
	int set;
	int n;
	Slot* slot;

	set = 0;
	if (g_1052de0 == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(buf);
		p = buf;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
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
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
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
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef void (__cdecl *HST_NATIVE_COMMAND)(int, int, char*);

/* Attested name in the native label and group diagnostics. */
/* ADDRESS: GOLD 0x004b2530 */
int __cdecl hst_ParseCommandline_2nd_Pass(int textRef)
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
        group = (int) g_1007bc0 + slot*0x44;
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

int __cdecl hst_ParseContext(char*, int*, int*);

/* Attested name in the native syntax diagnostic at 0x601e78. */
/* ADDRESS: GOLD 0x004b28d0 */
int __cdecl hst_ParseText_Fake_2nd_Pass(int outRef, int id)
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
