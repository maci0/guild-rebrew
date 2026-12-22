#include <ctype.h>
#include <string.h>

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
 * directive digit in esi.  The 0xf8 size kept haupt_buf at the native 0x398 but
 * collapsed to two pushes and carried an extra spill slot for the index.
 * The 0xfc size adds 4 bytes of aggregate tail padding and leaves haupt_buf/zwischen_buf at
 * 0x394/0x1b64, four below native.  The small locals occupy 0x10..0x28; the
 * art slot is 0x20 here where the native one is 0x24.
 *
 * Native locals, offsets from the post-push esp:
 *   0x10 ergebnis, 0x14 k, 0x18 vararg walker, 0x1c grammatik_zustand,
 *   0x20 eingabe_zeiger, 0x24 art, 0x28 erfolg_flag, 0x2c zahl_buf[0x14], 0x40 format scratch,
 *   0x78 tab78[8], 0x98/0x118/0x158/0x198/0x1d8/0x218/0x258/0x298
 *   per-branch scratch, 0x398 haupt_buf[0x17d0], 0x1b68 zwischen_buf[0x17d0].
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
 * S/s grammatik_zustand 1..4 blocks) and short by a few hundred bytes from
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
int _isctype(int, int);
int sprintf(char*, const char*, ...);

/* Native operand pairs TL0x51af00 / DE0x505970; these are views, not storage. */
#if defined(REBREW_GOLDDETL)
#define io_DirectivePrefixB ((char**) ((char*) txt_TextEntries + 0xe0))
#define io_DirectivePrefixU ((char**) ((char*) txt_TextEntries + 0xec))
#define io_DirectivePrefixE ((char**) ((char*) txt_TextEntries + 0xf8))
#define g_14a5450 ((char**) ((char*) txt_TextEntries + 0x130))
#define d2_ObjektNameTable ((char**) ((char*) txt_TextEntries + 0x26a0))
#define IO_FORMAT_ENTITY_BASE 0x810154
#elif defined(REBREW_GOLD)
#define IO_FORMAT_ENTITY_BASE 0x7e3f94
#else
#define IO_FORMAT_ENTITY_BASE 0x8680b4
#endif

/* ADDRESS: GOLDDETL 0x00505970 */
/* ADDRESS: GOLDDE 0x005176d0 */
void io_FormatTextBuffer(char* output, int format_selector, ...)
{
	char zahl_buf[0x14];
	char format_scratch[0x38];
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
		 * 0x332c chkstk immediate; it puts haupt_buf/zwischen_buf at 0x394/0x1b64. */
		char unrecovered[0xc0];
		char haupt_buf[0x17d0];
		char zwischen_buf[0x17d0];
	} text;
	register int i = 0;
	int erfolg_flag;
	int art;
	int grammatik_zustand;
	char* eingabe_zeiger;
	char* cursor;
	int k;
	int ergebnis;
	register int e;
	register int r;
	int j;
	char c;

	grammatik_zustand = 0;
	art = 0;
	erfolg_flag = 0;
	if (hst_CommandlineErrorFlag == 0) {
		return;
	}
	cursor = (char*) &format_selector + 4;
	memset(text.haupt_buf, 0, 0x17d0);
	if (format_selector < 0x4800) {
		eingabe_zeiger = txt_TextEntries[format_selector];
		if (eingabe_zeiger == 0) {
			return;
		}
		if (strlen(eingabe_zeiger) > 0x17c0) {
			return;
		}
		strncpy(text.haupt_buf, eingabe_zeiger, 0x17c0);
	}
	else {
		strcpy(text.haupt_buf, (char*) format_selector);
	}
	if (strlen(text.haupt_buf) == 0) {
		goto done;
	}
	for (;;) {
		if (i > 0x17d0) {
			break;
		}
		for (;;) {
			c = text.haupt_buf[i];
			if (c != '%' && c != '$' && c != '{') {
				break;
			}
			r = text.haupt_buf[++i] - '0';
			if (r < 0 || r > 9) {
				r = -1;
			}
			else {
				i++;
			}
			switch (text.haupt_buf[i]) {
			case 'C':
				i++;
				memset(output, 0, 0x80);
				break;
			case 'S':
			case 's':
				i++;
				cursor += 4;
				eingabe_zeiger = *(char**) (cursor - 4);
				j = (int) eingabe_zeiger;
				if (j > 0x4800) {
					j = j;
				}
				else {
					art = txt_EntryVariantKinds[j];
					j = (int) txt_TextEntries[j];
				}
				k = (r != -1) + 2;
				eingabe_zeiger = (char*) j;
				if (art != 0xff) {
					if (r == -1) {
						r = 1;
					}
					if (text.haupt_buf[i - 1] == 's' && erfolg_flag == 0) {
						eingabe_zeiger = (char*) io_SelectDelimitedString(eingabe_zeiger, r, 4);
					}
					else {
						eingabe_zeiger = (char*) io_SelectDelimitedString(eingabe_zeiger, r, 8);
					}
				}
				else if (eingabe_zeiger == 0) {
					eingabe_zeiger = txt_TextEntries[j];
				}
				if (grammatik_zustand == 0) {
					if (strlen(eingabe_zeiger) + i > 0x17cb) {
						return;
					}
					e = i - k;
					memmove(
						text.haupt_buf + e + strlen(eingabe_zeiger),
						text.haupt_buf + i,
						strlen(text.haupt_buf) + 2 - i
					);
					memcpy(text.haupt_buf + e, eingabe_zeiger, strlen(eingabe_zeiger));
					i = e;
					break;
				}
				e = i - k - 1;
				while (e >= 0) {
					if (crt_MbCurMax > 1) {
						ergebnis = _isctype(text.haupt_buf[e], 4);
					}
					else {
						ergebnis = ((unsigned char*) crt_CtypeTablePtr)[text.haupt_buf[e] * 2] & 4;
					}
					if (ergebnis != 0) {
						break;
					}
					if (text.haupt_buf[e] != 0x20) {
						e = -1;
						break;
					}
					e--;
				}
				if (grammatik_zustand == 1 || grammatik_zustand == 2) {
					if (text.haupt_buf[i - 1] == 's' && erfolg_flag == 0) {
						ergebnis = io_SelectDelimitedString(io_DirectivePrefixU[art], r, 4);
					}
					else {
						ergebnis = io_SelectDelimitedString(io_DirectivePrefixU[art], r, 8);
					}
					if (e <= (0) - 1) {
						sprintf(text.zwischen_buf, str_s_s, ergebnis, eingabe_zeiger);
					}
					else {
						k = io_CopyTrailingDigits(text.haupt_buf, e, scratch.slot258);
						sprintf(text.zwischen_buf, str_s_s_s, ergebnis, scratch.slot258, eingabe_zeiger);
						k = i - k;
					}
					if (main_GetLanguage() == 0 && grammatik_zustand == 2) {
						text.zwischen_buf[0] = toupper(text.zwischen_buf[0]);
					}
				}
				if (grammatik_zustand == 3 || grammatik_zustand == 4) {
					if (text.haupt_buf[i - 1] == 's' && erfolg_flag == 0) {
						ergebnis = io_SelectDelimitedString(io_DirectivePrefixB[art], r, 4);
					}
					else {
						ergebnis = io_SelectDelimitedString(io_DirectivePrefixB[art], r, 8);
					}
					if (e <= -1) {
						sprintf(text.zwischen_buf, str_s_s, ergebnis, eingabe_zeiger);
					}
					else {
						k = io_CopyTrailingDigits(text.haupt_buf, e, scratch.slot198);
						sprintf(text.zwischen_buf, str_s_s_s, ergebnis, scratch.slot198, eingabe_zeiger);
						k = i - k;
					}
					if (main_GetLanguage() == 0 && grammatik_zustand == 4) {
						text.zwischen_buf[0] = toupper(text.zwischen_buf[0]);
					}
				}
				if (grammatik_zustand == 5 || grammatik_zustand == 6) {
					if (text.haupt_buf[i - 1] == 's' && erfolg_flag == 0) {
						ergebnis = io_SelectDelimitedString(io_DirectivePrefixE[art], r, 4);
					}
					else {
						ergebnis = io_SelectDelimitedString(io_DirectivePrefixE[art], r, 8);
					}
					if (e <= -1) {
						sprintf(text.zwischen_buf, str_s_s, ergebnis, eingabe_zeiger);
					}
					else {
						k = io_CopyTrailingDigits(text.haupt_buf, e, scratch.slot218);
						sprintf(text.zwischen_buf, str_s_s_s, ergebnis, scratch.slot218, eingabe_zeiger);
						k = i - k;
					}
					if (main_GetLanguage() == 0 && grammatik_zustand == 6) {
						text.zwischen_buf[0] = toupper(text.zwischen_buf[0]);
					}
				}
				if (strlen(text.zwischen_buf) + i > 0x17cb) {
					return;
				}
				e = i - k;
				memmove(
					text.haupt_buf + e + strlen(text.zwischen_buf),
					text.haupt_buf + i,
					strlen(text.haupt_buf) + 2 - i
				);
				memcpy(text.haupt_buf + e, text.zwischen_buf, strlen(text.zwischen_buf));
				i = e;
				grammatik_zustand = 0;
				erfolg_flag = 0;
				break;
			case 'i':
				c = text.haupt_buf[i + 1];
				if (c == 'i' || c == 'c' || c == 'b' || c == 'a' || c == 'n') {
					i += 2;
					break;
				}
				cursor += 4;
				if (r != -1) {
					j = *(int*) (cursor - 4);
					if (j > 1 || j == 0) {
						erfolg_flag = 1;
					}
					sprintf(zahl_buf, str_0_ii_2, r);
					sprintf(text.zwischen_buf, zahl_buf, j);
					memmove(
						text.haupt_buf + i - 2 + strlen(text.zwischen_buf),
						text.haupt_buf + i,
						strlen(text.haupt_buf) + 1 - i
					);
					memcpy(text.haupt_buf + i - 2, text.zwischen_buf, strlen(text.zwischen_buf));
				}
				else {
					j = *(int*) (cursor - 4);
					if (j > 1 || j == 0) {
						erfolg_flag = 1;
					}
					sprintf(text.zwischen_buf, "%i", j);
					e = i - 1;
					memmove(
						text.haupt_buf + e + strlen(text.zwischen_buf),
						text.haupt_buf + i + 1,
						strlen(text.haupt_buf) + 1 - i
					);
					memcpy(text.haupt_buf + e, text.zwischen_buf, strlen(text.zwischen_buf));
				}
				break;
			case 'I':
				if (r != -1) {
					itoa(r, format_scratch + 0x18, 10);
					strcpy(zahl_buf, "%0");
					strcat(zahl_buf, format_scratch + 0x18);
					strcat(zahl_buf, "i");
					cursor += 4;
					j = *(int*) (cursor - 4);
					if (j > 1 || j == 0) {
						erfolg_flag = 1;
					}
					sprintf(text.zwischen_buf, zahl_buf, j);
					e = (strlen(text.zwischen_buf) + strlen(text.zwischen_buf) / 3);
					ergebnis = -1;
					k = strlen(text.zwischen_buf);
					j = e;
					while (k >= 0) {
						zahl_buf[e] = text.zwischen_buf[k];
						e--;
						if (k != 0 && ergebnis > 0 && (ergebnis + 1) % 3 == 0) {
							zahl_buf[e] = '.';
							e--;
						}
						ergebnis++;
						k--;
					}
					zahl_buf[j] = 0;
					memmove(
						text.haupt_buf + i - 2 + strlen(zahl_buf),
						text.haupt_buf + i,
						strlen(text.haupt_buf) + 1 - i
					);
					memcpy(text.haupt_buf + i - 2, zahl_buf, strlen(zahl_buf));
				}
				else {
					cursor += 4;
					j = *(int*) (cursor - 4);
					if (j > 1 || j == 0) {
						erfolg_flag = 1;
					}
					if (j < 0) {
						sprintf(zahl_buf, "%i", -j);
					}
					else {
						sprintf(zahl_buf, "%i", j);
					}
					e = (strlen(zahl_buf) + (strlen(zahl_buf) - 1) / 3);
					k = strlen(zahl_buf);
					ergebnis = -1;
					j = e;
					while (k >= 0) {
						text.zwischen_buf[e] = zahl_buf[k];
						e--;
						if (k != 0 && ergebnis > 0 && (ergebnis + 1) % 3 == 0) {
							text.zwischen_buf[e] = '.';
							e--;
						}
						ergebnis++;
						k--;
					}
					text.zwischen_buf[j] = 0;
					if (j >= 0) {
						strcpy(scratch.slot298, text.zwischen_buf);
					}
					else {
						scratch.slot298[0] = '-';
						strcpy(scratch.slot298 + 1, text.zwischen_buf);
					}
					memmove(
						text.haupt_buf + i - 1 + strlen(scratch.slot298),
						text.haupt_buf + i + 1,
						strlen(text.haupt_buf) + 1 - i
					);
					memcpy(text.haupt_buf + i - 1, scratch.slot298, strlen(scratch.slot298));
				}
				break;
			case 'T':
				if (text.haupt_buf[i - 1] != '%') {
					break;
				}
				cursor += 4;
				ergebnis = *(int*) (cursor - 4);
				d2_FormatCurrencyString(ergebnis, gm_ActiveTownIndex[0], text.zwischen_buf);
				memmove(
					text.haupt_buf + i - 1 + strlen(text.zwischen_buf),
					text.haupt_buf + i + 1,
					strlen(text.haupt_buf) - i + 1
				);
				memcpy(text.haupt_buf + i - 1, text.zwischen_buf, strlen(text.zwischen_buf));
				break;
			case 'w':
				cursor += 4;
				ergebnis = *(int*) (cursor - 4);
				ergebnis = io_SelectDelimitedString(
					d2_ObjektNameTable[*(unsigned short*) (IO_FORMAT_ENTITY_BASE + ergebnis * 189 * 4) * 2],
					1,
					8
				);
				strcpy(text.zwischen_buf, (char*) ergebnis);
				memmove(
					text.haupt_buf + i - 1 + strlen(text.zwischen_buf),
					text.haupt_buf + i + 1,
					strlen(text.haupt_buf) - i + 1
				);
				memcpy(text.haupt_buf + i - 1, text.zwischen_buf, strlen(text.zwischen_buf));
				break;
			case 'f':
				ergebnis = text.haupt_buf[i + 1] - '0';
				if (ergebnis > 0 && ergebnis < 9) {
					i++;
				}
				else {
					ergebnis = 0;
				}
				if (r != -1) {
					itoa(r, format_scratch + 0x18, 10);
					strcpy(zahl_buf, "%0");
					strcat(zahl_buf, format_scratch + 0x18);
					itoa(ergebnis, format_scratch + 0x18, 10);
					strcat(zahl_buf, ".");
					strcat(zahl_buf, format_scratch + 0x18);
					strcat(zahl_buf, "f");
					cursor += 8;
					{
						double d = *(double*) (cursor - 8);
						sprintf(text.zwischen_buf, zahl_buf, d);
					}
					if (strlen(text.zwischen_buf) + i > 0x17cb) {
						return;
					}
					i++;
					memmove(
						text.haupt_buf + i - 4 + strlen(text.zwischen_buf),
						text.haupt_buf + i,
						strlen(text.haupt_buf) + 1 - i
					);
					memcpy(text.haupt_buf + i - 4, text.zwischen_buf, strlen(text.zwischen_buf));
				}
				else {
					itoa(ergebnis, format_scratch + 0x18, 10);
					strcpy(zahl_buf, "%.");
					strcat(zahl_buf, format_scratch + 0x18);
					strcat(zahl_buf, "f");
					cursor += 8;
					{
						double d = *(double*) (cursor - 8);
						sprintf(text.zwischen_buf, zahl_buf, d);
					}
					if (strlen(text.zwischen_buf) + i > 0x17cb) {
						return;
					}
					i++;
					memmove(
						text.haupt_buf + i - 3 + strlen(text.zwischen_buf),
						text.haupt_buf + i,
						strlen(text.haupt_buf) + 1 - i
					);
					memcpy(text.haupt_buf + i - 3, text.zwischen_buf, strlen(text.zwischen_buf));
				}
				break;
			case 'v':
				c = text.haupt_buf[i + 1];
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
				e = i - (r != -1) - 1;
				grammatik_zustand = 1;
				memmove(text.haupt_buf + e, text.haupt_buf + i + 1, strlen(text.haupt_buf) - i);
				i = e - 1;
				break;
			case 'U':
				e = i - (r != -1) - 1;
				grammatik_zustand = 2;
				memmove(text.haupt_buf + e, text.haupt_buf + i + 1, strlen(text.haupt_buf) - i);
				i = e - 1;
				break;
			case 'b':
				e = i - (r != -1) - 1;
				grammatik_zustand = 3;
				memmove(text.haupt_buf + e, text.haupt_buf + i + 1, strlen(text.haupt_buf) - i);
				i = e - 1;
				break;
			case 'B':
				e = i - (r != -1) - 1;
				if (text.haupt_buf[e] == '%') {
					grammatik_zustand = 4;
					memmove(text.haupt_buf + e, text.haupt_buf + i + 1, strlen(text.haupt_buf) - i);
					i = e - 1;
					break;
				}
				i++;
				break;
			case 'e':
				e = i - (r != -1) - 1;
				grammatik_zustand = 5;
				memmove(text.haupt_buf + e, text.haupt_buf + i + 1, strlen(text.haupt_buf) - i);
				i = e - 1;
				break;
			case 'E':
				e = i - (r != -1) - 1;
				grammatik_zustand = 6;
				memmove(text.haupt_buf + e, text.haupt_buf + i + 1, strlen(text.haupt_buf) - i);
				i = e - 1;
				break;
			case 'N':
				i++;
				if (r == -1) {
					break;
				}
				if (text.haupt_buf[i - 3] != '%' || text.haupt_buf[i - 2] == '$') {
					break;
				}
				cursor += 4;
				gm_FormatEntityTitleAndName(*(int*) (cursor - 4), r, (text.haupt_buf[i] - '0'), text.zwischen_buf);
				memmove(
					text.haupt_buf + i - 3 + strlen(text.zwischen_buf),
					text.haupt_buf + i,
					strlen(text.haupt_buf) + 2 - i
				);
				memcpy(text.haupt_buf + i - 3, text.zwischen_buf, strlen(text.zwischen_buf));
				break;
			case 'a':
				if (text.haupt_buf[i - 1] == '%') {
					cursor += 4;
					ergebnis = *(int*) (cursor - 4);
					sprintf(text.zwischen_buf, str_i_c, ergebnis, 0x14);
					memmove(
						text.haupt_buf + i - 1 + strlen(text.zwischen_buf),
						text.haupt_buf + i + 1,
						strlen(text.haupt_buf) - i + 1
					);
					memcpy(text.haupt_buf + i - 1, text.zwischen_buf, strlen(text.zwischen_buf));
					break;
				}
				sprintf(text.zwischen_buf, str_c, 0x14);
				memmove(
					text.haupt_buf + i - 1 + strlen(text.zwischen_buf),
					text.haupt_buf + i + 1,
					strlen(text.haupt_buf) - i + 1
				);
				memcpy(text.haupt_buf + i - 1, text.zwischen_buf, strlen(text.zwischen_buf));
				break;
			case 'D':
				cursor += 4;
				ergebnis = *(int*) (cursor - 4);
				gm_PackGameTime(format_scratch + 0xc, (void*) ergebnis);
				ergebnis = gm_GetSeasonFromDate(format_scratch + 0xc, *(short*) (format_scratch + 0xe));
				sprintf(text.zwischen_buf, str_s_i, g_14a5450[ergebnis]);
				memmove(
					text.haupt_buf + i - 1 + strlen(text.zwischen_buf),
					text.haupt_buf + i,
					strlen(text.haupt_buf) + 2 - i
				);
				memcpy(text.haupt_buf + i - 1, text.zwischen_buf, strlen(text.zwischen_buf));
				break;
			case 'G':
				i++;
				cursor += 4;
				eingabe_zeiger = *(char**) (cursor - 4);
				ergebnis = (int) eingabe_zeiger;
				j = *(unsigned char*) eingabe_zeiger;
				j = j * 14 + 0x48e;
				if (j > 0x4800) {
					eingabe_zeiger = (char*) j;
				}
				else {
					eingabe_zeiger = txt_TextEntries[j];
					art = txt_EntryVariantKinds[j];
				}
				if (r == -1) {
					k = 2;
					r = 1;
				}
				else {
					k = 3;
				}
				eingabe_zeiger = (char*) io_SelectDelimitedString(eingabe_zeiger, r, 4);
				if (eingabe_zeiger == 0) {
					eingabe_zeiger = txt_TextEntries[j];
				}
				if (((char*) ergebnis)[5] != 0) {
					sprintf(scratch.slot98, str_s_s_3, eingabe_zeiger, (char*) ergebnis + 5);
				}
				else {
					strcpy(scratch.slot98, eingabe_zeiger);
				}
				if (grammatik_zustand == 0) {
					if (strlen(scratch.slot98) + i > 0x17cb) {
						return;
					}
					e = i - k;
					memmove(
						text.haupt_buf + e + strlen(scratch.slot98),
						text.haupt_buf + i,
						strlen(text.haupt_buf) + 2 - i
					);
					memcpy(text.haupt_buf + e, scratch.slot98, strlen(scratch.slot98));
					i = e;
					break;
				}
				e = i - k - 1;
				while (e >= 0) {
					if (crt_MbCurMax > 1) {
						ergebnis = _isctype(text.haupt_buf[e], 4);
					}
					else {
						ergebnis = ((unsigned char*) crt_CtypeTablePtr)[text.haupt_buf[e] * 2] & 4;
					}
					if (ergebnis != 0) {
						break;
					}
					if (text.haupt_buf[e] != 0x20) {
						e = -1;
						break;
					}
					e--;
				}
				if (grammatik_zustand == 1 || grammatik_zustand == 2) {
					ergebnis = io_SelectDelimitedString(io_DirectivePrefixU[art], r, 4);
					if (e <= -1) {
						sprintf(text.zwischen_buf, str_s_s, ergebnis, scratch.slot98);
					}
					else {
						k = io_CopyTrailingDigits(text.haupt_buf, e, scratch.slot1d8);
						sprintf(text.zwischen_buf, str_s_s_s, ergebnis, scratch.slot1d8, scratch.slot98);
						k = i - k;
					}
					if (main_GetLanguage() == 0 && grammatik_zustand == 2) {
						text.zwischen_buf[0] = toupper(text.zwischen_buf[0]);
					}
				}
				if (grammatik_zustand == 3 || grammatik_zustand == 4) {
					ergebnis = io_SelectDelimitedString(io_DirectivePrefixB[art], r, 4);
					if (e <= -1) {
						sprintf(text.zwischen_buf, str_s_s, ergebnis, scratch.slot98);
					}
					else {
						k = io_CopyTrailingDigits(text.haupt_buf, e, scratch.slot118);
						sprintf(text.zwischen_buf, str_s_s_s, ergebnis, scratch.slot118, scratch.slot98);
						k = i - k;
					}
					if (main_GetLanguage() == 0 && grammatik_zustand == 4) {
						text.zwischen_buf[0] = toupper(text.zwischen_buf[0]);
					}
				}
				if (grammatik_zustand == 5 || grammatik_zustand == 6) {
					ergebnis = io_SelectDelimitedString(io_DirectivePrefixE[art], r, 4);
					if (e <= -1) {
						sprintf(text.zwischen_buf, str_s_s, ergebnis, scratch.slot98);
					}
					else {
						k = io_CopyTrailingDigits(text.haupt_buf, e, scratch.slot158);
						sprintf(text.zwischen_buf, str_s_s_s, ergebnis, scratch.slot158, scratch.slot98);
						k = i - k;
					}
					if (main_GetLanguage() == 0 && grammatik_zustand == 6) {
						text.zwischen_buf[0] = toupper(text.zwischen_buf[0]);
					}
				}
				if (strlen(text.zwischen_buf) + i > 0x17cb) {
					return;
				}
				e = i - k;
				memmove(
					text.haupt_buf + e + strlen(text.zwischen_buf),
					text.haupt_buf + i,
					strlen(text.haupt_buf) + 2 - i
				);
				memcpy(text.haupt_buf + e, text.zwischen_buf, strlen(text.zwischen_buf));
				i = e;
				grammatik_zustand = 0;
				break;
			case 'r':
				memset(scratch.tab78, 0, 0x20);
				ergebnis = 0;
				j = text.haupt_buf[i + 1] - '1';
				if (j >= 0 && j <= 9) {
					ergebnis = j;
					ergebnis += 9;
				}
				e = i + 3;
				do {
					if (crt_MbCurMax > 1) {
						ergebnis = _isctype(text.haupt_buf[e++], 4);
					}
					else {
						ergebnis = ((unsigned char*) crt_CtypeTablePtr)[text.haupt_buf[e++] * 2] & 4;
					}
				} while (ergebnis == 0);
				strncpy((char*) scratch.tab78, text.haupt_buf + i + 3, e - i - 4);
				j = atoi((char*) scratch.tab78);
				for (r = format_selector; r < txt_EntryCount; r++) {
					if (txt_EntryVariantKinds[r] == ergebnis) {
						break;
					}
				}
				if (r >= txt_EntryCount) {
					ReportClientMessage(str_io_Text_Missing_Random_Text_e_g_r1);
					break;
				}
				j = gm_RandomMod(j) & 0xffff;
				ergebnis = (int) txt_TextEntries[j + r];
				if (ergebnis == 0) {
					break;
				}
				eingabe_zeiger = (char*) ergebnis;
				memmove(
					text.haupt_buf + i - 1 + strlen(eingabe_zeiger),
					text.haupt_buf + i,
					strlen(text.haupt_buf) - (i - e) + 5
				);
				memcpy(text.haupt_buf + i - 1, eingabe_zeiger, strlen(eingabe_zeiger));
				break;
			case '%':
				text.haupt_buf[i - 1] = 0x16;
				memmove(text.haupt_buf + i, text.haupt_buf + i + 1, strlen(text.haupt_buf) - i + 1);
				break;
			default:
				break;
			}
		}
		i++;
		if (i < strlen(text.haupt_buf)) {
			continue;
		}
		break;
	}
done:
	strcpy(output, text.haupt_buf);
}

#undef IO_FORMAT_ENTITY_BASE
#if defined(REBREW_GOLDDETL)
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
