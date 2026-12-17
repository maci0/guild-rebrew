/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/vfs/txt_text_entries.h"
/* clang-format on */
extern char gm_CityDisplayNames[];

int sprintf(char*, const char*, ...);
int io_FormatTextBuffer(char*, char*, ...);
int atoi(void*);

typedef struct Parts {
	char a;
	char b;
	short year;
	int extra[2];
} Parts;

/*
 * Native frame is 0x17f8, but bytes -0x24..-0x1d are never read, written or
 * addressed by any instruction and no spill, fill or copy window lands there.
 * With evidenced locals only the frame is 0x17f0, so the 8-byte gap is
 * unreachable from C without inventing dead members; it is left unreproduced.
 */

/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
__inline static void fill0(char* d, int n)
{
	char* dd;
	int nn;

	nn = n;
	dd = d;
	/* clang-format off */
	__asm {
		mov edi, dd
		mov ebx, nn
		xor eax, eax
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short L1
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	L1:
		add ecx, ebx
		rep stosb
	}
	/* clang-format on */
}

/* block-copy prelude, see archived docs/codegen-walls.md section 6b */
__inline static void copy0(char* d, char* s, int n)
{
	char* dd;
	char* sp_;
	int nn;

	nn = n;
	sp_ = s;
	dd = d;
	/* clang-format off */
	__asm {
		mov edi, dd
		mov esi, sp_
		mov ebx, nn
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short L2
		rep movsb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep movsd
	L2:
		add ecx, ebx
		rep movsb
	}
	/* clang-format on */
}

/* ADDRESS: GOLDTL 0x004b3010 */
/* ADDRESS: GOLDDETL 0x004a1330 */
int hst_ParseDate(int key, int flags, int* out, char* text)
{
#if defined(REBREW_GOLDDETL)
#define hst_CommandlineErrorFlag (*(int*) 0xff7ce0)
#define hst_HistoryTextBase (*(int*) 0x62a2f0)
#define gm_CityDisplayNames ((char*) 0x810120)
#define HST_DATE_DIAGNOSTIC 0x62b1d4
#define HST_DATE_FORMAT_YEAR 0x62b1cc
#define HST_DATE_FORMAT_MONTH 0x62b1c0
#define HST_DATE_FORMAT_DAY 0x62b1b0
#define HST_DATE_CACHE_ADDRESS 0xfaf6e0
#else
#define HST_DATE_DIAGNOSTIC 0x680b84
#define HST_DATE_FORMAT_YEAR 0x680b7c
#define HST_DATE_FORMAT_MONTH 0x680b70
#define HST_DATE_FORMAT_DAY 0x680b60
#define HST_DATE_CACHE_ADDRESS offset hst_EventHistoryFlags
#endif
	char buf[0x17d0];
	Parts parts;
	int mode;
	unsigned char tmp[0x10];
	char* src;
	int val;

#define a parts.a
#define b parts.b
#define c parts.year

	mode = 0;
	do {
		if (hst_CommandlineErrorFlag == 0) {
			break;
		}
		if (hst_HistoryTextBase == -1) {
			break;
		}
		fill0(buf, 0x17d0);
		fill0((char*) tmp, 0x10);
		if (key < 0x4800) {
			src = txt_TextEntries[key];
			if (src == 0) {
				return 0;
			}
			if (strlen(src) > 0x17c0) {
				break;
			}
			strncpy(buf, src, 0x17c0);
		}
		else {
			strcpy(buf, (char*) key);
		}
		if (strlen(buf) == 0xa) {
			copy0((char*) tmp, buf, 2);
			a = atoi(tmp);
			copy0((char*) tmp, buf + 3, 2);
			b = atoi(tmp);
			copy0((char*) tmp, buf + 6, 4);
			c = atoi(tmp);
			val = atoi(tmp);
			if (a == 0) {
				a = 1;
				mode = 1;
			}
			if (b == 0) {
				b = 1;
				mode = 2;
			}
			*out = val - 0x578;
			if ((flags & 4) != 0) {
				int n6;
				char* s6;

				n6 = strlen(buf);
				s6 = buf;
				/* clang-format off */
			__asm {
				mov edi, text
				mov esi, s6
				mov ebx, n6
				lea ecx, [edi+edi*2]
				and ecx, 3
				sub ebx, ecx
				jle short Lc4
				rep movsb
				mov ecx, ebx
				and ebx, 3
				shr ecx, 2
				rep movsd
			Lc4:
				add ecx, ebx
				rep movsb
			}
				/* clang-format on */
			}
			else if ((flags & 2) != 0) {
				switch (mode) {
				case 2:
					io_FormatTextBuffer(
						text,
						(char*) HST_DATE_FORMAT_YEAR,
						gm_CityDisplayNames + gm_ActiveTownIndex * 0x2f4,
						c
					);
					break;
				case 1:
					io_FormatTextBuffer(
						text,
						(char*) HST_DATE_FORMAT_MONTH,
						gm_CityDisplayNames + gm_ActiveTownIndex * 0x2f4,
						b + 0x4f,
						c
					);
					break;
				case 0:
					io_FormatTextBuffer(
						text,
						(char*) HST_DATE_FORMAT_DAY,
						gm_CityDisplayNames + gm_ActiveTownIndex * 0x2f4,
						a,
						b + 0x4f,
						c
					);
					break;
				}
			}
			if ((flags & 1) != 0) {
				int n7;
				char* s8;

				n7 = 0x10;
				/* clang-format off */
			__asm {
				mov edi, HST_DATE_CACHE_ADDRESS
				mov ebx, n7
				xor eax, eax
				lea ecx, [edi+edi*2]
				and ecx, 3
				sub ebx, ecx
				jle short Lf5
				rep stosb
				mov ecx, ebx
				and ebx, 3
				shr ecx, 2
				rep stosd
			Lf5:
				add ecx, ebx
				rep stosb
			}
				/* clang-format on */
				n7 = 0xa;
				s8 = buf;
				/* clang-format off */
			__asm {
				mov edi, HST_DATE_CACHE_ADDRESS
				mov esi, s8
				mov ebx, n7
				lea ecx, [edi+edi*2]
				and ecx, 3
				sub ebx, ecx
				jle short Lc6
				rep movsb
				mov ecx, ebx
				and ebx, 3
				shr ecx, 2
				rep movsd
			Lc6:
				add ecx, ebx
				rep movsb
			}
				/* clang-format on */
			}
			return 1;
		}
		sprintf(buf, (char*) HST_DATE_DIAGNOSTIC, key - hst_HistoryTextBase);
	} while (0);
	return 0;
#undef HST_DATE_DIAGNOSTIC
#undef HST_DATE_FORMAT_YEAR
#undef HST_DATE_FORMAT_MONTH
#undef HST_DATE_FORMAT_DAY
#undef HST_DATE_CACHE_ADDRESS
#undef c
#if defined(REBREW_GOLDDETL)
#undef hst_CommandlineErrorFlag
#undef hst_HistoryTextBase
#undef gm_ActiveTownIndex
#undef gm_CityDisplayNames
#endif
}
#if !defined(REBREW_GOLDDETL)
unsigned char _dpad_868080[5120];
#endif
