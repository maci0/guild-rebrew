/* clang-format off */
#include <stdio.h>
#include <string.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/Units/vfs/txt_text_entries.h"
/* clang-format on */

/* Inline assembly takes the address of a complete type only. */
extern char hst_EventHistoryFlags[16];
extern char gm_CityDisplayNames[];
extern unsigned char hst_HistoryTextActive;
extern char* d2_CurrentWindow;

#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/gold_window.h"
#define SCROLL_TOP(w) (*(int*) ((char*) (w) + 0x248))
#define SCROLL_KIND(w) (*((char*) (w) + 0x260))
#define SCROLL_STEP(w) (*(int*) ((char*) (w) + 0x264))
#else
extern Win_1015f40 d2_Windows[0x60];
#define SCROLL_TOP(w) (*(int*) &((D2_WIN*) (w))->pad3c[0x21c])
#define SCROLL_KIND(w) (((D2_WIN*) (w))->pad3c[0x234])
#define SCROLL_STEP(w) (*(int*) &((D2_WIN*) (w))->pad3c[0x238])
#endif

typedef struct Parts {
	char a;
	char b;
	short year;
	int extra[2];
} Parts;

int hst_ParseText_Fake_2nd_Pass(int, int);
int io_FormatTextBuffer(void*, const char*, ...);
int atoi(void*);
void d2_SetOverlayAnimation(int, int);
int d2_SetForm(int k, int i);
int io_AppendText(char*, ...);
int main_RunFrameLoop(void*, int);

/* ADDRESS: GOLDTL 0x004b2dd0 */
/* ADDRESS: GOLDDETL 0x004a10f0 */
/* ADDRESS: GOLDDE 0x004b2c90 */
int hst_ParseTextPasses(int output_text, int cursor, int parse_commandline)
{
	if (hst_ParseText_Fake_1st_Pass((char*) output_text, cursor + 1) == 0) {
		return 0;
	}
	cursor += 2;
	if (hst_ParseText_Fake_2nd_Pass(output_text, cursor) == 0) {
		return 0;
	}
	if (parse_commandline != 0) {
		hst_ParseCommandline_2nd_Pass(cursor);
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x004b2e20 */
/* ADDRESS: GOLD 0x004b2ce0 */
/* ADDRESS: GOLDDETL 0x004a1140 */
/* ADDRESS: GOLDDE 0x004b2ce0 */
void hst_ParseText_Real(int out, int src)
{
	char buf[0x17d0];
	char msg[0x100];
	char* open;
	char* hash;
	char* scan;
	char* p;
	char c;
	void* fill_dst;
	int fill_size;

	open = 0;
	hash = 0;
	if (hst_CommandlineErrorFlag == 0) {
		return;
	}
	fill_size = sizeof(buf);
	fill_dst = buf;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (fill_dst);
		int fill_len_ = (int) (fill_size);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, fill_dst     ; edi = destination
		mov ebx, fill_size    ; ebx = byte count
		xor eax, eax          ; fill value 0
		lea ecx, [edi+edi*2]  ; ecx = 3 * destination
		and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx          ; bytes left after the head
		jle short L4b2e20fill ; too short for the aligned path: do it all bytewise
		rep stosb             ; fill one byte at a time
		mov ecx, ebx          ; ecx = bytes after the head
		and ebx, 3            ; ebx = tail bytes
		shr ecx, 2            ; ecx = whole dwords
		rep stosd             ; fill four bytes at a time
	L4b2e20fill:
		add ecx, ebx          ; ecx = remaining bytes
		rep stosb             ; fill one byte at a time
	}
	/* clang-format on */
#endif
	if (src < 0x4800) {
		p = *(char**) (src * 4 + (int) &txt_TextEntries);
		if (p == 0) {
			return;
		}
		if (strlen(p) > 0x17c0) {
			return;
		}
		strncpy(buf, p, 0x17c0);
	}
	else {
		strcpy(buf, (char*) src);
	}
	scan = buf;
	while (*scan) {
		c = *scan;
		if (c == '[') {
			if (open != 0) {
				sprintf(msg, "hst_ParseText_Real() failed: Syntax Error in Label %i", src - hst_HistoryTextBase);
				return;
			}
			open = scan;
			scan++;
		}
		else if (c == '#') {
			if (open == 0 || hash != 0) {
				sprintf(msg, "hst_ParseText_Real() failed: Syntax Error in Label %i", src - hst_HistoryTextBase);
				return;
			}
			hash = scan;
			scan++;
		}
		else if (c == ']') {
			if (open == 0 || hash == 0) {
				sprintf(msg, "hst_ParseText_Real() failed: Syntax Error in Label %i", src - hst_HistoryTextBase);
				return;
			}
			memmove(hash, scan + 1, strlen(scan + 1) + 1);
			memmove(open, open + 1, strlen(open + 1) + 1);
			scan = hash - 1;
			hash = 0;
			open = 0;
		}
		else {
			scan++;
		}
	}
	if (open != 0) {
		return;
	}
	if (hash != 0) {
		return;
	}
	io_FormatTextBuffer((void*) out, (const char*) &str_fmt_s, buf);
}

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
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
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
	/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination boundary,
	 * then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the compiler saves the ebx, esi
	 * and edi it sees used. Asm because the original likely used an inline asm copy macro, and no
	 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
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
#define HST_DATE_CACHE_ADDRESS offset hst_EventHistoryFlags
#define HST_DATE_CACHE_PTR ((char*) &hst_EventHistoryFlags)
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
				/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
				 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the
				 * compiler saves the ebx, esi and edi it sees used. Asm because the original likely
				 * used an inline asm copy macro, and no MSVC 6 memcpy spelling emits this sequence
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
					io_FormatTextBuffer(text, "%s, %i", gm_CityDisplayNames + gm_ActiveTownIndex * 0x2f4, c);
					break;
				case 1:
					io_FormatTextBuffer(
						text,
						"%s, %s %i",
						gm_CityDisplayNames + gm_ActiveTownIndex * 0x2f4,
						b + 0x4f,
						c
					);
					break;
				case 0:
					io_FormatTextBuffer(
						text,
						"%s, %i %s %i",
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
				/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
				 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
				 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because
				 * the original likely used an inline asm fill macro, and no MSVC 6 memset spelling
				 * emits this sequence (docs/handwritten-asm.md). */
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
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the compiler
			 * saves the ebx, esi and edi it sees used. Asm because the original likely used an
			 * inline asm copy macro, and no MSVC 6 memcpy spelling emits this sequence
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
		sprintf(buf, "hst_ParseDate() failed: Label %i is not a <<DATE>> ", key - hst_HistoryTextBase);
	} while (0);
	return 0;
#undef HST_DATE_CACHE_ADDRESS
#undef HST_DATE_CACHE_PTR
#undef a
#undef b
#undef c
}

/* ADDRESS: GOLD 0x004b3280 */
/* ADDRESS: GOLDTL 0x004b33c0 */
/* ADDRESS: GOLDDETL 0x004a16e0 */
/* ADDRESS: GOLDDE 0x004b3280 */
int hst_ReadDueText(int date_text, char* textOut)
{
	int result;
	int parsed_date[4];
	int diff;

	do {
		if (hst_HistoryTextActive == 0) {
			goto inactive;
		}
		if (((int (*)(int pos, int flags, int* out, int date_text))
				 hst_ParseDate)(hst_HistoryTextCursor, 3, parsed_date, date_text) == 0) {
			goto parse_err;
		}
#if defined(REBREW_GOLD)
		diff = gm_CurrentYear - parsed_date[0];
#else
		diff = gm_GameTime.a - parsed_date[0];
#endif
		if (diff == 1) {
			result = 1;
			hst_ParseText_Real((int) textOut, hst_HistoryTextCursor + 1);
		}
		else {
			if (diff <= 1) {
				result = 2;
				continue;
			}
			result = 0;
		}
		if (diff == 1 && *textOut == 0) {
			result = 6;
		}
		hst_HistoryTextCursor += 3;
		if (hst_HistoryTextSize < hst_HistoryTextCursor) {
			hst_HistoryTextActive = 0;
		}
	} while (result == 0 || result == 6);
	return result;
inactive:
	return 3;
parse_err:
	hst_HistoryTextActive = 0;
	return 4;
}

/* ADDRESS: GOLDTL 0x004b3490 */
/* ADDRESS: GOLD 0x004b3350 */
/* ADDRESS: GOLDDE 0x004b3350 */
/* ADDRESS: GOLDDETL 0x004a17b0 */
void hst_ShowDueTextScroll(void)
{
	char text[0x1fb8];
	char name[0x100];
	int h;
	int w;

	{
		char* p;
		int len;

		len = sizeof(name);
		p = name;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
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
	{
		char* p;
		int len;

		len = sizeof(text);
		p = text;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L2         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L2:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	if (hst_ReadDueText((int) name, text) != 1) {
		return;
	}
	h = d2_CreateScrollPerga();
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(h, 1);
	w = d2_CurrentWindowId;
	d2_SetForm(h, 2);
	io_AppendText((char*) (0x10b0));
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
	SCROLL_STEP(&d2_Windows[w]) = 0x18;
	d2_SetForm(h, 1);
	io_AppendText((char*) ((int) "$C%s"), text);
	d2_SetForm(h, 3);
	io_AppendText((char*) ((int) "$C$Z$[%s$]"), name);
	d2_DialogButtonAction = -1;
	do {
		d2_UpdateScrollPerga();
		if (d2_DialogButtonAction == D2_ACTION_CONFIRM) {
			{
				char* p;
				int len;

				len = sizeof(text);
				p = text;
				/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
				{
					char* fill_dst_ = (char*) (p);
					int fill_len_ = (int) (len);

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
				 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
				 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because
				 * the original likely used an inline asm fill macro, and no MSVC 6 memset spelling
				 * emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, p           ; edi = destination
					mov ebx, len         ; ebx = byte count
					xor eax, eax         ; fill value 0
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L3         ; too short for the aligned path: do it all bytewise
					rep stosb            ; fill one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep stosd            ; fill four bytes at a time
				L3:
					add ecx, ebx         ; ecx = remaining bytes
					rep stosb            ; fill one byte at a time
				}
				/* clang-format on */
#endif
			}
			{
				char* p;
				int len;

				len = sizeof(name);
				p = name;
				/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
				{
					char* fill_dst_ = (char*) (p);
					int fill_len_ = (int) (len);

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
				 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
				 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because
				 * the original likely used an inline asm fill macro, and no MSVC 6 memset spelling
				 * emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, p           ; edi = destination
					mov ebx, len         ; ebx = byte count
					xor eax, eax         ; fill value 0
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L4         ; too short for the aligned path: do it all bytewise
					rep stosb            ; fill one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep stosd            ; fill four bytes at a time
				L4:
					add ecx, ebx         ; ecx = remaining bytes
					rep stosb            ; fill one byte at a time
				}
				/* clang-format on */
#endif
			}
			if (hst_ReadDueText((int) name, text) != 1) {
				d2_DialogCloseRequested = 1;
			}
			else {
				d2_SetForm(h, 2);
				io_AppendText((char*) (0x10b0));
				d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
				SCROLL_STEP(&d2_Windows[w]) = 0x18;
				d2_SetForm(h, 1);
				io_AppendText((char*) ((int) "$C%s"), text);
				SCROLL_TOP(d2_CurrentWindow) = 0;
				SCROLL_KIND(d2_CurrentWindow) = 2;
				d2_SetForm(h, 3);
				io_AppendText((char*) ((int) "$C$Z$[%s$]"), name);
			}
		}
	} while (main_RunFrameLoop(hst_ShowDueTextScroll, 0x66087) != 0);
	d2_DestroyScrollPerga();
}

#if defined(REBREW_GOLD)
#define gm_GameTime (*(pos14_7f4c00*) &gm_CurrentYear)
#endif

/* ADDRESS: GOLDTL 0x004b3720 */
/* ADDRESS: GOLDDETL 0x004a1a40 */
/* ADDRESS: GOLDDE 0x004b35e0 */
int hst_ReadNextChronicleEntry(char* text, char* outputText, int parse_commandline)
{
	int pos;
	int result = 0;
	int diff;
	int slot[4];
	unsigned char active;

	pos = hst_HistoryTextCursor;
	do {
		active = hst_HistoryTextActive;
		if (active != 0 && hst_ParseDate(pos, 3, slot, text)) {
			diff = gm_GameTime.a - slot[0];
			if (diff == 1) {
				result = 1;
			}
			else if (diff <= 1) {
				result = 2;
				break;
			}
			else {
				result = 0;
			}
			if (diff == 1) {
				pos = hst_ParseTextPasses((int) outputText, hst_HistoryTextCursor, parse_commandline);
				if (pos == 0) {
					result = 5;
				}
			}
			if (result == 1 && *outputText == 0) {
				result = 6;
			}
			pos = hst_HistoryTextCursor + 3;
			hst_HistoryTextCursor = pos;
			if (hst_HistoryTextSize < pos) {
				hst_HistoryTextActive = 0;
			}
		}
		else if (active == 0) {
			return 3;
		}
		else {
			hst_HistoryTextActive = 0;
			return 4;
		}
	} while (result == 0 || result == 6 || result == 5);
	return result;
}

#if defined(REBREW_GOLD)
#undef gm_GameTime
#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004b3810 */
/* ADDRESS: GOLDDETL 0x004a1b30 */
void d2_ShowHistoryScrollDialog(int arg)
{
	char text[0x1fb8];
	char name[0x100];
	int h;
	int w;

	{
		char* p;
		int len;

		len = sizeof(name);
		p = name;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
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
	{
		char* p;
		int len;

		len = sizeof(text);
		p = text;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L2         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L2:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	if (hst_ReadNextChronicleEntry(name, text, arg) != 1) {
		return;
	}
	h = d2_CreateScrollPerga();
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(h, 1);
	w = d2_CurrentWindowId;
	d2_SetForm(h, 2);
	io_AppendText((char*) (0x10b0));
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
	*(int*) &((D2_WIN*) d2_Windows)[w].pad3c[0x238] = 0x18;
	d2_SetForm(h, 1);
	io_AppendText((char*) ((int) "$C%s"), text);
	d2_SetForm(h, 3);
	io_AppendText((char*) ((int) "$C$Z$[%s$]"), name);
	d2_DialogButtonAction = -1;
	do {
		d2_UpdateScrollPerga();
		if (d2_DialogButtonAction == 2) {
			{
				char* p;
				int len;

				len = sizeof(text);
				p = text;
				/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
				{
					char* fill_dst_ = (char*) (p);
					int fill_len_ = (int) (len);

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
				 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
				 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because
				 * the original likely used an inline asm fill macro, and no MSVC 6 memset spelling
				 * emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, p           ; edi = destination
					mov ebx, len         ; ebx = byte count
					xor eax, eax         ; fill value 0
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L3         ; too short for the aligned path: do it all bytewise
					rep stosb            ; fill one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep stosd            ; fill four bytes at a time
				L3:
					add ecx, ebx         ; ecx = remaining bytes
					rep stosb            ; fill one byte at a time
				}
				/* clang-format on */
#endif
			}
			{
				char* p;
				int len;

				len = sizeof(name);
				p = name;
				/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
				{
					char* fill_dst_ = (char*) (p);
					int fill_len_ = (int) (len);

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
				 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
				 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because
				 * the original likely used an inline asm fill macro, and no MSVC 6 memset spelling
				 * emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, p           ; edi = destination
					mov ebx, len         ; ebx = byte count
					xor eax, eax         ; fill value 0
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L4         ; too short for the aligned path: do it all bytewise
					rep stosb            ; fill one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep stosd            ; fill four bytes at a time
				L4:
					add ecx, ebx         ; ecx = remaining bytes
					rep stosb            ; fill one byte at a time
				}
				/* clang-format on */
#endif
			}
			if (hst_ReadNextChronicleEntry(name, text, arg) != 1) {
				d2_DialogCloseRequested = 1;
			}
			else {
				d2_SetForm(h, 2);
				io_AppendText((char*) (0x10b0));
				d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
				*(int*) &((D2_WIN*) d2_Windows)[w].pad3c[0x238] = 0x18;
				d2_SetForm(h, 1);
				io_AppendText((char*) ((int) "$C%s"), text);
				*(int*) &((D2_WIN*) d2_CurrentWindow)->pad3c[0x21c] = 0;
				((D2_WIN*) d2_CurrentWindow)->pad3c[0x234] = 2;
				d2_SetForm(h, 3);
				io_AppendText((char*) ((int) "$C$Z$[%s$]"), name);
			}
		}
	} while (main_RunFrameLoop(d2_ShowHistoryScrollDialog, 0x66087) != 0);
	d2_DestroyScrollPerga();
}
#else
#if defined(REBREW_GOLD)
/* Corresponding TL routine is d2_ShowHistoryScrollDialog. */
/* ADDRESS: GOLD 0x004b36d0 */
/* ADDRESS: GOLDDE 0x004b36d0 */
void d2_ShowHistoryScrollDialog(int arg)
{
	int h;
	int w;
	int* q;
	char name[0x100], text[0x1fb8];

	{
		char* p;
		int len;

		len = sizeof(name);
		p = name;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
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
	{
		char* p;
		int len;

		len = sizeof(text);
		p = text;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L2         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L2:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	if (hst_ReadNextChronicleEntry(name, text, arg) == 1) {
		h = d2_CreateScrollPerga();
		d2_SetOverlayAnimation(0, 0);
		d2_SetForm(h, 1);
		w = d2_CurrentWindowId;
		d2_SetForm(h, 2);
		io_AppendText((char*) 0x10b0);
		d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
		q = (int*) (((int) d2_Windows + 0x264) + w * 0x3c4);
		*q = 0x18;
		d2_SetForm(h, 1);
		io_AppendText("$C%s", text);
		d2_SetForm(h, 3);
		io_AppendText("$C$Z$[%s$]", name);
		d2_DialogButtonAction = -1;
		do {
			d2_UpdateScrollPerga();
			if (d2_DialogButtonAction == 0) {
				{
					char* p;
					int len;

					len = sizeof(text);
					p = text;
					/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (p);
						int fill_len_ = (int) (len);

						while (fill_len_-- > 0) {
							*fill_dst_++ = 0;
						}
					}
#else
					/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte
					 * of eax), bytewise up to a 4-byte boundary, then dwords, then the tail.
					 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees
					 * used. Asm because the original likely used an inline asm fill macro, and no
					 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
						mov edi, p           ; edi = destination
						mov ebx, len         ; ebx = byte count
						xor eax, eax         ; fill value 0
						lea ecx, [edi+edi*2] ; ecx = 3 * destination
						and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
						sub ebx, ecx         ; bytes left after the head
						jle short L3         ; too short for the aligned path: do it all bytewise
						rep stosb            ; fill one byte at a time
						mov ecx, ebx         ; ecx = bytes after the head
						and ebx, 3           ; ebx = tail bytes
						shr ecx, 2           ; ecx = whole dwords
						rep stosd            ; fill four bytes at a time
					L3:
						add ecx, ebx         ; ecx = remaining bytes
						rep stosb            ; fill one byte at a time
					}
					/* clang-format on */
#endif
				}
				{
					char* p;
					int len;

					len = sizeof(name);
					p = name;
					/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (p);
						int fill_len_ = (int) (len);

						while (fill_len_-- > 0) {
							*fill_dst_++ = 0;
						}
					}
#else
					/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte
					 * of eax), bytewise up to a 4-byte boundary, then dwords, then the tail.
					 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees
					 * used. Asm because the original likely used an inline asm fill macro, and no
					 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
						mov edi, p           ; edi = destination
						mov ebx, len         ; ebx = byte count
						xor eax, eax         ; fill value 0
						lea ecx, [edi+edi*2] ; ecx = 3 * destination
						and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
						sub ebx, ecx         ; bytes left after the head
						jle short L4         ; too short for the aligned path: do it all bytewise
						rep stosb            ; fill one byte at a time
						mov ecx, ebx         ; ecx = bytes after the head
						and ebx, 3           ; ebx = tail bytes
						shr ecx, 2           ; ecx = whole dwords
						rep stosd            ; fill four bytes at a time
					L4:
						add ecx, ebx         ; ecx = remaining bytes
						rep stosb            ; fill one byte at a time
					}
					/* clang-format on */
#endif
				}
				if (hst_ReadNextChronicleEntry(name, text, arg) != 1) {
					d2_DialogCloseRequested = 1;
				}
				else {
					d2_SetForm(h, 2);
					io_AppendText((char*) 0x10b0);
					d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
					*q = 0x18;
					d2_SetForm(h, 1);
					io_AppendText("$C%s", text);
					{
						extern char* d2_CurrentWindow;
						*(int*) (d2_CurrentWindow + 0x248) = 0;
						*(unsigned char*) (d2_CurrentWindow + 0x260) = 2;
					}
					d2_SetForm(h, 3);
					io_AppendText("$C$Z$[%s$]", name);
				}
			}
		} while (main_RunFrameLoop((void*) d2_ShowHistoryScrollDialog, 0x66087) != 0);
		d2_DestroyScrollPerga();
	}
}
#endif
#endif
