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
	char num[0x14];
	char fmt_scratch[0x38];
	struct {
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
	} scratch;
	struct {
		/* native scratch 0x2a0..0x397; its users are not yet identified.
		 * 0xfc makes the allocator save ebx/esi/edi and emit the native
		 * 0x332c chkstk immediate; it puts buf/tmp at 0x394/0x1b64. */
		char unrecovered[0xc0];
		char buf[0x17d0];
		char tmp[0x17d0];
	} text;
	register int i = 0;
	int flag;
	int kind;
	int grammar_state;
	char* p;
	char* cursor;
	int k;
	int res;
	register int e;
	register int r;
	int j;
	char c;

	grammar_state = 0;
	kind = 0;
	flag = 0;
	if (hst_CommandlineErrorFlag == 0) {
		return;
	}
	cursor = (char*) &format_selector + 4;
	memset(text.buf, 0, 0x17d0);
	if (format_selector < 0x4800) {
		p = txt_TextEntries[format_selector];
		if (p == 0) {
			return;
		}
		if (strlen(p) > 0x17c0) {
			return;
		}
		strncpy(text.buf, p, 0x17c0);
	}
	else {
		strcpy(text.buf, (char*) format_selector);
	}
	if (strlen(text.buf) == 0) {
		goto done;
	}
	for (;;) {
		if (i > 0x17d0) {
			break;
		}
		for (;;) {
			c = text.buf[i];
			if (c != '%' && c != '$' && c != '{') {
				break;
			}
			r = text.buf[++i] - '0';
			if (r < 0 || r > 9) {
				r = -1;
			}
			else {
				i++;
			}
			switch (text.buf[i]) {
			case 'C':
				i++;
				memset(output, 0, 0x80);
				break;
			case 'S':
			case 's':
				i++;
				cursor += 4;
				p = *(char**) (cursor - 4);
				j = (int) p;
				if (j > 0x4800) {
					p = (char*) j;
				}
				else {
					kind = txt_EntryVariantKinds[j];
					p = txt_TextEntries[j];
				}
				k = (r != -1) + 2;
				if (kind != 0xff) {
					if (r == -1) {
						r = 1;
					}
					if (text.buf[i - 1] == 's' && flag == 0) {
						p = (char*) io_SelectDelimitedString(p, r, 4);
					}
					else {
						p = (char*) io_SelectDelimitedString(p, r, 8);
					}
				}
				else if (p == 0) {
					p = txt_TextEntries[j];
				}
				if (grammar_state == 0) {
					if (strlen(p) + i > 0x17cb) {
						return;
					}
					e = i - k;
					memmove(text.buf + e + strlen(p), text.buf + i, strlen(text.buf) + 2 - i);
					memcpy(text.buf + e, p, strlen(p));
					i = e;
					break;
				}
				e = i - k - 1;
				while (e >= 0) {
					if (crt_MbCurMax > 1) {
						res = __isctype(text.buf[e], 4);
					}
					else {
						res = ((unsigned char*) crt_CtypeTablePtr)[text.buf[e] * 2] & 4;
					}
					if (res != 0) {
						break;
					}
					if (text.buf[e] != 0x20) {
						e = -1;
						break;
					}
					e--;
				}
				if (grammar_state == 1 || grammar_state == 2) {
					if (text.buf[i - 1] == 's' && flag == 0) {
						res = io_SelectDelimitedString(io_DirectivePrefixU[kind], r, 4);
					}
					else {
						res = io_SelectDelimitedString(io_DirectivePrefixU[kind], r, 8);
					}
					if (e <= -1) {
						sprintf(text.tmp, str_s_s, res, p);
					}
					else {
						k = io_CopyTrailingDigits(text.buf, e, scratch.slot258);
						sprintf(text.tmp, str_s_s_s, res, scratch.slot258, p);
						k = i - k;
					}
					if (main_GetLanguage() == 0 && grammar_state == 2) {
						text.tmp[0] = toupper(text.tmp[0]);
					}
				}
				if (grammar_state == 3 || grammar_state == 4) {
					if (text.buf[i - 1] == 's' && flag == 0) {
						res = io_SelectDelimitedString(io_DirectivePrefixB[kind], r, 4);
					}
					else {
						res = io_SelectDelimitedString(io_DirectivePrefixB[kind], r, 8);
					}
					if (e <= -1) {
						sprintf(text.tmp, str_s_s, res, p);
					}
					else {
						k = io_CopyTrailingDigits(text.buf, e, scratch.slot198);
						sprintf(text.tmp, str_s_s_s, res, scratch.slot198, p);
						k = i - k;
					}
					if (main_GetLanguage() == 0 && grammar_state == 4) {
						text.tmp[0] = toupper(text.tmp[0]);
					}
				}
				if (grammar_state == 5 || grammar_state == 6) {
					if (text.buf[i - 1] == 's' && flag == 0) {
						res = io_SelectDelimitedString(io_DirectivePrefixE[kind], r, 4);
					}
					else {
						res = io_SelectDelimitedString(io_DirectivePrefixE[kind], r, 8);
					}
					if (e <= -1) {
						sprintf(text.tmp, str_s_s, res, p);
					}
					else {
						k = io_CopyTrailingDigits(text.buf, e, scratch.slot218);
						sprintf(text.tmp, str_s_s_s, res, scratch.slot218, p);
						k = i - k;
					}
					if (main_GetLanguage() == 0 && grammar_state == 6) {
						text.tmp[0] = toupper(text.tmp[0]);
					}
				}
				if (strlen(text.tmp) + i > 0x17cb) {
					return;
				}
				e = i - k;
				memmove(text.buf + e + strlen(text.tmp), text.buf + i, strlen(text.buf) + 2 - i);
				memcpy(text.buf + e, text.tmp, strlen(text.tmp));
				i = e;
				grammar_state = 0;
				flag = 0;
				break;
			case 'i':
				c = text.buf[i + 1];
				if (c == 'i' || c == 'c' || c == 'b' || c == 'a' || c == 'n') {
					i += 2;
					break;
				}
				cursor += 4;
				if (r != -1) {
					j = *(int*) (cursor - 4);
					if (j > 1 || j == 0) {
						flag = 1;
					}
					sprintf(num, str_0_ii_2, r);
					sprintf(text.tmp, num, j);
					memmove(text.buf + i - 2 + strlen(text.tmp), text.buf + i, strlen(text.buf) + 1 - i);
					memcpy(text.buf + i - 2, text.tmp, strlen(text.tmp));
				}
				else {
					j = *(int*) (cursor - 4);
					if (j > 1 || j == 0) {
						flag = 1;
					}
					sprintf(text.tmp, "%i", j);
					e = i - 1;
					memmove(text.buf + e + strlen(text.tmp), text.buf + i + 1, strlen(text.buf) + 1 - i);
					memcpy(text.buf + e, text.tmp, strlen(text.tmp));
				}
				break;
			case 'I':
				if (r != -1) {
					itoa(r, fmt_scratch + 0x18, 10);
					strcpy(num, "%0");
					strcat(num, fmt_scratch + 0x18);
					strcat(num, "i");
					cursor += 4;
					j = *(int*) (cursor - 4);
					if (j > 1 || j == 0) {
						flag = 1;
					}
					sprintf(text.tmp, num, j);
					e = (strlen(text.tmp) + strlen(text.tmp) / 3);
					k = strlen(text.tmp);
					res = -1;
					j = e;
					while (k >= 0) {
						num[e] = text.tmp[k];
						e--;
						if (k != 0 && res > 0 && (res + 1) % 3 == 0) {
							num[e] = '.';
							e--;
						}
						res++;
						k--;
					}
					num[j] = 0;
					memmove(text.buf + i - 2 + strlen(num), text.buf + i, strlen(text.buf) + 1 - i);
					memcpy(text.buf + i - 2, num, strlen(num));
				}
				else {
					cursor += 4;
					j = *(int*) (cursor - 4);
					if (j > 1 || j == 0) {
						flag = 1;
					}
					if (j < 0) {
						sprintf(num, "%i", -j);
					}
					else {
						sprintf(num, "%i", j);
					}
					e = (strlen(num) + (strlen(num) - 1) / 3);
					k = strlen(num);
					res = -1;
					j = e;
					while (k >= 0) {
						text.tmp[e] = num[k];
						e--;
						if (k != 0 && res > 0 && (res + 1) % 3 == 0) {
							text.tmp[e] = '.';
							e--;
						}
						res++;
						k--;
					}
					text.tmp[j] = 0;
					if (j >= 0) {
						strcpy(scratch.slot298, text.tmp);
					}
					else {
						scratch.slot298[0] = '-';
						strcpy(scratch.slot298 + 1, text.tmp);
					}
					memmove(text.buf + i - 1 + strlen(scratch.slot298), text.buf + i + 1, strlen(text.buf) + 1 - i);
					memcpy(text.buf + i - 1, scratch.slot298, strlen(scratch.slot298));
				}
				break;
			case 'T':
				if (text.buf[i - 1] != '%') {
					break;
				}
				cursor += 4;
				res = *(int*) (cursor - 4);
				d2_FormatCurrencyString(res, gm_ActiveTownIndex[0], text.tmp);
				memmove(text.buf + i - 1 + strlen(text.tmp), text.buf + i + 1, strlen(text.buf) - i + 1);
				memcpy(text.buf + i - 1, text.tmp, strlen(text.tmp));
				break;
			case 'w':
				cursor += 4;
				res = *(int*) (cursor - 4);
				res = io_SelectDelimitedString(
					d2_ObjektNameTable[*(unsigned short*) (IO_FORMAT_ENTITY_BASE + res * 189 * 4) * 2],
					1,
					8
				);
				strcpy(text.tmp, (char*) res);
				memmove(text.buf + i - 1 + strlen(text.tmp), text.buf + i + 1, strlen(text.buf) - i + 1);
				memcpy(text.buf + i - 1, text.tmp, strlen(text.tmp));
				break;
			case 'f':
				res = text.buf[i + 1] - '0';
				if (res > 0 && res < 9) {
					i++;
				}
				else {
					res = 0;
				}
				if (r != -1) {
					itoa(r, fmt_scratch + 0x18, 10);
					strcpy(num, "%0");
					strcat(num, fmt_scratch + 0x18);
					itoa(res, fmt_scratch + 0x18, 10);
					strcat(num, ".");
					strcat(num, fmt_scratch + 0x18);
					strcat(num, "f");
					cursor += 8;
					{
						double d = *(double*) (cursor - 8);
						sprintf(text.tmp, num, d);
					}
					if (strlen(text.tmp) + i > 0x17cb) {
						return;
					}
					i++;
					memmove(text.buf + i - 4 + strlen(text.tmp), text.buf + i, strlen(text.buf) + 1 - i);
					memcpy(text.buf + i - 4, text.tmp, strlen(text.tmp));
				}
				else {
					itoa(res, fmt_scratch + 0x18, 10);
					strcpy(num, "%.");
					strcat(num, fmt_scratch + 0x18);
					strcat(num, "f");
					cursor += 8;
					{
						double d = *(double*) (cursor - 8);
						sprintf(text.tmp, num, d);
					}
					if (strlen(text.tmp) + i > 0x17cb) {
						return;
					}
					i++;
					memmove(text.buf + i - 3 + strlen(text.tmp), text.buf + i, strlen(text.buf) + 1 - i);
					memcpy(text.buf + i - 3, text.tmp, strlen(text.tmp));
				}
				break;
			case 'v':
				c = text.buf[i + 1];
				i++;
				if (c != 'v') {
					break;
				}
				cursor += 4;
				break;
			case 'F':
				i++;
				break;
			case 'u':
				e = i - ((r != -1) + 1);
				grammar_state = 1;
				memmove(text.buf + e, text.buf + i + 1, strlen(text.buf) - i);
				i = e - 1;
				break;
			case 'U':
				e = i - ((r != -1) + 1);
				grammar_state = 2;
				memmove(text.buf + e, text.buf + i + 1, strlen(text.buf) - i);
				i = e - 1;
				break;
			case 'b':
				e = i - ((r != -1) + 1);
				grammar_state = 3;
				memmove(text.buf + e, text.buf + i + 1, strlen(text.buf) - i);
				i = e - 1;
				break;
			case 'B':
				e = i - ((r != -1) + 1);
				if (text.buf[e] == '%') {
					grammar_state = 4;
					memmove(text.buf + e, text.buf + i + 1, strlen(text.buf) - i);
					i = e - 1;
					break;
				}
				i++;
				break;
			case 'e':
				e = i - ((r != -1) + 1);
				grammar_state = 5;
				memmove(text.buf + e, text.buf + i + 1, strlen(text.buf) - i);
				i = e - 1;
				break;
			case 'E':
				e = i - ((r != -1) + 1);
				grammar_state = 6;
				memmove(text.buf + e, text.buf + i + 1, strlen(text.buf) - i);
				i = e - 1;
				break;
			case 'N':
				i++;
				if (r == -1) {
					break;
				}
				if (text.buf[i - 3] != '%' || text.buf[i - 2] == '$') {
					break;
				}
				cursor += 4;
				gm_FormatEntityTitleAndName(*(int*) (cursor - 4), r, (text.buf[i] - '0'), text.tmp);
				memmove(text.buf + i - 3 + strlen(text.tmp), text.buf + i, strlen(text.buf) + 2 - i);
				memcpy(text.buf + i - 3, text.tmp, strlen(text.tmp));
				break;
			case 'a':
				if (text.buf[i - 1] == '%') {
					cursor += 4;
					res = *(int*) (cursor - 4);
					sprintf(text.tmp, str_i_c, res, 0x14);
					memmove(text.buf + i - 1 + strlen(text.tmp), text.buf + i + 1, strlen(text.buf) - i + 1);
					memcpy(text.buf + i - 1, text.tmp, strlen(text.tmp));
					break;
				}
				sprintf(text.tmp, str_c, 0x14);
				memmove(text.buf + i - 1 + strlen(text.tmp), text.buf + i + 1, strlen(text.buf) - i + 1);
				memcpy(text.buf + i - 1, text.tmp, strlen(text.tmp));
				break;
			case 'D':
				cursor += 4;
				res = *(int*) (cursor - 4);
				gm_PackGameTime(fmt_scratch + 0xc, (void*) res);
				res = gm_GetSeasonFromDate(fmt_scratch + 0xc, *(short*) (fmt_scratch + 0xe));
				sprintf(text.tmp, str_s_i, g_14a5450[res]);
				memmove(text.buf + i - 1 + strlen(text.tmp), text.buf + i, strlen(text.buf) + 2 - i);
				memcpy(text.buf + i - 1, text.tmp, strlen(text.tmp));
				break;
			case 'G':
				i++;
				cursor += 4;
				p = *(char**) (cursor - 4);
				res = (int) p;
				j = *(unsigned char*) p;
				j = j * 14 + 0x48e;
				if (j > 0x4800) {
					p = (char*) j;
				}
				else {
					kind = txt_EntryVariantKinds[j];
					p = txt_TextEntries[j];
				}
				if (r == -1) {
					k = 2;
					r = 1;
				}
				else {
					k = 3;
				}
				p = (char*) io_SelectDelimitedString(p, r, 4);
				if (p == 0) {
					p = txt_TextEntries[j];
				}
				if (((char*) res)[5] != 0) {
					sprintf(scratch.slot98, str_s_s_3, p, (char*) res + 5);
				}
				else {
					strcpy(scratch.slot98, p);
				}
				if (grammar_state == 0) {
					if (strlen(scratch.slot98) + i > 0x17cb) {
						return;
					}
					e = i - k;
					memmove(text.buf + e + strlen(scratch.slot98), text.buf + i, strlen(text.buf) + 2 - i);
					memcpy(text.buf + e, scratch.slot98, strlen(scratch.slot98));
					i = e;
					break;
				}
				e = i - k - 1;
				while (e >= 0) {
					if (crt_MbCurMax > 1) {
						res = __isctype(text.buf[e], 4);
					}
					else {
						res = ((unsigned char*) crt_CtypeTablePtr)[text.buf[e] * 2] & 4;
					}
					if (res != 0) {
						break;
					}
					if (text.buf[e] != 0x20) {
						e = -1;
						break;
					}
					e--;
				}
				if (grammar_state == 1 || grammar_state == 2) {
					res = io_SelectDelimitedString(io_DirectivePrefixU[kind], r, 4);
					if (e <= -1) {
						sprintf(text.tmp, str_s_s, res, scratch.slot98);
					}
					else {
						k = io_CopyTrailingDigits(text.buf, e, scratch.slot1d8);
						sprintf(text.tmp, str_s_s_s, res, scratch.slot1d8, scratch.slot98);
						k = i - k;
					}
					if (main_GetLanguage() == 0 && grammar_state == 2) {
						text.tmp[0] = toupper(text.tmp[0]);
					}
				}
				if (grammar_state == 3 || grammar_state == 4) {
					res = io_SelectDelimitedString(io_DirectivePrefixB[kind], r, 4);
					if (e <= -1) {
						sprintf(text.tmp, str_s_s, res, scratch.slot98);
					}
					else {
						k = io_CopyTrailingDigits(text.buf, e, scratch.slot118);
						sprintf(text.tmp, str_s_s_s, res, scratch.slot118, scratch.slot98);
						k = i - k;
					}
					if (main_GetLanguage() == 0 && grammar_state == 4) {
						text.tmp[0] = toupper(text.tmp[0]);
					}
				}
				if (grammar_state == 5 || grammar_state == 6) {
					res = io_SelectDelimitedString(io_DirectivePrefixE[kind], r, 4);
					if (e <= -1) {
						sprintf(text.tmp, str_s_s, res, scratch.slot98);
					}
					else {
						k = io_CopyTrailingDigits(text.buf, e, scratch.slot158);
						sprintf(text.tmp, str_s_s_s, res, scratch.slot158, scratch.slot98);
						k = i - k;
					}
					if (main_GetLanguage() == 0 && grammar_state == 6) {
						text.tmp[0] = toupper(text.tmp[0]);
					}
				}
				if (strlen(text.tmp) + i > 0x17cb) {
					return;
				}
				e = i - k;
				memmove(text.buf + e + strlen(text.tmp), text.buf + i, strlen(text.buf) + 2 - i);
				memcpy(text.buf + e, text.tmp, strlen(text.tmp));
				i = e;
				grammar_state = 0;
				break;
			case 'r':
				memset(scratch.tab78, 0, 0x20);
				res = 0;
				j = text.buf[i + 1] - '1';
				if (j >= 0 && j <= 9) {
					res = j;
					res += 9;
				}
				e = i + 3;
				do {
					if (crt_MbCurMax > 1) {
						res = __isctype(text.buf[e++], 4);
					}
					else {
						res = ((unsigned char*) crt_CtypeTablePtr)[text.buf[e++] * 2] & 4;
					}
				} while (res == 0);
				strncpy((char*) scratch.tab78, text.buf + i + 3, e - i - 4);
				j = atoi((char*) scratch.tab78);
				for (r = format_selector; r < txt_EntryCount; r++) {
					if (txt_EntryVariantKinds[r] == res) {
						break;
					}
				}
				if (r >= txt_EntryCount) {
					ReportClientMessage(str_io_Text_Missing_Random_Text_e_g_r1);
					break;
				}
				j = gm_RandomMod(j) & 0xffff;
				res = (int) txt_TextEntries[j + r];
				if (res == 0) {
					break;
				}
				p = (char*) res;
				memmove(text.buf + i - 1 + strlen(p), text.buf + i, strlen(text.buf) - (i - e) + 5);
				memcpy(text.buf + i - 1, p, strlen(p));
				break;
			case '%':
				text.buf[i - 1] = 0x16;
				memmove(text.buf + i, text.buf + i + 1, strlen(text.buf) - i + 1);
				break;
			default:
				break;
			}
		}
		i++;
		if (i < strlen(text.buf)) {
			continue;
		}
		break;
	}
done:
	strcpy(output, text.buf);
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
