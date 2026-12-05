#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/vfs/vfs.h"
#include <string.h>
#include <ctype.h>


/*
 * io_Text: localized markup formatter. Native frame 0x3294, locals
 * (esp-relative after the callee-saved pushes):
 *   0x10 base window scale, 0x14 state, 0x18 p (buf - 1, also loop index
 *   and write cursor), 0x1c call result, 0x20 flag, 0x24 num[0x14],
 *   0x38 tmpl[0xa], 0x42 z42[6], 0x48 date/time record (0x10),
 *   0x58 rec58[0xc], 0x64 numbuf[0xc], 0x70 s70[8], 0x78 tab78[8],
 *   0x98 s98[0x100], 0x198 rec[0xac], 0x244 b1[0x40],
 *   0x284 b2[0x40], 0x2c4 b3[0x40], 0x304 buf[0x17d0], 0x1ad4 tmp[0x17c0].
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
extern char str_fmt_i[];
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
extern char str_char_i[];
extern char str_pct_0[];
extern char g_6a238e[];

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
int __isctype(int, int);

/* ADDRESS: GOLDTL 0x0051c840 */
int d2_AppendPlaceholderMarkup(int id)
{
	int base;
	int state;
	char* p;
	int res;
	int flag;
	char num[0x14];
	struct {
		char tmpl[10];
		char z42[6];
		int dt[3];
		short w54;
	} st;
	char rec58[0xc];
	char numbuf[0x14];

	int tab78[8];
	char s98[0x100]; char rec[0xac];
	char b1[0x40];
	char b2[0x40];
	char b3[0x40];
	char buf[0x17d0];
	char tmp[0x17d0];
	int i;
	int k;
	int r;
	int e;
	char c;
	int j;

	st.w54 = 0;
	memcpy(st.tmpl, str_XXXXXXXXX, 10);
	memset(st.z42, 0, 6);
	memset(st.dt, 0, 0xc);
	state = 0;
	flag = 0;
	i = 0;
	*(int*) (num + 0xc) = 0;
	st.dt[0] = 4;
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
	if ((unsigned) id < 0x4800) {
		if (txt_TextEntries[id] == 0) {
			return -1;
		}
		if (strlen(txt_TextEntries[id]) > 0x17c0) {
			return -1;
		}
		strncpy(buf, txt_TextEntries[id], 0x17c0);
	} else {
		strcpy(buf, (char*) id);
	}
	if (strlen(buf) == 0) {
		goto done;
	}
	while (i <= 0x17d0) {
body:
		c = buf[i];
		if (c != '%' && c != '$' && c != '{') {
			i++;
			if (i < strlen(buf)) {
				continue;
			}
			break;
		}
		r = buf[++i] - '0';
		if (r >= 0 && r <= 9) {
			i++;
		} else {
			r = -1;
		}
		c = buf[i];
		switch (c) {
		case 'C':
			i++;
			memset(*(char**) ((char*) base + 0x1015f7c), 0, 0x80);
			*(int*) ((char*) base + 0x10162d4) = 0;
			memset((char*) base + 0x10161d4, 0, 0x100);
			d2_ClearWindowChildren(*(int*) ((char*) base + 0x1015f40), 0);
			break;
		case 'S':
		case 's':

			if (buf[i - 1] == '$') {
				memmove(buf + i + 9, buf + i + 1, strlen(buf) - i);
				memset(buf + i - 1, 0x20, 10);
				break;
			}
			*(int*) (num + 0xc) = 0xff;
			if (buf[i - 1] == '{') {
				i++;
				break;
			}
			i++;
			k = (r != -1) ? 3 : 2;
			if (state == 0) {
				if (strlen(st.tmpl) + i > 0x17cb) {
					return -1;
				}
				e = i - k;
				memmove(buf + e + strlen(st.tmpl), buf + i,
					strlen(buf) - i + 2);
				flag = 0;
				memcpy(buf + e, st.tmpl, strlen(st.tmpl) + 1);
				break;
			}
			e = i - k - 1;
			while (e >= 0) {
				if (crt_MbCurMax > 1) {
					res = __isctype(buf[e], 4);
				} else {
					res = ((unsigned char*)
					       crt_CtypeTablePtr)[buf[e] * 2] & 4;
				}
				if (res != 0) {
					break;
				}
				if (buf[e] != 0x20) {
					e = -1;
					break;
				}
				e--;
			}
			if (state == 1 || state == 2) {
				if (buf[i - 1] == 's' && flag == 0) {
					res = io_SelectDelimitedString(io_DirectivePrefixU[0], r, 4);
				} else {
					res = io_SelectDelimitedString(io_DirectivePrefixU[0], r, 8);
				}
				if (e < 0) {
					sprintf(tmp, str_s_s, res, st.tmpl);
				} else {
					k = i - io_CopyTrailingDigits(buf, e, b3);
					sprintf(tmp, str_s_s_s, res, b3, st.tmpl);
				}
				if (main_GetLanguage() == 0 && state == 2) {
					tmp[0] = toupper(tmp[0]);
				}
			}
			if (state == 3 || state == 4) {
				if (buf[i - 1] == 's' && flag == 0) {
					res = io_SelectDelimitedString(io_DirectivePrefixB[0], r, 4);
				} else {
					res = io_SelectDelimitedString(io_DirectivePrefixB[0], r, 8);
				}
				if (e > -1) {
					k = i - io_CopyTrailingDigits(buf, e, b1);
					sprintf(tmp, str_s_s_s, res, b1, st.tmpl);
				} else {
					sprintf(tmp, str_s_s, res, st.tmpl);
				}
				if (main_GetLanguage() == 0 && state == 4) {
					tmp[0] = toupper(tmp[0]);
				}
			}
			if (state == 5 || state == 6) {
				if (buf[i - 1] == 's' && flag == 0) {
					res = io_SelectDelimitedString(io_DirectivePrefixE[0], r, 4);
				} else {
					res = io_SelectDelimitedString(io_DirectivePrefixE[0], r, 8);
				}
				if (e > -1) {
					k = i - io_CopyTrailingDigits(buf, e, b2);
					sprintf(tmp, str_s_s_s, res, b2, st.tmpl);
				} else {
					sprintf(tmp, str_s_s, res, st.tmpl);
				}
				if (main_GetLanguage() == 0 && state == 6) {
					tmp[0] = toupper(tmp[0]);
				}
			}
			if (strlen(tmp) + i > 0x17cb) {
				return -1;
			}
			memmove(buf + (i - k) + strlen(tmp), buf + i,
				strlen(buf) - (i - k));
			strcpy(buf + (i - k), tmp);
			state = 0;
			flag = 0;
			break;
		case 'F':
			i++;
			break;
		case 't':
			*(int*) ((char*) base + 0x10161d4 +
				 *(int*) ((char*) base + 0x10162d4) * 4) = 0x1c70;
			*(int*) ((char*) base + 0x10162d4) += 1;
			i++;
			break;
		case 'l':
			*(int*) ((char*) base + 0x10161d4 +
				 *(int*) ((char*) base + 0x10162d4) * 4) = 0x1c70;
			*(int*) ((char*) base + 0x10162d4) += 1;
			i++;
			break;
		case 'T':
			if (buf[i - 1] == '%') {
				sprintf(tmp, str_i_c, 0x3e8, 0x11);
				memmove(buf + i - 1 + strlen(tmp), buf + i + 1,
					strlen(buf) - i + 1);
				strcpy(buf + i - 1, tmp);
			}
			i++;
			break;
		case 'w':
			res = io_SelectDelimitedString(g_14a7bb0[0], 1, 8);
			strcpy(tmp, (char*) res);
			k = strlen(buf) - i + 1;
			goto wtail;
		case 'i':
			if (buf[i + 1] == 'i' || buf[i + 1] == 'c' ||
			    buf[i + 1] == 'b' || buf[i + 1] == 'a' ||
			    buf[i + 1] == 'n' || buf[i + 1] == 't') {
				if (*(int*) ((char*) base + 0x10162d4) > 0x40) {
					ReportClientMessage(str_io_Text_too_many_icons_before_redraw);
					i += 2;
					break;
				}
				*(int*) ((char*) base + 0x10161d4 +
					 *(int*) ((char*) base + 0x10162d4) * 4) = -1;
				if (buf[i + 1] == 'a') {
					if (*(int*) ((char*) (d2_CurrentWindowId * 0x3cc) + 0x10161cc) == 0x53 ||
					    *(int*) ((char*) (d2_CurrentWindowId * 0x3cc) + 0x10161cc) == 0x55) {
						*(int*) ((char*) base + 0x10161d4 +
							 *(int*) ((char*) base + 0x10162d4) * 4) = -1;
					} else {
						*(int*) ((char*) base + 0x10161d4 +
							 *(int*) ((char*) base + 0x10162d4) * 4) = -1;
					}
				} else if (buf[i + 1] == 'n') {
					if (*(int*) ((char*) (d2_CurrentWindowId * 0x3cc) + 0x10161cc) == 0x53 ||
					    *(int*) ((char*) (d2_CurrentWindowId * 0x3cc) + 0x10161cc) == 0x55) {
						*(int*) ((char*) base + 0x10161d4 +
							 *(int*) ((char*) base + 0x10162d4) * 4) = -1;
					} else {
						*(int*) ((char*) base + 0x10161d4 +
							 *(int*) ((char*) base + 0x10162d4) * 4) = -1;
					}
				} else if (buf[i + 1] == 't') {
					if (*(int*) ((char*) (d2_CurrentWindowId * 0x3cc) + 0x10161cc) == 0x53 ||
					    *(int*) ((char*) (d2_CurrentWindowId * 0x3cc) + 0x10161cc) == 0x55) {
						*(int*) ((char*) base + 0x10161d4 +
							 *(int*) ((char*) base + 0x10162d4) * 4) = 2;
					} else {
						*(int*) ((char*) base + 0x10161d4 +
							 *(int*) ((char*) base + 0x10162d4) * 4) = 5;
					}
				} else {
					*(int*) ((char*) base + 0x10161d4 +
						 *(int*) ((char*) base + 0x10162d4) * 4) = 2;
				}
				*(int*) ((char*) base + 0x10162d4) += 1;
				i += 2;
				break;
			}
			if (r != -1) {
				_ltoa(r, numbuf, 10);
				strcpy(num, "%0");
				strcat(num, numbuf);
				strcat(num, "i");
				flag = 2;
				sprintf(tmp, num, 0x3e7);
				res = strlen(tmp) / 3 + strlen(tmp);
				{
					char** pp = &p;
					*pp = num + res;
				}
				e = strlen(tmp) - 1;
				k = -1;
				while (e >= 0) {
					*p = tmp[e];
					p--;
					if (e != 0 && k > 0 && (k + 1) % 3 == 0) {
						*p = '.';
						p--;
					}
					k++;
					e--;
				}
				num[res] = 0;
				memmove(buf + i - 3 + strlen(num), buf + i,
					strlen(buf) - i + 1);
				memcpy(buf + i - 2, num, strlen(num));
			} else {
				sprintf(num, "%i", 0x3e7);
				flag = 2;
				res = (strlen(num) - 2) / 3 + strlen(num);
				p = tmp + res;
				k = -1;
				e = strlen(num);
				while (e >= 0) {
					*p = num[e];
					p--;
					if (e != 0 && k > 0 && (k + 1) % 3 == 0) {
						*p = '.';
						p--;
					}
					k++;
					e--;
				}
				tmp[res] = 0;
				k = strlen(buf) - i + 1;
			wtail:
				memmove(buf + i - 1 + strlen(tmp), buf + i + 1, k);
				memcpy(buf + i - 1, tmp, strlen(tmp));
			}
			break;
		case 'I':
			if (r != -1) {
				sprintf(num, str_0_ii_2, r);
				sprintf(tmp, num, 0x270f);
				memmove(buf + i - 3 + strlen(tmp), buf + i,
					strlen(buf) - i + 1);
				memcpy(buf + i - 2, tmp, strlen(tmp));
			} else {
				sprintf(tmp, "%i", 0x270f);
				memmove(buf + i - 1 + strlen(tmp), buf + i + 1,
					strlen(buf) - i + 1);
				strcpy(buf + i - 1, tmp);
			}
			break;
		case 'm':
			c = buf[i + 1];
			i++;
			if (c == 't') {
				*(int*) ((char*) base + 0x10161d4 +
					 *(int*) ((char*) base + 0x10162d4) * 4) = 0x1c70;
				*(int*) ((char*) base + 0x10162d4) += 1;
				*(int*) ((char*) base + 0x10161d4 +
					 *(int*) ((char*) base + 0x10162d4) * 4) = 0x1c70;
				*(int*) ((char*) base + 0x10162d4) += 1;
				i++;
			} else if (c == 'b') {
				*(int*) ((char*) base + 0x10161d4 +
					 *(int*) ((char*) base + 0x10162d4) * 4) = -1;
				*(int*) ((char*) base + 0x10162d4) += 1;
				i++;
			} else {
				*(int*) ((char*) base + 0x10161d4 +
					 *(int*) ((char*) base + 0x10162d4) * 4) = -1;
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
			p = *(char**) ((char*) base + 0x1015f7c);
			if (strlen(p) + strlen(buf) < 0x17cf) {
				strncpy(p, buf, i);
				*(short*) (p + strlen(p)) =
					*(short*) str_space_lit;
				*(int*) ((char*) base + 0x10161b8) = 2;
			}
			memmove(buf, buf + i + 2, strlen(buf) - i);
			buf[strlen(buf) - i] = 0;
			d2_SetForm(r, e);
			if (e != -1) {
				i += 2;
			} else {
				i++;
			}
			break;
		case 'u':
			k = (r != -1) ? 2 : 1;
			e = i - k;
			state = 1;
			memmove(buf + e, buf + i + 1, strlen(buf) - i);
			i = e - 1;
			break;
		case 'U':
			k = (r != -1) ? 2 : 1;
			e = i - k;
			memmove(buf + e, buf + i + 1, strlen(buf) - i);
			state = 2;
			i = e - 1;
			break;
		case 'b':
			k = (r != -1) ? 2 : 1;
			e = i - k;
			if (buf[e] != '%') {
				break;
			}
			state = 3;
			memmove(buf + e, buf + i + 1, strlen(buf) - i);
			i = e - 1;
			break;
		case 'B':
			k = (r != -1) ? 2 : 1;
			e = i - k;
			if (buf[e] != '%') {
				break;
			}
			state = 4;
			memmove(buf + e, buf + i + 1, strlen(buf) - i);
			i = e - 1;
			break;
		case 'e':
			state = 5;
			goto join;
		case 'E':
			state = 6;
		join:
			c = buf[i + 1];
			k = (r != -1) ? 2 : 1;
			e = i - k;
			if (c == 0x20) {
				memmove(buf + e, buf + i + 1, strlen(buf) + 2 - i);
			} else {
				memmove(buf + e, buf + i + 2, strlen(buf) + 2 - i);
			}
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
			*(int*) (tmp + 4) = g_6a2394;
			*(int*) (tmp + 8) = g_6a2398;
			*(int*) tmp = str_Spielername;
			memmove(buf + i + strlen(tmp) - 4, buf + i,
				strlen(buf) + 2 - i);
			memcpy(buf + i - 3, tmp, strlen(tmp));
			break;
		case 'a':
			if (buf[i - 1] == '%') {
				sprintf(tmp, str_i_c, 4, 0x14);
				memmove(buf + i - 1 + strlen(tmp), buf + i + 1,
					strlen(buf) - i + 1);
			} else {
				sprintf(tmp, str_c, 0x14);
				memmove(buf + i - 1 + strlen(tmp), buf + i + 1,
					strlen(buf) - i + 1);
			}
			memcpy(buf + i - 1, tmp, strlen(tmp));
			break;
		case 'r':
			memset(tab78, 0, 0x20);
			e = 0;
			k = buf[i + 1] - '1';
			if (k >= 0 && k <= 9) {
				e = k + 9;
			}
			k = i + 3;
			while (1) {
				if (crt_MbCurMax > 1) {
					res = __isctype(buf[k], 4);
				} else {
					res = ((unsigned char*)
					       crt_CtypeTablePtr)[buf[k] * 2] & 4;
				}
				if (res == 0) {
					break;
				}
				k++;
			}
			strncpy((char*) tab78, buf + i + 3, k - i - 4);
			res = atoi((char*) tab78);
			for (j = id; j < txt_EntryCount; j++) {
				if (txt_EntryVariantKinds[j] == e) {
					break;
				}
			}
			if (j >= txt_EntryCount) {
				ReportClientMessage(str_io_Text_Missing_Random_Text_e_g_r1);
				break;
			}
			res = gm_RandomMod(res) & 0xffff;
			p = txt_TextEntries[res + j];
			if (p == 0) {
				break;
			}
			memmove(buf + strlen(p) + (i - k) - 5, buf + i,
				strlen(buf) - (i - k) + 5);
			strcpy(buf + i - 1, p);
			break;
		case 'D':
			gm_PackGameTime(st.dt, rec58);
			res = gm_GetSeasonFromDate(rec58, *(short*) (rec58 + 2));
			sprintf(tmp, str_s_i, g_14a5450[res]);
			memmove(buf + i - 2 + strlen(tmp), buf + i, strlen(buf) + 2 - i);
			memcpy(buf + i - 1, tmp, strlen(tmp));
			break;
		case 'G':
			e = (*(unsigned char*) rec & 0xff) * 7;
			i++;
			e = e * 2 + 0x48e;
			if (e > 0x4800) {
				p = (char*) e;
			} else {
				(*(int*) (num + 0xc)) = txt_EntryVariantKinds[e];
				p = txt_TextEntries[e];
			}
			if (r != -1) {
				p = (char*) io_SelectDelimitedString(p, r, 4);
				i--;
			}
			if (p == 0) {
				p = txt_TextEntries[e];
			}
			if (rec[5] != 0) {
				sprintf(s98, str_s_s_3, p, rec + 5);
			} else {
				strcpy(s98, p);
			}
			if (state == 0) {
				if (strlen(s98) + i > 0x17cb) {
					return -1;
				}
				if (r == -1) {
					memmove(buf + i - 2 + strlen(s98), buf + i,
						strlen(buf) + 2 - i);
				}
				if (r != -1) {
					memmove(buf + i - 3 + strlen(s98), buf + i,
						strlen(buf) + 2 - i);
				}
				memcpy(buf + i - 2, s98, strlen(s98));
				i -= 2;
				break;
			}
			if (state == 1 || state == 2) {
				sprintf(tmp, str_s_s,
					io_SelectDelimitedString(io_DirectivePrefixU[(*(int*) (num + 0xc))], r, 4),
					s98);
				if (main_GetLanguage() == 0 && state == 2) {
					tmp[0] = toupper((unsigned char) tmp[0]);
				}
			} else if (state == 3 || state == 4) {
				sprintf(tmp, str_s_s,
					io_SelectDelimitedString(io_DirectivePrefixB[(*(int*) (num + 0xc))], r, 4),
					s98);
				if (main_GetLanguage() == 0 && state == 4) {
					tmp[0] = toupper((unsigned char) tmp[0]);
				}
			} else {
				sprintf(tmp, str_s_s,
					io_SelectDelimitedString(io_DirectivePrefixE[(*(int*) (num + 0xc))], r, 4),
					s98);
				if (main_GetLanguage() == 0 && state == 6) {
					tmp[0] = toupper((unsigned char) tmp[0]);
				}
			}
			if (strlen(tmp) + i > 0x17cb) {
				return -1;
			}
			if (r == -1) {
				memmove(buf + i - 2 + strlen(tmp), buf + i,
					strlen(buf) + 2 - i);
			} else {
				memmove(buf + i - 3 + strlen(tmp), buf + i,
					strlen(buf) + 2 - i);
			}
			memcpy(buf + i - 2, tmp, strlen(tmp));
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
	p = *(char**) ((char*) (d2_CurrentWindowId * 0x3cc) + 0x1015f7c);
	if (strlen(p) + strlen(buf) > 0x17cf) {
		return -1;
	}
	strcat(p, buf);
	*(int*) ((char*) (d2_CurrentWindowId * 0x3cc) + 0x10161b8) = 2;
	return 0;
}
