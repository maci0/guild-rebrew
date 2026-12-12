#include <string.h>
#include <ctype.h>

/*
 * io_Text-family output-buffer grammar expansion (attested "io_Text()"
 * diagnostic at 0x51c68a). Native shape from 0x51af00:
 *
 *   push ebp / mov ebp,esp / and esp,-8 / mov eax,0x332c / call __chkstk
 *   push ebx / push esi / push edi
 *
 * chkstk immediate = total local bytes - 4 x saved-register pushes (verified
 * with a throwaway frame probe: 0x17e0 locals and four pushes produced
 * 0x17d0).  With text.unrecovered at 0xfc this TU now emits the native
 * prologue: push ebx/esi/edi, immediate 0x332c, loop index in ebx and the
 * directive digit in esi.  The 0xf8 size kept buf at the native 0x398 but
 * collapsed to two pushes and carried an extra spill slot for the index.
 * The 0xfc size adds 4 bytes of aggregate tail padding and leaves buf/tmp at
 * 0x394/0x1b64, four below native.  The small locals occupy 0x10..0x28; the
 * kind slot is 0x20 here where the native one is 0x24.
 *
 * Native locals, offsets from the post-push esp:
 *   0x10 res, 0x14 k, 0x18 vararg walker, 0x1c grammar_state,
 *   0x20 p, 0x24 kind, 0x28 flag, 0x2c num[0x14], 0x40 format scratch,
 *   0x78 tab78[8], 0x98/0x118/0x158/0x198/0x1d8/0x218/0x258/0x298
 *   per-branch scratch, 0x398 buf[0x17d0], 0x1b68 tmp[0x17d0].
 *   The smaller scratch arrays move when the spill set changes (this build:
 *   format scratch 0x48, tab78 0xc0, per-branch bases from 0x40), so their
 *   displacements are not held yet.  text.unrecovered stands in for the
 *   native scratch at 0x2a8..0x397, whose users are not yet identified; it
 *   carries no source semantics.
 *
 * arg1 out buffer, arg2 text id (<0x4800 indexes g_14a5320) or a direct
 * char* template, then printf-style varargs read through one walking
 * pointer.  The 22-case dispatch (selector table 0x51c7e4, jump table
 * 0x51c78c) covers % B C D E F G I N S T U a b e f i r u v w; the case
 * bodies are laid out in native order.
 *
 * Remaining gaps: the object body is 6383 bytes against the native 6455, so
 * 72 bytes of native code are still unrecovered; the earlier 0xf8 build only
 * reached 6455 by spilling the loop index.  Gap trace shows the object
 * running 180 bytes ahead by native offset 819 (extra spill traffic in the
 * S/s grammar_state 1..4 blocks) and short by a few hundred bytes from
 * native 1021 onward.  The copy bursts after each memmove use
 * memcpy(dst, src, strlen(src)), which folds into the reference's shared
 * strlen+rep-movs tails.  The 'I' and 'f' itoa paths, the 'G' index (*14) and
 * the u/U/b/B/e/E directive length (2/1) are transcribed from the native
 * listing.  The kind==0xff reload indexes g_14a5320 with the raw vararg
 * selector, as native reloads it from eax at 0x51b0be; keeping that value in
 * `j` also moved the reference's own S/s setup shape into place.  First
 * remaining divergence is native 227 (inc ebx) against object 230.
 * text.unrecovered has no user yet.
 */

extern int hst_CommandlineErrorFlag;
#include "Develop/Units/vfs/txt_text_entries.h"
extern int txt_EntryVariantKinds[];
extern char* io_DirectivePrefixB[];
extern char* io_DirectivePrefixU[];
extern char* io_DirectivePrefixE[];
extern char* g_14a5450[];
extern char* d2_ObjektNameTable[];
extern int crt_MbCurMax;
extern int crt_CtypeTablePtr;
extern int txt_EntryCount;
extern char str_s_s_s[9];
extern char str_s_s[6];
extern char str_s_s_3[8];
extern char str_s_i[6];
extern char str_io_Text_Missing_Random_Text_e_g_r1[46];
extern char str_c[3];
extern char str_0_ii_2[6];
extern char str_i_c[5];
extern char gm_ActiveTownIndex[];

int io_SelectDelimitedString(char*, int, int);
int atoi(char*);
int io_CopyTrailingDigits(char*, int, char*);
int main_GetLanguage(void);
void gm_PackGameTime(void*, void*);
int gm_GetSeasonFromDate(char*, int);
void d2_FormatCurrencyString(int value, unsigned char mode, char* dst);
int gm_FormatEntityTitleAndName(int, int, int, char*);
int ReportClientMessage(char*);
int gm_RandomMod(int);
int __isctype(int, int);
int sprintf(char*, const char*, ...);

/* Native operand pairs TL0x51af00 / DE0x505970; these are views, not storage. */
#if defined(REBREW_GOLDDE)
#define txt_EntryVariantKinds ((int*)0x115ff20)
#define io_DirectivePrefixB ((char **)0x144a360)
#define io_DirectivePrefixU ((char **)0x144a36c)
#define io_DirectivePrefixE ((char **)0x144a378)
#define g_14a5450 ((char **)0x144a3b0)
#define d2_ObjektNameTable ((char **)0x144c920)
#define IO_FORMAT_ENTITY_BASE 0x810154
#elif defined(REBREW_GOLD)
#define IO_FORMAT_ENTITY_BASE 0x7e3f94
#else
#define IO_FORMAT_ENTITY_BASE 0x8680b4
#endif

/* ADDRESS: GOLDDE 0x00505970 */
void io_FormatTextBuffer(char* output, int format_selector, ...)
{
	struct {
		int res;
		int k;
		char* cursor;
		int grammar_state;
		char* p;
		int kind;
		int flag;
		char num[0x14];
		char fmt_scratch[0x38];
		int tab78[8];
		char slot98[0x40];
		char slotd8[0x40];
		char slot118[0x40];
		char slot158[0x40];
		char slot198[0x40];
		char slot1d8[0x40];
		char slot218[0x40];
		char slot258[0x40];
		char slot298[0x40];
		char unrecovered[0xc0];
		char buf[0x17d0];
		char tmp[0x17d0];
	} L;
	int i = 0;
	int r;
	int e;
	int j;
	int t;
	char c;

	L.grammar_state = 0;
	L.kind = 0;
	L.flag = 0;
	if (hst_CommandlineErrorFlag == 0) {
		return;
	}
	L.cursor = (char*) &format_selector + 4;
	memset(L.buf, 0, 0x17d0);
	if (format_selector < 0x4800) {
		L.p = txt_TextEntries[format_selector];
		if (L.p == 0) {
			return;
		}
		if (strlen(L.p) > 0x17c0) {
			return;
		}
		strncpy(L.buf, L.p, 0x17c0);
	}
	else {
		strcpy(L.buf, (char*) format_selector);
	}
	if (strlen(L.buf) == 0) {
		goto done;
	}
	for (;;) {
		if (i > 0x17d0) {
			break;
		}
		for (;;) {
			c = L.buf[i];
			if (c != '%' && c != '$' && c != '{') {
				break;
			}
			r = L.buf[i + 1];
			i++;
			r -= '0';
			if (r >= 0 && r <= 9) {
				i++;
			}
			else {
				r = -1;
			}
			c = L.buf[i];
			switch (c) {
			case 'C':
				i++;
				memset(output, 0, 0x80);
				break;
			case 'S':
			case 's':
				L.cursor += 4;
				L.p = *(char**) (L.cursor - 4);
				j = (int) L.p;
				if (j <= 0x4800) {
					L.kind = txt_EntryVariantKinds[j];
					L.p = txt_TextEntries[j];
				}
				L.k = (r != -1) + 2;
				if (L.kind != 0xff) {
					if (r == -1) {
						r = 1;
					}
					if (L.buf[i - 1] == 's' && L.flag == 0) {
						L.p = (char*) io_SelectDelimitedString(L.p, r, 4);
					}
					else {
						L.p = (char*) io_SelectDelimitedString(L.p, r, 8);
					}
				}
				else if (L.p == 0) {
					L.p = txt_TextEntries[j];
				}
				if (L.grammar_state == 0) {
					if (strlen(L.p) + i > 0x17cb) {
						return;
					}
					e = i - L.k;
					memmove(L.buf + e + strlen(L.p), L.buf + i, strlen(L.buf) + 2 - i);
					memcpy(L.buf + e, L.p, strlen(L.p));
					break;
				}
				e = i - L.k - 1;
				while (e >= 0) {
					if (crt_MbCurMax > 1) {
						L.res = __isctype(L.buf[e], 4);
					}
					else {
						L.res = ((unsigned char*) crt_CtypeTablePtr)[L.buf[e] * 2] & 4;
					}
					if (L.res != 0) {
						break;
					}
					if (L.buf[e] != 0x20) {
						e = -1;
						break;
					}
					e--;
				}
				if (L.grammar_state == 1 || L.grammar_state == 2) {
					if (L.buf[i - 1] == 's' && L.flag == 0) {
						L.res = io_SelectDelimitedString(io_DirectivePrefixU[L.kind], r, 4);
					}
					else {
						L.res = io_SelectDelimitedString(io_DirectivePrefixU[L.kind], r, 8);
					}
					if (e > -1) {
						L.k = io_CopyTrailingDigits(L.buf, e, L.slot258);
						sprintf(L.tmp, str_s_s_s, L.res, L.slot258, L.p);
					}
					else {
						sprintf(L.tmp, str_s_s, L.res, L.p);
					}
					if (main_GetLanguage() == 0 && L.grammar_state == 2) {
						L.tmp[0] = toupper(L.tmp[0]);
					}
				}
				if (L.grammar_state == 3 || L.grammar_state == 4) {
					if (L.buf[i - 1] == 's' && L.flag == 0) {
						L.res = io_SelectDelimitedString(io_DirectivePrefixB[L.kind], r, 4);
					}
					else {
						L.res = io_SelectDelimitedString(io_DirectivePrefixB[L.kind], r, 8);
					}
					if (e > -1) {
						L.k = io_CopyTrailingDigits(L.buf, e, L.slot198);
						sprintf(L.tmp, str_s_s_s, L.res, L.slot198, L.p);
					}
					else {
						sprintf(L.tmp, str_s_s, L.res, L.p);
					}
					if (main_GetLanguage() == 0 && L.grammar_state == 4) {
						L.tmp[0] = toupper(L.tmp[0]);
					}
				}
				if (L.grammar_state == 5 || L.grammar_state == 6) {
					if (L.buf[i - 1] == 's' && L.flag == 0) {
						L.res = io_SelectDelimitedString(io_DirectivePrefixE[L.kind], r, 4);
					}
					else {
						L.res = io_SelectDelimitedString(io_DirectivePrefixE[L.kind], r, 8);
					}
					if (e > -1) {
						L.k = io_CopyTrailingDigits(L.buf, e, L.slot218);
						sprintf(L.tmp, str_s_s_s, L.res, L.slot218, L.p);
					}
					else {
						sprintf(L.tmp, str_s_s, L.res, L.p);
					}
					if (main_GetLanguage() == 0 && L.grammar_state == 6) {
						L.tmp[0] = toupper(L.tmp[0]);
					}
				}
				if (strlen(L.tmp) + i > 0x17cb) {
					return;
				}
				e = i - L.k;
				memmove(L.buf + e + strlen(L.tmp), L.buf + i, strlen(L.buf) + 2 - i);
				memcpy(L.buf + e, L.tmp, strlen(L.tmp));
				L.grammar_state = 0;
				L.flag = 0;
				break;
			case 'i':
				c = L.buf[i + 1];
				if (c == 'i' || c == 'c' || c == 'b' || c == 'a' || c == 'n') {
					i += 2;
					break;
				}
				L.cursor += 4;
				e = *(int*) (L.cursor - 4);
				if (e > 1 || e == 0) {
					L.flag = 1;
				}
				if (r != -1) {
					sprintf(L.num, str_0_ii_2, r);
					sprintf(L.tmp, L.num, e);
					memmove(L.buf + i - 2 + strlen(L.tmp), L.buf + i, strlen(L.buf) + 1 - i);
					memcpy(L.buf + i - 2, L.tmp, strlen(L.tmp));
				}
				else {
					sprintf(L.tmp, "%i", e);
					memmove(L.buf + i - 1 + strlen(L.tmp), L.buf + i + 1, strlen(L.buf) + 1 - i);
					memcpy(L.buf + i - 1, L.tmp, strlen(L.tmp));
				}
				break;
			case 'I':
				if (r != -1) {
					itoa(r, L.fmt_scratch + 0x18, 10);
					strcpy(L.num, "%0");
					strcat(L.num, L.fmt_scratch + 0x18);
					strcat(L.num, "i");
					L.cursor += 4;
					j = *(int*) (L.cursor - 4);
					if (j > 1 || j == 0) {
						L.flag = 1;
					}
					sprintf(L.tmp, L.num, j);
					e = (strlen(L.tmp) + strlen(L.tmp) / 3);
					L.k = strlen(L.tmp);
					L.res = -1;
					L.p = L.num + e;
					while (L.k >= 0) {
						*L.p = L.tmp[L.k];
						L.p--;
						if (L.k != 0 && L.res > 0 && (L.res + 1) % 3 == 0) {
							*L.p = '.';
							L.p--;
						}
						L.res++;
						L.k--;
					}
					L.num[e] = 0;
					memmove(L.buf + i - 2 + strlen(L.num), L.buf + i, strlen(L.buf) + 1 - i);
					memcpy(L.buf + i - 2, L.num, strlen(L.num));
				}
				else {
					L.cursor += 4;
					j = *(int*) (L.cursor - 4);
					if (j > 1 || j == 0) {
						L.flag = 1;
					}
					if (j < 0) {
						sprintf(L.num, "%i", -j);
					}
					else {
						sprintf(L.num, "%i", j);
					}
					e = (strlen(L.num) + (strlen(L.num) - 1) / 3);
					L.k = strlen(L.num);
					L.res = -1;
					L.p = L.tmp + e;
					while (L.k >= 0) {
						*L.p = L.num[L.k];
						L.p--;
						if (L.k != 0 && L.res > 0 && (L.res + 1) % 3 == 0) {
							*L.p = '.';
							L.p--;
						}
						L.res++;
						L.k--;
					}
					L.tmp[e] = 0;
					if (j >= 0) {
						strcpy(L.slot298, L.tmp);
					}
					else {
						L.slot298[0] = '-';
						strcpy(L.slot298 + 1, L.tmp);
					}
					memmove(L.buf + i - 1 + strlen(L.slot298), L.buf + i + 1, strlen(L.buf) + 1 - i);
					memcpy(L.buf + i - 1, L.slot298, strlen(L.slot298));
				}
				break;
			case 'T':
				if (L.buf[i - 1] != '%') {
					break;
				}
				L.cursor += 4;
				e = *(int*) (L.cursor - 4);
				d2_FormatCurrencyString(e, gm_ActiveTownIndex[0], L.tmp);
				memmove(L.buf + i - 1 + strlen(L.tmp), L.buf + i + 1, strlen(L.buf) - i + 1);
				memcpy(L.buf + i - 1, L.tmp, strlen(L.tmp));
				break;
			case 'w':
				L.cursor += 4;
				L.res = *(int*) (L.cursor - 4);
				e = io_SelectDelimitedString(
					d2_ObjektNameTable[*(unsigned short*) (0x8680b4 + L.res * 189 * 4) * 2],
					1,
					8
				);
				strcpy(L.tmp, (char*) e);
				memmove(L.buf + i - 1 + strlen(L.tmp), L.buf + i + 1, strlen(L.buf) - i + 1);
				memcpy(L.buf + i - 1, L.tmp, strlen(L.tmp));
				break;
			case 'f':
				L.res = L.buf[i + 1] - '0';
				if (L.res > 0 && L.res < 9) {
					i++;
				}
				else {
					L.res = 0;
				}
				if (r != -1) {
					itoa(r, L.fmt_scratch + 0x18, 10);
					strcpy(L.num, "%0");
					strcat(L.num, L.fmt_scratch + 0x18);
					itoa(L.res, L.fmt_scratch + 0x18, 10);
					strcat(L.num, ".");
					strcat(L.num, L.fmt_scratch + 0x18);
					strcat(L.num, "f");
					L.cursor += 8;
					{
						double d = *(double*) (L.cursor - 8);
						sprintf(L.tmp, L.num, d);
					}
					if (strlen(L.tmp) + i > 0x17cb) {
						return;
					}
					i++;
					memmove(L.buf + i - 4 + strlen(L.tmp), L.buf + i, strlen(L.buf) + 1 - i);
					memcpy(L.buf + i - 4, L.tmp, strlen(L.tmp));
				}
				else {
					itoa(L.res, L.fmt_scratch + 0x18, 10);
					strcpy(L.num, "%.");
					strcat(L.num, L.fmt_scratch + 0x18);
					strcat(L.num, "f");
					L.cursor += 8;
					{
						double d = *(double*) (L.cursor - 8);
						sprintf(L.tmp, L.num, d);
					}
					if (strlen(L.tmp) + i > 0x17cb) {
						return;
					}
					i++;
					memmove(L.buf + i - 3 + strlen(L.tmp), L.buf + i, strlen(L.buf) + 1 - i);
					memcpy(L.buf + i - 3, L.tmp, strlen(L.tmp));
				}
				break;
			case 'v':
				c = L.buf[i + 1];
				i++;
				if (c != 'v') {
					break;
				}
				L.cursor += 4;
				break;
			case 'F':
				i++;
				break;
			case 'u':
				t = i - ((r != -1) + 1);
				L.grammar_state = 1;
				memmove(L.buf + t, L.buf + i + 1, strlen(L.buf) - i);
				i = t - 1;
				break;
			case 'U':
				t = i - ((r != -1) + 1);
				L.grammar_state = 2;
				memmove(L.buf + t, L.buf + i + 1, strlen(L.buf) - i);
				i = t - 1;
				break;
			case 'b':
				t = i - ((r != -1) + 1);
				L.grammar_state = 3;
				memmove(L.buf + t, L.buf + i + 1, strlen(L.buf) - i);
				i = t - 1;
				break;
			case 'B':
				t = i - ((r != -1) + 1);
				if (L.buf[t] == '%') {
					L.grammar_state = 4;
					memmove(L.buf + t, L.buf + i + 1, strlen(L.buf) - i);
					i = t - 1;
					break;
				}
				i++;
				break;
			case 'e':
				t = i - ((r != -1) + 1);
				L.grammar_state = 5;
				memmove(L.buf + t, L.buf + i + 1, strlen(L.buf) - i);
				i = t - 1;
				break;
			case 'E':
				t = i - ((r != -1) + 1);
				L.grammar_state = 6;
				memmove(L.buf + t, L.buf + i + 1, strlen(L.buf) - i);
				i = t - 1;
				break;
			case 'N':
				i++;
				if (r == -1) {
					break;
				}
				if (L.buf[i - 3] != '%' || L.buf[i - 2] == '$') {
					break;
				}
				L.cursor += 4;
				gm_FormatEntityTitleAndName(*(int*) (L.cursor - 4), r, (L.buf[i] - '0'), L.tmp);
				memmove(L.buf + i - 3 + strlen(L.tmp), L.buf + i, strlen(L.buf) + 2 - i);
				memcpy(L.buf + i - 3, L.tmp, strlen(L.tmp));
				break;
			case 'a':
				if (L.buf[i - 1] == '%') {
					L.cursor += 4;
					e = *(int*) (L.cursor - 4);
					sprintf(L.tmp, str_i_c, e, 0x14);
				}
				else {
					sprintf(L.tmp, str_c, 0x14);
				}
				memmove(L.buf + i - 1 + strlen(L.tmp), L.buf + i + 1, strlen(L.buf) - i + 1);
				memcpy(L.buf + i - 1, L.tmp, strlen(L.tmp));
				break;
			case 'D':
				L.cursor += 4;
				e = *(int*) (L.cursor - 4);
				gm_PackGameTime(L.fmt_scratch + 0xc, (void*) e);
				e = gm_GetSeasonFromDate(L.fmt_scratch + 0xc, *(short*) (L.fmt_scratch + 0xe));
				sprintf(L.tmp, str_s_i, g_14a5450[e]);
				memmove(L.buf + i - 1 + strlen(L.tmp), L.buf + i, strlen(L.buf) + 2 - i);
				memcpy(L.buf + i - 1, L.tmp, strlen(L.tmp));
				break;
			case 'G':
				L.cursor += 4;
				L.p = *(char**) (L.cursor - 4);
				i++;
				L.kind = 0;
				L.res = (int) L.p;
				j = *(unsigned char*) L.p;
				j = j * 14 + 0x48e;
				if (j <= 0x4800) {
					L.kind = txt_EntryVariantKinds[j];
					L.p = txt_TextEntries[j];
				}
				else {
					L.p = (char*) j;
				}
				if (r == -1) {
					L.k = 2;
					r = 1;
				}
				else {
					L.k = 3;
				}
				L.p = (char*) io_SelectDelimitedString(L.p, r, 4);
				if (L.p == 0) {
					L.p = txt_TextEntries[j];
				}
				if (((char*) L.res)[5] != 0) {
					sprintf(L.slot98, str_s_s_3, L.p, (char*) L.res + 5);
				}
				else {
					strcpy(L.slot98, L.p);
				}
				if (L.grammar_state == 0) {
					if (strlen(L.slot98) + i > 0x17cb) {
						return;
					}
					e = i - L.k;
					memmove(L.buf + e + strlen(L.slot98), L.buf + i, strlen(L.buf) + 2 - i);
					memcpy(L.buf + e, L.slot98, strlen(L.slot98));
					break;
				}
				e = i - L.k - 1;
				while (e >= 0) {
					if (crt_MbCurMax > 1) {
						L.res = __isctype(L.buf[e], 4);
					}
					else {
						L.res = ((unsigned char*) crt_CtypeTablePtr)[L.buf[e] * 2] & 4;
					}
					if (L.res != 0) {
						break;
					}
					if (L.buf[e] != 0x20) {
						e = -1;
						break;
					}
					e--;
				}
				if (L.grammar_state == 1 || L.grammar_state == 2) {
					L.res = io_SelectDelimitedString(io_DirectivePrefixU[L.kind], r, 4);
					if (e > -1) {
						L.k = io_CopyTrailingDigits(L.buf, e, L.slot1d8);
						sprintf(L.tmp, str_s_s_s, L.res, L.slot1d8, L.slot98);
					}
					else {
						sprintf(L.tmp, str_s_s, L.res, L.slot98);
					}
					if (main_GetLanguage() == 0 && L.grammar_state == 2) {
						L.tmp[0] = toupper(L.tmp[0]);
					}
				}
				if (L.grammar_state == 3 || L.grammar_state == 4) {
					L.res = io_SelectDelimitedString(io_DirectivePrefixB[L.kind], r, 4);
					if (e > -1) {
						L.k = io_CopyTrailingDigits(L.buf, e, L.slot118);
						sprintf(L.tmp, str_s_s_s, L.res, L.slot118, L.slot98);
					}
					else {
						sprintf(L.tmp, str_s_s, L.res, L.slot98);
					}
					if (main_GetLanguage() == 0 && L.grammar_state == 4) {
						L.tmp[0] = toupper(L.tmp[0]);
					}
				}
				if (L.grammar_state == 5 || L.grammar_state == 6) {
					L.res = io_SelectDelimitedString(io_DirectivePrefixE[L.kind], r, 4);
					if (e > -1) {
						L.k = io_CopyTrailingDigits(L.buf, e, L.slot158);
						sprintf(L.tmp, str_s_s_s, L.res, L.slot158, L.slot98);
					}
					else {
						sprintf(L.tmp, str_s_s, L.res, L.slot98);
					}
					if (main_GetLanguage() == 0 && L.grammar_state == 6) {
						L.tmp[0] = toupper(L.tmp[0]);
					}
				}
				if (strlen(L.tmp) + i > 0x17cb) {
					return;
				}
				e = i - L.k;
				memmove(L.buf + e + strlen(L.tmp), L.buf + i, strlen(L.buf) + 2 - i);
				memcpy(L.buf + e, L.tmp, strlen(L.tmp));
				L.grammar_state = 0;
				break;
			case 'r':
				memset(L.tab78, 0, 0x20);
				L.res = 0;
				j = L.buf[i + 1] - '1';
				if (j >= 0 && j <= 9) {
					L.res = j + 9;
				}
				e = i + 3;
				do {
					if (crt_MbCurMax > 1) {
						j = __isctype(L.buf[e], 4);
					}
					else {
						j = ((unsigned char*) crt_CtypeTablePtr)[L.buf[e] * 2] & 4;
					}
					e++;
				} while (j != 0);
				strncpy((char*) L.tab78, L.buf + i + 3, e - i - 4);
				j = atoi((char*) L.tab78);
				r = format_selector;
				while (r < txt_EntryCount) {
					if (txt_EntryVariantKinds[r] == L.res) {
						break;
					}
					r++;
				}
				if (r >= txt_EntryCount) {
					ReportClientMessage(str_io_Text_Missing_Random_Text_e_g_r1);
					break;
				}
				j = gm_RandomMod(j) & 0xffff;
				if (txt_TextEntries[j + r] == 0) {
					break;
				}
				L.p = txt_TextEntries[j + r];
				memmove(L.buf + i - 1 + strlen(L.p), L.buf + i, strlen(L.buf) - (i - e) + 5);
				memcpy(L.buf + i - 1, L.p, strlen(L.p));
				break;
			case '%':
				L.buf[i - 1] = 0x16;
				memmove(L.buf + i, L.buf + i + 1, strlen(L.buf) - i + 1);
				break;
			default:
				break;
			}
		}
		i++;
		if ((unsigned int) i < strlen(L.buf)) {
			continue;
		}
		break;
	}
done:
	strcpy(output, L.buf);
}

#undef IO_FORMAT_ENTITY_BASE
#if defined(REBREW_GOLDDE)
#undef txt_EntryVariantKinds
#undef io_DirectivePrefixB
#undef io_DirectivePrefixU
#undef io_DirectivePrefixE
#undef g_14a5450
#undef d2_ObjektNameTable
#undef str_s_s_s
#undef str_s_s
#undef str_s_s_3
#undef str_s_i
#undef str_io_Text_Missing_Random_Text_e_g_r1
#undef str_c
#undef str_0_ii_2
#undef str_i_c
#undef gm_ActiveTownIndex
#endif
