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
int gm_PackGameTime(int, char*);
int gm_GetSeasonFromDate(char*, int);
void d2_FormatCurrencyString(int value, unsigned char mode, char* dst);
int gm_FormatEntityTitleAndName(int, unsigned char, unsigned char, char*);
int io_CopyTrailingDigits(char*, int, char*);
int main_GetLanguage(void);
int toupper(int);
long atoi(char*);

/*
 * io_Text family markup expander.
 * Native extent 0x519190-0x51af00 (0x1d70 bytes: 0x1cac code, 0x68-entry
 * jump table at 0x51ae3c, 0x53-byte index table at 0x51aea4, 8 NOPs).
 * Native locals, measured from the post-push esp: random_count 0x80, arg_bufs[7][0x40]
 * 0xa0, text 0x260, work 0x1a30, i.e. 0x3200 bytes of stack. MSVC 6 /O2 only
 * puts text above arg_bufs when the two 0x17d0 buffers are members of one
 * aggregate, so they share a struct here. This build's locals total 0x31ec;
 * the native 0x31f4 immediate adds the 4 bytes that its `and esp,-8` prologue
 * reserves. That prologue is not reachable from C at /O2 (see group-323).
 */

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
#define NEXT_ARG(type) (arg_cursor += sizeof(type), *(type*) (arg_cursor - sizeof(type)))

extern int d2_SuppressTextOutput;
extern int txt_EntryCount;
extern char gm_TownTable[];

/* ADDRESS: GOLDTL 0x00519190 */
/* ADDRESS: GOLDDE 0x00515960 */
int io_AppendText(char* format_selector, ...)
{
	__declspec(align(8)) struct {
		char text[0x17d0];
		char work[0x17cc];
	} S;
	char arg_bufs[7][0x40];
	char random_count[0x20];
	char date[0xc];
	char number_buf[0x14];
	char scratch_buf[0x20];
	int present_frame;
	int redraw;
	int plural;
	int variant;
	char* source;
	int window_offset;
	int inflection_mode;
	int result;
	char* arg_cursor;
	int digit;
	char* article;
	int text_index;
	int directive_length;
	int digit_pos;
	int target;
	int value;
	int k;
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
	memset(S.text, 0, sizeof(S.text));
	if ((unsigned) format_selector < 0x4800) {
		source = txt_TextEntries[(int) format_selector];
		if (source == 0) {
			return -1;
		}
		if (strlen(source) > 0x17c0) {
			return -1;
		}
		strncpy(S.text, source, 0x17c0);
	}
	else {
		strcpy(S.text, format_selector);
	}
	if (strlen(S.text) == 0) {
		goto append;
	}
	do {
		if (text_index > 0x17d0) {
			break;
		}
		for (;;) {
			c = S.text[text_index];
			if (c != '%' && c != '$' && c != '{') {
				break;
			}
			digit = S.text[++text_index] - '0';
			if (digit < 0 || digit > 9) {
				digit = -1;
			}
			else {
				text_index++;
			}
			directive = S.text[text_index];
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
				if (S.text[text_index - 1] == '$') {
					memmove(S.text + text_index + 9, S.text + text_index + 1, strlen(S.text) - text_index);
					memcpy(S.text + text_index - 1, "          ", 10);
					break;
				}
				variant = 0xff;
				if (S.text[text_index - 1] == '{') {
					text_index++;
					break;
				}
				value = NEXT_ARG(int);
				text_index++;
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
					if (S.text[text_index - 1] == 's' && plural == 0) {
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
					memmove(S.text + target + strlen(source), S.text + text_index, strlen(S.text) + 2 - text_index);
					memcpy(S.text + target, source, strlen(source));
				}
				else {
					for (digit_pos = text_index - directive_length - 1; digit_pos >= 0; digit_pos--) {
						if (isdigit(S.text[digit_pos])) {
							break;
						}
						if (S.text[digit_pos] != ' ') {
							digit_pos = -1;
							break;
						}
					}
					if (inflection_mode == 1 || inflection_mode == 2) {
						article = io_SelectDelimitedString(
							(txt_TextEntries + 0x3b)[variant],
							digit,
							S.text[text_index - 1] == 's' && plural == 0 ? 4 : 8
						);
						if (digit_pos <= -1) {
							sprintf(S.work, "%s %s", article, source);
						}
						else {
							directive_length = text_index - io_CopyTrailingDigits(S.text, digit_pos, arg_bufs[6]);
							sprintf(S.work, "%s %s %s", article, arg_bufs[6], source);
						}
						if (main_GetLanguage() == 0 && inflection_mode == 2) {
							S.work[0] = toupper(S.work[0]);
						}
					}
					if (inflection_mode == 3 || inflection_mode == 4) {
						article = io_SelectDelimitedString(
							(txt_TextEntries + 0x38)[variant],
							digit,
							S.text[text_index - 1] == 's' && plural == 0 ? 4 : 8
						);
						if (digit_pos <= -1) {
							sprintf(S.work, "%s %s", article, source);
						}
						else {
							directive_length = text_index - io_CopyTrailingDigits(S.text, digit_pos, arg_bufs[5]);
							sprintf(S.work, "%s %s %s", article, arg_bufs[5], source);
						}
						if (main_GetLanguage() == 0 && inflection_mode == 4) {
							S.work[0] = toupper(S.work[0]);
						}
					}
					if (inflection_mode == 5 || inflection_mode == 6) {
						article = io_SelectDelimitedString(
							(txt_TextEntries + 0x3e)[variant],
							digit,
							S.text[text_index - 1] == 's' && plural == 0 ? 4 : 8
						);
						if (digit_pos <= -1) {
							sprintf(S.work, "%s %s", article, source);
						}
						else {
							directive_length = text_index - io_CopyTrailingDigits(S.text, digit_pos, arg_bufs[4]);
							sprintf(S.work, "%s %s %s", article, arg_bufs[4], source);
						}
						if (main_GetLanguage() == 0 && inflection_mode == 6) {
							S.work[0] = toupper(S.work[0]);
						}
					}
					if (strlen(S.work) + text_index > 0x17cb) {
						return -1;
					}
					target = text_index - directive_length;
					memmove(S.text + target + strlen(S.work), S.text + text_index, strlen(S.text) + 2 - text_index);
					memcpy(S.text + target, S.work, strlen(S.work));
					inflection_mode = 0;
				}
				text_index = target;
				plural = 0;
				break;
			case 'l':
			case 't':
				value = NEXT_ARG(int);
				redraw = 1;
				ENTRY_CHILD = value;
				ENTRY_CHILD_COUNT++;
				text_index++;
				break;
			case 'T':
				if (S.text[text_index - 1] != '%') {
					text_index++;
					break;
				}
				d2_FormatCurrencyString(NEXT_ARG(int), gm_ActiveTownIndex, S.work);
				memmove(
					S.text + text_index - 1 + strlen(S.work),
					S.text + text_index + 1,
					strlen(S.text) + 1 - text_index
				);
				memcpy(S.text + text_index - 1, S.work, strlen(S.work));
				break;
			case 'w':
				value = NEXT_ARG(int);
				strcpy(
					S.work,
					io_SelectDelimitedString(
						(txt_TextEntries + 0x9a8)[*(unsigned short*) (gm_TownTable + 0x54 + value * 0x2f4) * 2],
						1,
						8
					)
				);
				memmove(
					S.text + text_index - 1 + strlen(S.work),
					S.text + text_index + 1,
					strlen(S.text) + 1 - text_index
				);
				memcpy(S.text + text_index - 1, S.work, strlen(S.work));
				break;
			case 'i':
				c = S.text[text_index + 1];
				if (c == 'i' || c == 'c' || c == 'b' || c == 'a' || c == 'n' || c == 't') {
					if (ENTRY_CHILD_COUNT > 0x40) {
						ReportMessage("io_Text(): too many icons before redraw!");
						text_index += 2;
						break;
					}
					ENTRY_CHILD = -1;
					/* NOLINTBEGIN(bugprone-branch-clone): identical branches reproduce the native code */
					if (S.text[text_index + 1] == 'a') {
						if (CURRENT_WINDOW(IO_WINDOW_FIELD, IO_WINDOW_FONT) == 0x53 ||
							CURRENT_WINDOW(IO_WINDOW_FIELD, IO_WINDOW_FONT) == 0x55) {
							ENTRY_CHILD = -1;
						}
						else {
							ENTRY_CHILD = -1;
						}
					}
					else if (S.text[text_index + 1] == 'n') {
						if (CURRENT_WINDOW(IO_WINDOW_FIELD, IO_WINDOW_FONT) == 0x53 ||
							CURRENT_WINDOW(IO_WINDOW_FIELD, IO_WINDOW_FONT) == 0x55) {
							ENTRY_CHILD = -1;
						}
						else {
							ENTRY_CHILD = -1;
						}
					}
					else if (S.text[text_index + 1] == 't') {
						if (CURRENT_WINDOW(IO_WINDOW_FIELD, IO_WINDOW_FONT) == 0x53 ||
							CURRENT_WINDOW(IO_WINDOW_FIELD, IO_WINDOW_FONT) == 0x55) {
							ENTRY_CHILD = 2;
						}
						else {
							ENTRY_CHILD = 5;
						}
					}
					else {
						value = NEXT_ARG(int);
						ENTRY_CHILD = value;
					}
					/* NOLINTEND(bugprone-branch-clone) */
					redraw = 1;
					ENTRY_CHILD_COUNT++;
					text_index += 2;
					break;
				}
				if (digit != -1) {
					itoa(digit, number_buf, 10);
					strcpy(scratch_buf, "%0");
					strcat(scratch_buf, number_buf);
					strcat(scratch_buf, "i");
					value = NEXT_ARG(int);
					if (value > 1 || value == 0) {
						plural = 2;
					}
					sprintf(S.work, scratch_buf, value);
					result = -1;
					value = strlen(S.work) / 3 + strlen(S.work);
					target = value;
					for (k = strlen(S.work); k >= 0; k--) {
						scratch_buf[target--] = S.work[k];
						if (k != 0 && result > 0 && (result + 1) % 3 == 0) {
							scratch_buf[target--] = '.';
						}
						result++;
					}
					scratch_buf[value] = 0;
					memmove(
						S.text + text_index - 2 + strlen(scratch_buf),
						S.text + text_index,
						strlen(S.text) + 1 - text_index
					);
					memcpy(S.text + text_index - 2, scratch_buf, strlen(scratch_buf));
				}
				else {
					value = NEXT_ARG(int);
					if (value > 1 || value == 0) {
						plural = 2;
					}
					sprintf(scratch_buf, "%i", value);
					result = -1;
					value = (strlen(scratch_buf) - 1) / 3 + strlen(scratch_buf);
					target = value;
					for (k = strlen(scratch_buf); k >= 0; k--) {
						S.work[target--] = scratch_buf[k];
						if (k != 0 && result > 0 && (result + 1) % 3 == 0) {
							S.work[target--] = '.';
						}
						result++;
					}
					S.work[value] = 0;
					memmove(
						S.text + text_index - 1 + strlen(S.work),
						S.text + text_index + 1,
						strlen(S.text) + 1 - text_index
					);
					memcpy(S.text + text_index - 1, S.work, strlen(S.work));
				}
				break;
			case 'I':
				if (digit != -1) {
					sprintf(scratch_buf, "%0%ii", digit);
					sprintf(S.work, scratch_buf, NEXT_ARG(int));
					memmove(
						S.text + text_index - 2 + strlen(S.work),
						S.text + text_index,
						strlen(S.text) + 1 - text_index
					);
					memcpy(S.text + text_index - 2, S.work, strlen(S.work));
				}
				else {
					sprintf(S.work, "%i", NEXT_ARG(int));
					memmove(
						S.text + text_index - 1 + strlen(S.work),
						S.text + text_index + 1,
						strlen(S.text) + 1 - text_index
					);
					memcpy(S.text + text_index - 1, S.work, strlen(S.work));
				}
				break;
			case 'f':
				result = S.text[text_index + 1] - '0';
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
					arg_cursor += sizeof(double);
					sprintf(S.work, scratch_buf, *(double*) (arg_cursor - sizeof(double)));
					if (strlen(S.work) + text_index > 0x17cb) {
						return -1;
					}
					text_index++;
					target = text_index - (result != -1) - 2;
					memmove(S.text + target + strlen(S.work), S.text + text_index, strlen(S.text) + 1 - text_index);
					memcpy(S.text + target, S.work, strlen(S.work));
				}
				else {
					itoa(result, number_buf, 10);
					strcpy(scratch_buf, "%.");
					strcat(scratch_buf, number_buf);
					strcat(scratch_buf, "f");
					arg_cursor += sizeof(double);
					sprintf(S.work, scratch_buf, *(double*) (arg_cursor - sizeof(double)));
					if (strlen(S.work) + text_index > 0x17cb) {
						return -1;
					}
					text_index++;
					target = text_index - (result != -1) - 2;
					memmove(S.text + target + strlen(S.work), S.text + text_index, strlen(S.text) + 1 - text_index);
					memcpy(S.text + target, S.work, strlen(S.work));
				}
				break;
			case 'v':
				if (S.text[++text_index] != 'v') {
					break;
				}
				arg_cursor += 4;
				break;
			case 'm':
				c = S.text[++text_index];
				redraw = 1;
				if (c == 't') {
					ENTRY_CHILD = NEXT_ARG(int);
					ENTRY_CHILD_COUNT++;
					ENTRY_CHILD = NEXT_ARG(int);
					ENTRY_CHILD_COUNT++;
					text_index++;
				}
				else if (c == 'b') {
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
				S.text[text_index - 1] = ' ';
				present_frame = 1;
				S.text[text_index] = ' ';
				text_index++;
				break;
			case 'W':
				if (digit == -1) {
					digit = 0;
				}
				result = S.text[text_index + 1] - '0';
				if (result <= 0 || result >= 9) {
					result = -1;
				}
				source = CURRENT_WINDOW(char*, IO_WINDOW_TEXT);
				if (strlen(source) + strlen(S.text) < 0x17cf) {
					strncat(source, S.text, text_index);
					strcat(CURRENT_WINDOW(char*, IO_WINDOW_TEXT), " ");
					CURRENT_WINDOW(IO_WINDOW_FIELD, IO_WINDOW_STATE) = 2;
				}
				memmove(S.text, S.text + text_index + 2, strlen(S.text) - text_index);
				S.text[strlen(S.text) - text_index] = 0;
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
				goto shift;
			case 'U':
				inflection_mode = 2;
			shift:
				target = text_index - ((digit != -1) + 1);
				memmove(S.text + target, S.text + text_index + 1, strlen(S.text) - text_index);
				text_index = target - 1;
				break;
			case 'b':
				target = text_index - ((digit != -1) + 1);
				if (S.text[target] != '%') {
					text_index++;
					break;
				}
				inflection_mode = 3;
				memmove(S.text + target, S.text + text_index + 1, strlen(S.text) - text_index);
				text_index = target - 1;
				break;
			case 'B':
				target = text_index - ((digit != -1) + 1);
				if (S.text[target] != '%') {
					text_index++;
					break;
				}
				inflection_mode = 4;
				memmove(S.text + target, S.text + text_index + 1, strlen(S.text) - text_index);
				text_index = target - 1;
				break;
			case 'e':
				inflection_mode = 5;
				goto shift_e;
			case 'E':
				inflection_mode = 6;
			shift_e:
				if (S.text[text_index + 1] != ' ') {
					target = text_index - ((digit != -1) + 1);
					memmove(S.text + target, S.text + text_index + 2, strlen(S.text) + 2 - text_index);
				}
				else {
					target = text_index - ((digit != -1) + 1);
					memmove(S.text + target, S.text + text_index + 1, strlen(S.text) + 2 - text_index);
				}
				text_index = target - 1;
				break;
			case 'N':
				text_index++;
				if (digit == -1) {
					break;
				}
				if (S.text[text_index - 3] != '%' || S.text[text_index - 2] == '$') {
					break;
				}
				gm_FormatEntityTitleAndName(NEXT_ARG(int), digit, S.text[text_index] - '0', S.work);
				memmove(S.text + text_index - 3 + strlen(S.work), S.text + text_index, strlen(S.text) + 2 - text_index);
				memcpy(S.text + text_index - 3, S.work, strlen(S.work));
				break;
			case 'a':
				if (S.text[text_index - 1] == '%') {
					sprintf(S.work, "%i%c", NEXT_ARG(int), 0x14);
					memmove(
						S.text + text_index - 1 + strlen(S.work),
						S.text + text_index + 1,
						strlen(S.text) + 1 - text_index
					);
					memcpy(S.text + text_index - 1, S.work, strlen(S.work));
					break;
				}
				sprintf(S.work, "%c", 0x14);
				memmove(
					S.text + text_index - 1 + strlen(S.work),
					S.text + text_index + 1,
					strlen(S.text) + 1 - text_index
				);
				memcpy(S.text + text_index - 1, S.work, strlen(S.work));
				break;
			case 'r':
				if (directive != 'r') {
					break;
				}
				memset(random_count, 0, sizeof(random_count));
				result = 0;
				value = S.text[text_index + 1] - '1';
				if (value >= 0 && value <= 9) {
					result = value + 9;
				}
				target = text_index + 3;
				while (isdigit(S.text[target++])) {
				}
				target = target - text_index - 4;
				strncpy(random_count, S.text + text_index + 3, target);
				value = atoi(random_count);
				for (k = (int) format_selector; k < txt_EntryCount; k++) {
					if (txt_EntryVariantKinds[k] == result) {
						break;
					}
				}
				if (k >= txt_EntryCount) {
					ReportMessage("io_Text(): Missing Random-Text (e.g. {r1})...");
					break;
				}
				source = txt_TextEntries[(gm_RandomMod(value) & 0xffff) + k];
				if (source == 0) {
					break;
				}
				memmove(
					S.text + strlen(source) + text_index - target - 5,
					S.text + text_index,
					strlen(S.text) + (target - text_index) + 5
				);
				memcpy(S.text + text_index - 1, source, strlen(source));
				break;
			case 'D':
				gm_PackGameTime(NEXT_ARG(int), date);
				value = *(short*) (date + 2);
				sprintf(S.work, "%s %i", (txt_TextEntries + 0x4c)[gm_GetSeasonFromDate(date, value)], value);
				memmove(S.text + text_index - 1 + strlen(S.work), S.text + text_index, strlen(S.text) + 2 - text_index);
				memcpy(S.text + text_index - 1, S.work, strlen(S.work));
				break;
			case 'G':
				text_index++;
				article = NEXT_ARG(char*);
				value = *(unsigned char*) article * 14 + 0x48e;
				if (value > 0x4800) {
					source = (char*) value;
				}
				else {
					variant = txt_EntryVariantKinds[value];
					source = txt_TextEntries[value];
				}
				if (digit != -1) {
					source = io_SelectDelimitedString(source, digit, 4);
					text_index--;
				}
				if (source == 0) {
					source = txt_TextEntries[value];
				}
				if (article[5] != 0) {
					sprintf(arg_bufs[0], "%s >%s<", source, article + 5);
				}
				else {
					strcpy(arg_bufs[0], source);
				}
				if (inflection_mode == 0) {
					if (strlen(arg_bufs[0]) + text_index > 0x17cb) {
						return -1;
					}
					if (digit != -1) {
						memmove(
							S.text + text_index - 2 + strlen(arg_bufs[0]),
							S.text + text_index,
							strlen(S.text) + 2 - text_index
						);
					}
					else {
						memmove(
							S.text + text_index - 1 + strlen(arg_bufs[0]),
							S.text + text_index,
							strlen(S.text) + 2 - text_index
						);
					}
					memcpy(S.text + text_index - 2, arg_bufs[0], strlen(arg_bufs[0]));
					text_index -= 2;
					break;
				}
				if (inflection_mode == 1 || inflection_mode == 2) {
					article = io_SelectDelimitedString((txt_TextEntries + 0x3b)[variant], digit, 4);
					sprintf(S.work, "%s %s", article, arg_bufs[0]);
					if (main_GetLanguage() == 0 && inflection_mode == 2) {
						S.work[0] = toupper(S.work[0]);
					}
				}
				if (inflection_mode == 3 || inflection_mode == 4) {
					article = io_SelectDelimitedString((txt_TextEntries + 0x38)[variant], digit, 4);
					sprintf(S.work, "%s %s", article, arg_bufs[0]);
					if (main_GetLanguage() == 0 && inflection_mode == 4) {
						S.work[0] = toupper(S.work[0]);
					}
				}
				if (inflection_mode == 5 || inflection_mode == 6) {
					article = io_SelectDelimitedString((txt_TextEntries + 0x3e)[variant], digit, 4);
					sprintf(S.work, "%s %s", article, arg_bufs[0]);
					if (main_GetLanguage() == 0 && inflection_mode == 6) {
						S.work[0] = toupper(S.work[0]);
					}
				}
				if (strlen(S.work) + text_index > 0x17cb) {
					return -1;
				}
				if (digit != -1) {
					memmove(
						S.text + text_index - 2 + strlen(S.work),
						S.text + text_index,
						strlen(S.text) + 2 - text_index
					);
				}
				else {
					memmove(
						S.text + text_index - 1 + strlen(S.work),
						S.text + text_index,
						strlen(S.text) + 2 - text_index
					);
				}
				memcpy(S.text + text_index - 2, S.work, strlen(S.work));
				text_index -= 2;
				inflection_mode = 0;
				break;
			case '%':
				S.text[text_index - 1] = 0x16;
				memmove(S.text + text_index, S.text + text_index + 1, strlen(S.text) + 1 - text_index);
				break;
			case 'F':
				text_index++;
				break;
			default:
				break;
			}
		}
		text_index++;
	} while (text_index < strlen(S.text));

append:
	source = CURRENT_WINDOW(char*, IO_WINDOW_TEXT);
	if (strlen(source) + strlen(S.text) > 0x17cf) {
		return -1;
	}
	strcat(source, S.text);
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
