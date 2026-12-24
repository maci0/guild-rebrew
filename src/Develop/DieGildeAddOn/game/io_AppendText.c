#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"

#include <ctype.h>
#include <stdarg.h>
#include <string.h>
extern Win_1015f40 d2_Windows[0x60];
extern char* txt_TextEntries[];
extern int hst_CommandlineErrorFlag;
extern int txt_EntryVariantKinds[];
extern unsigned char gm_ActiveTownIndex;

void ReportMessage(char*);
char* io_SelectDelimitedString(char*, int, int);
int gm_RandomMod(int);
void d2_DrawWindow(int, int);
int d2_ClearWindowChildren(int, int);
int gm_PackGameTime(int, void*);
int gm_GetSeasonFromDate(void*);
void d2_FormatCurrencyString(int value, unsigned char mode, char* dst);
int gm_FormatEntityTitleAndName(int, unsigned char, unsigned char, char*);
int io_CopyTrailingDigits(char*, int, char*);
int main_GetLanguage(void);
int toupper(int);
long atoi(char*);

/* io_Text family markup expander; a sibling of io_FormatTextBuffer. */

/* Byte offsets of the used fields in a d2_Windows entry; three fields are narrower in the older client. */
#if defined(REBREW_GOLD)
typedef short IO_WINDOW_FIELD;
#define IO_WINDOW_SIZE 0x3c4
#define IO_WINDOW_LINES 0x1c
#define IO_WINDOW_TEXT 0x2c
#define IO_WINDOW_STATE 0x268
#define IO_WINDOW_ELEMENT_ID 0x26c
#define IO_WINDOW_FONT 0x27c
#define IO_WINDOW_ACTIVE 0x280
#define IO_WINDOW_CHILDREN 0x284
#define IO_WINDOW_CHILD_COUNT 0x384
#else
typedef int IO_WINDOW_FIELD;
#define IO_WINDOW_SIZE 0x3cc
#define IO_WINDOW_LINES 0x2c
#define IO_WINDOW_TEXT 0x3c
#define IO_WINDOW_STATE 0x278
#define IO_WINDOW_ELEMENT_ID 0x27c
#define IO_WINDOW_FONT 0x28c
#define IO_WINDOW_ACTIVE 0x290
#define IO_WINDOW_CHILDREN 0x294
#define IO_WINDOW_CHILD_COUNT 0x394
#endif

/* The window selected on entry, and the one selected now. */
#define ENTRY_WINDOW(type, field) (*(type*) ((char*) d2_Windows + window_offset + (field)))
#define CURRENT_WINDOW(type, field) (*(type*) ((char*) d2_Windows + d2_CurrentWindowId * IO_WINDOW_SIZE + (field)))
#define ENTRY_CHILD_COUNT ENTRY_WINDOW(int, IO_WINDOW_CHILD_COUNT)
#define ENTRY_CHILD (&ENTRY_WINDOW(int, IO_WINDOW_CHILDREN))[ENTRY_CHILD_COUNT]
#define NEXT_ARG(type) (*(type*) ((arg_cursor += sizeof(type)) - sizeof(type)))
#define BEFORE(s) (text + (text_index + strlen(s) - 1))

extern int d2_SuppressTextOutput;
extern int txt_EntryCount;
extern char gm_TownTable[];

/* ADDRESS: GOLDTL 0x00519190 */
/* ADDRESS: GOLDDE 0x00515960 */
int io_AppendText(char* format_selector, ...)
{
	char text[0x17d0];
	char work[0x17d0];
	char name_buf[0x100];
	char article_digits[0x40];
	char prefix_digits[0x40];
	char ending_digits[0x40];
	char random_count[0x20];
	char scratch_buf[0x20];
	char number_buf[0x14];
	short date[6];
	int text_index;
	int present_frame;
	int redraw;
	int plural;
	int variant;
	int window_offset;
	int inflection_mode;
	char* source;
	char* arg_cursor;
	char* article;
	int digit;
	int value;
	int target;
	int k;
	int e;
	int result;
	int directive_length;
	int* form;
	int saved;
	char directive;
	char c;

	text_index = 0;
	redraw = 0;
	present_frame = 0;
	inflection_mode = 0;
	variant = 0;
	plural = 0;
	if (hst_CommandlineErrorFlag == 0) {
		return -1;
	}
	window_offset = d2_CurrentWindowId * IO_WINDOW_SIZE;
	if (ENTRY_WINDOW(int, IO_WINDOW_ACTIVE) == 0) {
		return -1;
	}
	arg_cursor = (char*) &format_selector + 4;
	memset(text, 0, 0x17d0);
	if ((unsigned) format_selector < 0x4800) {
		source = txt_TextEntries[(int) format_selector];
		if (source == 0) {
			return -1;
		}
		if (strlen(source) > 0x17c0) {
			return -1;
		}
		strncpy(text, source, 0x17c0);
	}
	else {
		strcpy(text, format_selector);
	}
	if (strlen(text) == 0) {
		goto append;
	}
	for (;;) {
		if (text_index > 0x17d0) {
			break;
		}
		for (;;) {
			c = text[text_index];
			if (c != '%' && c != '$' && c != '{') {
				break;
			}
			digit = text[++text_index] - '0';
			if (digit < 0 || digit > 9) {
				digit = -1;
			}
			else {
				text_index++;
			}
			directive = text[text_index];
			switch (directive) {
			case 'C':
				text_index++;
				memset(ENTRY_WINDOW(char*, IO_WINDOW_TEXT), 0, 0x80);
				ENTRY_CHILD_COUNT = 0;
				memset(&ENTRY_WINDOW(int, IO_WINDOW_CHILDREN), 0, 0x100);
				d2_ClearWindowChildren(ENTRY_WINDOW(int, 0), 0);
				break;
			case 'S':
			case 's':
				if (text[text_index - 1] == '$') {
					memmove(text + text_index + 9, text + text_index + 1, strlen(text) - text_index);
					memset(text + text_index - 1, ' ', 10);
					break;
				}
				variant = 0xff;
				if (text[text_index - 1] == '{') {
					text_index++;
					break;
				}
				text_index++;
				value = NEXT_ARG(int);
				if (value > 0x4800) {
					source = (char*) value;
				}
				else {
					source = txt_TextEntries[value];
					variant = txt_EntryVariantKinds[value];
				}
				directive_length = (digit != -1) + 2;
				if (variant != 0xff) {
					if (digit == -1) {
						digit = 1;
					}
					if (text[text_index - 1] == 's' && plural == 0) {
						source = io_SelectDelimitedString(source, digit, 4);
					}
					else {
						source = io_SelectDelimitedString(source, digit, 8);
					}
				}
				else if (source == 0) {
					source = txt_TextEntries[value];
				}
				if (inflection_mode == 0) {
					if (strlen(source) + text_index > 0x17cb) {
						return -1;
					}
					target = text_index - directive_length;
					memmove(text + target + strlen(source), text + text_index, strlen(text) + 2 - text_index);
					memcpy(text + target, source, strlen(source));
					text_index = target;
					plural = 0;
				}
				else {
					for (e = text_index - directive_length - 1; e >= 0; e--) {
						if (isdigit(text[e])) {
							break;
						}
						if (text[e] != ' ') {
							e = -1;
							break;
						}
					}
					if (inflection_mode == 1 || inflection_mode == 2) {
						if (text[text_index - 1] == 's' && plural == 0) {
							article = io_SelectDelimitedString((txt_TextEntries + 0x3b)[variant], digit, 4);
						}
						else {
							article = io_SelectDelimitedString((txt_TextEntries + 0x3b)[variant], digit, 8);
						}
						if (e <= -1) {
							sprintf(work, "%s %s", article, source);
						}
						else {
							directive_length = io_CopyTrailingDigits(text, e, article_digits);
							sprintf(work, "%s %s %s", article, article_digits, source);
							directive_length = text_index - directive_length;
						}
						if (main_GetLanguage() == 0 && inflection_mode == 2) {
							work[0] = toupper(work[0]);
						}
					}
					if (inflection_mode == 3 || inflection_mode == 4) {
						if (text[text_index - 1] == 's' && plural == 0) {
							article = io_SelectDelimitedString((txt_TextEntries + 0x38)[variant], digit, 4);
						}
						else {
							article = io_SelectDelimitedString((txt_TextEntries + 0x38)[variant], digit, 8);
						}
						if (e <= -1) {
							sprintf(work, "%s %s", article, source);
						}
						else {
							directive_length = io_CopyTrailingDigits(text, e, prefix_digits);
							sprintf(work, "%s %s %s", article, prefix_digits, source);
							directive_length = text_index - directive_length;
						}
						if (main_GetLanguage() == 0 && inflection_mode == 4) {
							work[0] = toupper(work[0]);
						}
					}
					if (inflection_mode == 5 || inflection_mode == 6) {
						if (text[text_index - 1] == 's' && plural == 0) {
							article = io_SelectDelimitedString((txt_TextEntries + 0x3e)[variant], digit, 4);
						}
						else {
							article = io_SelectDelimitedString((txt_TextEntries + 0x3e)[variant], digit, 8);
						}
						if (e <= -1) {
							sprintf(work, "%s %s", article, source);
						}
						else {
							directive_length = io_CopyTrailingDigits(text, e, ending_digits);
							sprintf(work, "%s %s %s", article, ending_digits, source);
							directive_length = text_index - directive_length;
						}
						if (main_GetLanguage() == 0 && inflection_mode == 6) {
							work[0] = toupper(work[0]);
						}
					}
					if (strlen(work) + text_index > 0x17cb) {
						return -1;
					}
					target = text_index - directive_length;
					memmove(text + target + strlen(work), text + text_index, strlen(text) + 2 - text_index);
					memcpy(text + target, work, strlen(work));
					text_index = target;
					inflection_mode = 0;
					plural = 0;
				}
				break;
			case 'l':
			case 't':
				redraw = 1;
				ENTRY_CHILD = NEXT_ARG(int);
				ENTRY_CHILD_COUNT++;
				text_index++;
				break;
			case 'T':
				if (text[text_index - 1] == '%') {
					d2_FormatCurrencyString(NEXT_ARG(int), gm_ActiveTownIndex, work);
					memmove(BEFORE(work), text + text_index + 1, strlen(text) + 1 - text_index);
					memcpy(text + text_index - 1, work, strlen(work));
				}
				text_index++;
				break;
			case 'w':
				value = NEXT_ARG(int);
				strcpy(
					work,
					io_SelectDelimitedString(
						(txt_TextEntries + 0x9a8)[*(unsigned short*) (gm_TownTable + 0x54 + value * 0x2f4) * 2],
						1,
						8
					)
				);
				memmove(BEFORE(work), text + text_index + 1, strlen(text) + 1 - text_index);
				memcpy(text + text_index - 1, work, strlen(work));
				break;
			case 'i':
				c = text[text_index + 1];
				if (c != 'i' && c != 'c' && c != 'b' && c != 'a' && c != 'n' && c != 't') {
					if (digit != -1) {
						itoa(digit, number_buf, 10);
						strcpy(scratch_buf, "%0");
						strcat(scratch_buf, number_buf);
						strcat(scratch_buf, "i");
						value = NEXT_ARG(int);
						if (value > 1 || value == 0) {
							plural = 2;
						}
						sprintf(work, scratch_buf, value);
						result = -1;
						value = strlen(work) / 3 + strlen(work);
						e = value;
						for (k = strlen(work); k >= 0; k--) {
							scratch_buf[e--] = work[k];
							if (k != 0 && result > 0 && (result + 1) % 3 == 0) {
								scratch_buf[e--] = '.';
							}
							result++;
						}
						scratch_buf[value] = 0;
						memmove(
							text + text_index - 3 + strlen(scratch_buf),
							text + text_index,
							strlen(text) + 1 - text_index
						);
						memcpy(text + text_index - 2, scratch_buf, strlen(scratch_buf));
					}
					else {
						value = NEXT_ARG(int);
						if (value > 1 || value == 0) {
							plural = 2;
						}
						sprintf(scratch_buf, "%i", value);
						result = -1;
						value = (strlen(scratch_buf) - 1) / 3 + strlen(scratch_buf);
						e = value;
						for (k = strlen(scratch_buf); k >= 0; k--) {
							work[e--] = scratch_buf[k];
							if (k != 0 && result > 0 && (result + 1) % 3 == 0) {
								work[e--] = '.';
							}
							result++;
						}
						work[value] = 0;
						memmove(BEFORE(work), text + text_index + 1, strlen(text) + 1 - text_index);
						memcpy(text + text_index - 1, work, strlen(work));
					}
					break;
				}
				if (ENTRY_CHILD_COUNT > 0x40) {
					ReportMessage("io_Text(): too many icons before redraw!");
					text_index += 2;
					break;
				}
				ENTRY_CHILD = -1;
				/* NOLINTBEGIN(bugprone-branch-clone): identical branches reproduce the native code */
				if (text[text_index + 1] == 'a') {
					if (CURRENT_WINDOW(IO_WINDOW_FIELD, IO_WINDOW_FONT) == 0x53 ||
						CURRENT_WINDOW(IO_WINDOW_FIELD, IO_WINDOW_FONT) == 0x55) {
						ENTRY_CHILD = -1;
					}
					else {
						ENTRY_CHILD = -1;
					}
				}
				else if (text[text_index + 1] == 'n') {
					if (CURRENT_WINDOW(IO_WINDOW_FIELD, IO_WINDOW_FONT) == 0x53 ||
						CURRENT_WINDOW(IO_WINDOW_FIELD, IO_WINDOW_FONT) == 0x55) {
						ENTRY_CHILD = -1;
					}
					else {
						ENTRY_CHILD = -1;
					}
				}
				else if (text[text_index + 1] == 't') {
					if (CURRENT_WINDOW(IO_WINDOW_FIELD, IO_WINDOW_FONT) == 0x53 ||
						CURRENT_WINDOW(IO_WINDOW_FIELD, IO_WINDOW_FONT) == 0x55) {
						ENTRY_CHILD = 2;
					}
					else {
						ENTRY_CHILD = 5;
					}
				}
				else {
					ENTRY_CHILD = NEXT_ARG(int);
				}
				/* NOLINTEND(bugprone-branch-clone) */
				redraw = 1;
				ENTRY_CHILD_COUNT++;
				text_index += 2;
				break;
			case 'I':
				if (digit != -1) {
					sprintf(scratch_buf, "%0%ii", digit);
					sprintf(work, scratch_buf, NEXT_ARG(int));
					memmove(text + text_index - 3 + strlen(work), text + text_index, strlen(text) + 1 - text_index);
					memcpy(text + text_index - 2, work, strlen(work));
				}
				else {
					sprintf(work, "%i", NEXT_ARG(int));
					memmove(BEFORE(work), text + text_index + 1, strlen(text) + 1 - text_index);
					memcpy(text + text_index - 1, work, strlen(work));
				}
				break;
			case 'f':
				result = text[text_index + 1] - '0';
				if (result > 0 && result < 9) {
					text_index++;
				}
				else {
					result = 2;
				}
				if (digit != -1) {
					itoa(digit, number_buf, 10);
					strcpy(scratch_buf, "%0");
					strcat(scratch_buf, number_buf);
					itoa(result, number_buf, 10);
					strcat(scratch_buf, ".");
					strcat(scratch_buf, number_buf);
					strcat(scratch_buf, "f");
					{
						double number = NEXT_ARG(double);
						sprintf(work, scratch_buf, number);
					}
					if (strlen(work) + text_index > 0x17cb) {
						return -1;
					}
					text_index++;
					article = text + (text_index - (result != -1) - 2);
					memmove(article + strlen(work), text + text_index, strlen(text) + 1 - text_index);
					memcpy(article, work, strlen(work));
				}
				else {
					itoa(result, number_buf, 10);
					strcpy(scratch_buf, "%.");
					strcat(scratch_buf, number_buf);
					strcat(scratch_buf, "f");
					{
						double number = NEXT_ARG(double);
						sprintf(work, scratch_buf, number);
					}
					if (strlen(work) + text_index > 0x17cb) {
						return -1;
					}
					text_index++;
					article = text + (text_index - (result != -1) - 2);
					memmove(article + strlen(work), text + text_index, strlen(text) + 1 - text_index);
					memcpy(article, work, strlen(work));
				}
				break;
			case 'v':
				text_index++;
				if (text[text_index] == 'v') {
					arg_cursor += 4;
				}
				break;
			case 'm':
				text_index++;
				redraw = 1;
				if (text[text_index] == 't') {
					ENTRY_CHILD = NEXT_ARG(int);
					ENTRY_CHILD_COUNT++;
					ENTRY_CHILD = NEXT_ARG(int);
					ENTRY_CHILD_COUNT++;
					text_index++;
				}
				else if (text[text_index] == 'b') {
					ENTRY_CHILD = -1;
					ENTRY_CHILD_COUNT++;
					text_index++;
				}
				else {
					ENTRY_CHILD = -1;
					ENTRY_CHILD_COUNT++;
				}
				break;
			case 'X':
				text[text_index - 1] = ' ';
				present_frame = 1;
				text[text_index] = ' ';
				text_index++;
				break;
			case 'W':
				if (digit == -1) {
					digit = 0;
				}
				result = text[text_index + 1] - '0';
				if (result <= 0 || result >= 9) {
					result = -1;
				}
				source = CURRENT_WINDOW(char*, IO_WINDOW_TEXT);
				if (strlen(source) + strlen(text) < 0x17cf) {
					strncat(source, text, text_index);
					strcat(CURRENT_WINDOW(char*, IO_WINDOW_TEXT), " ");
					CURRENT_WINDOW(IO_WINDOW_FIELD, IO_WINDOW_STATE) = 2;
				}
				memmove(text, text + text_index + 2, strlen(text) - text_index);
				text[strlen(text) - text_index] = 0;
				d2_SetForm(digit, result);
				if (result == -1) {
					text_index++;
				}
				else {
					text_index += 2;
				}
				break;
			case 'u':
				inflection_mode = 1;
				target = text_index - ((digit != -1) + 1);
				memmove(text + target, text + text_index + 1, strlen(text) - text_index);
				text_index = target - 1;
				break;
			case 'U':
				inflection_mode = 2;
				target = text_index - ((digit != -1) + 1);
				memmove(text + target, text + text_index + 1, strlen(text) - text_index);
				text_index = target - 1;
				break;
			case 'b':
				target = text_index - ((digit != -1) + 1);
				if (text[target] == '%') {
					inflection_mode = 3;
					memmove(text + target, text + text_index + 1, strlen(text) - text_index);
					text_index = target - 1;
				}
				else {
					text_index++;
				}
				break;
			case 'B':
				target = text_index - ((digit != -1) + 1);
				if (text[target] == '%') {
					inflection_mode = 4;
					memmove(text + target, text + text_index + 1, strlen(text) - text_index);
					text_index = target - 1;
				}
				else {
					text_index++;
				}
				break;
			case 'e':
				inflection_mode = 5;
				if (text[text_index + 1] != ' ') {
					target = text_index - ((digit != -1) + 1);
					memmove(text + target, text + text_index + 2, strlen(text) + 2 - text_index);
				}
				else {
					target = text_index - ((digit != -1) + 1);
					memmove(text + target, text + text_index + 1, strlen(text) + 2 - text_index);
				}
				text_index = target - 1;
				break;
			case 'E':
				inflection_mode = 6;
				if (text[text_index + 1] != ' ') {
					target = text_index - ((digit != -1) + 1);
					memmove(text + target, text + text_index + 2, strlen(text) + 2 - text_index);
				}
				else {
					target = text_index - ((digit != -1) + 1);
					memmove(text + target, text + text_index + 1, strlen(text) + 2 - text_index);
				}
				text_index = target - 1;
				break;
			case 'N':
				text_index++;
				if (digit != -1 && text[text_index - 3] == '%' && text[text_index - 2] != '$') {
					gm_FormatEntityTitleAndName(NEXT_ARG(int), digit, text[text_index] - '0', work);
					memmove(text + text_index - 4 + strlen(work), text + text_index, strlen(text) + 2 - text_index);
					memcpy(text + text_index - 3, work, strlen(work));
				}
				break;
			case 'a':
				if (text[text_index - 1] == '%') {
					sprintf(work, "%i%c", NEXT_ARG(int), 0x14);
					memmove(BEFORE(work), text + text_index + 1, strlen(text) + 1 - text_index);
					memcpy(text + text_index - 1, work, strlen(work));
				}
				else {
					sprintf(work, "%c", 0x14);
					memmove(BEFORE(work), text + text_index + 1, strlen(text) + 1 - text_index);
					memcpy(text + text_index - 1, work, strlen(work));
				}
				break;
			case 'r':
				if (directive == 'r') {
					result = 0;
					memset(random_count, 0, sizeof(random_count));
					value = text[text_index + 1] - '1';
					if (value >= 0 && value <= 9) {
						result = value + 9;
					}
					target = text_index + 3;
					while (isdigit(text[target++])) {
					}
					target = target - text_index - 4;
					strncpy(random_count, text + text_index + 3, target);
					value = atoi(random_count);
					for (k = (int) format_selector; k < txt_EntryCount; k++) {
						if (txt_EntryVariantKinds[k] == result) {
							break;
						}
					}
					if (k < txt_EntryCount) {
						source = txt_TextEntries[(gm_RandomMod(value) & 0xffff) + k];
						if (source != 0) {
							memmove(
								text + strlen(source) + (text_index - target - 5),
								text + text_index,
								strlen(text) + (target - text_index) + 5
							);
							memcpy(text + text_index - 1, source, strlen(source));
						}
					}
					else {
						ReportMessage("io_Text(): Missing Random-Text (e.g. {r1})...");
					}
				}
				break;
			case 'D':
				gm_PackGameTime(NEXT_ARG(int), date);
				sprintf(work, "%s %i", (txt_TextEntries + 0x4c)[gm_GetSeasonFromDate(date)], date[1]);
				memmove(text + text_index - 2 + strlen(work), text + text_index, strlen(text) + 2 - text_index);
				memcpy(text + text_index - 1, work, strlen(work));
				break;
			case 'G':
				text_index++;
				article = NEXT_ARG(char*);
				value = *(unsigned char*) article * 14 + 0x48e;
				if (value > 0x4800) {
					source = (char*) value;
				}
				else {
					source = txt_TextEntries[value];
					variant = txt_EntryVariantKinds[value];
				}
				if (digit != -1) {
					source = io_SelectDelimitedString(source, digit, 4);
					text_index--;
				}
				if (source == 0) {
					source = txt_TextEntries[value];
				}
				if (article[5] != 0) {
					sprintf(name_buf, "%s >%s<", source, article + 5);
				}
				else {
					strcpy(name_buf, source);
				}
				if (inflection_mode == 0) {
					if (strlen(name_buf) + text_index > 0x17cb) {
						return -1;
					}
					if (digit != -1) {
						memmove(
							text + text_index - 3 + strlen(name_buf),
							text + text_index,
							strlen(text) + 2 - text_index
						);
					}
					else {
						memmove(
							text + text_index - 2 + strlen(name_buf),
							text + text_index,
							strlen(text) + 2 - text_index
						);
					}
					memcpy(text + text_index - 2, name_buf, strlen(name_buf));
					text_index -= 2;
				}
				else {
					if (inflection_mode == 1 || inflection_mode == 2) {
						article = io_SelectDelimitedString((txt_TextEntries + 0x3b)[variant], digit, 4);
						sprintf(work, "%s %s", article, name_buf);
						if (main_GetLanguage() == 0 && inflection_mode == 2) {
							work[0] = toupper(work[0]);
						}
					}
					if (inflection_mode == 3 || inflection_mode == 4) {
						article = io_SelectDelimitedString((txt_TextEntries + 0x38)[variant], digit, 4);
						sprintf(work, "%s %s", article, name_buf);
						if (main_GetLanguage() == 0 && inflection_mode == 4) {
							work[0] = toupper(work[0]);
						}
					}
					if (inflection_mode == 5 || inflection_mode == 6) {
						article = io_SelectDelimitedString((txt_TextEntries + 0x3e)[variant], digit, 4);
						sprintf(work, "%s %s", article, name_buf);
						if (main_GetLanguage() == 0 && inflection_mode == 6) {
							work[0] = toupper(work[0]);
						}
					}
					if (strlen(work) + text_index > 0x17cb) {
						return -1;
					}
					if (digit != -1) {
						memmove(text + text_index - 3 + strlen(work), text + text_index, strlen(text) + 2 - text_index);
					}
					else {
						memmove(text + text_index - 2 + strlen(work), text + text_index, strlen(text) + 2 - text_index);
					}
					memcpy(text + text_index - 2, work, strlen(work));
					text_index -= 2;
					inflection_mode = 0;
				}
				break;
			case '%':
				text[text_index - 1] = 0x16;
				memmove(text + text_index, text + text_index + 1, strlen(text) + 1 - text_index);
				break;
			case 'F':
				text_index++;
				break;
			default:
				break;
			}
		}
		text_index++;
		if (text_index < strlen(text)) {
			continue;
		}
		break;
	}

append:
	source = CURRENT_WINDOW(char*, IO_WINDOW_TEXT);
	if (strlen(source) + strlen(text) > 0x17cf) {
		return -1;
	}
	strcat(source, text);
	CURRENT_WINDOW(IO_WINDOW_FIELD, IO_WINDOW_STATE) = 2;
	result = CURRENT_WINDOW(IO_WINDOW_FIELD, IO_WINDOW_LINES);
	if (redraw) {
		if (present_frame) {
			d2_RenderAndPresentFrame();
			return result;
		}
		saved = d2_SuppressTextOutput;
		d2_SuppressTextOutput = 1;
		form = *(int**) ((char*) d2_Controls + CURRENT_WINDOW(int, IO_WINDOW_ELEMENT_ID) * 0x2f4 + 0x50);
		if (form != 0) {
			if (form[0x198 / 4] != 0) {
				d2_RenderFormToTextures(*form);
				d2_SuppressTextOutput = saved;
				return result;
			}
			d2_DrawWindow(d2_CurrentWindowId, d2_ScreenSurface);
			d2_SuppressTextOutput = saved;
			return result;
		}
		d2_DrawWindow(d2_CurrentWindowId, d2_ScreenSurface);
		d2_SuppressTextOutput = saved;
		return result;
	}
	if (present_frame) {
		d2_RenderAndPresentFrame();
	}
	return result;
}
