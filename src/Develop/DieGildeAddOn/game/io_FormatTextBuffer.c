#include <ctype.h>
#include <string.h>

/*
 * io_Text-family output-buffer grammar expansion (attested "io_Text()"
 * diagnostic at 0x51c68a).
 *
 * arg1 out buffer, arg2 text id (<0x4800 indexes txt_TextEntries) or a direct
 * char* template, then printf-style varargs read through one walking
 * pointer.  The 22-case dispatch covers % B C D E F G I N S T U a b e f i r
 * u v w; the case bodies are laid out in native order.
 *
 * Native frame, offsets from the post-push esp:
 *   0x10 ergebnis, 0x14 k, 0x18 cursor, 0x1c grammatik_zustand,
 *   0x20 eingabe_zeiger, 0x24 art, 0x28 erfolg_flag, 0x2c zahl_buf[0x20],
 *   0x4c datum (12 bytes), 0x58 itoa_buf[0x20], 0x78 tab78[0x20],
 *   0x98 slot98[0x80], 0x118..0x258 six 0x40 buffers, 0x298 slot298[0x100],
 *   0x398 haupt_buf[0x17d0], 0x1b68 zwischen_buf[0x17d0].
 * Each directive keeps its own result local; they all share 0x10.
 */

extern int hst_CommandlineErrorFlag;
#include "Develop/Units/vfs/txt_text_entries.h"
extern int txt_EntryVariantKinds[];
extern char* io_DirectivePrefixB[];
extern char* io_DirectivePrefixU[];
extern char* io_DirectivePrefixE[];
extern char* g_14a5450[];
extern char gm_TownTable[];
extern int crt_MbCurMax;
extern int crt_CtypeTablePtr;
extern int txt_EntryCount;
extern char gm_ActiveTownIndex[];

char* io_SelectDelimitedString(char*, int, int);
int atoi(const char*);
char* itoa(int, char*, int);
int io_CopyTrailingDigits(char*, int, char*);
int main_GetLanguage(void);
void gm_PackGameTime(int, void*);
int gm_GetSeasonFromDate(void*);
void d2_FormatCurrencyString(int value, unsigned char mode, char* dst);
int gm_FormatEntityTitleAndName(int, unsigned char, unsigned char, char*);
int ReportMessage(char*);
int gm_RandomMod(unsigned short);
int sprintf(char*, const char*, ...);

#define d2_ObjektNameTable ((char**) ((char*) txt_TextEntries + 0x26a0))

/* Native operand pairs TL0x51af00 / DE0x505970; these are views, not storage. */
#if defined(REBREW_GOLDDETL)
#define io_DirectivePrefixB ((char**) ((char*) txt_TextEntries + 0xe0))
#define io_DirectivePrefixU ((char**) ((char*) txt_TextEntries + 0xec))
#define io_DirectivePrefixE ((char**) ((char*) txt_TextEntries + 0xf8))
#define g_14a5450 ((char**) ((char*) txt_TextEntries + 0x130))
#define IO_FORMAT_ENTITY_BASE ((int) gm_TownTable + 0x54)
#elif defined(REBREW_GOLD)
#define IO_FORMAT_ENTITY_BASE ((int) gm_TownTable + 0x54)
#else
#define IO_FORMAT_ENTITY_BASE ((int) gm_TownTable + 0x54)
#endif

#define NEXT_ARG(type) (*(type*) ((cursor += sizeof(type)) - sizeof(type)))
#define BEFORE(s) (haupt_buf + (i + strlen(s) - 1))

/* ADDRESS: GOLDTL 0x0051af00 */
/* ADDRESS: GOLDDETL 0x00505970 */
/* ADDRESS: GOLDDE 0x005176d0 */
void io_FormatTextBuffer(char* output, int format_selector, ...)
{
	char haupt_buf[0x17d0];
	char zwischen_buf[0x17d0];
	char slot298[0x100];
	char slot98[0x80];
	char slot258[0x40];
	char slot198[0x40];
	char slot218[0x40];
	char slot1d8[0x40];
	char slot118[0x40];
	char slot158[0x40];
	char tab78[0x20];
	char zahl_buf[0x20];
	char itoa_buf[0x20];
	short datum[6];
	int i = 0;
	int erfolg_flag;
	int art;
	int grammatik_zustand;
	char* eingabe_zeiger;
	char* cursor;
	char* vorlage;
	char* wort;
	int k;
	int e;
	int r;
	int j;
	int wert;
	int ergebnis;
	int stellen;
	int entity;
	int nachkomma;
	int eintrag;
	int zufall;
	char c;

	grammatik_zustand = 0;
	art = 0;
	erfolg_flag = 0;
	if (hst_CommandlineErrorFlag == 0) {
		return;
	}
	cursor = (char*) &format_selector + 4;
	memset(haupt_buf, 0, 0x17d0);
	if (format_selector < 0x4800) {
		vorlage = txt_TextEntries[format_selector];
		if (vorlage == 0) {
			return;
		}
		if (strlen(vorlage) > 0x17c0) {
			return;
		}
		strncpy(haupt_buf, vorlage, 0x17c0);
	}
	else {
		strcpy(haupt_buf, (char*) format_selector);
	}
	if (strlen(haupt_buf) == 0) {
		goto done;
	}
	for (;;) {
		if (i > 0x17d0) {
			break;
		}
		for (;;) {
			c = haupt_buf[i];
			if (c != '%' && c != '$' && c != '{') {
				break;
			}
			r = haupt_buf[++i] - '0';
			if (r < 0 || r > 9) {
				r = -1;
			}
			else {
				i++;
			}
			switch (haupt_buf[i]) {
			case 'C':
				i++;
				memset(output, 0, 0x80);
				break;
			case 'S':
			case 's':
				i++;
				j = NEXT_ARG(int);
				if (j > 0x4800) {
					eingabe_zeiger = (char*) j;
				}
				else {
					art = txt_EntryVariantKinds[j];
					eingabe_zeiger = txt_TextEntries[j];
				}
				k = (r != -1) + 2;
				if (art != 0xff) {
					if (r == -1) {
						r = 1;
					}
					if (haupt_buf[i - 1] == 's' && erfolg_flag == 0) {
						eingabe_zeiger = io_SelectDelimitedString(eingabe_zeiger, r, 4);
					}
					else {
						eingabe_zeiger = io_SelectDelimitedString(eingabe_zeiger, r, 8);
					}
				}
				else if (eingabe_zeiger == 0) {
					eingabe_zeiger = txt_TextEntries[j];
				}
				if (grammatik_zustand == 0) {
					if (strlen(eingabe_zeiger) + i > 0x17cb) {
						return;
					}
					ergebnis = i - k;
					memmove(haupt_buf + ergebnis + strlen(eingabe_zeiger), haupt_buf + i, strlen(haupt_buf) + 2 - i);
					memcpy(haupt_buf + ergebnis, eingabe_zeiger, strlen(eingabe_zeiger));
					i = ergebnis;
				}
				else {
					for (e = i - k - 1; e >= 0; e--) {
						if (isdigit(haupt_buf[e])) {
							break;
						}
						if (haupt_buf[e] != ' ') {
							e = -1;
							break;
						}
					}
					if (grammatik_zustand == 1 || grammatik_zustand == 2) {
						if (haupt_buf[i - 1] == 's' && erfolg_flag == 0) {
							ergebnis = (int) io_SelectDelimitedString(io_DirectivePrefixU[art], r, 4);
						}
						else {
							ergebnis = (int) io_SelectDelimitedString(io_DirectivePrefixU[art], r, 8);
						}
						if (e <= -1) {
							sprintf(zwischen_buf, "%s %s", ergebnis, eingabe_zeiger);
						}
						else {
							k = io_CopyTrailingDigits(haupt_buf, e, slot258);
							sprintf(zwischen_buf, "%s %s %s", ergebnis, slot258, eingabe_zeiger);
							k = i - k;
						}
						if (main_GetLanguage() == 0 && grammatik_zustand == 2) {
							zwischen_buf[0] = toupper(zwischen_buf[0]);
						}
					}
					if (grammatik_zustand == 3 || grammatik_zustand == 4) {
						if (haupt_buf[i - 1] == 's' && erfolg_flag == 0) {
							ergebnis = (int) io_SelectDelimitedString(io_DirectivePrefixB[art], r, 4);
						}
						else {
							ergebnis = (int) io_SelectDelimitedString(io_DirectivePrefixB[art], r, 8);
						}
						if (e <= -1) {
							sprintf(zwischen_buf, "%s %s", ergebnis, eingabe_zeiger);
						}
						else {
							k = io_CopyTrailingDigits(haupt_buf, e, slot198);
							sprintf(zwischen_buf, "%s %s %s", ergebnis, slot198, eingabe_zeiger);
							k = i - k;
						}
						if (main_GetLanguage() == 0 && grammatik_zustand == 4) {
							zwischen_buf[0] = toupper(zwischen_buf[0]);
						}
					}
					if (grammatik_zustand == 5 || grammatik_zustand == 6) {
						if (haupt_buf[i - 1] == 's' && erfolg_flag == 0) {
							ergebnis = (int) io_SelectDelimitedString(io_DirectivePrefixE[art], r, 4);
						}
						else {
							ergebnis = (int) io_SelectDelimitedString(io_DirectivePrefixE[art], r, 8);
						}
						if (e <= -1) {
							sprintf(zwischen_buf, "%s %s", ergebnis, eingabe_zeiger);
						}
						else {
							k = io_CopyTrailingDigits(haupt_buf, e, slot218);
							sprintf(zwischen_buf, "%s %s %s", ergebnis, slot218, eingabe_zeiger);
							k = i - k;
						}
						if (main_GetLanguage() == 0 && grammatik_zustand == 6) {
							zwischen_buf[0] = toupper(zwischen_buf[0]);
						}
					}
					if (strlen(zwischen_buf) + i > 0x17cb) {
						return;
					}
					ergebnis = i - k;
					memmove(haupt_buf + ergebnis + strlen(zwischen_buf), haupt_buf + i, strlen(haupt_buf) + 2 - i);
					memcpy(haupt_buf + ergebnis, zwischen_buf, strlen(zwischen_buf));
					i = ergebnis;
					grammatik_zustand = 0;
					erfolg_flag = 0;
				}
				break;
			case 'i':
				c = haupt_buf[i + 1];
				if (c == 'i' || c == 'c' || c == 'b' || c == 'a' || c == 'n') {
					i += 2;
				}
				else if (r != -1) {
					j = NEXT_ARG(int);
					if (j > 1 || j == 0) {
						erfolg_flag = 1;
					}
					sprintf(zahl_buf, "%0%ii", r);
					sprintf(zwischen_buf, zahl_buf, j);
					memmove(haupt_buf + i - 3 + strlen(zwischen_buf), haupt_buf + i, strlen(haupt_buf) + 1 - i);
					memcpy(haupt_buf + i - 2, zwischen_buf, strlen(zwischen_buf));
				}
				else {
					j = NEXT_ARG(int);
					if (j > 1 || j == 0) {
						erfolg_flag = 1;
					}
					sprintf(zwischen_buf, "%i", j);
					memmove(BEFORE(zwischen_buf), haupt_buf + i + 1, strlen(haupt_buf) + 1 - i);
					memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
				}
				break;
			case 'I':
				if (r != -1) {
					itoa(r, itoa_buf, 10);
					strcpy(zahl_buf, "%0");
					strcat(zahl_buf, itoa_buf);
					strcat(zahl_buf, "i");
					j = NEXT_ARG(int);
					if (j > 1 || j == 0) {
						erfolg_flag = 1;
					}
					sprintf(zwischen_buf, zahl_buf, j);
					stellen = -1;
					j = strlen(zwischen_buf) / 3 + strlen(zwischen_buf);
					e = j;
					for (k = strlen(zwischen_buf); k >= 0; k--) {
						zahl_buf[e--] = zwischen_buf[k];
						if (k != 0 && stellen > 0 && (stellen + 1) % 3 == 0) {
							zahl_buf[e--] = '.';
						}
						stellen++;
					}
					zahl_buf[j] = 0;
					memmove(haupt_buf + i - 3 + strlen(zahl_buf), haupt_buf + i, strlen(haupt_buf) + 1 - i);
					memcpy(haupt_buf + i - 2, zahl_buf, strlen(zahl_buf));
				}
				else {
					wert = NEXT_ARG(int);
					if (wert > 1 || wert == 0) {
						erfolg_flag = 1;
					}
					if (wert < 0) {
						sprintf(zahl_buf, "%i", -wert);
						stellen = -1;
						j = (strlen(zahl_buf) - 1) / 3 + strlen(zahl_buf);
					}
					else {
						sprintf(zahl_buf, "%i", wert);
						stellen = -1;
						j = (strlen(zahl_buf) - 1) / 3 + strlen(zahl_buf);
					}
					e = j;
					k = strlen(zahl_buf);
					while (k >= 0) {
						zwischen_buf[e--] = zahl_buf[k];
						if (k != 0 && stellen > 0 && (stellen + 1) % 3 == 0) {
							zwischen_buf[e--] = '.';
						}
						stellen++;
						k--;
					}
					zwischen_buf[j] = 0;
					if (wert >= 0) {
						strcpy(slot298, zwischen_buf);
					}
					else {
						strcpy(slot298 + 1, zwischen_buf);
						slot298[0] = '-';
					}
					memmove(BEFORE(slot298), haupt_buf + i + 1, strlen(haupt_buf) + 1 - i);
					memcpy(haupt_buf + i - 1, slot298, strlen(slot298));
				}
				break;
			case 'T':
				if (haupt_buf[i - 1] == '%') {
					d2_FormatCurrencyString(NEXT_ARG(int), gm_ActiveTownIndex[0], zwischen_buf);
					memmove(BEFORE(zwischen_buf), haupt_buf + i + 1, strlen(haupt_buf) + 1 - i);
					memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
				}
				break;
			case 'w':
				entity = NEXT_ARG(int);
				strcpy(
					zwischen_buf,
					io_SelectDelimitedString(
						d2_ObjektNameTable[*(unsigned short*) (IO_FORMAT_ENTITY_BASE + entity * 189 * 4) * 2],
						1,
						8
					)
				);
				memmove(BEFORE(zwischen_buf), haupt_buf + i + 1, strlen(haupt_buf) + 1 - i);
				memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
				break;
			case 'f':
				nachkomma = haupt_buf[i + 1] - '0';
				if (nachkomma > 0 && nachkomma < 9) {
					i++;
				}
				else {
					nachkomma = 0;
				}
				if (r != -1) {
					itoa(r, itoa_buf, 10);
					strcpy(zahl_buf, "%0");
					strcat(zahl_buf, itoa_buf);
					itoa(nachkomma, itoa_buf, 10);
					strcat(zahl_buf, ".");
					strcat(zahl_buf, itoa_buf);
					strcat(zahl_buf, "f");
					{
						double d = NEXT_ARG(double);
						sprintf(zwischen_buf, zahl_buf, d);
					}
					if (strlen(zwischen_buf) + i > 0x17cb) {
						return;
					}
					i++;
					memmove(haupt_buf + i - 4 + strlen(zwischen_buf), haupt_buf + i, strlen(haupt_buf) + 1 - i);
					memcpy(haupt_buf + i - 4, zwischen_buf, strlen(zwischen_buf));
				}
				else {
					itoa(nachkomma, itoa_buf, 10);
					strcpy(zahl_buf, "%.");
					strcat(zahl_buf, itoa_buf);
					strcat(zahl_buf, "f");
					{
						double d = NEXT_ARG(double);
						sprintf(zwischen_buf, zahl_buf, d);
					}
					if (strlen(zwischen_buf) + i > 0x17cb) {
						return;
					}
					i++;
					memmove(haupt_buf + i - 3 + strlen(zwischen_buf), haupt_buf + i, strlen(haupt_buf) + 1 - i);
					memcpy(haupt_buf + i - 3, zwischen_buf, strlen(zwischen_buf));
				}
				break;
			case 'v':
				i++;
				if (haupt_buf[i] == 'v') {
					cursor += 4;
				}
				break;
			case 'F':
				i++;
				break;
			case 'u':
				k = (r != -1 ? 2 : 1);
				grammatik_zustand = 1;
				memmove(haupt_buf + i - k, haupt_buf + i + 1, strlen(haupt_buf) - i);
				i = i - k - 1;
				break;
			case 'U':
				k = (r != -1 ? 2 : 1);
				grammatik_zustand = 2;
				memmove(haupt_buf + i - k, haupt_buf + i + 1, strlen(haupt_buf) - i);
				i = i - k - 1;
				break;
			case 'b':
				k = (r != -1 ? 2 : 1);
				grammatik_zustand = 3;
				memmove(haupt_buf + i - k, haupt_buf + i + 1, strlen(haupt_buf) - i);
				i = i - k - 1;
				break;
			case 'B':
				k = (r != -1 ? 2 : 1);
				if (haupt_buf[i - k] == '%') {
					grammatik_zustand = 4;
					memmove(haupt_buf + i - k, haupt_buf + i + 1, strlen(haupt_buf) - i);
					i = i - k - 1;
				}
				else {
					i++;
				}
				break;
			case 'e':
				k = (r != -1 ? 2 : 1);
				grammatik_zustand = 5;
				memmove(haupt_buf + i - k, haupt_buf + i + 1, strlen(haupt_buf) - i);
				i = i - k - 1;
				break;
			case 'E':
				k = (r != -1 ? 2 : 1);
				grammatik_zustand = 6;
				memmove(haupt_buf + i - k, haupt_buf + i + 1, strlen(haupt_buf) - i);
				i = i - k - 1;
				break;
			case 'N':
				i++;
				if (r != -1 && haupt_buf[i - 3] == '%' && haupt_buf[i - 2] != '$') {
					gm_FormatEntityTitleAndName(NEXT_ARG(int), r, haupt_buf[i] - '0', zwischen_buf);
					memmove(haupt_buf + i - 4 + strlen(zwischen_buf), haupt_buf + i, strlen(haupt_buf) + 2 - i);
					memcpy(haupt_buf + i - 3, zwischen_buf, strlen(zwischen_buf));
				}
				break;
			case 'a':
				if (haupt_buf[i - 1] == '%') {
					sprintf(zwischen_buf, "%i%c", NEXT_ARG(int), 0x14);
					memmove(BEFORE(zwischen_buf), haupt_buf + i + 1, strlen(haupt_buf) + 1 - i);
					memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
				}
				else {
					sprintf(zwischen_buf, "%c", 0x14);
					memmove(BEFORE(zwischen_buf), haupt_buf + i + 1, strlen(haupt_buf) + 1 - i);
					memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
				}
				break;
			case 'D':
				gm_PackGameTime(NEXT_ARG(int), datum);
				sprintf(zwischen_buf, "%s %i", g_14a5450[gm_GetSeasonFromDate(datum)], datum[1]);
				memmove(haupt_buf + i - 2 + strlen(zwischen_buf), haupt_buf + i, strlen(haupt_buf) + 2 - i);
				memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
				break;
			case 'G':
				i++;
				eintrag = NEXT_ARG(int);
				j = *(unsigned char*) eintrag * 14 + 0x48e;
				if (j > 0x4800) {
					wort = (char*) j;
				}
				else {
					wort = txt_TextEntries[j];
					art = txt_EntryVariantKinds[j];
				}
				if (r == -1) {
					k = 2;
					r = 1;
				}
				else {
					k = 3;
				}
				wort = io_SelectDelimitedString(wort, r, 4);
				if (wort == 0) {
					wort = txt_TextEntries[j];
				}
				if (((char*) eintrag)[5] != 0) {
					sprintf(slot98, "%s >%s<", wort, (char*) eintrag + 5);
				}
				else {
					strcpy(slot98, wort);
				}
				if (grammatik_zustand == 0) {
					if (strlen(slot98) + i > 0x17cb) {
						return;
					}
					eintrag = i - k;
					memmove(haupt_buf + eintrag + strlen(slot98), haupt_buf + i, strlen(haupt_buf) + 2 - i);
					memcpy(haupt_buf + eintrag, slot98, strlen(slot98));
					i = eintrag;
				}
				else {
					for (e = i - k - 1; e >= 0; e--) {
						if (isdigit(haupt_buf[e])) {
							break;
						}
						if (haupt_buf[e] != ' ') {
							e = -1;
							break;
						}
					}
					if (grammatik_zustand == 1 || grammatik_zustand == 2) {
						eintrag = (int) io_SelectDelimitedString(io_DirectivePrefixU[art], r, 4);
						if (e <= -1) {
							sprintf(zwischen_buf, "%s %s", eintrag, slot98);
						}
						else {
							k = io_CopyTrailingDigits(haupt_buf, e, slot1d8);
							sprintf(zwischen_buf, "%s %s %s", eintrag, slot1d8, slot98);
							k = i - k;
						}
						if (main_GetLanguage() == 0 && grammatik_zustand == 2) {
							zwischen_buf[0] = toupper(zwischen_buf[0]);
						}
					}
					if (grammatik_zustand == 3 || grammatik_zustand == 4) {
						eintrag = (int) io_SelectDelimitedString(io_DirectivePrefixB[art], r, 4);
						if (e <= -1) {
							sprintf(zwischen_buf, "%s %s", eintrag, slot98);
						}
						else {
							k = io_CopyTrailingDigits(haupt_buf, e, slot118);
							sprintf(zwischen_buf, "%s %s %s", eintrag, slot118, slot98);
							k = i - k;
						}
						if (main_GetLanguage() == 0 && grammatik_zustand == 4) {
							zwischen_buf[0] = toupper(zwischen_buf[0]);
						}
					}
					if (grammatik_zustand == 5 || grammatik_zustand == 6) {
						eintrag = (int) io_SelectDelimitedString(io_DirectivePrefixE[art], r, 4);
						if (e <= -1) {
							sprintf(zwischen_buf, "%s %s", eintrag, slot98);
						}
						else {
							k = io_CopyTrailingDigits(haupt_buf, e, slot158);
							sprintf(zwischen_buf, "%s %s %s", eintrag, slot158, slot98);
							k = i - k;
						}
						if (main_GetLanguage() == 0 && grammatik_zustand == 6) {
							zwischen_buf[0] = toupper(zwischen_buf[0]);
						}
					}
					if (strlen(zwischen_buf) + i > 0x17cb) {
						return;
					}
					eintrag = i - k;
					memmove(haupt_buf + eintrag + strlen(zwischen_buf), haupt_buf + i, strlen(haupt_buf) + 2 - i);
					memcpy(haupt_buf + eintrag, zwischen_buf, strlen(zwischen_buf));
					i = eintrag;
					grammatik_zustand = 0;
				}
				break;
			case 'r':
				if (haupt_buf[i] == 'r') {
					zufall = 0;
					memset(tab78, 0, 0x20);
					j = haupt_buf[i + 1] - '1';
					if (j >= 0 && j <= 9) {
						zufall = j + 9;
					}
					r = i + 3;
					while (isdigit(haupt_buf[r++])) {
					}
					r = r - i - 4;
					strncpy(tab78, haupt_buf + i + 3, r);
					j = atoi(tab78);
					for (e = format_selector; e < txt_EntryCount; e++) {
						if (txt_EntryVariantKinds[e] == zufall) {
							break;
						}
					}
					if (e < txt_EntryCount) {
						zufall = (int) txt_TextEntries[(gm_RandomMod(j) & 0xffff) + e];
						if (zufall != 0) {
							memmove(
								haupt_buf + strlen((char*) zufall) + (i - r - 5),
								haupt_buf + i,
								strlen(haupt_buf) + (r - i) + 5
							);
							memcpy(haupt_buf + i - 1, (char*) zufall, strlen((char*) zufall));
						}
					}
					else {
						ReportMessage("io_Text(): Missing Random-Text (e.g. {r1})...");
					}
				}
				break;
			case '%':
				haupt_buf[i - 1] = 0x16;
				memmove(haupt_buf + i, haupt_buf + i + 1, strlen(haupt_buf) + 1 - i);
				break;
			default:
				break;
			}
		}
		i++;
		if (i < strlen(haupt_buf)) {
			continue;
		}
		break;
	}
done:
	strcpy(output, haupt_buf);
}

#undef BEFORE
#undef NEXT_ARG
#undef d2_ObjektNameTable
#undef IO_FORMAT_ENTITY_BASE
#if defined(REBREW_GOLDDETL)
#undef txt_EntryVariantKinds
#undef io_DirectivePrefixB
#undef io_DirectivePrefixU
#undef io_DirectivePrefixE
#undef g_14a5450
#undef gm_ActiveTownIndex
#endif
