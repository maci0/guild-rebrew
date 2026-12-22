#include "Develop/Units/d2.v1/d2_gui.h"

#include <ctype.h>
#include <stdarg.h>
#include <string.h>

void ReportClientMessage(char*);
int io_SelectDelimitedString(char*, int, int);
int gm_RandomMod(int);
void d2_DrawWindow(int, int);
int d2_ClearWindowChildren(int, int);
void d2_SetForm(char*, int, int);
int gm_PackGameTime(int, char*);
int gm_GetSeasonFromDate(char*, int);
void d2_FormatCurrencyString(int value, unsigned char mode, char* dst);
int gm_FormatEntityTitleAndName(int, unsigned char, int, char*);
int io_CopyTrailingDigits(char*, int, char*);
int main_GetLanguage(void);
int toupper(int);
long atoi(char*);

/*
 * io_Text family markup expander.
 * Native extent 0x519190-0x51af00 (0x1d70 bytes: 0x1cac code, 0x68-entry
 * jump table at 0x51ae3c, 0x53-byte index table at 0x51aea4, 8 NOPs).
 * Native locals, measured from the post-push esp: render_buf 0x80, arg_bufs[7][0x40]
 * 0xa0, text 0x260, work 0x1a30, i.e. 0x3200 bytes of stack. MSVC 6 /O2 only
 * puts text above arg_bufs when the two 0x17d0 buffers are members of one
 * aggregate, so they share a struct here. This build's locals total 0x31ec;
 * the native 0x31f4 immediate adds the 4 bytes that its `and esp,-8` prologue
 * reserves. That prologue is not reachable from C at /O2 (see group-323).
 */
/* DE 0x503c00 and TL 0x519190 have corresponding address operands throughout. */
#if defined(REBREW_GOLD)
#define IO_APPEND_ADDRESS(tl, de)                                                                                      \
	((tl) == 0x1052de0   ? 0xfe7c20                                                                                    \
	 : (tl) == 0x772514  ? 0x6ed938                                                                                    \
	 : (tl) == 0x10161d0 ? 0xf8f3a0                                                                                    \
	 : (tl) == 0x14a5320 ? 0x143a1c0                                                                                   \
						 : (tl))
#elif defined(REBREW_GOLDDETL)
#define IO_APPEND_ADDRESS(tl, de) (de)
#else
#define IO_APPEND_ADDRESS(tl, de) (tl)
#endif

#if defined(REBREW_GOLD)
#define IO_APPEND_ENTITY_BASE 0x7e3f94
#else
#define IO_APPEND_ENTITY_BASE IO_APPEND_ADDRESS(0x8680b4, 0x810154)
#endif

extern char txt_TextEntries[];
extern int d2_CurrentWindowId;
/* ADDRESS: GOLDTL 0x00519190 */
/* ADDRESS: GOLDDE 0x00515960 */
int io_AppendText(char* format_selector, ...)
{
	__declspec(align(8)) struct {
		char text[0x17d0];
		char work[0x17cc];
	} S;
	char arg_bufs[7][0x40];
	char render_buf[0x20];
	char digit_buf[0xc];
	char number_buf[0x14];
	char scratch_buf[0x20];
	int window_offset;
	int text_index;
	int digit;
	int present_frame;
	int numeric_substitution;
	int has_render_directives;
	int arg_or_form_index;
	char directive;
	char cur_char;
	int arg_len_or_result;
	int text_pos_or_form;
	int inflection_table_index;
	int substitution_source;
	int inflection_mode;
	int directive_pos;
	int digit_or_width;
	int format_or_render;
	int arg_cursor;

	text_index = 0;
	present_frame = 0;
	has_render_directives = 0;
	inflection_mode = 0;
	inflection_table_index = 0;
	numeric_substitution = 0;

	if (*(void**) IO_APPEND_ADDRESS(0x1052de0, 0xff7ce0) == 0) {
		return -1;
	}
	window_offset = *(int*) IO_APPEND_ADDRESS(0x772514, ((int) &d2_CurrentWindowId));
#if defined(REBREW_GOLD)
	window_offset = window_offset * 0x3c4;
#else
	window_offset = window_offset * 3;
	window_offset = window_offset * 9;
	window_offset = window_offset * 9;
	window_offset = window_offset << 2;
#endif
	if (*(int*) (window_offset + IO_APPEND_ADDRESS(0x10161d0, 0xfbb630)) == 0) {
		return -1;
	}
	arg_cursor = (int) &format_selector + 4;
	memset(S.text, 0, 0x17d0);
	if ((unsigned) format_selector < 0x4800) {
		substitution_source = *(int*) ((unsigned) format_selector * 4 + IO_APPEND_ADDRESS(0x14a5320, txt_TextEntries));
		if (substitution_source == 0) {
			return -1;
		}
		if ((int) strlen((char*) substitution_source) > 0x17c0) {
			return -1;
		}
		strncpy(S.text, (char*) substitution_source, 0x17c0);
	}
	else {
		strcpy(S.text, format_selector);
	}
	if ((int) strlen(S.text) == 0) {
		goto carry;
	}
	while (text_index <= 0x17d0) {
		cur_char = S.text[text_index];
		if (cur_char != 0x25 && cur_char != 0x24 && cur_char != 0x7b) {
			goto plain;
		}
		digit = (signed char) S.text[text_index + 1];
		text_index++;
		digit -= 0x30;
		if (digit < 0 || digit > 9) {
			digit = -1;
		}
		else {
			text_index++;
		}
		directive = S.text[text_index];
		text_pos_or_form = (int) (S.text + text_index);
		switch (directive) {
		case 'C':
			memset(*(void**) (window_offset + IO_APPEND_ADDRESS(0x1015f7c, 0xfbb3dc)), 0, 0x80);
			*(int*) (window_offset + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) = 0;
			memset((void*) (window_offset + IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)), 0, 0x100);
			text_index++;
			d2_ClearWindowChildren(*(int*) (window_offset + IO_APPEND_ADDRESS(0x1015f40, 0xfbb3a0)), 0);
			continue;
		case 'F':
			text_index++;
			continue;
		case 'S':
		case 's':
			directive_pos = (int) (S.text - 1);
			text_pos_or_form = directive_pos + text_index;
			if (*(char*) text_pos_or_form == '$') {
				memmove(S.text + text_index + 9, S.text + text_index + 1, strlen(S.text) - text_index);
				*(int*) text_pos_or_form = 0x20202020;
				*(int*) (text_pos_or_form + 4) = 0x20202020;
				*(short*) (text_pos_or_form + 8) = 0x2020;
				continue;
			}
			inflection_table_index = 0xff;
			if (*(char*) text_pos_or_form == '{') {
				text_index++;
				continue;
			}
		/* shared va_arg formatter (native 0x5193a3), reached by S/s/b/B */
		fmt:
			arg_len_or_result = *(int*) arg_cursor;
			arg_cursor += 4;
			text_index++;
			if (arg_len_or_result > 0x4800) {
				substitution_source = arg_len_or_result;
			}
			else {
				substitution_source = *(int*) (arg_len_or_result * 4 + IO_APPEND_ADDRESS(0x14a5320, txt_TextEntries));
				inflection_table_index = *(int*) (arg_len_or_result * 4 + IO_APPEND_ADDRESS(0x11bb000, 0x115ff20));
			}
			format_or_render = (digit != -1) + 2;
			if (inflection_table_index != 0xff) {
				if (digit == -1) {
					digit = 1;
				}
				if (*(char*) (directive_pos + text_index) == 's' && numeric_substitution == 0) {
					substitution_source = io_SelectDelimitedString((char*) substitution_source, digit, 4);
				}
				else {
					substitution_source = io_SelectDelimitedString((char*) substitution_source, digit, 8);
				}
			}
			else if (substitution_source == 0) {
				substitution_source = *(int*) (arg_len_or_result * 4 + IO_APPEND_ADDRESS(0x14a5320, txt_TextEntries));
			}
			if (inflection_mode == 0) {
				if (strlen((char*) substitution_source) + text_index > 0x17cb) {
					return -1;
				}
				text_pos_or_form = text_index - format_or_render;
				memmove(
					S.text + text_pos_or_form + 8 + strlen((char*) substitution_source),
					S.text + text_index,
					strlen(S.text) - text_index + 2
				);
			}
			else {
				text_pos_or_form = text_index - format_or_render - 1;
				if (text_pos_or_form >= 0) {
					for (;;) {
						if (isdigit(S.text[text_pos_or_form])) {
							break;
						}
						if (S.text[text_pos_or_form] != 0x20) {
							text_pos_or_form = -1;
							break;
						}
						text_pos_or_form--;
						if (text_pos_or_form < 0) {
							break;
						}
					}
				}
				if (inflection_mode == 1 || inflection_mode == 2) {
					format_or_render = 8;
					if (*(char*) (directive_pos + text_index) == 's' && numeric_substitution == 0) {
						format_or_render = 4;
					}
					arg_len_or_result = io_SelectDelimitedString(
						(char*) *(int*) (inflection_table_index * 4 + IO_APPEND_ADDRESS(0x14a540c, 0x144a36c)),
						digit,
						format_or_render
					);
					if (text_pos_or_form < 0) {
						text_pos_or_form = text_index - format_or_render;
						sprintf(
							S.work,
							(char*) IO_APPEND_ADDRESS(0x68b3f8, 0x635a48),
							(char*) arg_len_or_result,
							(char*) substitution_source
						);
					}
					else {
						text_pos_or_form = io_CopyTrailingDigits(S.text, text_pos_or_form, arg_bufs[6]);
						sprintf(
							S.work,
							(char*) IO_APPEND_ADDRESS(0x6a22d8, 0x64c824),
							(char*) arg_len_or_result,
							arg_bufs[6],
							(char*) substitution_source
						);
					}
					if (main_GetLanguage() == 0 && inflection_mode == 2) {
						S.work[0] = toupper(S.work[0]);
					}
				}
				if (inflection_mode == 3 || inflection_mode == 4) {
					format_or_render = 8;
					if (*(char*) (directive_pos + text_index) == 's' && numeric_substitution == 0) {
						format_or_render = 4;
					}
					arg_len_or_result = io_SelectDelimitedString(
						(char*) *(int*) (inflection_table_index * 4 + IO_APPEND_ADDRESS(0x14a5400, 0x144a360)),
						digit,
						format_or_render
					);
					if (text_pos_or_form < 0) {
						text_pos_or_form = text_index - format_or_render;
						sprintf(
							S.work,
							(char*) IO_APPEND_ADDRESS(0x68b3f8, 0x635a48),
							(char*) arg_len_or_result,
							(char*) substitution_source
						);
					}
					else {
						text_pos_or_form = io_CopyTrailingDigits(S.text, text_pos_or_form, arg_bufs[5]);
						sprintf(
							S.work,
							(char*) IO_APPEND_ADDRESS(0x6a22d8, 0x64c824),
							(char*) arg_len_or_result,
							arg_bufs[5],
							(char*) substitution_source
						);
					}
					if (main_GetLanguage() == 0 && inflection_mode == 4) {
						S.work[0] = toupper(S.work[0]);
					}
				}
				if (inflection_mode == 5 || inflection_mode == 6) {
					format_or_render = 8;
					if (*(char*) (directive_pos + text_index) == 's' && numeric_substitution == 0) {
						format_or_render = 4;
					}
					arg_len_or_result = io_SelectDelimitedString(
						(char*) *(int*) (inflection_table_index * 4 + IO_APPEND_ADDRESS(0x14a5418, 0x144a378)),
						digit,
						format_or_render
					);
					if (text_pos_or_form < 0) {
						text_pos_or_form = text_index - format_or_render;
						sprintf(
							S.work,
							(char*) IO_APPEND_ADDRESS(0x68b3f8, 0x635a48),
							(char*) arg_len_or_result,
							(char*) substitution_source
						);
					}
					else {
						text_pos_or_form = io_CopyTrailingDigits(S.text, text_pos_or_form, arg_bufs[4]);
						sprintf(
							S.work,
							(char*) IO_APPEND_ADDRESS(0x6a22d8, 0x64c824),
							(char*) arg_len_or_result,
							arg_bufs[4],
							(char*) substitution_source
						);
					}
					if (main_GetLanguage() == 0 && inflection_mode == 6) {
						S.work[0] = toupper(S.work[0]);
					}
				}
				memmove(
					S.text + text_pos_or_form + 8 + strlen(S.work),
					S.text + text_index,
					strlen(S.text) - text_pos_or_form
				);
				substitution_source = (int) S.work;
			}
			text_index = text_pos_or_form;
			inflection_mode = 0;
			memmove(S.text + text_pos_or_form, (char*) substitution_source, strlen((char*) substitution_source));
			numeric_substitution = 0;
			continue;

		case 'l':
		case 't':
			arg_or_form_index = *(int*) arg_cursor;
			format_or_render = *(int*) (window_offset + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734));
			has_render_directives = 1;
			arg_cursor += 4;
			*(int*) (window_offset + format_or_render * 4 + IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = arg_or_form_index;
			*(int*) (window_offset + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) = format_or_render + 1;
			text_index++;
			continue;
		case 'T':
			if (S.text[text_index - 1] != 0x25) {
				text_index++;
				continue;
			}
			format_or_render = *(int*) arg_cursor;
			d2_FormatCurrencyString(format_or_render, *(unsigned char*) IO_APPEND_ADDRESS(0x773d75, 0x71d095), S.work);
			arg_cursor += 4;
			arg_len_or_result = strlen(S.work);
			substitution_source = (int) strlen(S.text) - text_index + 1;
			memmove(S.text + text_index + arg_len_or_result - 1, S.text + text_index + 1, substitution_source);
			arg_len_or_result = strlen(S.work);
			memcpy(S.text + text_index - 1, S.work, arg_len_or_result);
			text_index++;
			continue;
		case 'w':
			arg_or_form_index = *(int*) arg_cursor;
			arg_cursor += 4;
			format_or_render = *(short*) (arg_or_form_index * 189 * 4 + IO_APPEND_ENTITY_BASE);
			substitution_source = io_SelectDelimitedString(
				(char*) *(int*) (format_or_render * 8 + IO_APPEND_ADDRESS(0x14a79c0, 0x144c920)),
				1,
				8
			);
			strcpy(S.work, (char*) substitution_source);
			format_or_render = (int) strlen(S.text) - text_index + 1;
			memmove(S.text + text_index + strlen(S.work) - 1, S.text + text_index + 1, format_or_render);
			memcpy(S.text + text_index - 1, S.work, strlen(S.work));
			continue;
		case 'i':
			format_or_render = (unsigned char) S.text[text_index + 1];
			if (format_or_render == 'i' || format_or_render == 'c' || format_or_render == 'b' ||
				format_or_render == 'a' || format_or_render == 'n' || format_or_render == 't') {
				goto icon;
			}
			if (digit != -1) {
				itoa(digit, number_buf, 10);
				*(short*) scratch_buf = *(short*) IO_APPEND_ADDRESS(0x6a238c, 0x64c8d8);
				scratch_buf[2] = *(char*) IO_APPEND_ADDRESS(0x6a238e, 0x64c8da);
				strcat(scratch_buf, number_buf);
				*(short*) (scratch_buf + strlen(scratch_buf)) = *(short*) IO_APPEND_ADDRESS(0x6a2388, 0x64c8d4);
				arg_or_form_index = *(int*) arg_cursor;
				arg_cursor += 4;
				if (arg_or_form_index > 1 || arg_or_form_index == 0) {
					numeric_substitution = 2;
				}
				sprintf(S.work, scratch_buf, arg_or_form_index);
				digit_or_width = -1;
				format_or_render = strlen(S.work) / 3;
				directive_pos = strlen(S.work);
				substitution_source = format_or_render + directive_pos;
				text_pos_or_form = strlen(S.work);
				while (text_pos_or_form >= 0) {
					scratch_buf[substitution_source] = S.work[text_pos_or_form];
					substitution_source--;
					if (text_pos_or_form != 0 && digit_or_width > 0 && (digit_or_width + 1) % 3 == 0) {
						scratch_buf[substitution_source] = '.';
						substitution_source--;
					}
					text_pos_or_form--;
					digit_or_width++;
				}
				scratch_buf[format_or_render + directive_pos] = 0;
				arg_len_or_result = strlen(scratch_buf);
				format_or_render = (int) strlen(S.text) - text_index + 1;
				memmove(S.text + text_index + 8 + arg_len_or_result - 3, S.text + text_index, format_or_render);
				memcpy(S.text + text_index - 2, scratch_buf, arg_len_or_result);
				continue;
			}
			arg_or_form_index = *(int*) arg_cursor;
			arg_cursor += 4;
			if (arg_or_form_index > 1 || arg_or_form_index == 0) {
				numeric_substitution = 2;
			}
			sprintf(scratch_buf, "%i", arg_or_form_index);
			digit_or_width = -1;
			format_or_render = (strlen(scratch_buf) - 1) / 3;
			directive_pos = strlen(scratch_buf);
			text_pos_or_form = strlen(scratch_buf);
			substitution_source = format_or_render + directive_pos;
			while (text_pos_or_form >= 0) {
				S.work[substitution_source] = scratch_buf[text_pos_or_form];
				substitution_source--;
				if (text_pos_or_form != 0 && digit_or_width > 0 && (digit_or_width + 1) % 3 == 0) {
					S.work[substitution_source] = '.';
					substitution_source--;
				}
				digit_or_width++;
				text_pos_or_form--;
			}
			S.work[format_or_render + directive_pos] = 0;
			arg_len_or_result = strlen(S.work);
			format_or_render = (int) strlen(S.text) - text_index + 1;
			memmove(S.text + text_index + arg_len_or_result - 1, S.text + text_index + 1, format_or_render);
			memmove(S.text + text_index - 1, S.work, arg_len_or_result);
			continue;
		icon:
			format_or_render = *(int*) (window_offset + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734));
			if (format_or_render > 0x40) {
				ReportClientMessage((char*) IO_APPEND_ADDRESS(0x6a235c, 0x64c8a8));
				text_index += 2;
				continue;
			}
			*(int*) (window_offset + format_or_render * 4 + IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = -1;
			substitution_source = (unsigned char) S.text[text_index + 1];
			if (substitution_source == 'a') {
				arg_len_or_result =
					*(int*) (*(int*) IO_APPEND_ADDRESS(0x772514, ((int) &d2_CurrentWindowId)) * 3 * 9 * 9 * 4 +
							 IO_APPEND_ADDRESS(0x10161cc, 0xfbb62c));
				if (arg_len_or_result != 0x53 && arg_len_or_result != 0x55) {
					*(int*) (window_offset + format_or_render * 4 + IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = -1;
				}
			}
			else if (substitution_source == 'n') {
				arg_len_or_result =
					*(int*) (*(int*) IO_APPEND_ADDRESS(0x772514, ((int) &d2_CurrentWindowId)) * 3 * 9 * 9 * 4 +
							 IO_APPEND_ADDRESS(0x10161cc, 0xfbb62c));
				if (arg_len_or_result == 0x53 || arg_len_or_result == 0x55) {
					*(int*) (window_offset + format_or_render * 4 + IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = -1;
				}
			}
			else if (substitution_source == 't') {
				arg_len_or_result =
					*(int*) (*(int*) IO_APPEND_ADDRESS(0x772514, ((int) &d2_CurrentWindowId)) * 3 * 9 * 9 * 4 +
							 IO_APPEND_ADDRESS(0x10161cc, 0xfbb62c));
				if (arg_len_or_result == 0x53 || arg_len_or_result == 0x55) {
					*(int*) (window_offset + format_or_render * 4 + IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = 2;
				}
				else {
					*(int*) (window_offset + format_or_render * 4 + IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = 5;
				}
			}
			else {
				*(int*) (window_offset + format_or_render * 4 + IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) =
					*(int*) arg_cursor;
				arg_cursor += 4;
			}
			has_render_directives = 1;
			text_index += 2;
			*(int*) (window_offset + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) = format_or_render + 1;
			continue;
		case 'I':
			if (digit != -1) {
				arg_cursor += 4;
				sprintf(scratch_buf, (char*) IO_APPEND_ADDRESS(0x6a2354, 0x64c8a0), digit);
				arg_len_or_result = *(int*) (arg_cursor - 4);
				sprintf(S.work, scratch_buf, arg_len_or_result);
				memmove(S.text + text_index + strlen(S.work) - 3, S.text + text_index, strlen(S.text) - text_index + 1);
				memcpy(S.text + text_index - 2, S.work, strlen(S.work));
				continue;
			}
			arg_len_or_result = *(int*) arg_cursor;
			arg_cursor += 4;
			sprintf(S.work, "%i", arg_len_or_result);
		join:
			memmove(S.text + text_index + strlen(S.work) - 1, S.text + text_index + 1, strlen(S.text) - text_index + 1);
			memcpy(S.text + text_index - 1, S.work, strlen(S.work));
			continue;
		case 'f':
			digit_or_width = (signed char) S.text[text_index + 1] - 0x30;
			if (digit_or_width > 0 && digit_or_width < 9) {
				text_index++;
			}
			else {
				digit_or_width = 2;
			}
			if (digit != -1) {
				itoa(digit, number_buf, 10);
				*(short*) scratch_buf = *(short*) IO_APPEND_ADDRESS(0x6a238c, 0x64c8d8);
				scratch_buf[2] = *(char*) IO_APPEND_ADDRESS(0x6a238e, 0x64c8da);
				strcat(scratch_buf, number_buf);
				itoa(digit_or_width, number_buf, 10);
				*(short*) (scratch_buf + strlen(scratch_buf)) = *(short*) IO_APPEND_ADDRESS(0x6790c4, 0x623de8);
				strcat(scratch_buf, number_buf);
				*(short*) (scratch_buf + strlen(scratch_buf)) = *(short*) IO_APPEND_ADDRESS(0x6a2350, 0x64c89c);
				arg_cursor += 8;
				sprintf(S.work, scratch_buf, *(double*) (arg_cursor - 8));
				format_or_render = strlen(S.work);
				if ((unsigned) format_or_render + text_index > 0x17cb) {
					return -1;
				}
				text_index++;
				directive_pos = (int) (S.text + text_index - (digit_or_width != -1) - 2);
				format_or_render = (int) strlen(S.text) - text_index + 1;
				arg_len_or_result = strlen(S.work);
				memmove((char*) directive_pos + arg_len_or_result, S.text + text_index, format_or_render);
				memmove((char*) directive_pos, S.work, arg_len_or_result);
			}
			else {
				itoa(digit_or_width, number_buf, 10);
				*(short*) scratch_buf = *(short*) IO_APPEND_ADDRESS(0x6a234c, 0x64c898);
				scratch_buf[2] = *(char*) IO_APPEND_ADDRESS(0x6a234e, 0x64c89a);
				strcat(scratch_buf, number_buf);
				*(short*) (scratch_buf + strlen(scratch_buf)) = *(short*) IO_APPEND_ADDRESS(0x6a2350, 0x64c89c);
				arg_cursor += 8;
				sprintf(S.work, scratch_buf, *(double*) (arg_cursor - 8));
				format_or_render = strlen(S.work);
				if ((unsigned) format_or_render + text_index > 0x17cb) {
					return -1;
				}
				text_index++;
				directive_pos = (int) (S.text + text_index - (digit_or_width != -1) - 2);
				format_or_render = (int) strlen(S.text) - text_index + 1;
				arg_len_or_result = strlen(S.work);
				memmove((char*) directive_pos + arg_len_or_result, S.text + text_index, format_or_render);
				memmove((char*) directive_pos, S.work, arg_len_or_result);
			}
			continue;
		case 'v':
			format_or_render = (unsigned char) S.text[text_index];
			text_index++;
			if ((char) format_or_render == 'v') {
				arg_cursor += 4;
			}
			continue;
		case 'm':
			format_or_render = (unsigned char) S.text[text_index + 1];
			text_index++;
			has_render_directives = 1;
			if ((char) format_or_render == 't') {
				*(int*) (window_offset + *(int*) (window_offset + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) * 4 +
						 IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = *(int*) arg_cursor;
				arg_cursor += 4;
				*(int*) (window_offset + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) =
					*(int*) (window_offset + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) + 1;
				*(int*) (window_offset + *(int*) (window_offset + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) * 4 +
						 IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = *(int*) arg_cursor;
				arg_cursor += 4;
				*(int*) (window_offset + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) =
					*(int*) (window_offset + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) + 1;
				text_index++;
			}
			else if ((char) format_or_render == 'b') {
				*(int*) (window_offset + *(int*) (window_offset + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) * 4 +
						 IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = -1;
				*(int*) (window_offset + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) =
					*(int*) (window_offset + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) + 1;
				text_index++;
			}
			else {
				*(int*) (window_offset + *(int*) (window_offset + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) * 4 +
						 IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = -1;
				*(int*) (window_offset + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) =
					*(int*) (window_offset + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) + 1;
			}
			continue;
		case 'X':
			S.text[text_index - 1] = 0x20;
			present_frame = 1;
			*(char*) text_pos_or_form = 0x20;
			text_index++;
			continue;
		case 'W':
			if (digit == -1) {
				digit = 0;
			}
			format_or_render = (signed char) S.text[text_index + 1] - 0x30;
			if (format_or_render > 0 && format_or_render < 9) {
				inflection_mode = format_or_render;
			}
			else {
				inflection_mode = -1;
			}
			substitution_source = (int) (S.text + text_index + 1);
			arg_len_or_result =
				(strlen((char*) *(int*) (window_offset + IO_APPEND_ADDRESS(0x1015f7c, 0xfbb3dc))) + strlen(S.text));
			if ((unsigned) arg_len_or_result < 0x17cf) {
				strncat((char*) *(int*) (window_offset + IO_APPEND_ADDRESS(0x1015f7c, 0xfbb3dc)), S.text, text_index);
				*(short*) (*(int*) (window_offset + IO_APPEND_ADDRESS(0x1015f7c, 0xfbb3dc)) +
						   strlen((char*) *(int*) (window_offset + IO_APPEND_ADDRESS(0x1015f7c, 0xfbb3dc)))) =
					*(short*) IO_APPEND_ADDRESS(0x677c94, 0x622b84);
				*(int*) (window_offset + IO_APPEND_ADDRESS(0x10161b8, 0xfbb618)) = 2;
			}
			arg_len_or_result = (int) strlen(S.text) - text_index;
			memcpy(S.text + text_index + 2, S.text + text_index + 1, arg_len_or_result);
			*(S.text + text_index + arg_len_or_result + 2) = 0;
			d2_SetForm(
				(char*) *(int*) (window_offset + IO_APPEND_ADDRESS(0x1015f7c, 0xfbb3dc)),
				inflection_mode,
				substitution_source
			);
			if (digit != -1) {
				text_index += 2;
			}
			else {
				text_index++;
			}
			continue;
		case 'u':
			inflection_mode = 1;
		shift1:
			directive_pos = text_index - (digit != -1 ? 2 : 1);
			memmove(S.text + directive_pos, S.text + text_index + 1, strlen(S.text) - text_index);
			text_index = directive_pos - 1;
			continue;
		case 'U':
			inflection_mode = 2;
			goto shift1;
		case 'b':
			directive_pos = text_index - (digit != -1 ? 2 : 1);
			if (S.text[directive_pos] != 0x25) {
				text_index++;
				continue;
			}
			inflection_mode = 3;
			arg_len_or_result = (int) strlen(S.text) - text_index;
			memmove(S.text + directive_pos, S.text + text_index + 1, arg_len_or_result);
			text_index = directive_pos - 1;
			continue;
		case 'B':
			directive_pos = text_index - (digit != -1 ? 2 : 1);
			if (S.text[directive_pos] != 0x25) {
				text_index++;
				continue;
			}
			inflection_mode = 4;
			arg_len_or_result = (int) strlen(S.text) - text_index;
			memmove(S.text + directive_pos, S.text + text_index + 1, arg_len_or_result);
			text_index = directive_pos - 1;
			continue;
		case 'e':
			inflection_mode = 5;
			goto shift2;
		case 'E':
			inflection_mode = 6;
		shift2:
			format_or_render = (unsigned char) S.text[text_index + 1];
			directive_pos = text_index - (digit != -1 ? 2 : 1);
			if ((char) format_or_render != 0x20) {
				memmove(S.text + directive_pos + 1, S.text + text_index + 1, strlen(S.text) - text_index + 2);
			}
			else {
				memmove(S.text + directive_pos, S.text + text_index + 2, strlen(S.text) - text_index + 2);
			}
			text_index = directive_pos;
			continue;
		case 'N':
			text_index++;
			if (digit == -1) {
				continue;
			}
			if (S.text[text_index - 2] != 0x25 || S.text[text_index - 1] == 0x24) {
				continue;
			}
			arg_or_form_index = *(int*) arg_cursor;
			arg_cursor += 4;
			format_or_render = S.text[text_index] - 0x30;
			gm_FormatEntityTitleAndName(arg_or_form_index, digit, format_or_render, S.work);
			arg_len_or_result = strlen(S.work);
			memmove(S.text + text_index + arg_len_or_result - 1, S.text + text_index, strlen(S.text) - text_index + 2);
			memcpy(S.text + text_index - 2, S.work, arg_len_or_result);
			continue;
		case 'a':
			arg_or_form_index = 0x14;
			if (S.text[text_index - 1] != 0x25) {
				sprintf(S.work, (char*) IO_APPEND_ADDRESS(0x6a2348, 0x64c894), arg_or_form_index);
				goto join;
			}
			arg_len_or_result = *(int*) arg_cursor;
			arg_cursor += 4;
			sprintf(S.work, (char*) IO_APPEND_ADDRESS(0x699a68, 0x643fe8), arg_len_or_result);
			memmove(S.text + text_index + strlen(S.work) - 1, S.text + text_index + 1, strlen(S.text) - text_index + 1);
			memmove(S.text + text_index - 1, S.work, strlen(S.work));
			continue;
		case 'r':
			if (directive != 'r') {
				continue;
			}
			directive_pos = 0;
			memset(render_buf, 0, 0x20);
			format_or_render = (signed char) S.text[text_index + 1] - 0x31;
			if (format_or_render >= 0 && format_or_render <= 9) {
				directive_pos = format_or_render + 9;
			}
			substitution_source = text_index + 3;
			for (format_or_render = substitution_source;; format_or_render++) {
				if ((unsigned char) S.text[format_or_render] < 0x30 ||
					(unsigned char) S.text[format_or_render] > 0x39) {
					break;
				}
			}
			window_offset = format_or_render - substitution_source;
			strncpy(render_buf, S.text + text_index + 3, window_offset);
			window_offset = atoi(render_buf);
			arg_len_or_result = *(int*) &format_selector;
			arg_or_form_index = *(int*) IO_APPEND_ADDRESS(0x6b7f98, 0x6612b8);
			for (format_or_render = arg_len_or_result; format_or_render < arg_or_form_index; format_or_render++) {
				if (*(int*) (format_or_render * 4 + IO_APPEND_ADDRESS(0x11bb000, 0x115ff20)) == directive_pos) {
					break;
				}
			}
			if (format_or_render >= arg_or_form_index) {
				ReportClientMessage((char*) IO_APPEND_ADDRESS(0x6a2318, 0x64c864));
				continue;
			}
			arg_len_or_result = (gm_RandomMod(window_offset) & 0xffff) + format_or_render;
			substitution_source = *(int*) (arg_len_or_result * 4 + IO_APPEND_ADDRESS(0x14a5320, txt_TextEntries));
			if (substitution_source == 0) {
				continue;
			}
			arg_len_or_result = (int) strlen(S.text) - text_index;
			memcpy(S.text + text_index + 5, S.text + text_index + 1, arg_len_or_result);
			arg_or_form_index = strlen((char*) substitution_source);
			memcpy(S.text + text_index + 3, (char*) substitution_source, arg_or_form_index);
			*(S.text + text_index + 3 + arg_or_form_index) = 0;
			text_index += arg_or_form_index;
			continue;
		case 'D':
			arg_len_or_result = *(int*) arg_cursor;
			arg_cursor += 4;
			gm_PackGameTime(arg_len_or_result, digit_buf);
			format_or_render = gm_GetSeasonFromDate(digit_buf, *(short*) (digit_buf + 2));
			substitution_source = *(int*) (format_or_render * 4 + IO_APPEND_ADDRESS(0x14a5450, 0x144a3b0));
			sprintf(S.work, (char*) IO_APPEND_ADDRESS(0x6a2310, 0x64c85c), (char*) substitution_source);
			format_or_render = (int) strlen(S.text) - text_index + 2;
			memmove(S.text + text_index + strlen(S.work) - 2, S.text + text_index, format_or_render);
			memcpy(S.text + text_index - 1, S.work, strlen(S.work));
			continue;
		case 'G':
			text_index++;
			substitution_source = *(int*) arg_cursor;
			arg_cursor += 4;
			format_or_render = (unsigned char) *(char*) substitution_source;
			format_or_render = format_or_render * 7 + 0x48e;
			if (format_or_render > 0x4800) {
				arg_len_or_result = format_or_render;
			}
			else {
				inflection_table_index = *(int*) (format_or_render * 4 + IO_APPEND_ADDRESS(0x11bb000, 0x115ff20));
				arg_len_or_result = *(int*) (format_or_render * 4 + IO_APPEND_ADDRESS(0x14a5320, txt_TextEntries));
			}
			if (digit != -1) {
				arg_len_or_result = io_SelectDelimitedString((char*) arg_len_or_result, digit, 4);
				text_index--;
			}
			if (arg_len_or_result == 0) {
				arg_len_or_result = *(int*) (format_or_render * 4 + IO_APPEND_ADDRESS(0x14a5320, txt_TextEntries));
			}
			directive_pos = substitution_source + 5;
			if (*(char*) directive_pos != 0) {
				sprintf(
					arg_bufs[0],
					(char*) IO_APPEND_ADDRESS(0x6a2308, 0x64c854),
					(char*) arg_len_or_result,
					(char*) directive_pos
				);
			}
			else {
				memcpy(arg_bufs[0], (char*) arg_len_or_result, strlen((char*) arg_len_or_result) + 1);
			}
			if (inflection_mode == 0) {
				if (strlen(arg_bufs[0]) + text_index > 0x17cb) {
					return -1;
				}
				if (digit != -1) {
					memmove(
						S.text + text_index + 8 + strlen(arg_bufs[0]) - 3,
						S.text + text_index,
						strlen(S.text) - text_index + 2
					);
				}
				else {
					memmove(
						S.text + text_index + 8 + strlen(arg_bufs[0]) - 2,
						S.text + text_index,
						strlen(S.text) - text_index + 2
					);
				}
				memcpy(S.text + text_index - 2, arg_bufs[0], strlen(arg_bufs[0]));
			}
			else {
				if (inflection_mode == 1 || inflection_mode == 2) {
					arg_len_or_result = io_SelectDelimitedString(
						(char*) *(int*) (inflection_table_index * 4 + IO_APPEND_ADDRESS(0x14a540c, 0x144a36c)),
						digit,
						4
					);
					sprintf(
						S.work,
						(char*) IO_APPEND_ADDRESS(0x68b3f8, 0x635a48),
						(char*) arg_len_or_result,
						arg_bufs[0]
					);
					if (main_GetLanguage() == 0 && inflection_mode == 2) {
						S.work[0] = toupper(S.work[0]);
					}
				}
				if (inflection_mode == 3 || inflection_mode == 4) {
					arg_len_or_result = io_SelectDelimitedString(
						(char*) *(int*) (inflection_table_index * 4 + IO_APPEND_ADDRESS(0x14a5400, 0x144a360)),
						digit,
						4
					);
					sprintf(
						S.work,
						(char*) IO_APPEND_ADDRESS(0x68b3f8, 0x635a48),
						(char*) arg_len_or_result,
						arg_bufs[0]
					);
					if (main_GetLanguage() == 0 && inflection_mode == 4) {
						S.work[0] = toupper(S.work[0]);
					}
				}
				if (inflection_mode == 5 || inflection_mode == 6) {
					arg_len_or_result = io_SelectDelimitedString(
						(char*) *(int*) (inflection_table_index * 4 + IO_APPEND_ADDRESS(0x14a5418, 0x144a378)),
						digit,
						4
					);
					sprintf(
						S.work,
						(char*) IO_APPEND_ADDRESS(0x68b3f8, 0x635a48),
						(char*) arg_len_or_result,
						arg_bufs[0]
					);
					if (main_GetLanguage() == 0 && inflection_mode == 6) {
						S.work[0] = toupper(S.work[0]);
					}
				}
				if (strlen(S.work) + text_index > 0x17cb) {
					return -1;
				}
				if (digit != -1) {
					memmove(
						S.text + text_index + 8 + strlen(S.work) - 3,
						S.text + text_index,
						strlen(S.text) - text_index + 2
					);
				}
				else {
					memmove(
						S.text + text_index + 8 + strlen(S.work) - 2,
						S.text + text_index,
						strlen(S.text) - text_index + 2
					);
				}
				memcpy(S.text + text_index - 2, S.work, strlen(S.work));
			}
			inflection_mode = 0;
			text_index -= 2;
			continue;
		case '%':
			arg_len_or_result = (int) strlen(S.text) - text_index;
			S.text[text_index - 1] = 0x16;
			memcpy(S.text + text_index, S.text + text_index + 1, arg_len_or_result);
			text_index += 0;
			continue;
		default:
			continue;
		}

	plain:
		text_index++;
		if (text_index > 0x17d0) {
			goto carry;
		}
		if (text_index < (int) strlen(S.text)) {
			continue;
		}
		goto carry;
	}

carry:
	arg_len_or_result =
		(strlen((char*) *(int*) (window_offset + IO_APPEND_ADDRESS(0x1015f7c, 0xfbb3dc))) + strlen(S.text));
	if ((unsigned) arg_len_or_result > 0x17cf) {
		return -1;
	}
	strcat((char*) *(int*) (window_offset + IO_APPEND_ADDRESS(0x1015f7c, 0xfbb3dc)), S.text);
	*(int*) (window_offset + IO_APPEND_ADDRESS(0x10161b8, 0xfbb618)) = 2;
	arg_len_or_result = *(int*) (window_offset + IO_APPEND_ADDRESS(0x1015f6c, 0xfbb3cc));
	if (has_render_directives != 0) {
		if (present_frame != 0) {
			d2_RenderAndPresentFrame();
			return arg_len_or_result;
		}
		format_or_render = *(int*) IO_APPEND_ADDRESS(0x772554, 0x71b874);
		*(int*) IO_APPEND_ADDRESS(0x772554, 0x71b874) = 1;
		arg_or_form_index = *(int*) (window_offset + IO_APPEND_ADDRESS(0x10161bc, 0xfbb61c));
		arg_or_form_index = ((arg_or_form_index << 6) - arg_or_form_index) * 3;
		text_pos_or_form = *(int*) (*(int*) IO_APPEND_ADDRESS(0x1015ea0, 0xfbb300) + arg_or_form_index * 4 + 0x50);
		if (text_pos_or_form != 0) {
			if (*(int*) (text_pos_or_form + 0x198) != 0) {
				d2_RenderFormToTextures(*(int*) text_pos_or_form);
				*(int*) IO_APPEND_ADDRESS(0x772554, 0x71b874) = format_or_render;
				return arg_len_or_result;
			}
			d2_DrawWindow(
				*(int*) IO_APPEND_ADDRESS(0x772514, ((int) &d2_CurrentWindowId)),
				*(int*) IO_APPEND_ADDRESS(0x77250c, 0x71b82c)
			);
			*(int*) IO_APPEND_ADDRESS(0x772554, 0x71b874) = format_or_render;
			return arg_len_or_result;
		}
		d2_DrawWindow(
			*(int*) IO_APPEND_ADDRESS(0x772514, ((int) &d2_CurrentWindowId)),
			*(int*) IO_APPEND_ADDRESS(0x77250c, 0x71b82c)
		);
		*(int*) IO_APPEND_ADDRESS(0x772554, 0x71b874) = format_or_render;
		return arg_len_or_result;
	}
	if (present_frame != 0) {
		d2_RenderAndPresentFrame();
	}
	return arg_len_or_result;
}

#undef IO_APPEND_ADDRESS
