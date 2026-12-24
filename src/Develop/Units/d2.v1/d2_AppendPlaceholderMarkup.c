#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/vfs/vfs.h"
#include "Develop/client_types.h"

#include <ctype.h>
#include <string.h>
extern Win_1015f40 d2_Windows[0x60];

/* The fields of a window this file uses. */
typedef struct TEXT_WINDOW {
	int id;
	char pad004[0x38];
	char* text;
	char pad040[0x238];
	int redraw;
	char pad27c[0x10];
	int kind;
	int active;
	int icons[0x40];
	int icon_count;
	char pad398[0x34];
} TEXT_WINDOW;

/* The fields of the sample date behind '%D'. */
typedef struct TEXT_TIME {
	int tag;
	int value_004;
	int value_008;
	short value_00c;
} TEXT_TIME;

#pragma pack(push, 1)
/* SIZE 0xa9; the sample person behind '%G'. */
typedef struct TEXT_PERSON {
	unsigned char kind;
	char pad001[4];
	char name[0x22];
	short value_027;
	char pad029[0x80];
} TEXT_PERSON;
#pragma pack(pop)

/*
 * io_Text with sample values: the formatter of io_FormatTextBuffer without
 * arguments. Every directive inserts a fixed placeholder.
 */
extern int hst_CommandlineErrorFlag;
extern char* txt_TextEntries[];
extern int txt_EntryVariantKinds[];
extern char* io_DirectivePrefixB[];
extern char* io_DirectivePrefixU[];
extern char* io_DirectivePrefixE[];
extern char* g_14a5450[];
extern char* g_14a7bb0[];

int sprintf(char*, const char*, ...);
int printf(const char*, ...);
char* io_SelectDelimitedString(char*, int, int);
int atoi(char*);
int io_CopyTrailingDigits(char*, int, char*);
int main_GetLanguage(void);
int d2_ClearWindowChildren(int, int);
int d2_SetForm(int, int);
int ReportMessage(char*);
int gm_RandomMod(int);
int gm_PackGameTime(void*, void*);
int gm_GetSeasonFromDate(void*);
char* _itoa(int, char*, int);

/* The window selected on entry, and the one selected now. */
#define ENTRY_WINDOW (*(TEXT_WINDOW*) ((char*) d2_Windows + window_offset))
#define CURRENT_WINDOW (((TEXT_WINDOW*) d2_Windows)[d2_CurrentWindowId])
#define PUT_ICON(value) (ENTRY_WINDOW.icons[ENTRY_WINDOW.icon_count] = (value))
/* Where the tail goes when s replaces the directive sign and its letter. */
#define BEFORE(s) (haupt_buf + (i + strlen(s) - 1))

/* ADDRESS: GOLDTL 0x0051c840 */
int d2_AppendPlaceholderMarkup(int text_id)
{
	char zahl_buf[0xc];
	char muster[0x10] = "XXXXXXXXX";
	TEXT_TIME spielzeit;
	short datum[6];
	char itoa_buf[0x14];
	char tab78[0x20];
	char name[0x100];
	TEXT_PERSON person;
	char slot_b[0x40];
	char slot_e[0x40];
	char slot_u[0x40];
	char haupt_buf[0x17d0];
	char zwischen_buf[0x17d0];
	int window_offset;
	int i;
	int grammatik_zustand;
	int art;
	int erfolg_flag;
	char* vorlage;
	char* wort;
	int ergebnis;
	int stellen;
	int zufall;
	int k;
	int e;
	int r;
	int j;
	char c;

	memset(&spielzeit, 0, 0xe);
	grammatik_zustand = 0;
	art = 0;
	erfolg_flag = 0;
	i = 0;
	spielzeit.tag = 4;
	memset(&person, 0, sizeof(person));
	person.kind = 0xb;
	person.value_027 = -1;
	if (hst_CommandlineErrorFlag == 0) {
		return -1;
	}
	window_offset = d2_CurrentWindowId * sizeof(TEXT_WINDOW);
	if (ENTRY_WINDOW.active == 0) {
		return -1;
	}
	memset(haupt_buf, 0, 0x17d0);
	if ((unsigned) text_id < 0x4800) {
		vorlage = txt_TextEntries[text_id];
		if (vorlage == 0) {
			return -1;
		}
		if (strlen(vorlage) > 0x17c0) {
			return -1;
		}
		strncpy(haupt_buf, vorlage, 0x17c0);
	}
	else {
		strcpy(haupt_buf, (char*) text_id);
	}
	if (strlen(haupt_buf) != 0) {
		while (i <= 0x17d0) {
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
					memset(ENTRY_WINDOW.text, 0, 0x80);
					ENTRY_WINDOW.icon_count = 0;
					memset(ENTRY_WINDOW.icons, 0, sizeof(ENTRY_WINDOW.icons));
					d2_ClearWindowChildren(ENTRY_WINDOW.id, 0);
					break;
				case 'S':
				case 's':
					if (haupt_buf[i - 1] == '$') {
						memmove(haupt_buf + i + 9, haupt_buf + i + 1, strlen(haupt_buf) - i);
						memset(haupt_buf + i - 1, ' ', 10);
						break;
					}
					art = 0xff;
					if (haupt_buf[i - 1] == '{') {
						i++;
						break;
					}
					i++;
					k = (r != -1) + 2;
					if (grammatik_zustand == 0) {
						if (strlen(muster) + i > 0x17cb) {
							return -1;
						}
						ergebnis = i - k;
						memmove(haupt_buf + ergebnis + strlen(muster), haupt_buf + i, strlen(haupt_buf) + 2 - i);
						memcpy(haupt_buf + ergebnis, muster, strlen(muster));
						i = ergebnis;
						erfolg_flag = 0;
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
								ergebnis = (int) io_SelectDelimitedString(io_DirectivePrefixU[0], r, 4);
							}
							else {
								ergebnis = (int) io_SelectDelimitedString(io_DirectivePrefixU[0], r, 8);
							}
							if (e <= -1) {
								sprintf(zwischen_buf, "%s %s", ergebnis, muster);
							}
							else {
								k = io_CopyTrailingDigits(haupt_buf, e, slot_u);
								sprintf(zwischen_buf, "%s %s %s", ergebnis, slot_u, muster);
								k = i - k;
							}
							if (main_GetLanguage() == 0 && grammatik_zustand == 2) {
								zwischen_buf[0] = toupper(zwischen_buf[0]);
							}
						}
						if (grammatik_zustand == 3 || grammatik_zustand == 4) {
							if (haupt_buf[i - 1] == 's' && erfolg_flag == 0) {
								ergebnis = (int) io_SelectDelimitedString(io_DirectivePrefixB[0], r, 4);
							}
							else {
								ergebnis = (int) io_SelectDelimitedString(io_DirectivePrefixB[0], r, 8);
							}
							if (e <= -1) {
								sprintf(zwischen_buf, "%s %s", ergebnis, muster);
							}
							else {
								k = io_CopyTrailingDigits(haupt_buf, e, slot_b);
								sprintf(zwischen_buf, "%s %s %s", ergebnis, slot_b, muster);
								k = i - k;
							}
							if (main_GetLanguage() == 0 && grammatik_zustand == 4) {
								zwischen_buf[0] = toupper(zwischen_buf[0]);
							}
						}
						if (grammatik_zustand == 5 || grammatik_zustand == 6) {
							if (haupt_buf[i - 1] == 's' && erfolg_flag == 0) {
								ergebnis = (int) io_SelectDelimitedString(io_DirectivePrefixE[0], r, 4);
							}
							else {
								ergebnis = (int) io_SelectDelimitedString(io_DirectivePrefixE[0], r, 8);
							}
							if (e <= -1) {
								sprintf(zwischen_buf, "%s %s", ergebnis, muster);
							}
							else {
								k = io_CopyTrailingDigits(haupt_buf, e, slot_e);
								sprintf(zwischen_buf, "%s %s %s", ergebnis, slot_e, muster);
								k = i - k;
							}
							if (main_GetLanguage() == 0 && grammatik_zustand == 6) {
								zwischen_buf[0] = toupper(zwischen_buf[0]);
							}
						}
						if (strlen(zwischen_buf) + i > 0x17cb) {
							return -1;
						}
						ergebnis = i - k;
						memmove(
							haupt_buf + ergebnis + strlen(zwischen_buf),
							haupt_buf + i,
							strlen(haupt_buf) + (k - i)
						);
						memcpy(haupt_buf + ergebnis, zwischen_buf, strlen(zwischen_buf));
						i = ergebnis;
						grammatik_zustand = 0;
						erfolg_flag = 0;
					}
					break;
				case 'F':
					i++;
					break;
				/* NOLINTNEXTLINE(bugprone-branch-clone): native has both copies */
				case 't':
					PUT_ICON(0x1c70);
					ENTRY_WINDOW.icon_count++;
					i++;
					break;
				case 'l':
					PUT_ICON(0x1c70);
					ENTRY_WINDOW.icon_count++;
					i++;
					break;
				case 'T':
					if (haupt_buf[i - 1] == '%') {
						/* Native calls printf here, with the buffer as the format. */
						printf(zwischen_buf, "%i%c", 1000, 0x11);
						memmove(BEFORE(zwischen_buf), haupt_buf + i + 1, strlen(haupt_buf) + 1 - i);
						memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
					}
					i++;
					break;
				case 'w':
					strcpy(zwischen_buf, io_SelectDelimitedString(g_14a7bb0[0], 1, 8));
					memmove(BEFORE(zwischen_buf), haupt_buf + i + 1, strlen(haupt_buf) + 1 - i);
					memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
					break;
				case 'i':
					c = haupt_buf[i + 1];
					if (c == 'i' || c == 'c' || c == 'b' || c == 'a' || c == 'n' || c == 't') {
						if (ENTRY_WINDOW.icon_count > 0x40) {
							ReportMessage("io_Text(): too many icons before redraw!");
							i += 2;
							break;
						}
						PUT_ICON(-1);
						/* NOLINTBEGIN(bugprone-branch-clone): native has these equal branches */
						if (haupt_buf[i + 1] == 'a') {
							if (CURRENT_WINDOW.kind == 0x53 || CURRENT_WINDOW.kind == 0x55) {
								PUT_ICON(-1);
							}
							else {
								PUT_ICON(-1);
							}
						}
						else if (haupt_buf[i + 1] == 'n') {
							if (CURRENT_WINDOW.kind == 0x53 || CURRENT_WINDOW.kind == 0x55) {
								PUT_ICON(-1);
							}
							else {
								PUT_ICON(-1);
							}
						}
						else if (haupt_buf[i + 1] == 't') {
							if (CURRENT_WINDOW.kind == 0x53 || CURRENT_WINDOW.kind == 0x55) {
								PUT_ICON(2);
							}
							else {
								PUT_ICON(5);
							}
						}
						else {
							PUT_ICON(2);
						}
						/* NOLINTEND(bugprone-branch-clone) */
						ENTRY_WINDOW.icon_count++;
						i += 2;
						break;
					}
					if (r != -1) {
						_itoa(r, itoa_buf, 10);
						strcpy(zahl_buf, "%0");
						strcat(zahl_buf, itoa_buf);
						strcat(zahl_buf, "i");
						erfolg_flag = 2;
						sprintf(zwischen_buf, zahl_buf, 999);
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
						erfolg_flag = 2;
						sprintf(zahl_buf, "%i", 999);
						stellen = -1;
						j = (strlen(zahl_buf) - 1) / 3 + strlen(zahl_buf);
						e = j;
						for (k = strlen(zahl_buf); k >= 0; k--) {
							zwischen_buf[e--] = zahl_buf[k];
							if (k != 0 && stellen > 0 && (stellen + 1) % 3 == 0) {
								zwischen_buf[e--] = '.';
							}
							stellen++;
						}
						zwischen_buf[j] = 0;
						memmove(BEFORE(zwischen_buf), haupt_buf + i + 1, strlen(haupt_buf) + 1 - i);
						memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
					}
					break;
				case 'I':
					if (r != -1) {
						sprintf(zahl_buf, "%0%ii", r);
						sprintf(zwischen_buf, zahl_buf, 9999);
						memmove(haupt_buf + i - 3 + strlen(zwischen_buf), haupt_buf + i, strlen(haupt_buf) + 1 - i);
						memcpy(haupt_buf + i - 2, zwischen_buf, strlen(zwischen_buf));
					}
					else {
						sprintf(zwischen_buf, "%i", 9999);
						memmove(BEFORE(zwischen_buf), haupt_buf + i + 1, strlen(haupt_buf) + 1 - i);
						memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
					}
					break;
				case 'm':
					i++;
					if (haupt_buf[i] == 't') {
						PUT_ICON(0x1c70);
						ENTRY_WINDOW.icon_count++;
						PUT_ICON(0x1c70);
						ENTRY_WINDOW.icon_count++;
						i++;
					}
					else if (haupt_buf[i] == 'b') {
						PUT_ICON(-1);
						ENTRY_WINDOW.icon_count++;
						i++;
					}
					else {
						PUT_ICON(-1);
						ENTRY_WINDOW.icon_count++;
					}
					break;
				case 'W':
					r = (r == -1 ? 0 : r);
					e = haupt_buf[i + 1] - '0';
					if (e <= 0 || e >= 9) {
						e = -1;
					}
					if (strlen(CURRENT_WINDOW.text) + strlen(haupt_buf) < 0x17cf) {
						strncat(CURRENT_WINDOW.text, haupt_buf, i);
						strcat(CURRENT_WINDOW.text, " ");
						CURRENT_WINDOW.redraw = 2;
					}
					memmove(haupt_buf, haupt_buf + i + 2, strlen(haupt_buf) - i);
					haupt_buf[strlen(haupt_buf) - i] = 0;
					d2_SetForm(r, e);
					if (e != -1) {
						i += 2;
					}
					else {
						i++;
					}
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
					if (haupt_buf[i - k] == '%') {
						grammatik_zustand = 3;
						memmove(haupt_buf + i - k, haupt_buf + i + 1, strlen(haupt_buf) - i);
						i = i - k - 1;
					}
					else {
						i++;
					}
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
					grammatik_zustand = 5;
					k = (r != -1 ? 2 : 1);
					if (haupt_buf[i + 1] != ' ') {
						memmove(haupt_buf + i - k, haupt_buf + i + 2, strlen(haupt_buf) + 2 - i);
					}
					else {
						memmove(haupt_buf + i - k, haupt_buf + i + 1, strlen(haupt_buf) + 2 - i);
					}
					i = i - k - 1;
					break;
				case 'E':
					grammatik_zustand = 6;
					k = (r != -1 ? 2 : 1);
					if (haupt_buf[i + 1] != ' ') {
						memmove(haupt_buf + i - k, haupt_buf + i + 2, strlen(haupt_buf) + 2 - i);
					}
					else {
						memmove(haupt_buf + i - k, haupt_buf + i + 1, strlen(haupt_buf) + 2 - i);
					}
					i = i - k - 1;
					break;
				case 'N':
					i++;
					if (r != -1 && haupt_buf[i - 3] == '%' && haupt_buf[i - 2] != '$') {
						strcpy(zwischen_buf, "Spielername");
						memmove(haupt_buf + i - 4 + strlen(zwischen_buf), haupt_buf + i, strlen(haupt_buf) + 2 - i);
						memcpy(haupt_buf + i - 3, zwischen_buf, strlen(zwischen_buf));
					}
					break;
				case 'a':
					if (haupt_buf[i - 1] == '%') {
						sprintf(zwischen_buf, "%i%c", 4, 0x14);
						memmove(BEFORE(zwischen_buf), haupt_buf + i + 1, strlen(haupt_buf) + 1 - i);
						memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
					}
					else {
						sprintf(zwischen_buf, "%c", 0x14);
						memmove(BEFORE(zwischen_buf), haupt_buf + i + 1, strlen(haupt_buf) + 1 - i);
						memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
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
						for (e = text_id; e < txt_EntryCount; e++) {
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
				case 'D':
					gm_PackGameTime(&spielzeit, datum);
					sprintf(zwischen_buf, "%s %i", g_14a5450[gm_GetSeasonFromDate(datum)], datum[1]);
					memmove(haupt_buf + i - 2 + strlen(zwischen_buf), haupt_buf + i, strlen(haupt_buf) + 2 - i);
					memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
					break;
				case 'G':
					i++;
					j = person.kind * 14 + 0x48e;
					if (j > 0x4800) {
						wort = (char*) j;
					}
					else {
						wort = txt_TextEntries[j];
						art = txt_EntryVariantKinds[j];
					}
					if (r != -1) {
						wort = io_SelectDelimitedString(wort, r, 4);
						i--;
					}
					if (wort == 0) {
						wort = txt_TextEntries[j];
					}
					if (person.name[0] != 0) {
						sprintf(name, "%s >%s<", wort, person.name);
					}
					else {
						strcpy(name, wort);
					}
					if (grammatik_zustand == 0) {
						if (strlen(name) + i > 0x17cb) {
							return -1;
						}
						if (r != -1) {
							memmove(haupt_buf + i - 3 + strlen(name), haupt_buf + i, strlen(haupt_buf) + 2 - i);
						}
						if (r == -1) {
							memmove(haupt_buf + i - 2 + strlen(name), haupt_buf + i, strlen(haupt_buf) + 2 - i);
						}
						memcpy(haupt_buf + i - 2, name, strlen(name));
						i -= 2;
					}
					else {
						if (grammatik_zustand == 1 || grammatik_zustand == 2) {
							wort = io_SelectDelimitedString(io_DirectivePrefixU[art], r, 4);
							sprintf(zwischen_buf, "%s %s", wort, name);
							if (main_GetLanguage() == 0 && grammatik_zustand == 2) {
								zwischen_buf[0] = toupper(zwischen_buf[0]);
							}
						}
						if (grammatik_zustand == 3 || grammatik_zustand == 4) {
							wort = io_SelectDelimitedString(io_DirectivePrefixB[art], r, 4);
							sprintf(zwischen_buf, "%s %s", wort, name);
							if (main_GetLanguage() == 0 && grammatik_zustand == 4) {
								zwischen_buf[0] = toupper(zwischen_buf[0]);
							}
						}
						if (grammatik_zustand == 5 || grammatik_zustand == 6) {
							wort = io_SelectDelimitedString(io_DirectivePrefixE[art], r, 4);
							sprintf(zwischen_buf, "%s %s", wort, name);
							if (main_GetLanguage() == 0 && grammatik_zustand == 6) {
								zwischen_buf[0] = toupper(zwischen_buf[0]);
							}
						}
						if (strlen(zwischen_buf) + i > 0x17cb) {
							return -1;
						}
						if (r != -1) {
							memmove(haupt_buf + i - 3 + strlen(zwischen_buf), haupt_buf + i, strlen(haupt_buf) + 2 - i);
						}
						else {
							memmove(haupt_buf + i - 2 + strlen(zwischen_buf), haupt_buf + i, strlen(haupt_buf) + 2 - i);
						}
						memcpy(haupt_buf + i - 2, zwischen_buf, strlen(zwischen_buf));
						grammatik_zustand = 0;
						i -= 2;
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
	}
	if (strlen(CURRENT_WINDOW.text) + strlen(haupt_buf) > 0x17cf) {
		return -1;
	}
	strcat(CURRENT_WINDOW.text, haupt_buf);
	CURRENT_WINDOW.redraw = 2;
	return 0;
}
