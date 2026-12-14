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
#define IO_APPEND_ADDRESS(tl, de)     ((tl) == 0x1052de0 ? 0xfe7c20 :      (tl) == 0x772514 ? 0x6ed938 :      (tl) == 0x10161d0 ? 0xf8f3a0 :      (tl) == 0x14a5320 ? 0x143a1c0 : (tl))
#elif defined(REBREW_GOLDDE)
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
	int v14;
	int text_index;
	int digit;
	int v30;
	int v32;
	int v2c;
	int v28;
	char directive;
	char ch;
	int v24;
	int v20;
	int v1c;
	int v18;
	int v10;
	int v0c;
	int v04;
	int v08;
	int ap;

	text_index = 0;
	v30 = 0;
	v2c = 0;
	v10 = 0;
	v1c = 0;
	v32 = 0;

	if (*(void**) IO_APPEND_ADDRESS(0x1052de0, 0xff7ce0) == 0) {
		return -1;
	}
	v14 = *(int*) IO_APPEND_ADDRESS(0x772514, 0x71b834);
#if defined(REBREW_GOLD)
	v14 = v14 * 0x3c4;
#else
	v14 = v14 * 3;
	v14 = v14 * 9;
	v14 = v14 * 9;
	v14 = v14 << 2;
#endif
	if (*(int*) (v14 + IO_APPEND_ADDRESS(0x10161d0, 0xfbb630)) == 0) {
		return -1;
	}
	ap = (int) &format_selector + 4;
	memset(S.text, 0, 0x17d0);
	if ((unsigned) format_selector < 0x4800) {
		v18 = *(int*) ((unsigned) format_selector * 4 + IO_APPEND_ADDRESS(0x14a5320, 0x144a280));
		if (v18 == 0) {
			return -1;
		}
		if ((int) strlen((char*) v18) > 0x17c0) {
			return -1;
		}
		strncpy(S.text, (char*) v18, 0x17c0);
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
		v20 = (int) (S.text + text_index);
		switch (directive) {
		case 'C':
			memset(*(void**) (v14 + IO_APPEND_ADDRESS(0x1015f7c, 0xfbb3dc)), 0, 0x80);
			*(int*) (v14 + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) = 0;
			memset((void*) (v14 + IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)), 0, 0x100);
			d2_ClearWindowChildren(*(int*) (v14 + IO_APPEND_ADDRESS(0x1015f40, 0xfbb3a0)), 0);
			text_index++;
			continue;
		case 'F':
			text_index++;
			continue;
		case 'S':
		case 's':
			v0c = (int) (S.text - 1);
			v20 = v0c + text_index;
			if (*(char*) v20 == '$') {
				memmove(S.text + text_index + 9, S.text + text_index + 1, strlen(S.text) - text_index);
				*(int*) v20 = 0x20202020;
				*(int*) (v20 + 4) = 0x20202020;
				*(short*) (v20 + 8) = 0x2020;
				continue;
			}
			v1c = 0xff;
			if (*(char*) v20 == '{') {
				text_index++;
				continue;
			}
		/* shared va_arg formatter (native 0x5193a3), reached by S/s/b/B */
		fmt:
			v24 = *(int*) ap;
			ap += 4;
			text_index++;
			if (v24 > 0x4800) {
				v18 = v24;
			}
			else {
				v18 = *(int*) (v24 * 4 + IO_APPEND_ADDRESS(0x14a5320, 0x144a280));
				v1c = *(int*) (v24 * 4 + IO_APPEND_ADDRESS(0x11bb000, 0x115ff20));
			}
			v08 = (digit != -1) + 2;
			if (v1c != 0xff) {
				if (digit == -1) {
					digit = 1;
				}
				if (*(char*) (v0c + text_index) == 's' && v32 == 0) {
					v18 = io_SelectDelimitedString((char*) v18, digit, 4);
				}
				else {
					v18 = io_SelectDelimitedString((char*) v18, digit, 8);
				}
			}
			else if (v18 == 0) {
				v18 = *(int*) (v24 * 4 + IO_APPEND_ADDRESS(0x14a5320, 0x144a280));
			}
			if (v10 == 0) {
				if (strlen((char*) v18) + text_index > 0x17cb) {
					return -1;
				}
				v20 = text_index - v08;
				memmove(S.text + v20 + 8 + strlen((char*) v18), S.text + text_index, strlen(S.text) - text_index + 2);
			}
			else {
				v20 = text_index - v08 - 1;
				if (v20 >= 0) {
					for (;;) {
						if (isdigit(S.text[v20])) {
							break;
						}
						if (S.text[v20] != 0x20) {
							v20 = -1;
							break;
						}
						v20--;
						if (v20 < 0) {
							break;
						}
					}
				}
				if (v10 == 1 || v10 == 2) {
					v08 = 8;
					if (*(char*) (v0c + text_index) == 's' && v32 == 0) {
						v08 = 4;
					}
					v24 = io_SelectDelimitedString(
						(char*) *(int*) (v1c * 4 + IO_APPEND_ADDRESS(0x14a540c, 0x144a36c)),
						digit,
						v08
					);
					if (v20 >= 0) {
						v20 = io_CopyTrailingDigits(S.text, v20, abuf[6]);
						sprintf(
							S.work,
							(char*) IO_APPEND_ADDRESS(0x6a22d8, 0x64c824),
							(char*) v24,
							abuf[6],
							(char*) v18
						);
					}
					else {
						v20 = text_index - v08;
						sprintf(S.work, (char*) IO_APPEND_ADDRESS(0x68b3f8, 0x635a48), (char*) v24, (char*) v18);
					}
					if (main_GetLanguage() == 0 && v10 == 2) {
						S.work[0] = toupper(S.work[0]);
					}
				}
				if (v10 == 3 || v10 == 4) {
					v08 = 8;
					if (*(char*) (v0c + text_index) == 's' && v32 == 0) {
						v08 = 4;
					}
					v24 = io_SelectDelimitedString(
						(char*) *(int*) (v1c * 4 + IO_APPEND_ADDRESS(0x14a5400, 0x144a360)),
						digit,
						v08
					);
					if (v20 >= 0) {
						v20 = io_CopyTrailingDigits(S.text, v20, abuf[5]);
						sprintf(
							S.work,
							(char*) IO_APPEND_ADDRESS(0x6a22d8, 0x64c824),
							(char*) v24,
							abuf[5],
							(char*) v18
						);
					}
					else {
						v20 = text_index - v08;
						sprintf(S.work, (char*) IO_APPEND_ADDRESS(0x68b3f8, 0x635a48), (char*) v24, (char*) v18);
					}
					if (main_GetLanguage() == 0 && v10 == 4) {
						S.work[0] = toupper(S.work[0]);
					}
				}
				if (v10 == 5 || v10 == 6) {
					v08 = 8;
					if (*(char*) (v0c + text_index) == 's' && v32 == 0) {
						v08 = 4;
					}
					v24 = io_SelectDelimitedString(
						(char*) *(int*) (v1c * 4 + IO_APPEND_ADDRESS(0x14a5418, 0x144a378)),
						digit,
						v08
					);
					if (v20 >= 0) {
						v20 = io_CopyTrailingDigits(S.text, v20, abuf[4]);
						sprintf(
							S.work,
							(char*) IO_APPEND_ADDRESS(0x6a22d8, 0x64c824),
							(char*) v24,
							abuf[4],
							(char*) v18
						);
					}
					else {
						v20 = text_index - v08;
						sprintf(S.work, (char*) IO_APPEND_ADDRESS(0x68b3f8, 0x635a48), (char*) v24, (char*) v18);
					}
					if (main_GetLanguage() == 0 && v10 == 6) {
						S.work[0] = toupper(S.work[0]);
					}
				}
				memmove(S.text + v20 + 8 + strlen(S.work), S.text + text_index, strlen(S.text) - v20);
				v18 = (int) S.work;
			}
			v10 = 0;
			text_index = v20;
			memmove(S.text + v20, (char*) v18, strlen((char*) v18));
			v32 = 0;
			continue;

		case 'l':
		case 't':
			v28 = *(int*) ap;
			ap += 4;
			v2c = 1;
			v08 = *(int*) (v14 + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734));
			*(int*) (v14 + v08 * 4 + IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = v28;
			*(int*) (v14 + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) = v08 + 1;
			text_index++;
			continue;
		case 'T':
			if (S.text[text_index - 1] != 0x25) {
				text_index++;
				continue;
			}
			v08 = *(int*) ap;
			ap += 4;
			d2_FormatCurrencyString(v08, *(unsigned char*) IO_APPEND_ADDRESS(0x773d75, 0x71d095), S.work);
			v24 = strlen(S.work);
			v18 = (int) strlen(S.text) - text_index + 1;
			memmove(S.text + text_index + v24 - 1, S.text + text_index + 1, v18);
			v24 = strlen(S.work);
			memcpy(S.text + text_index - 1, S.work, v24);
			text_index++;
			continue;
		case 'w':
			v28 = *(int*) ap;
			ap += 4;
			v08 = *(short*) (v28 * 189 * 4 + IO_APPEND_ENTITY_BASE);
			v18 = io_SelectDelimitedString((char*) *(int*) (v08 * 8 + IO_APPEND_ADDRESS(0x14a79c0, 0x144c920)), 1, 8);
			strcpy(S.work, (char*) v18);
			v08 = (int) strlen(S.text) - text_index + 1;
			memmove(S.text + text_index + strlen(S.work) - 1, S.text + text_index + 1, v08);
			memcpy(S.text + text_index - 1, S.work, strlen(S.work));
			continue;
		case 'i':
			v08 = (unsigned char) S.text[text_index + 1];
			if (v08 == 'i' || v08 == 'c' || v08 == 'b' || v08 == 'a' || v08 == 'n' || v08 == 't') {
				goto icon;
			}
			if (digit != -1) {
				itoa(digit, nbuf, 10);
				*(short*) sbuf = *(short*) IO_APPEND_ADDRESS(0x6a238c, 0x64c8d8);
				sbuf[2] = *(char*) IO_APPEND_ADDRESS(0x6a238e, 0x64c8da);
				strcat(sbuf, nbuf);
				*(short*) (sbuf + strlen(sbuf)) = *(short*) IO_APPEND_ADDRESS(0x6a2388, 0x64c8d4);
				v28 = *(int*) ap;
				ap += 4;
				if (v28 > 1 || v28 == 0) {
					v32 = 2;
				}
				sprintf(S.work, sbuf, v28);
				v04 = -1;
				v08 = strlen(S.work) / 3;
				v0c = strlen(S.work);
				v18 = v08 + v0c;
				v20 = strlen(S.work);
				while (v20 >= 0) {
					sbuf[v18] = S.work[v20];
					v18--;
					if (v20 != 0 && v04 > 0 && (v04 + 1) % 3 == 0) {
						sbuf[v18] = '.';
						v18--;
					}
					v04++;
					v20--;
				}
				sbuf[v08 + v0c] = 0;
				v24 = strlen(sbuf);
				v08 = (int) strlen(S.text) - text_index + 1;
				memmove(S.text + text_index + 8 + v24 - 3, S.text + text_index, v08);
				memcpy(S.text + text_index - 2, sbuf, v24);
				continue;
			}
			v28 = *(int*) ap;
			ap += 4;
			if (v28 > 1 || v28 == 0) {
				v32 = 2;
			}
			sprintf(sbuf, "%i", v28);
			v04 = -1;
			v08 = (strlen(sbuf) - 1) / 3;
			v0c = strlen(sbuf);
			v18 = v08 + v0c;
			v20 = strlen(sbuf);
			while (v20 >= 0) {
				S.work[v18] = sbuf[v20];
				v18--;
				if (v20 != 0 && v04 > 0 && (v04 + 1) % 3 == 0) {
					S.work[v18] = '.';
					v18--;
				}
				v04++;
				v20--;
			}
			S.work[v08 + v0c] = 0;
			v24 = strlen(S.work);
			v08 = (int) strlen(S.text) - text_index + 1;
			memmove(S.text + text_index + v24 - 1, S.text + text_index + 1, v08);
			memmove(S.text + text_index - 1, S.work, v24);
			continue;
		icon:
			v08 = *(int*) (v14 + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734));
			if (v08 > 0x40) {
				ReportClientMessage((char*) IO_APPEND_ADDRESS(0x6a235c, 0x64c8a8));
				text_index += 2;
				continue;
			}
			*(int*) (v14 + v08 * 4 + IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = -1;
			v18 = (unsigned char) S.text[text_index + 1];
			if (v18 == 'a') {
				v24 = *(int*) (*(int*) IO_APPEND_ADDRESS(0x772514, 0x71b834) * 3 * 9 * 9 * 4 +
							   IO_APPEND_ADDRESS(0x10161cc, 0xfbb62c));
				if (v24 != 0x53 && v24 != 0x55) {
					*(int*) (v14 + v08 * 4 + IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = -1;
				}
			}
			else if (v18 == 'n') {
				v24 = *(int*) (*(int*) IO_APPEND_ADDRESS(0x772514, 0x71b834) * 3 * 9 * 9 * 4 +
							   IO_APPEND_ADDRESS(0x10161cc, 0xfbb62c));
				if (v24 == 0x53 || v24 == 0x55) {
					*(int*) (v14 + v08 * 4 + IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = -1;
				}
			}
			else if (v18 == 't') {
				v24 = *(int*) (*(int*) IO_APPEND_ADDRESS(0x772514, 0x71b834) * 3 * 9 * 9 * 4 +
							   IO_APPEND_ADDRESS(0x10161cc, 0xfbb62c));
				if (v24 == 0x53 || v24 == 0x55) {
					*(int*) (v14 + v08 * 4 + IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = 2;
				}
				else {
					*(int*) (v14 + v08 * 4 + IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = 5;
				}
			}
			else {
				*(int*) (v14 + v08 * 4 + IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = *(int*) ap;
				ap += 4;
			}
			v2c = 1;
			*(int*) (v14 + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) = v08 + 1;
			text_index += 2;
			continue;
		case 'I':
			if (digit != -1) {
				ap += 4;
				sprintf(sbuf, (char*) IO_APPEND_ADDRESS(0x6a2354, 0x64c8a0), digit);
				v24 = *(int*) (ap - 4);
				sprintf(S.work, sbuf, v24);
				memmove(S.text + text_index + strlen(S.work) - 3, S.text + text_index, strlen(S.text) - text_index + 1);
				memcpy(S.text + text_index - 2, S.work, strlen(S.work));
				continue;
			}
			v24 = *(int*) ap;
			ap += 4;
			sprintf(S.work, "%i", v24);
		join:
			memmove(S.text + text_index + strlen(S.work) - 1, S.text + text_index + 1, strlen(S.text) - text_index + 1);
			memcpy(S.text + text_index - 1, S.work, strlen(S.work));
			continue;
		case 'f':
			v04 = (signed char) S.text[text_index + 1] - 0x30;
			if (v04 > 0 && v04 < 9) {
				text_index++;
			}
			else {
				v04 = 2;
			}
			if (digit != -1) {
				itoa(digit, nbuf, 10);
				*(short*) sbuf = *(short*) IO_APPEND_ADDRESS(0x6a238c, 0x64c8d8);
				sbuf[2] = *(char*) IO_APPEND_ADDRESS(0x6a238e, 0x64c8da);
				strcat(sbuf, nbuf);
				itoa(v04, nbuf, 10);
				*(short*) (sbuf + strlen(sbuf)) = *(short*) IO_APPEND_ADDRESS(0x6790c4, 0x623de8);
				strcat(sbuf, nbuf);
				*(short*) (sbuf + strlen(sbuf)) = *(short*) IO_APPEND_ADDRESS(0x6a2350, 0x64c89c);
				ap += 8;
				sprintf(S.work, sbuf, *(double*) (ap - 8));
				v08 = strlen(S.work);
				if ((unsigned) v08 + text_index > 0x17cb) {
					return -1;
				}
				text_index++;
				v0c = (int) (S.text + text_index - (v04 != -1) - 2);
				v08 = (int) strlen(S.text) - text_index + 1;
				v24 = strlen(S.work);
				memmove((char*) v0c + v24, S.text + text_index, v08);
				memmove((char*) v0c, S.work, v24);
			}
			else {
				itoa(v04, nbuf, 10);
				*(short*) sbuf = *(short*) IO_APPEND_ADDRESS(0x6a234c, 0x64c898);
				sbuf[2] = *(char*) IO_APPEND_ADDRESS(0x6a234e, 0x64c89a);
				strcat(sbuf, nbuf);
				*(short*) (sbuf + strlen(sbuf)) = *(short*) IO_APPEND_ADDRESS(0x6a2350, 0x64c89c);
				ap += 8;
				sprintf(S.work, sbuf, *(double*) (ap - 8));
				v08 = strlen(S.work);
				if ((unsigned) v08 + text_index > 0x17cb) {
					return -1;
				}
				text_index++;
				v0c = (int) (S.text + text_index - (v04 != -1) - 2);
				v08 = (int) strlen(S.text) - text_index + 1;
				v24 = strlen(S.work);
				memmove((char*) v0c + v24, S.text + text_index, v08);
				memmove((char*) v0c, S.work, v24);
			}
			continue;
		case 'v':
			v08 = (unsigned char) S.text[text_index];
			text_index++;
			if ((char) v08 == 'v') {
				ap += 4;
			}
			continue;
		case 'm':
			v08 = (unsigned char) S.text[text_index + 1];
			text_index++;
			v2c = 1;
			if ((char) v08 == 't') {
				*(int*) (v14 + *(int*) (v14 + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) * 4 +
						 IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = *(int*) ap;
				ap += 4;
				*(int*) (v14 + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) =
					*(int*) (v14 + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) + 1;
				*(int*) (v14 + *(int*) (v14 + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) * 4 +
						 IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = *(int*) ap;
				ap += 4;
				*(int*) (v14 + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) =
					*(int*) (v14 + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) + 1;
				text_index++;
			}
			else if ((char) v08 == 'b') {
				*(int*) (v14 + *(int*) (v14 + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) * 4 +
						 IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = -1;
				*(int*) (v14 + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) =
					*(int*) (v14 + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) + 1;
				text_index++;
			}
			else {
				*(int*) (v14 + *(int*) (v14 + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) * 4 +
						 IO_APPEND_ADDRESS(0x10161d4, 0xfbb634)) = -1;
				*(int*) (v14 + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) =
					*(int*) (v14 + IO_APPEND_ADDRESS(0x10162d4, 0xfbb734)) + 1;
			}
			continue;
		case 'X':
			S.text[text_index - 1] = 0x20;
			v30 = 1;
			*(char*) v20 = 0x20;
			text_index++;
			continue;
		case 'W':
			if (digit == -1) {
				digit = 0;
			}
			v08 = (signed char) S.text[text_index + 1] - 0x30;
			if (v08 > 0 && v08 < 9) {
				v10 = v08;
			}
			else {
				v10 = -1;
			}
			v18 = (int) (S.text + text_index + 1);
			v24 = (strlen((char*) *(int*) (v14 + IO_APPEND_ADDRESS(0x1015f7c, 0xfbb3dc))) + strlen(S.text));
			if ((unsigned) v24 < 0x17cf) {
				strncat((char*) *(int*) (v14 + IO_APPEND_ADDRESS(0x1015f7c, 0xfbb3dc)), S.text, text_index);
				*(short*) (*(int*) (v14 + IO_APPEND_ADDRESS(0x1015f7c, 0xfbb3dc)) +
						   strlen((char*) *(int*) (v14 + IO_APPEND_ADDRESS(0x1015f7c, 0xfbb3dc)))) =
					*(short*) IO_APPEND_ADDRESS(0x677c94, 0x622b84);
				*(int*) (v14 + IO_APPEND_ADDRESS(0x10161b8, 0xfbb618)) = 2;
			}
			v24 = (int) strlen(S.text) - text_index;
			memcpy(S.text + text_index + 2, S.text + text_index + 1, v24);
			*(S.text + text_index + v24 + 2) = 0;
			d2_SetForm((char*) *(int*) (v14 + IO_APPEND_ADDRESS(0x1015f7c, 0xfbb3dc)), v10, v18);
			if (digit != -1) {
				text_index += 2;
			}
			else {
				text_index++;
			}
			continue;
		case 'u':
			v10 = 1;
		shift1:
			v0c = text_index - (digit != -1 ? 2 : 1);
			memmove(S.text + v0c, S.text + text_index + 1, strlen(S.text) - text_index);
			text_index = v0c - 1;
			continue;
		case 'U':
			v10 = 2;
			goto shift1;
		case 'b':
			v0c = text_index - (digit != -1 ? 2 : 1);
			if (S.text[v0c] != 0x25) {
				text_index++;
				continue;
			}
			v10 = 3;
			v24 = (int) strlen(S.text) - text_index;
			memmove(S.text + v0c + 2, S.text + text_index + 1, v24);
			text_index = v0c;
			continue;
		case 'B':
			v0c = text_index - (digit != -1 ? 2 : 1);
			if (S.text[v0c] != 0x25) {
				text_index++;
				continue;
			}
			v10 = 4;
			v24 = (int) strlen(S.text) - text_index;
			memmove(S.text + v0c + 2, S.text + text_index + 1, v24);
			text_index = v0c;
			continue;
		case 'e':
			v10 = 5;
			goto shift2;
		case 'E':
			v10 = 6;
		shift2:
			v08 = (unsigned char) S.text[text_index + 1];
			v0c = text_index - (digit != -1 ? 2 : 1);
			if ((char) v08 == 0x20) {
				memmove(S.text + v0c, S.text + text_index + 2, strlen(S.text) - text_index + 2);
			}
			else {
				memmove(S.text + v0c + 1, S.text + text_index + 1, strlen(S.text) - text_index + 2);
			}
			text_index = v0c;
			continue;
		case 'N':
			text_index++;
			if (digit == -1) {
				continue;
			}
			if (S.text[text_index - 2] != 0x25 || S.text[text_index - 1] == 0x24) {
				continue;
			}
			v28 = *(int*) ap;
			ap += 4;
			v08 = S.text[text_index] - 0x30;
			gm_FormatEntityTitleAndName(v28, digit, v08, S.work);
			v24 = strlen(S.work);
			memmove(S.text + text_index + v24 - 1, S.text + text_index, strlen(S.text) - text_index + 2);
			memcpy(S.text + text_index - 2, S.work, v24);
			continue;
		case 'a':
			v28 = 0x14;
			if (S.text[text_index - 1] != 0x25) {
				sprintf(S.work, (char*) IO_APPEND_ADDRESS(0x6a2348, 0x64c894), v28);
				goto join;
			}
			v24 = *(int*) ap;
			ap += 4;
			sprintf(S.work, (char*) IO_APPEND_ADDRESS(0x699a68, 0x643fe8), v24);
			memmove(S.text + text_index + strlen(S.work) - 1, S.text + text_index + 1, strlen(S.text) - text_index + 1);
			memmove(S.text + text_index - 1, S.work, strlen(S.work));
			continue;
		case 'r':
			if (directive != 'r') {
				continue;
			}
			memset(rbuf, 0, 0x20);
			v0c = 0;
			v08 = (signed char) S.text[text_index + 1] - 0x31;
			if (v08 >= 0 && v08 <= 9) {
				v0c = v08 + 9;
			}
			v18 = text_index + 3;
			for (v08 = v18;; v08++) {
				if ((unsigned char) S.text[v08] < 0x30 || (unsigned char) S.text[v08] > 0x39) {
					break;
				}
			}
			v14 = v08 - v18;
			strncpy(rbuf, S.text + text_index + 3, v14);
			v14 = atoi(rbuf);
			v24 = *(int*) &format_selector;
			v28 = *(int*) IO_APPEND_ADDRESS(0x6b7f98, 0x6612b8);
			for (v08 = v24; v08 < v28; v08++) {
				if (*(int*) (v08 * 4 + IO_APPEND_ADDRESS(0x11bb000, 0x115ff20)) == v0c) {
					break;
				}
			}
			if (v08 >= v28) {
				ReportClientMessage((char*) IO_APPEND_ADDRESS(0x6a2318, 0x64c864));
				continue;
			}
			v24 = (gm_RandomMod(v14) & 0xffff) + v08;
			v18 = *(int*) (v24 * 4 + IO_APPEND_ADDRESS(0x14a5320, 0x144a280));
			if (v18 == 0) {
				continue;
			}
			v24 = (int) strlen(S.text) - text_index;
			memcpy(S.text + text_index + 5, S.text + text_index + 1, v24);
			v28 = strlen((char*) v18);
			memcpy(S.text + text_index + 3, (char*) v18, v28);
			*(S.text + text_index + 3 + v28) = 0;
			text_index += v28;
			continue;
		case 'D':
			v24 = *(int*) ap;
			ap += 4;
			gm_PackGameTime(v24, dbuf);
			v08 = gm_GetSeasonFromDate(dbuf, *(short*) (dbuf + 2));
			v18 = *(int*) (v08 * 4 + IO_APPEND_ADDRESS(0x14a5450, 0x144a3b0));
			sprintf(S.work, (char*) IO_APPEND_ADDRESS(0x6a2310, 0x64c85c), (char*) v18);
			v08 = (int) strlen(S.text) - text_index + 2;
			memmove(S.text + text_index + strlen(S.work) - 2, S.text + text_index, v08);
			memcpy(S.text + text_index - 1, S.work, strlen(S.work));
			continue;
		case 'G':
			text_index++;
			v18 = *(int*) ap;
			ap += 4;
			v08 = (unsigned char) *(char*) v18;
			v08 = v08 * 7 + 0x48e;
			if (v08 > 0x4800) {
				v24 = v08;
			}
			else {
				v1c = *(int*) (v08 * 4 + IO_APPEND_ADDRESS(0x11bb000, 0x115ff20));
				v24 = *(int*) (v08 * 4 + IO_APPEND_ADDRESS(0x14a5320, 0x144a280));
			}
			if (digit != -1) {
				v24 = io_SelectDelimitedString((char*) v24, digit, 4);
				text_index--;
			}
			if (v24 == 0) {
				v24 = *(int*) (v08 * 4 + IO_APPEND_ADDRESS(0x14a5320, 0x144a280));
			}
			v0c = v18 + 5;
			if (*(char*) v0c != 0) {
				sprintf(abuf[0], (char*) IO_APPEND_ADDRESS(0x6a2308, 0x64c854), (char*) v24, (char*) v0c);
			}
			else {
				memcpy(abuf[0], (char*) v24, strlen((char*) v24) + 1);
			}
			if (v10 == 0) {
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
				if (v10 == 1 || v10 == 2) {
					v24 = io_SelectDelimitedString(
						(char*) *(int*) (v1c * 4 + IO_APPEND_ADDRESS(0x14a540c, 0x144a36c)),
						digit,
						4
					);
					sprintf(S.work, (char*) IO_APPEND_ADDRESS(0x68b3f8, 0x635a48), (char*) v24, abuf[0]);
					if (main_GetLanguage() == 0 && v10 == 2) {
						S.work[0] = toupper(S.work[0]);
					}
				}
				if (v10 == 3 || v10 == 4) {
					v24 = io_SelectDelimitedString(
						(char*) *(int*) (v1c * 4 + IO_APPEND_ADDRESS(0x14a5400, 0x144a360)),
						digit,
						4
					);
					sprintf(S.work, (char*) IO_APPEND_ADDRESS(0x68b3f8, 0x635a48), (char*) v24, abuf[0]);
					if (main_GetLanguage() == 0 && v10 == 4) {
						S.work[0] = toupper(S.work[0]);
					}
				}
				if (v10 == 5 || v10 == 6) {
					v24 = io_SelectDelimitedString(
						(char*) *(int*) (v1c * 4 + IO_APPEND_ADDRESS(0x14a5418, 0x144a378)),
						digit,
						4
					);
					sprintf(S.work, (char*) IO_APPEND_ADDRESS(0x68b3f8, 0x635a48), (char*) v24, abuf[0]);
					if (main_GetLanguage() == 0 && v10 == 6) {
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
			v10 = 0;
			text_index -= 2;
			continue;
		case '%':
			v24 = (int) strlen(S.text) - text_index;
			S.text[text_index - 1] = 0x16;
			memcpy(S.text + text_index + 4, S.text + text_index + 1, v24);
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
	v24 = (strlen((char*) *(int*) (v14 + IO_APPEND_ADDRESS(0x1015f7c, 0xfbb3dc))) + strlen(S.text));
	if ((unsigned) v24 > 0x17cf) {
		return -1;
	}
	strcat((char*) *(int*) (v14 + IO_APPEND_ADDRESS(0x1015f7c, 0xfbb3dc)), S.text);
	*(int*) (v14 + IO_APPEND_ADDRESS(0x10161b8, 0xfbb618)) = 2;
	v24 = *(int*) (v14 + IO_APPEND_ADDRESS(0x1015f6c, 0xfbb3cc));
	if (v2c != 0) {
		if (v30 != 0) {
			d2_RenderAndPresentFrame();
			return v24;
		}
		v08 = *(int*) IO_APPEND_ADDRESS(0x772554, 0x71b874);
		*(int*) IO_APPEND_ADDRESS(0x772554, 0x71b874) = 1;
		v28 = *(int*) (v14 + IO_APPEND_ADDRESS(0x10161bc, 0xfbb61c));
		v28 = ((v28 << 6) - v28) * 3;
		v20 = *(int*) (*(int*) IO_APPEND_ADDRESS(0x1015ea0, 0xfbb300) + v28 * 4 + 0x50);
		if (v20 != 0) {
			if (*(int*) (v20 + 0x198) != 0) {
				d2_RenderFormToTextures(*(int*) v20);
				*(int*) IO_APPEND_ADDRESS(0x772554, 0x71b874) = v08;
				return v24;
			}
			d2_DrawWindow(*(int*) IO_APPEND_ADDRESS(0x772514, 0x71b834), *(int*) IO_APPEND_ADDRESS(0x77250c, 0x71b82c));
			*(int*) IO_APPEND_ADDRESS(0x772554, 0x71b874) = v08;
			return v24;
		}
		d2_DrawWindow(*(int*) IO_APPEND_ADDRESS(0x772514, 0x71b834), *(int*) IO_APPEND_ADDRESS(0x77250c, 0x71b82c));
		*(int*) IO_APPEND_ADDRESS(0x772554, 0x71b874) = v08;
		return v24;
	}
	if (v30 != 0) {
		d2_RenderAndPresentFrame();
	}
	return v24;
}

#undef IO_APPEND_ADDRESS
