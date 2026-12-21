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
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (dd);
		int fill_len_ = (int) (nn);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: zero (or, for the value variant, fill with the low byte of
	 * eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
	 * dwords, then the tail. Inputs: edi destination, ebx byte count. Clobbers
	 * eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees used.
	 * Asm because the original likely used an inline asm fill macro, and no
	 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, dd          ; edi = destination
		mov ebx, nn          ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L1         ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	L1:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
	/* clang-format on */
#endif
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
#ifdef NOASM
	{
		char* copy_dst_ = (char*) (dd);
		const char* copy_src_ = (const char*) (sp_);
		int copy_len_ = (int) (nn);

		while (copy_len_-- > 0) {
			*copy_dst_++ = *copy_src_++;
		}
	}
#else
	/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
	 * destination boundary, then dwords, then the tail. Inputs: edi
	 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and edi;
	 * the compiler saves the ebx, esi and edi it sees used. Asm because the
	 * original likely used an inline asm copy macro, and no MSVC 6 memcpy
	 * spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, dd          ; edi = destination
		mov esi, sp_         ; esi = source
		mov ebx, nn          ; ebx = byte count
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L2         ; too short for the aligned path: do it all bytewise
		rep movsb            ; copy one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep movsd            ; copy four bytes at a time
	L2:
		add ecx, ebx         ; ecx = remaining bytes
		rep movsb            ; copy one byte at a time
	}
	/* clang-format on */
#endif
}

/* ADDRESS: GOLD 0x004b2ed0 */
/* ADDRESS: GOLDTL 0x004b3010 */
/* ADDRESS: GOLDDETL 0x004a1330 */
/* ADDRESS: GOLDDE 0x004b2ed0 */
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
#define HST_DATE_CACHE_PTR ((char*) 0xfaf6e0)
#elif defined(REBREW_GOLD)
#define HST_DATE_DIAGNOSTIC 0x601f1c
#define HST_DATE_FORMAT_YEAR 0x601f14
#define HST_DATE_FORMAT_MONTH 0x601f08
#define HST_DATE_FORMAT_DAY 0x601ef8
#define HST_DATE_CACHE_ADDRESS offset hst_EventHistoryFlags
#define HST_DATE_CACHE_PTR ((char*) &hst_EventHistoryFlags)
#else
#define HST_DATE_DIAGNOSTIC 0x680b84
#define HST_DATE_FORMAT_YEAR 0x680b7c
#define HST_DATE_FORMAT_MONTH 0x680b70
#define HST_DATE_FORMAT_DAY 0x680b60
#define HST_DATE_CACHE_ADDRESS offset hst_EventHistoryFlags
#define HST_DATE_CACHE_PTR ((char*) &hst_EventHistoryFlags)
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
#ifdef NOASM
				{
					char* copy_dst_ = (char*) (text);
					const char* copy_src_ = (const char*) (s6);
					int copy_len_ = (int) (n6);

					while (copy_len_-- > 0) {
						*copy_dst_++ = *copy_src_++;
					}
				}
#else
				/* Block copy: copy ebx bytes from esi to edi: bytewise up to a
			 * 4-byte destination boundary, then dwords, then the tail. Inputs:
			 * edi destination, esi source, ebx byte count. Clobbers ebx, ecx,
			 * esi and edi; the compiler saves the ebx, esi and edi it sees
			 * used. Asm because the original likely used an inline asm copy
			 * macro, and no MSVC 6 memcpy spelling emits this sequence
			 * (docs/handwritten-asm.md). */
				/* clang-format off */
			__asm {
				mov edi, text        ; edi = destination
				mov esi, s6          ; esi = source
				mov ebx, n6          ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short Lc4        ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			Lc4:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
			/* clang-format on */
#endif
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
#ifdef NOASM
				{
					char* fill_dst_ = HST_DATE_CACHE_PTR;
					int fill_len_ = (int) (n7);

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill: zero (or, for the value variant, fill with the low
			 * byte of eax) the ebx bytes at edi: bytewise up to a 4-byte
			 * boundary, then dwords, then the tail. Inputs: edi destination,
			 * ebx byte count. Clobbers eax, ebx, ecx and edi; the compiler
			 * saves the ebx and edi it sees used. Asm because the original
			 * likely used an inline asm fill macro, and no MSVC 6 memset
			 * spelling emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
			__asm {
				mov edi, HST_DATE_CACHE_ADDRESS ; edi = destination
				mov ebx, n7                     ; ebx = byte count
				xor eax, eax                    ; fill value 0
				lea ecx, [edi+edi*2]            ; ecx = 3 * destination
				and ecx, 3                      ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx                    ; bytes left after the head
				jle short Lf5                   ; too short for the aligned path: do it all bytewise
				rep stosb                       ; fill one byte at a time
				mov ecx, ebx                    ; ecx = bytes after the head
				and ebx, 3                      ; ebx = tail bytes
				shr ecx, 2                      ; ecx = whole dwords
				rep stosd                       ; fill four bytes at a time
			Lf5:
				add ecx, ebx                    ; ecx = remaining bytes
				rep stosb                       ; fill one byte at a time
			}
			/* clang-format on */
#endif
				n7 = 0xa;
				s8 = buf;
#ifdef NOASM
				{
					char* copy_dst_ = HST_DATE_CACHE_PTR;
					const char* copy_src_ = (const char*) (s8);
					int copy_len_ = (int) (n7);

					while (copy_len_-- > 0) {
						*copy_dst_++ = *copy_src_++;
					}
				}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a
			 * 4-byte destination boundary, then dwords, then the tail. Inputs:
			 * edi destination, esi source, ebx byte count. Clobbers ebx, ecx,
			 * esi and edi; the compiler saves the ebx, esi and edi it sees
			 * used. Asm because the original likely used an inline asm copy
			 * macro, and no MSVC 6 memcpy spelling emits this sequence
			 * (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, HST_DATE_CACHE_ADDRESS ; edi = destination
				mov esi, s8                     ; esi = source
				mov ebx, n7                     ; ebx = byte count
				lea ecx, [edi+edi*2]            ; ecx = 3 * destination
				and ecx, 3                      ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx                    ; bytes left after the head
				jle short Lc6                   ; too short for the aligned path: do it all bytewise
				rep movsb                       ; copy one byte at a time
				mov ecx, ebx                    ; ecx = bytes after the head
				and ebx, 3                      ; ebx = tail bytes
				shr ecx, 2                      ; ecx = whole dwords
				rep movsd                       ; copy four bytes at a time
			Lc6:
				add ecx, ebx                    ; ecx = remaining bytes
				rep movsb                       ; copy one byte at a time
			}
			/* clang-format on */
#endif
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
#undef HST_DATE_CACHE_PTR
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
