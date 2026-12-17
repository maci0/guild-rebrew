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
 * Native locals, measured from the post-push esp: rbuf 0x80, abuf[7][0x40]
 * 0xa0, text 0x260, work 0x1a30, i.e. 0x3200 bytes of stack. MSVC 6 /O2 only
 * puts text above abuf when the two 0x17d0 buffers are members of one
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

/* ADDRESS: GOLDTL 0x00519190 */
int io_AppendText(char* format_selector, ...)
{
	__declspec(align(8)) struct {
		char text[0x17d0];
		char work[0x17cc];
	} S;
	char abuf[7][0x40];
	char rbuf[0x20];
	char dbuf[0xc];
	char nbuf[0x14];
	char sbuf[0x20];
	int window_offset_or_random_count;
	int text_index;
	int digit;
	int present_frame;
	int numeric_substitution;
	int has_render_directives;
	int argument_or_span_or_form_index;
	char directive;
	char ch;
	int argument_or_buffer_length_or_result;
	int text_position_or_form_address;
	int inflection_table_index;
	int substitution_source;
	int inflection_mode;
	int directive_position_or_group;
	int digit_index_or_width;
	int format_value_or_render_state;
	int ap;

	text_index = 0;
	present_frame = 0;
	has_render_directives = 0;
	inflection_mode = 0;
	inflection_table_index = 0;
	numeric_substitution = 0;

	if (*(void**) IO_APPEND_ADDRESS(0x1052de0, 0xff7ce0) == 0) {
		return -1;
	}
	window_offset_or_random_count = *(int*) IO_APPEND_ADDRESS(0x772514, 0x71b834);
#if defined(REBREW_GOLD)
	window_offset_or_random_count = window_offset_or_random_count * 0x3c4;
#else
	window_offset_or_random_count = window_offset_or_random_count * 3;
	window_offset_or_random_count = window_offset_or_random_count * 9;
	window_offset_or_random_count = window_offset_or_random_count * 9;
	window_offset_or_random_count = window_offset_or_random_count << 2;
#endif
	if (*(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x10161d0, 0xfbb630)) == 0) {
		return -1;
	}
	ap = (int) &format_selector + 4;
	memset(S.text, 0, 0x17d0);
	if ((unsigned) format_selector < 0x4800) {
		substitution_source = *(int*) ((unsigned) format_selector * 4 + IO_APPEND_ADDRESS(0x14a5320, 0x144a280));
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
		ch = S.text[text_index];
		if (ch != 0x25 && ch != 0x24 && ch != 0x7b) {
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
		text_position_or_form_address = (int) (S.text + text_index);
		switch (directive) {
		case 'C':
			memset(*(void**) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x1015f7c, 0xfbb3dc)), 0, 0x80);
			*(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) = 0;
			memset((void*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)), 0, 0x100);
			d2_ClearWindowChildren(*(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x1015f40, 0xfbb3a0)), 0);
			text_index++;
			continue;
		case 'F':
			text_index++;
			continue;
		case 'S':
		case 's':
			directive_position_or_group = (int) (S.text - 1);
			text_position_or_form_address = directive_position_or_group + text_index;
			if (*(char*) text_position_or_form_address == '$') {
				memmove(S.text + text_index + 9, S.text + text_index + 1, strlen(S.text) - text_index);
				*(int*) text_position_or_form_address = 0x20202020;
				*(int*) (text_position_or_form_address + 4) = 0x20202020;
				*(short*) (text_position_or_form_address + 8) = 0x2020;
				continue;
			}
			inflection_table_index = 0xff;
			if (*(char*) text_position_or_form_address == '{') {
				text_index++;
				continue;
			}
		/* shared va_arg formatter (native 0x5193a3), reached by S/s/b/B */
		fmt:
			argument_or_buffer_length_or_result = *(int*) ap;
			ap += 4;
			text_index++;
			if (argument_or_buffer_length_or_result > 0x4800) {
				substitution_source = argument_or_buffer_length_or_result;
			}
			else {
				substitution_source =
					*(int*) (argument_or_buffer_length_or_result * 4 + IO_APPEND_ADDRESS(0x14a5320, 0x144a280));
				inflection_table_index =
					*(int*) (argument_or_buffer_length_or_result * 4 + IO_APPEND_ADDRESS(0x11bb000, 0x115ff20));
			}
			format_value_or_render_state = (digit != -1) + 2;
			if (inflection_table_index != 0xff) {
				if (digit == -1) {
					digit = 1;
				}
				if (*(char*) (directive_position_or_group + text_index) == 's' && numeric_substitution == 0) {
					substitution_source = io_SelectDelimitedString((char*) substitution_source, digit, 4);
				}
				else {
					substitution_source = io_SelectDelimitedString((char*) substitution_source, digit, 8);
				}
			}
			else if (substitution_source == 0) {
				substitution_source =
					*(int*) (argument_or_buffer_length_or_result * 4 + IO_APPEND_ADDRESS(0x14a5320, 0x144a280));
			}
			if (inflection_mode == 0) {
				if (strlen((char*) substitution_source) + text_index > 0x17cb) {
					return -1;
				}
				text_position_or_form_address = text_index - format_value_or_render_state;
				memmove(
					S.text + text_position_or_form_address + 8 + strlen((char*) substitution_source),
					S.text + text_index,
					strlen(S.text) - text_index + 2
				);
			}
			else {
				text_position_or_form_address = text_index - format_value_or_render_state - 1;
				if (text_position_or_form_address >= 0) {
					for (;;) {
						if (isdigit(S.text[text_position_or_form_address])) {
							break;
						}
						if (S.text[text_position_or_form_address] != 0x20) {
							text_position_or_form_address = -1;
							break;
						}
						text_position_or_form_address--;
						if (text_position_or_form_address < 0) {
							break;
						}
					}
				}
				if (inflection_mode == 1 || inflection_mode == 2) {
					format_value_or_render_state = 8;
					if (*(char*) (directive_position_or_group + text_index) == 's' && numeric_substitution == 0) {
						format_value_or_render_state = 4;
					}
					argument_or_buffer_length_or_result = io_SelectDelimitedString(
						(char*) *(int*) (inflection_table_index * 4 + IO_APPEND_ADDRESS(0x14a540c, 0x144a36c)),
						digit,
						format_value_or_render_state
					);
					if (text_position_or_form_address >= 0) {
						text_position_or_form_address =
							io_CopyTrailingDigits(S.text, text_position_or_form_address, abuf[6]);
						sprintf(
							S.work,
							(char*) IO_APPEND_ADDRESS(0x6a22d8, 0x64c824),
							(char*) argument_or_buffer_length_or_result,
							abuf[6],
							(char*) substitution_source
						);
					}
					else {
						text_position_or_form_address = text_index - format_value_or_render_state;
						sprintf(
							S.work,
							(char*) IO_APPEND_ADDRESS(0x68b3f8, 0x635a48),
							(char*) argument_or_buffer_length_or_result,
							(char*) substitution_source
						);
					}
					if (main_GetLanguage() == 0 && inflection_mode == 2) {
						S.work[0] = toupper(S.work[0]);
					}
				}
				if (inflection_mode == 3 || inflection_mode == 4) {
					format_value_or_render_state = 8;
					if (*(char*) (directive_position_or_group + text_index) == 's' && numeric_substitution == 0) {
						format_value_or_render_state = 4;
					}
					argument_or_buffer_length_or_result = io_SelectDelimitedString(
						(char*) *(int*) (inflection_table_index * 4 + IO_APPEND_ADDRESS(0x14a5400, 0x144a360)),
						digit,
						format_value_or_render_state
					);
					if (text_position_or_form_address >= 0) {
						text_position_or_form_address =
							io_CopyTrailingDigits(S.text, text_position_or_form_address, abuf[5]);
						sprintf(
							S.work,
							(char*) IO_APPEND_ADDRESS(0x6a22d8, 0x64c824),
							(char*) argument_or_buffer_length_or_result,
							abuf[5],
							(char*) substitution_source
						);
					}
					else {
						text_position_or_form_address = text_index - format_value_or_render_state;
						sprintf(
							S.work,
							(char*) IO_APPEND_ADDRESS(0x68b3f8, 0x635a48),
							(char*) argument_or_buffer_length_or_result,
							(char*) substitution_source
						);
					}
					if (main_GetLanguage() == 0 && inflection_mode == 4) {
						S.work[0] = toupper(S.work[0]);
					}
				}
				if (inflection_mode == 5 || inflection_mode == 6) {
					format_value_or_render_state = 8;
					if (*(char*) (directive_position_or_group + text_index) == 's' && numeric_substitution == 0) {
						format_value_or_render_state = 4;
					}
					argument_or_buffer_length_or_result = io_SelectDelimitedString(
						(char*) *(int*) (inflection_table_index * 4 + IO_APPEND_ADDRESS(0x14a5418, 0x144a378)),
						digit,
						format_value_or_render_state
					);
					if (text_position_or_form_address >= 0) {
						text_position_or_form_address =
							io_CopyTrailingDigits(S.text, text_position_or_form_address, abuf[4]);
						sprintf(
							S.work,
							(char*) IO_APPEND_ADDRESS(0x6a22d8, 0x64c824),
							(char*) argument_or_buffer_length_or_result,
							abuf[4],
							(char*) substitution_source
						);
					}
					else {
						text_position_or_form_address = text_index - format_value_or_render_state;
						sprintf(
							S.work,
							(char*) IO_APPEND_ADDRESS(0x68b3f8, 0x635a48),
							(char*) argument_or_buffer_length_or_result,
							(char*) substitution_source
						);
					}
					if (main_GetLanguage() == 0 && inflection_mode == 6) {
						S.work[0] = toupper(S.work[0]);
					}
				}
				memmove(
					S.text + text_position_or_form_address + 8 + strlen(S.work),
					S.text + text_index,
					strlen(S.text) - text_position_or_form_address
				);
				substitution_source = (int) S.work;
			}
			inflection_mode = 0;
			text_index = text_position_or_form_address;
			memmove(
				S.text + text_position_or_form_address,
				(char*) substitution_source,
				strlen((char*) substitution_source)
			);
			numeric_substitution = 0;
			continue;

		case 'l':
		case 't':
			argument_or_span_or_form_index = *(int*) ap;
			ap += 4;
			has_render_directives = 1;
			format_value_or_render_state =
				*(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734));
			*(int*) (window_offset_or_random_count + format_value_or_render_state * 4 +
					 IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = argument_or_span_or_form_index;
			*(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) =
				format_value_or_render_state + 1;
			text_index++;
			continue;
		case 'T':
			if (S.text[text_index - 1] != 0x25) {
				text_index++;
				continue;
			}
			format_value_or_render_state = *(int*) ap;
			ap += 4;
			d2_FormatCurrencyString(
				format_value_or_render_state,
				*(unsigned char*) IO_APPEND_ADDRESS(0x773d75, 0x71d095),
				S.work
			);
			argument_or_buffer_length_or_result = strlen(S.work);
			substitution_source = (int) strlen(S.text) - text_index + 1;
			memmove(
				S.text + text_index + argument_or_buffer_length_or_result - 1,
				S.text + text_index + 1,
				substitution_source
			);
			argument_or_buffer_length_or_result = strlen(S.work);
			memcpy(S.text + text_index - 1, S.work, argument_or_buffer_length_or_result);
			text_index++;
			continue;
		case 'w':
			argument_or_span_or_form_index = *(int*) ap;
			ap += 4;
			format_value_or_render_state = *(short*) (argument_or_span_or_form_index * 189 * 4 + IO_APPEND_ENTITY_BASE);
			substitution_source = io_SelectDelimitedString(
				(char*) *(int*) (format_value_or_render_state * 8 + IO_APPEND_ADDRESS(0x14a79c0, 0x144c920)),
				1,
				8
			);
			strcpy(S.work, (char*) substitution_source);
			format_value_or_render_state = (int) strlen(S.text) - text_index + 1;
			memmove(S.text + text_index + strlen(S.work) - 1, S.text + text_index + 1, format_value_or_render_state);
			memcpy(S.text + text_index - 1, S.work, strlen(S.work));
			continue;
		case 'i':
			format_value_or_render_state = (unsigned char) S.text[text_index + 1];
			if (format_value_or_render_state == 'i' || format_value_or_render_state == 'c' ||
				format_value_or_render_state == 'b' || format_value_or_render_state == 'a' ||
				format_value_or_render_state == 'n' || format_value_or_render_state == 't') {
				goto icon;
			}
			if (digit != -1) {
				itoa(digit, nbuf, 10);
				*(short*) sbuf = *(short*) IO_APPEND_ADDRESS(0x6a238c, 0x64c8d8);
				sbuf[2] = *(char*) IO_APPEND_ADDRESS(0x6a238e, 0x64c8da);
				strcat(sbuf, nbuf);
				*(short*) (sbuf + strlen(sbuf)) = *(short*) IO_APPEND_ADDRESS(0x6a2388, 0x64c8d4);
				argument_or_span_or_form_index = *(int*) ap;
				ap += 4;
				if (argument_or_span_or_form_index > 1 || argument_or_span_or_form_index == 0) {
					numeric_substitution = 2;
				}
				sprintf(S.work, sbuf, argument_or_span_or_form_index);
				digit_index_or_width = -1;
				format_value_or_render_state = strlen(S.work) / 3;
				directive_position_or_group = strlen(S.work);
				substitution_source = format_value_or_render_state + directive_position_or_group;
				text_position_or_form_address = strlen(S.work);
				while (text_position_or_form_address >= 0) {
					sbuf[substitution_source] = S.work[text_position_or_form_address];
					substitution_source--;
					if (text_position_or_form_address != 0 && digit_index_or_width > 0 &&
						(digit_index_or_width + 1) % 3 == 0) {
						sbuf[substitution_source] = '.';
						substitution_source--;
					}
					digit_index_or_width++;
					text_position_or_form_address--;
				}
				sbuf[format_value_or_render_state + directive_position_or_group] = 0;
				argument_or_buffer_length_or_result = strlen(sbuf);
				format_value_or_render_state = (int) strlen(S.text) - text_index + 1;
				memmove(
					S.text + text_index + 8 + argument_or_buffer_length_or_result - 3,
					S.text + text_index,
					format_value_or_render_state
				);
				memcpy(S.text + text_index - 2, sbuf, argument_or_buffer_length_or_result);
				continue;
			}
			argument_or_span_or_form_index = *(int*) ap;
			ap += 4;
			if (argument_or_span_or_form_index > 1 || argument_or_span_or_form_index == 0) {
				numeric_substitution = 2;
			}
			sprintf(sbuf, "%i", argument_or_span_or_form_index);
			digit_index_or_width = -1;
			format_value_or_render_state = (strlen(sbuf) - 1) / 3;
			directive_position_or_group = strlen(sbuf);
			substitution_source = format_value_or_render_state + directive_position_or_group;
			text_position_or_form_address = strlen(sbuf);
			while (text_position_or_form_address >= 0) {
				S.work[substitution_source] = sbuf[text_position_or_form_address];
				substitution_source--;
				if (text_position_or_form_address != 0 && digit_index_or_width > 0 &&
					(digit_index_or_width + 1) % 3 == 0) {
					S.work[substitution_source] = '.';
					substitution_source--;
				}
				digit_index_or_width++;
				text_position_or_form_address--;
			}
			S.work[format_value_or_render_state + directive_position_or_group] = 0;
			argument_or_buffer_length_or_result = strlen(S.work);
			format_value_or_render_state = (int) strlen(S.text) - text_index + 1;
			memmove(
				S.text + text_index + argument_or_buffer_length_or_result - 1,
				S.text + text_index + 1,
				format_value_or_render_state
			);
			memmove(S.text + text_index - 1, S.work, argument_or_buffer_length_or_result);
			continue;
		icon:
			format_value_or_render_state =
				*(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734));
			if (format_value_or_render_state > 0x40) {
				ReportClientMessage((char*) IO_APPEND_ADDRESS(0x6a235c, 0x64c8a8));
				text_index += 2;
				continue;
			}
			*(int*) (window_offset_or_random_count + format_value_or_render_state * 4 +
					 IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = -1;
			substitution_source = (unsigned char) S.text[text_index + 1];
			if (substitution_source == 'a') {
				argument_or_buffer_length_or_result =
					*(int*) (*(int*) IO_APPEND_ADDRESS(0x772514, 0x71b834) * 3 * 9 * 9 * 4 +
							 IO_APPEND_ADDRESS(0x10161cc, 0xfbb62c));
				if (argument_or_buffer_length_or_result != 0x53 && argument_or_buffer_length_or_result != 0x55) {
					*(int*) (window_offset_or_random_count + format_value_or_render_state * 4 +
							 IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = -1;
				}
			}
			else if (substitution_source == 'n') {
				argument_or_buffer_length_or_result =
					*(int*) (*(int*) IO_APPEND_ADDRESS(0x772514, 0x71b834) * 3 * 9 * 9 * 4 +
							 IO_APPEND_ADDRESS(0x10161cc, 0xfbb62c));
				if (argument_or_buffer_length_or_result == 0x53 || argument_or_buffer_length_or_result == 0x55) {
					*(int*) (window_offset_or_random_count + format_value_or_render_state * 4 +
							 IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = -1;
				}
			}
			else if (substitution_source == 't') {
				argument_or_buffer_length_or_result =
					*(int*) (*(int*) IO_APPEND_ADDRESS(0x772514, 0x71b834) * 3 * 9 * 9 * 4 +
							 IO_APPEND_ADDRESS(0x10161cc, 0xfbb62c));
				if (argument_or_buffer_length_or_result == 0x53 || argument_or_buffer_length_or_result == 0x55) {
					*(int*) (window_offset_or_random_count + format_value_or_render_state * 4 +
							 IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = 2;
				}
				else {
					*(int*) (window_offset_or_random_count + format_value_or_render_state * 4 +
							 IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = 5;
				}
			}
			else {
				*(int*) (window_offset_or_random_count + format_value_or_render_state * 4 +
						 IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = *(int*) ap;
				ap += 4;
			}
			has_render_directives = 1;
			*(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) =
				format_value_or_render_state + 1;
			text_index += 2;
			continue;
		case 'I':
			if (digit != -1) {
				ap += 4;
				sprintf(sbuf, (char*) IO_APPEND_ADDRESS(0x6a2354, 0x64c8a0), digit);
				argument_or_buffer_length_or_result = *(int*) (ap - 4);
				sprintf(S.work, sbuf, argument_or_buffer_length_or_result);
				memmove(S.text + text_index + strlen(S.work) - 3, S.text + text_index, strlen(S.text) - text_index + 1);
				memcpy(S.text + text_index - 2, S.work, strlen(S.work));
				continue;
			}
			argument_or_buffer_length_or_result = *(int*) ap;
			ap += 4;
			sprintf(S.work, "%i", argument_or_buffer_length_or_result);
		join:
			memmove(S.text + text_index + strlen(S.work) - 1, S.text + text_index + 1, strlen(S.text) - text_index + 1);
			memcpy(S.text + text_index - 1, S.work, strlen(S.work));
			continue;
		case 'f':
			digit_index_or_width = (signed char) S.text[text_index + 1] - 0x30;
			if (digit_index_or_width > 0 && digit_index_or_width < 9) {
				text_index++;
			}
			else {
				digit_index_or_width = 2;
			}
			if (digit != -1) {
				itoa(digit, nbuf, 10);
				*(short*) sbuf = *(short*) IO_APPEND_ADDRESS(0x6a238c, 0x64c8d8);
				sbuf[2] = *(char*) IO_APPEND_ADDRESS(0x6a238e, 0x64c8da);
				strcat(sbuf, nbuf);
				itoa(digit_index_or_width, nbuf, 10);
				*(short*) (sbuf + strlen(sbuf)) = *(short*) IO_APPEND_ADDRESS(0x6790c4, 0x623de8);
				strcat(sbuf, nbuf);
				*(short*) (sbuf + strlen(sbuf)) = *(short*) IO_APPEND_ADDRESS(0x6a2350, 0x64c89c);
				ap += 8;
				sprintf(S.work, sbuf, *(double*) (ap - 8));
				format_value_or_render_state = strlen(S.work);
				if ((unsigned) format_value_or_render_state + text_index > 0x17cb) {
					return -1;
				}
				text_index++;
				directive_position_or_group = (int) (S.text + text_index - (digit_index_or_width != -1) - 2);
				format_value_or_render_state = (int) strlen(S.text) - text_index + 1;
				argument_or_buffer_length_or_result = strlen(S.work);
				memmove(
					(char*) directive_position_or_group + argument_or_buffer_length_or_result,
					S.text + text_index,
					format_value_or_render_state
				);
				memmove((char*) directive_position_or_group, S.work, argument_or_buffer_length_or_result);
			}
			else {
				itoa(digit_index_or_width, nbuf, 10);
				*(short*) sbuf = *(short*) IO_APPEND_ADDRESS(0x6a234c, 0x64c898);
				sbuf[2] = *(char*) IO_APPEND_ADDRESS(0x6a234e, 0x64c89a);
				strcat(sbuf, nbuf);
				*(short*) (sbuf + strlen(sbuf)) = *(short*) IO_APPEND_ADDRESS(0x6a2350, 0x64c89c);
				ap += 8;
				sprintf(S.work, sbuf, *(double*) (ap - 8));
				format_value_or_render_state = strlen(S.work);
				if ((unsigned) format_value_or_render_state + text_index > 0x17cb) {
					return -1;
				}
				text_index++;
				directive_position_or_group = (int) (S.text + text_index - (digit_index_or_width != -1) - 2);
				format_value_or_render_state = (int) strlen(S.text) - text_index + 1;
				argument_or_buffer_length_or_result = strlen(S.work);
				memmove(
					(char*) directive_position_or_group + argument_or_buffer_length_or_result,
					S.text + text_index,
					format_value_or_render_state
				);
				memmove((char*) directive_position_or_group, S.work, argument_or_buffer_length_or_result);
			}
			continue;
		case 'v':
			format_value_or_render_state = (unsigned char) S.text[text_index];
			text_index++;
			if ((char) format_value_or_render_state == 'v') {
				ap += 4;
			}
			continue;
		case 'm':
			format_value_or_render_state = (unsigned char) S.text[text_index + 1];
			text_index++;
			has_render_directives = 1;
			if ((char) format_value_or_render_state == 't') {
				*(int*) (window_offset_or_random_count +
						 *(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) * 4 +
						 IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = *(int*) ap;
				ap += 4;
				*(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) =
					*(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) + 1;
				*(int*) (window_offset_or_random_count +
						 *(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) * 4 +
						 IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = *(int*) ap;
				ap += 4;
				*(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) =
					*(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) + 1;
				text_index++;
			}
			else if ((char) format_value_or_render_state == 'b') {
				*(int*) (window_offset_or_random_count +
						 *(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) * 4 +
						 IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = -1;
				*(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) =
					*(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) + 1;
				text_index++;
			}
			else {
				*(int*) (window_offset_or_random_count +
						 *(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) * 4 +
						 IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = -1;
				*(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) =
					*(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) + 1;
			}
			continue;
		case 'X':
			S.text[text_index - 1] = 0x20;
			present_frame = 1;
			*(char*) text_position_or_form_address = 0x20;
			text_index++;
			continue;
		case 'W':
			if (digit == -1) {
				digit = 0;
			}
			format_value_or_render_state = (signed char) S.text[text_index + 1] - 0x30;
			if (format_value_or_render_state > 0 && format_value_or_render_state < 9) {
				inflection_mode = format_value_or_render_state;
			}
			else {
				inflection_mode = -1;
			}
			substitution_source = (int) (S.text + text_index + 1);
			argument_or_buffer_length_or_result =
				(strlen((char*) *(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x1015f7c, 0xfbb3dc))) +
				 strlen(S.text));
			if ((unsigned) argument_or_buffer_length_or_result < 0x17cf) {
				strncat(
					(char*) *(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x1015f7c, 0xfbb3dc)),
					S.text,
					text_index
				);
				*(short*) (*(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x1015f7c, 0xfbb3dc)) +
						   strlen((char*) *(int*) (window_offset_or_random_count +
												   IO_APPEND_ADDRESS(0x1015f7c, 0xfbb3dc)))) =
					*(short*) IO_APPEND_ADDRESS(0x677c94, 0x622b84);
				*(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x10161b8, 0xfbb618)) = 2;
			}
			argument_or_buffer_length_or_result = (int) strlen(S.text) - text_index;
			memcpy(S.text + text_index + 2, S.text + text_index + 1, argument_or_buffer_length_or_result);
			*(S.text + text_index + argument_or_buffer_length_or_result + 2) = 0;
			d2_SetForm(
				(char*) *(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x1015f7c, 0xfbb3dc)),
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
			directive_position_or_group = text_index - (digit != -1 ? 2 : 1);
			memmove(S.text + directive_position_or_group, S.text + text_index + 1, strlen(S.text) - text_index);
			text_index = directive_position_or_group - 1;
			continue;
		case 'U':
			inflection_mode = 2;
			goto shift1;
		case 'b':
			directive_position_or_group = text_index - (digit != -1 ? 2 : 1);
			if (S.text[directive_position_or_group] != 0x25) {
				text_index++;
				continue;
			}
			inflection_mode = 3;
			argument_or_buffer_length_or_result = (int) strlen(S.text) - text_index;
			memmove(
				S.text + directive_position_or_group + 2,
				S.text + text_index + 1,
				argument_or_buffer_length_or_result
			);
			text_index = directive_position_or_group;
			continue;
		case 'B':
			directive_position_or_group = text_index - (digit != -1 ? 2 : 1);
			if (S.text[directive_position_or_group] != 0x25) {
				text_index++;
				continue;
			}
			inflection_mode = 4;
			argument_or_buffer_length_or_result = (int) strlen(S.text) - text_index;
			memmove(
				S.text + directive_position_or_group + 2,
				S.text + text_index + 1,
				argument_or_buffer_length_or_result
			);
			text_index = directive_position_or_group;
			continue;
		case 'e':
			inflection_mode = 5;
			goto shift2;
		case 'E':
			inflection_mode = 6;
		shift2:
			format_value_or_render_state = (unsigned char) S.text[text_index + 1];
			directive_position_or_group = text_index - (digit != -1 ? 2 : 1);
			if ((char) format_value_or_render_state == 0x20) {
				memmove(S.text + directive_position_or_group, S.text + text_index + 2, strlen(S.text) - text_index + 2);
			}
			else {
				memmove(
					S.text + directive_position_or_group + 1,
					S.text + text_index + 1,
					strlen(S.text) - text_index + 2
				);
			}
			text_index = directive_position_or_group;
			continue;
		case 'N':
			text_index++;
			if (digit == -1) {
				continue;
			}
			if (S.text[text_index - 2] != 0x25 || S.text[text_index - 1] == 0x24) {
				continue;
			}
			argument_or_span_or_form_index = *(int*) ap;
			ap += 4;
			format_value_or_render_state = S.text[text_index] - 0x30;
			gm_FormatEntityTitleAndName(argument_or_span_or_form_index, digit, format_value_or_render_state, S.work);
			argument_or_buffer_length_or_result = strlen(S.work);
			memmove(
				S.text + text_index + argument_or_buffer_length_or_result - 1,
				S.text + text_index,
				strlen(S.text) - text_index + 2
			);
			memcpy(S.text + text_index - 2, S.work, argument_or_buffer_length_or_result);
			continue;
		case 'a':
			argument_or_span_or_form_index = 0x14;
			if (S.text[text_index - 1] != 0x25) {
				sprintf(S.work, (char*) IO_APPEND_ADDRESS(0x6a2348, 0x64c894), argument_or_span_or_form_index);
				goto join;
			}
			argument_or_buffer_length_or_result = *(int*) ap;
			ap += 4;
			sprintf(S.work, (char*) IO_APPEND_ADDRESS(0x699a68, 0x643fe8), argument_or_buffer_length_or_result);
			memmove(S.text + text_index + strlen(S.work) - 1, S.text + text_index + 1, strlen(S.text) - text_index + 1);
			memmove(S.text + text_index - 1, S.work, strlen(S.work));
			continue;
		case 'r':
			if (directive != 'r') {
				continue;
			}
			memset(rbuf, 0, 0x20);
			directive_position_or_group = 0;
			format_value_or_render_state = (signed char) S.text[text_index + 1] - 0x31;
			if (format_value_or_render_state >= 0 && format_value_or_render_state <= 9) {
				directive_position_or_group = format_value_or_render_state + 9;
			}
			substitution_source = text_index + 3;
			for (format_value_or_render_state = substitution_source;; format_value_or_render_state++) {
				if ((unsigned char) S.text[format_value_or_render_state] < 0x30 ||
					(unsigned char) S.text[format_value_or_render_state] > 0x39) {
					break;
				}
			}
			window_offset_or_random_count = format_value_or_render_state - substitution_source;
			strncpy(rbuf, S.text + text_index + 3, window_offset_or_random_count);
			window_offset_or_random_count = atoi(rbuf);
			argument_or_buffer_length_or_result = *(int*) &format_selector;
			argument_or_span_or_form_index = *(int*) IO_APPEND_ADDRESS(0x6b7f98, 0x6612b8);
			for (format_value_or_render_state = argument_or_buffer_length_or_result;
				 format_value_or_render_state < argument_or_span_or_form_index;
				 format_value_or_render_state++) {
				if (*(int*) (format_value_or_render_state * 4 + IO_APPEND_ADDRESS(0x11bb000, 0x115ff20)) ==
					directive_position_or_group) {
					break;
				}
			}
			if (format_value_or_render_state >= argument_or_span_or_form_index) {
				ReportClientMessage((char*) IO_APPEND_ADDRESS(0x6a2318, 0x64c864));
				continue;
			}
			argument_or_buffer_length_or_result =
				(gm_RandomMod(window_offset_or_random_count) & 0xffff) + format_value_or_render_state;
			substitution_source =
				*(int*) (argument_or_buffer_length_or_result * 4 + IO_APPEND_ADDRESS(0x14a5320, 0x144a280));
			if (substitution_source == 0) {
				continue;
			}
			argument_or_buffer_length_or_result = (int) strlen(S.text) - text_index;
			memcpy(S.text + text_index + 5, S.text + text_index + 1, argument_or_buffer_length_or_result);
			argument_or_span_or_form_index = strlen((char*) substitution_source);
			memcpy(S.text + text_index + 3, (char*) substitution_source, argument_or_span_or_form_index);
			*(S.text + text_index + 3 + argument_or_span_or_form_index) = 0;
			text_index += argument_or_span_or_form_index;
			continue;
		case 'D':
			argument_or_buffer_length_or_result = *(int*) ap;
			ap += 4;
			gm_PackGameTime(argument_or_buffer_length_or_result, dbuf);
			format_value_or_render_state = gm_GetSeasonFromDate(dbuf, *(short*) (dbuf + 2));
			substitution_source = *(int*) (format_value_or_render_state * 4 + IO_APPEND_ADDRESS(0x14a5450, 0x144a3b0));
			sprintf(S.work, (char*) IO_APPEND_ADDRESS(0x6a2310, 0x64c85c), (char*) substitution_source);
			format_value_or_render_state = (int) strlen(S.text) - text_index + 2;
			memmove(S.text + text_index + strlen(S.work) - 2, S.text + text_index, format_value_or_render_state);
			memcpy(S.text + text_index - 1, S.work, strlen(S.work));
			continue;
		case 'G':
			text_index++;
			substitution_source = *(int*) ap;
			ap += 4;
			format_value_or_render_state = (unsigned char) *(char*) substitution_source;
			format_value_or_render_state = format_value_or_render_state * 7 + 0x48e;
			if (format_value_or_render_state > 0x4800) {
				argument_or_buffer_length_or_result = format_value_or_render_state;
			}
			else {
				inflection_table_index =
					*(int*) (format_value_or_render_state * 4 + IO_APPEND_ADDRESS(0x11bb000, 0x115ff20));
				argument_or_buffer_length_or_result =
					*(int*) (format_value_or_render_state * 4 + IO_APPEND_ADDRESS(0x14a5320, 0x144a280));
			}
			if (digit != -1) {
				argument_or_buffer_length_or_result =
					io_SelectDelimitedString((char*) argument_or_buffer_length_or_result, digit, 4);
				text_index--;
			}
			if (argument_or_buffer_length_or_result == 0) {
				argument_or_buffer_length_or_result =
					*(int*) (format_value_or_render_state * 4 + IO_APPEND_ADDRESS(0x14a5320, 0x144a280));
			}
			directive_position_or_group = substitution_source + 5;
			if (*(char*) directive_position_or_group != 0) {
				sprintf(
					abuf[0],
					(char*) IO_APPEND_ADDRESS(0x6a2308, 0x64c854),
					(char*) argument_or_buffer_length_or_result,
					(char*) directive_position_or_group
				);
			}
			else {
				memcpy(
					abuf[0],
					(char*) argument_or_buffer_length_or_result,
					strlen((char*) argument_or_buffer_length_or_result) + 1
				);
			}
			if (inflection_mode == 0) {
				if (strlen(abuf[0]) + text_index > 0x17cb) {
					return -1;
				}
				if (digit != -1) {
					memmove(
						S.text + text_index + 8 + strlen(abuf[0]) - 3,
						S.text + text_index,
						strlen(S.text) - text_index + 2
					);
				}
				else {
					memmove(
						S.text + text_index + 8 + strlen(abuf[0]) - 2,
						S.text + text_index,
						strlen(S.text) - text_index + 2
					);
				}
				memcpy(S.text + text_index - 2, abuf[0], strlen(abuf[0]));
			}
			else {
				if (inflection_mode == 1 || inflection_mode == 2) {
					argument_or_buffer_length_or_result = io_SelectDelimitedString(
						(char*) *(int*) (inflection_table_index * 4 + IO_APPEND_ADDRESS(0x14a540c, 0x144a36c)),
						digit,
						4
					);
					sprintf(
						S.work,
						(char*) IO_APPEND_ADDRESS(0x68b3f8, 0x635a48),
						(char*) argument_or_buffer_length_or_result,
						abuf[0]
					);
					if (main_GetLanguage() == 0 && inflection_mode == 2) {
						S.work[0] = toupper(S.work[0]);
					}
				}
				if (inflection_mode == 3 || inflection_mode == 4) {
					argument_or_buffer_length_or_result = io_SelectDelimitedString(
						(char*) *(int*) (inflection_table_index * 4 + IO_APPEND_ADDRESS(0x14a5400, 0x144a360)),
						digit,
						4
					);
					sprintf(
						S.work,
						(char*) IO_APPEND_ADDRESS(0x68b3f8, 0x635a48),
						(char*) argument_or_buffer_length_or_result,
						abuf[0]
					);
					if (main_GetLanguage() == 0 && inflection_mode == 4) {
						S.work[0] = toupper(S.work[0]);
					}
				}
				if (inflection_mode == 5 || inflection_mode == 6) {
					argument_or_buffer_length_or_result = io_SelectDelimitedString(
						(char*) *(int*) (inflection_table_index * 4 + IO_APPEND_ADDRESS(0x14a5418, 0x144a378)),
						digit,
						4
					);
					sprintf(
						S.work,
						(char*) IO_APPEND_ADDRESS(0x68b3f8, 0x635a48),
						(char*) argument_or_buffer_length_or_result,
						abuf[0]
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
			argument_or_buffer_length_or_result = (int) strlen(S.text) - text_index;
			S.text[text_index - 1] = 0x16;
			memcpy(S.text + text_index + 4, S.text + text_index + 1, argument_or_buffer_length_or_result);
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
	argument_or_buffer_length_or_result =
		(strlen((char*) *(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x1015f7c, 0xfbb3dc))) +
		 strlen(S.text));
	if ((unsigned) argument_or_buffer_length_or_result > 0x17cf) {
		return -1;
	}
	strcat((char*) *(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x1015f7c, 0xfbb3dc)), S.text);
	*(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x10161b8, 0xfbb618)) = 2;
	argument_or_buffer_length_or_result =
		*(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x1015f6c, 0xfbb3cc));
	if (has_render_directives != 0) {
		if (present_frame != 0) {
			d2_RenderAndPresentFrame();
			return argument_or_buffer_length_or_result;
		}
		format_value_or_render_state = *(int*) IO_APPEND_ADDRESS(0x772554, 0x71b874);
		*(int*) IO_APPEND_ADDRESS(0x772554, 0x71b874) = 1;
		argument_or_span_or_form_index =
			*(int*) (window_offset_or_random_count + IO_APPEND_ADDRESS(0x10161bc, 0xfbb61c));
		argument_or_span_or_form_index = ((argument_or_span_or_form_index << 6) - argument_or_span_or_form_index) * 3;
		text_position_or_form_address =
			*(int*) (*(int*) IO_APPEND_ADDRESS(0x1015ea0, 0xfbb300) + argument_or_span_or_form_index * 4 + 0x50);
		if (text_position_or_form_address != 0) {
			if (*(int*) (text_position_or_form_address + 0x198) != 0) {
				d2_RenderFormToTextures(*(int*) text_position_or_form_address);
				*(int*) IO_APPEND_ADDRESS(0x772554, 0x71b874) = format_value_or_render_state;
				return argument_or_buffer_length_or_result;
			}
			d2_DrawWindow(*(int*) IO_APPEND_ADDRESS(0x772514, 0x71b834), *(int*) IO_APPEND_ADDRESS(0x77250c, 0x71b82c));
			*(int*) IO_APPEND_ADDRESS(0x772554, 0x71b874) = format_value_or_render_state;
			return argument_or_buffer_length_or_result;
		}
		d2_DrawWindow(*(int*) IO_APPEND_ADDRESS(0x772514, 0x71b834), *(int*) IO_APPEND_ADDRESS(0x77250c, 0x71b82c));
		*(int*) IO_APPEND_ADDRESS(0x772554, 0x71b874) = format_value_or_render_state;
		return argument_or_buffer_length_or_result;
	}
	if (present_frame != 0) {
		d2_RenderAndPresentFrame();
	}
	return argument_or_buffer_length_or_result;
}

#undef IO_APPEND_ADDRESS
