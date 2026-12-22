#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/vfs/vfs.h"

#include <ctype.h>
#include <string.h>

/*
 * io_Text: localized markup formatter. Native frame 0x3294, locals
 * (esp-relative after the callee-saved pushes):
 *   0x10 base window scale, 0x14 state, 0x18 p (buf - 1, also loop index
 *   and write cursor), 0x1c call result, 0x20 flag, 0x24 num[0x14],
 *   0x38 tmpl[0xa], 0x42 zero_pad[6], 0x48 spielzeit (0x10),
 *   0x58 zeit_rec[0xc], 0x64 zahl_buf[0xc], 0x70 s70[8], 0x78 tab78[8],
 *   0x98 name_scratch[0x100], 0x198 rec[0xac], 0x244 prefix_b[0x40],
 *   0x284 prefix_e[0x40], 0x2c4 prefix_u[0x40], 0x304 buf[0x17d0],
 *   0x1ad4 arbeits_buf[0x17c0].
 * Separate source buffers retain the native independent string/record uses.
 *
 */
extern int hst_CommandlineErrorFlag;
extern char* txt_TextEntries[];
extern int txt_EntryVariantKinds[];
extern char* io_DirectivePrefixB[];
extern char* io_DirectivePrefixU[];
extern char* io_DirectivePrefixE[];
extern char* g_14a5450[];
extern char* g_14a7bb0[];
extern int crt_MbCurMax;
extern int crt_CtypeTablePtr;
extern char str_XXXXXXXXX[];
extern int str_Spielername;
extern int g_6a2394;
extern int g_6a2398;
extern char str_s_s_3[];
extern char str_s_i[];
extern char str_io_Text_Missing_Random_Text_e_g_r1[];
extern char str_c[];
extern char str_0_ii_2[];
extern char str_io_Text_too_many_icons_before_redraw[];
extern char str_s_s[];
extern char str_s_s_s[];
extern char str_i_c[];
extern char str_space_lit[];

int sprintf(char*, const char*, ...);
int io_SelectDelimitedString(char*, int, int);
int atoi(char*);
int io_CopyTrailingDigits(char*, int, char*);
int main_GetLanguage(void);
int d2_ClearWindowChildren(int, int);
int d2_SetForm(int, int);
int ReportClientMessage(char*);
int gm_RandomMod(int);
int gm_PackGameTime(void*, void*);
int gm_GetSeasonFromDate(void*, int);
int _ltoa(long, char*, int);
int _isctype(int, int);

/* ADDRESS: GOLDTL 0x0051c840 */
int d2_AppendPlaceholderMarkup(int text_id)
{
	int base;
	int state;
	char* cursor;
	int ergebnis;
	int flag;
	char num[0x14];
	struct {
		char tmpl[10];
		char zero_pad[6];
		int spielzeit[3];
		short w54;
	} st;
	char zeit_rec[0xc];
	char zahl_buf[0x14];

	int tab78[8];
	char name_scratch[0x100];
	char rec[0xac];
	char prefix_b[0x40];
	char prefix_e[0x40];
	char prefix_u[0x40];
	char buf[0x17d0];
	char arbeits_buf[0x17d0];
	int i;
	int r;
	int k;
	int e;
	char c;
	int j;

	memcpy(st.tmpl, str_XXXXXXXXX, 10);
	memset(st.zero_pad, 0, 6);
	memset(st.spielzeit, 0, 0xc);
	st.w54 = 0;
	state = 0;
	*(int*) (num + 0xc) = 0;
	flag = 0;
	i = 0;
	st.spielzeit[0] = 4;
	memset(rec, 0, 0xa9);
	rec[0] = 0x0b;
	*(short*) (rec + 0x27) = -1;
	if (hst_CommandlineErrorFlag == 0) {
		return -1;
	}
	base = d2_CurrentWindowId * 0x3cc;
	if (*(int*) ((char*) base + 0x10161d0) == 0) {
		return -1;
	}
	memset(buf, 0, 0x17d0);
	if ((unsigned) text_id < 0x4800) {
		if (txt_TextEntries[text_id] == 0) {
			return -1;
		}
		if (strlen(txt_TextEntries[text_id]) > 0x17c0) {
			return -1;
		}
		strncpy(buf, txt_TextEntries[text_id], 0x17c0);
	}
	else {
		strcpy(buf, (char*) text_id);
	}
	if (strlen(buf) == 0) {
		goto done;
	}
	while (i <= 0x17d0) {
	body:
		c = buf[i];
		if (c != '%' && c != '$' && c != '{') {
			i++;
			if ((unsigned) i < strlen(buf)) {
				continue;
			}
			break;
		}
		r = buf[++i] - '0';
		if (r >= 0 && r <= 9) {
			i++;
		}
		else {
			r = -1;
		}
		c = buf[i];
		switch (c) {
		case 'C':
			i++;
			memset(*(char**) ((char*) base + 0x1015f7c), 0, 0x80);
			*(int*) ((char*) base + 0x10162d4) = 0;
			memset((char*) base + 0x10161d4, 0, 0x100);
			{
				extern char d2_Windows[];
				d2_ClearWindowChildren(*(int*) ((char*) base + (int) d2_Windows), 0);
			}
			break;
		case 'S':
		case 's':

			cursor = buf - 1;
			if (cursor[i] == '$') {
				memmove(buf + i + 9, buf + i + 1, strlen(buf) - i);
				memset(cursor + i, 0x20, 10);
				break;
			}
			*(int*) (num + 0xc) = 0xff;
			if (cursor[i] == '{') {
				i++;
				break;
			}
			i++;
			k = (r != -1) + 2;
			if (state == 0) {
				if (strlen(st.tmpl) + i > 0x17cb) {
					return -1;
				}
				e = i - k;
				memmove(buf + e + strlen(st.tmpl), buf + i, strlen(buf) - i + 2);
				flag = 0;
				memcpy(buf + e, st.tmpl, strlen(st.tmpl) + 1);
				i = e;
				break;
			}
			e = i - k - 1;
			while (e >= 0) {
				if (crt_MbCurMax > 1) {
					ergebnis = _isctype(buf[e], 4);
				}
				else {
					ergebnis = ((unsigned char*) crt_CtypeTablePtr)[buf[e] * 2] & 4;
				}
				if (ergebnis != 0) {
					break;
				}
				if (buf[e] != 0x20) {
					e = -1;
					break;
				}
				e--;
			}
			if (state == 1 || state == 2) {
				if (cursor[i] == 's' && flag == 0) {
					ergebnis = io_SelectDelimitedString(io_DirectivePrefixU[0], r, 4);
				}
				else {
					ergebnis = io_SelectDelimitedString(io_DirectivePrefixU[0], r, 8);
				}
				if (e <= -1) {
					sprintf(arbeits_buf, str_s_s, ergebnis, st.tmpl);
				}
				else {
					k = i - io_CopyTrailingDigits(buf, e, prefix_u);
					sprintf(arbeits_buf, str_s_s_s, ergebnis, prefix_u, st.tmpl);
				}
				if (main_GetLanguage() == 0 && state == 2) {
					arbeits_buf[0] = toupper(arbeits_buf[0]);
				}
			}
			if (state == 3 || state == 4) {
				if (cursor[i] == 's' && flag == 0) {
					ergebnis = io_SelectDelimitedString(io_DirectivePrefixB[0], r, 4);
				}
				else {
					ergebnis = io_SelectDelimitedString(io_DirectivePrefixB[0], r, 8);
				}
				if (e <= -1) {
					sprintf(arbeits_buf, str_s_s, ergebnis, st.tmpl);
				}
				else {
					k = i - io_CopyTrailingDigits(buf, e, prefix_b);
					sprintf(arbeits_buf, str_s_s_s, ergebnis, prefix_b, st.tmpl);
				}
				if (main_GetLanguage() == 0 && state == 4) {
					arbeits_buf[0] = toupper(arbeits_buf[0]);
				}
			}
			if (state == 5 || state == 6) {
				if (cursor[i] == 's' && flag == 0) {
					ergebnis = io_SelectDelimitedString(io_DirectivePrefixE[0], r, 4);
				}
				else {
					ergebnis = io_SelectDelimitedString(io_DirectivePrefixE[0], r, 8);
				}
				if (e <= -1) {
					sprintf(arbeits_buf, str_s_s, ergebnis, st.tmpl);
				}
				else {
					k = i - io_CopyTrailingDigits(buf, e, prefix_e);
					sprintf(arbeits_buf, str_s_s_s, ergebnis, prefix_e, st.tmpl);
				}
				if (main_GetLanguage() == 0 && state == 6) {
					arbeits_buf[0] = toupper(arbeits_buf[0]);
				}
			}
			if (strlen(arbeits_buf) + i > 0x17cb) {
				return -1;
			}
			e = i - k;
			memmove(buf + e + strlen(arbeits_buf), buf + i, strlen(buf) - e);
			memcpy(buf + e, arbeits_buf, strlen(arbeits_buf));
			flag = 0;
			state = 0;
			i = e;
			break;
		case 'F':
			i++;
			break;
		case 't':
			*(int*) ((char*) base + 0x10161d4 + *(int*) ((char*) base + 0x10162d4) * 4) = 0x1c70;
			*(int*) ((char*) base + 0x10162d4) += 1;
			i++;
			break;
		case 'l':
			*(int*) ((char*) base + 0x10161d4 + *(int*) ((char*) base + 0x10162d4) * 4) = 0x1c70;
			*(int*) ((char*) base + 0x10162d4) += 1;
			i++;
			break;
		case 'T':
			if (buf[i - 1] == '%') {
				sprintf(arbeits_buf, str_i_c, 0x3e8, 0x11);
				memmove(buf + i - 1 + strlen(arbeits_buf), buf + i + 1, strlen(buf) - i + 1);
				memcpy(buf + i - 1, arbeits_buf, strlen(arbeits_buf));
			}
			i++;
			break;
		case 'w':
			ergebnis = io_SelectDelimitedString(g_14a7bb0[0], 1, 8);
			strcpy(arbeits_buf, (char*) ergebnis);
			k = strlen(buf) - i + 1;
			goto wtail;
		case 'i':
			if (buf[i + 1] == 'i' || buf[i + 1] == 'c' || buf[i + 1] == 'b' || buf[i + 1] == 'a' || buf[i + 1] == 'n' ||
				buf[i + 1] == 't') {
				if (*(int*) ((char*) base + 0x10162d4) > 0x40) {
					ReportClientMessage(str_io_Text_too_many_icons_before_redraw);
					i += 2;
					break;
				}
				*(int*) ((char*) base + 0x10161d4 + *(int*) ((char*) base + 0x10162d4) * 4) = -1;
				if (buf[i + 1] == 'a') {
					if (*(int*) ((char*) (d2_CurrentWindowId * 0x3cc) + 0x10161cc) == 0x53 ||
						*(int*) ((char*) (d2_CurrentWindowId * 0x3cc) + 0x10161cc) == 0x55) {
						*(int*) ((char*) base + 0x10161d4 + *(int*) ((char*) base + 0x10162d4) * 4) = -1;
					}
					else {
						*(int*) ((char*) base + 0x10161d4 + *(int*) ((char*) base + 0x10162d4) * 4) = -1;
					}
				}
				else if (buf[i + 1] == 'n') {
					if (*(int*) ((char*) (d2_CurrentWindowId * 0x3cc) + 0x10161cc) == 0x53 ||
						*(int*) ((char*) (d2_CurrentWindowId * 0x3cc) + 0x10161cc) == 0x55) {
						*(int*) ((char*) base + 0x10161d4 + *(int*) ((char*) base + 0x10162d4) * 4) = -1;
					}
					else {
						*(int*) ((char*) base + 0x10161d4 + *(int*) ((char*) base + 0x10162d4) * 4) = -1;
					}
				}
				else if (buf[i + 1] == 't') {
					if (*(int*) ((char*) (d2_CurrentWindowId * 0x3cc) + 0x10161cc) == 0x53 ||
						*(int*) ((char*) (d2_CurrentWindowId * 0x3cc) + 0x10161cc) == 0x55) {
						*(int*) ((char*) base + 0x10161d4 + *(int*) ((char*) base + 0x10162d4) * 4) = 2;
					}
					else {
						*(int*) ((char*) base + 0x10161d4 + *(int*) ((char*) base + 0x10162d4) * 4) = 5;
					}
				}
				else {
					*(int*) ((char*) base + 0x10161d4 + *(int*) ((char*) base + 0x10162d4) * 4) = 2;
				}
				*(int*) ((char*) base + 0x10162d4) += 1;
				i += 2;
				break;
			}
			if (r != -1) {
				_ltoa(r, zahl_buf, 10);
				strcpy(num, "%0");
				strcat(num, zahl_buf);
				strcat(num, "i");
				flag = 2;
				sprintf(arbeits_buf, num, 0x3e7);
				ergebnis = strlen(arbeits_buf) / 3 + strlen(arbeits_buf);
				cursor = num + ergebnis;
				e = strlen(arbeits_buf) - 1;
				k = -1;
				while (e >= 0) {
					*cursor = arbeits_buf[e];
					cursor--;
					if (e != 0 && k > 0 && (k + 1) % 3 == 0) {
						*cursor = '.';
						cursor--;
					}
					k++;
					e--;
				}
				num[ergebnis] = 0;
				memmove(buf + i - 3 + strlen(num), buf + i, strlen(buf) - i + 1);
				memcpy(buf + i - 2, num, strlen(num));
			}
			else {
				sprintf(num, "%i", 0x3e7);
				flag = 2;
				ergebnis = (strlen(num) - 2) / 3 + strlen(num);
				cursor = arbeits_buf + ergebnis;
				k = -1;
				e = strlen(num) - 1;
				while (e >= 0) {
					*cursor = num[e];
					cursor--;
					if (e != 0 && k > 0 && (k + 1) % 3 == 0) {
						*cursor = '.';
						cursor--;
					}
					k++;
					e--;
				}
				arbeits_buf[ergebnis] = 0;
				k = strlen(buf) - i + 1;
			wtail:
				memmove(buf + i - 1 + strlen(arbeits_buf), buf + i + 1, k);
				memcpy(buf + i - 1, arbeits_buf, strlen(arbeits_buf));
			}
			break;
		case 'I':
			if (r != -1) {
				sprintf(num, str_0_ii_2, r);
				sprintf(arbeits_buf, num, 0x270f);
				memmove(buf + i - 3 + strlen(arbeits_buf), buf + i, strlen(buf) - i + 1);
				memcpy(buf + i - 2, arbeits_buf, strlen(arbeits_buf));
			}
			else {
				sprintf(arbeits_buf, "%i", 0x270f);
				memmove(buf + i - 1 + strlen(arbeits_buf), buf + i + 1, strlen(buf) - i + 1);
				memcpy(buf + i - 1, arbeits_buf, strlen(arbeits_buf));
			}
			break;
		case 'm':
			c = buf[i + 1];
			i++;
			if (c == 't') {
				*(int*) ((char*) base + 0x10161d4 + *(int*) ((char*) base + 0x10162d4) * 4) = 0x1c70;
				*(int*) ((char*) base + 0x10162d4) += 1;
				*(int*) ((char*) base + 0x10161d4 + *(int*) ((char*) base + 0x10162d4) * 4) = 0x1c70;
				*(int*) ((char*) base + 0x10162d4) += 1;
				i++;
			}
			else if (c == 'b') {
				*(int*) ((char*) base + 0x10161d4 + *(int*) ((char*) base + 0x10162d4) * 4) = -1;
				*(int*) ((char*) base + 0x10162d4) += 1;
				i++;
			}
			else {
				*(int*) ((char*) base + 0x10161d4 + *(int*) ((char*) base + 0x10162d4) * 4) = -1;
				*(int*) ((char*) base + 0x10162d4) += 1;
			}
			break;
		case 'W':
			if (r == -1) {
				r = 0;
			}
			e = buf[i + 1] - 0x30;
			if (e <= 0 || e >= 9) {
				e = -1;
			}
			cursor = *(char**) ((char*) (d2_CurrentWindowId * 0x3cc) + 0x1015f7c);
			if (strlen(cursor) + strlen(buf) < 0x17cf) {
				strncpy(cursor, buf, i);
				cursor = *(char**) ((char*) (d2_CurrentWindowId * 0x3cc) + 0x1015f7c);
				*(short*) (cursor + strlen(cursor)) = *(short*) str_space_lit;
				*(int*) ((char*) (d2_CurrentWindowId * 0x3cc) + 0x10161b8) = 2;
			}
			memmove(buf, buf + i + 2, strlen(buf) - i);
			buf[strlen(buf) - i] = 0;
			d2_SetForm(r, e);
			if (e != -1) {
				i += 2;
			}
			else {
				i++;
			}
			break;
		case 'u':
			k = r != -1 ? 2 : 1;
			e = i - k;
			state = 1;
			cursor = buf + i + 1;
			k = strlen(buf) - i;
			goto stail;
		case 'U':
			k = r != -1 ? 2 : 1;
			e = i - k;
			state = 2;
			cursor = buf + i + 1;
			k = strlen(buf) - i;
			goto stail;
		case 'b':
			k = r != -1 ? 2 : 1;
			e = i - k;
			if (buf[e] != '%') {
				i++;
				break;
			}
			state = 3;
			cursor = buf + i + 1;
			k = strlen(buf) - i;
			goto stail;
		case 'B':
			k = r != -1 ? 2 : 1;
			e = i - k;
			if (buf[e] != '%') {
				i++;
				break;
			}
			state = 4;
			cursor = buf + i + 1;
			k = strlen(buf) - i;
			goto stail;
		case 'e':
			state = 5;
			goto join;
		case 'E':
			state = 6;
		join:
			c = buf[i + 1];
			k = r != -1 ? 2 : 1;
			e = i - k;
			k = strlen(buf) + 2 - i;
			if (c != 0x20) {
				cursor = buf + i + 2;
			}
			else {
				cursor = buf + i + 1;
			}
			goto stail;
		stail:
			memmove(buf + e, cursor, k);
			i = e - 1;
			break;
		case 'N':
			i++;
			if (r == -1) {
				break;
			}
			if (buf[i - 3] != '%' || buf[i - 2] == '$') {
				break;
			}
			*(int*) (arbeits_buf + 4) = g_6a2394;
			*(int*) (arbeits_buf + 8) = g_6a2398;
			*(int*) arbeits_buf = str_Spielername;
			memmove(buf + i + strlen(arbeits_buf) - 4, buf + i, strlen(buf) + 2 - i);
			cursor = buf + i - 3;
			goto copytail;
		case 'a':
			cursor = buf + i - 1;
			if (buf[i - 1] == '%') {
				sprintf(arbeits_buf, str_i_c, 4, 0x14);
				memmove(cursor + strlen(arbeits_buf), buf + i + 1, strlen(buf) - i + 1);
			}
			else {
				sprintf(arbeits_buf, str_c, 0x14);
				memmove(cursor + strlen(arbeits_buf), buf + i + 1, strlen(buf) - i + 1);
			}
		copytail:
			memcpy(cursor, arbeits_buf, strlen(arbeits_buf));
			break;
		case 'r':
			memset(tab78, 0, 0x20);
			k = buf[i + 1] - '1';
			e = 0;
			if (k >= 0 && k <= 9) {
				e = k + 9;
			}
			k = i + 3;
			do {
				if (crt_MbCurMax > 1) {
					ergebnis = _isctype(buf[k++], 4);
				}
				else {
					ergebnis = ((unsigned char*) crt_CtypeTablePtr)[buf[k++] * 2] & 4;
				}
			} while (ergebnis != 0);
			strncpy((char*) tab78, buf + i + 3, k - i - 4);
			ergebnis = atoi((char*) tab78);
			for (j = text_id; j < txt_EntryCount; j++) {
				if (txt_EntryVariantKinds[j] == e) {
					break;
				}
			}
			if (j >= txt_EntryCount) {
				ReportClientMessage(str_io_Text_Missing_Random_Text_e_g_r1);
				break;
			}
			ergebnis = gm_RandomMod(ergebnis) & 0xffff;
			cursor = txt_TextEntries[ergebnis + j];
			if (cursor == 0) {
				break;
			}
			memmove(buf + strlen(cursor) + (i - k) - 5, buf + i, strlen(buf) - (i - k) + 5);
			memcpy(buf + i - 1, cursor, strlen(cursor));
			break;
		case 'D':
			gm_PackGameTime(st.spielzeit, zeit_rec);
			ergebnis = gm_GetSeasonFromDate(zeit_rec, *(short*) (zeit_rec + 2));
			sprintf(arbeits_buf, str_s_i, g_14a5450[ergebnis]);
			memmove(buf + i - 2 + strlen(arbeits_buf), buf + i, strlen(buf) + 2 - i);
			cursor = buf + i - 1;
			goto copytail;
		case 'G':
			e = (*(unsigned char*) rec & 0xff) * 7;
			i++;
			e = e * 2 + 0x48e;
			if (e > 0x4800) {
				cursor = (char*) e;
			}
			else {
				cursor = txt_TextEntries[e];
				(*(int*) (num + 0xc)) = txt_EntryVariantKinds[e];
			}
			if (r != -1) {
				cursor = (char*) io_SelectDelimitedString(cursor, r, 4);
				i--;
			}
			if (cursor == 0) {
				cursor = txt_TextEntries[e];
			}
			if (rec[5] != 0) {
				sprintf(name_scratch, str_s_s_3, cursor, rec + 5);
			}
			else {
				strcpy(name_scratch, cursor);
			}
			if (state == 0) {
				if (strlen(name_scratch) + i > 0x17cb) {
					return -1;
				}
				if (r != -1) {
					memmove(buf + i - 3 + strlen(name_scratch), buf + i, strlen(buf) + 2 - i);
				}
				if (r == -1) {
					memmove(buf + i - 2 + strlen(name_scratch), buf + i, strlen(buf) + 2 - i);
				}
				memcpy(buf + i - 2, name_scratch, strlen(name_scratch));
				i -= 2;
				break;
			}
			if (state == 1 || state == 2) {
				ergebnis = io_SelectDelimitedString(io_DirectivePrefixU[(*(int*) (num + 0xc))], r, 4);
				sprintf(arbeits_buf, str_s_s, ergebnis, name_scratch);
				if (main_GetLanguage() == 0 && state == 2) {
					arbeits_buf[0] = toupper(arbeits_buf[0]);
				}
			}
			if (state == 3 || state == 4) {
				ergebnis = io_SelectDelimitedString(io_DirectivePrefixB[(*(int*) (num + 0xc))], r, 4);
				sprintf(arbeits_buf, str_s_s, ergebnis, name_scratch);
				if (main_GetLanguage() == 0 && state == 4) {
					arbeits_buf[0] = toupper(arbeits_buf[0]);
				}
			}
			if (state == 5 || state == 6) {
				ergebnis = io_SelectDelimitedString(io_DirectivePrefixE[(*(int*) (num + 0xc))], r, 4);
				sprintf(arbeits_buf, str_s_s, ergebnis, name_scratch);
				if (main_GetLanguage() == 0 && state == 6) {
					arbeits_buf[0] = toupper(arbeits_buf[0]);
				}
			}
			if (strlen(arbeits_buf) + i > 0x17cb) {
				return -1;
			}
			if (r != -1) {
				memmove(buf + i + strlen(arbeits_buf) - 3, buf + i, strlen(buf) + 2 - i);
			}
			else {
				memmove(buf + i + strlen(arbeits_buf) - 2, buf + i, strlen(buf) + 2 - i);
			}
			memcpy(buf + i - 2, arbeits_buf, strlen(arbeits_buf));
			state = 0;
			i -= 2;
			break;
		case '%':
			buf[i - 1] = 0x16;
			memmove(buf + i, buf + i + 1, strlen(buf) - i + 1);
			break;
		default:
			break;
		}
		goto body;
	}
done:
	cursor = *(char**) ((char*) (d2_CurrentWindowId * 0x3cc) + 0x1015f7c);
	if (strlen(cursor) + strlen(buf) > 0x17cf) {
		return -1;
	}
	strcat(cursor, buf);
	*(int*) ((char*) (d2_CurrentWindowId * 0x3cc) + 0x10161b8) = 2;
	return 0;
}
