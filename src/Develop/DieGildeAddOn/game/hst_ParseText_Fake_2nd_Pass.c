#if !defined(REBREW_GOLD)
/* clang-format off */
#include <string.h>
#include <ctype.h>
/* clang-format on */

typedef struct Slot {
	int x0;
	char pad4[0x40];
} Slot;
/* SIZE 0x44 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char str_hst_ParseText_Fake_2nd_Pass_failed_Syntax_Er
	[]; /* hst_ParseText_Fake_2nd_Pass() failed: Syntax Error in Label %i < %s > */

int sprintf(char*, const char*, ...);
Slot* hst_ParseCommandline_1st_Pass(int id);
int hst_ParseContext(char* label, char* out, Slot* slot);

#pragma optimize("y", off)

/* Second pass over a fake text line: every "_name--<n>" label is closed by
 * expanding its context through hst_ParseContext, everything else is copied. */
/* ADDRESS: GOLDTL 0x004b2a10 */
/* ADDRESS: GOLDDETL 0x004a0d30 */
int hst_ParseText_Fake_2nd_Pass(char* out, int id)
{
	char buf[0x17d0];
	char msg[0x400];
	struct {
		char slotname[0x100];
		char label[0x100];
	} work;
	Slot* slot;
	int in_label;
	int dashes;
	char* d;
	char* p;
	char* s;
	char c;
	char* q;

	in_label = 0;
	dashes = 0;
	{
		int n = sizeof(buf);
		char* fp = buf;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (fp);
			int fill_len_ = (int) (n);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, fp          ; edi = destination
			mov ebx, n           ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short fill_end1  ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		fill_end1:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	{
		int n = strlen(out);
		char* fp = buf;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (fp);
			const char* copy_src_ = (const char*) (out);
			int copy_len_ = (int) (n);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
			mov edi, fp          ; edi = destination
			mov esi, out         ; esi = source
			mov ebx, n           ; ebx = byte count
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short fill_end2  ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		fill_end2:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
		/* clang-format on */
#endif
	}
	slot = hst_ParseCommandline_1st_Pass(id);
	s = buf;
	d = out;
	{
		while (*s != 0) {
			if (in_label == 0) {
				c = *s;
				if (c == '_') {
					{
						int n = sizeof(work.label);
						char* fp = work.label;
#ifdef NOASM
						{
							char* fill_dst_ = (char*) (fp);
							int fill_len_ = (int) (n);

							while (fill_len_-- > 0) {
								*fill_dst_++ = 0;
							}
						}
#else
						/* Block fill: zero (or, for the value variant, fill
						 * with the low byte of eax) the ebx bytes at edi:
						 * bytewise up to a 4-byte boundary, then dwords, then
						 * the tail. Inputs: edi destination, ebx byte count.
						 * Clobbers eax, ebx, ecx and edi; the compiler saves
						 * the ebx and edi it sees used. Asm because the
						 * original likely used an inline asm fill macro, and
						 * no MSVC 6 memset spelling emits this sequence
						 * (docs/handwritten-asm.md). */
						/* clang-format off */
						__asm {
							mov edi, fp          ; edi = destination
							mov ebx, n           ; ebx = byte count
							xor eax, eax         ; fill value 0
							lea ecx, [edi+edi*2] ; ecx = 3 * destination
							and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
							sub ebx, ecx         ; bytes left after the head
							jle short fill_end3  ; too short for the aligned path: do it all bytewise
							rep stosb            ; fill one byte at a time
							mov ecx, ebx         ; ecx = bytes after the head
							and ebx, 3           ; ebx = tail bytes
							shr ecx, 2           ; ecx = whole dwords
							rep stosd            ; fill four bytes at a time
						fill_end3:
							add ecx, ebx         ; ecx = remaining bytes
							rep stosb            ; fill one byte at a time
						}
						/* clang-format on */
#endif
					}
					p = work.label;
					*p++ = *s;
					in_label = 1;
					dashes = 0;
				}
				else {
					*d++ = c;
				}
				s++;
				continue;
			}
			c = *s;
			if (c == ' ') {
				sprintf(
					msg,
					"hst_ParseText_Fake_2nd_Pass() failed: Syntax Error in Label %i < %s >",
					id - hst_HistoryTextBase - 1,
					work.label
				);
				return 0;
			}
			if (c == '-') {
				dashes++;
				*p++ = c;
				s++;
				if (dashes > 2) {
					sprintf(
						msg,
						"hst_ParseText_Fake_2nd_Pass() failed: Syntax Error in Label %i < %s >",
						id - hst_HistoryTextBase - 1,
						work.label
					);
					return 0;
				}
			}
			else if (dashes < 2) {
				*p++ = c;
				s++;
			}
			else if (dashes == 2) {
				if (isdigit(c) == 0) {
					sprintf(
						msg,
						"hst_ParseText_Fake_2nd_Pass() failed: Syntax Error in Label %i < %s >",
						id - hst_HistoryTextBase - 1,
						work.label
					);
					return 0;
				}
				while (isdigit(*s) && *s != 0) {
					*p++ = *s++;
				}
				{
					int n = sizeof(work.slotname);
					char* fp = work.slotname;
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (fp);
						int fill_len_ = (int) (n);

						while (fill_len_-- > 0) {
							*fill_dst_++ = 0;
						}
					}
#else
					/* Block fill: zero (or, for the value variant, fill with
					 * the low byte of eax) the ebx bytes at edi: bytewise up
					 * to a 4-byte boundary, then dwords, then the tail.
					 * Inputs: edi destination, ebx byte count. Clobbers eax,
					 * ebx, ecx and edi; the compiler saves the ebx and edi it
					 * sees used. Asm because the original likely used an
					 * inline asm fill macro, and no MSVC 6 memset spelling
					 * emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
						mov edi, fp          ; edi = destination
						mov ebx, n           ; ebx = byte count
						xor eax, eax         ; fill value 0
						lea ecx, [edi+edi*2] ; ecx = 3 * destination
						and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
						sub ebx, ecx         ; bytes left after the head
						jle short fill_end4  ; too short for the aligned path: do it all bytewise
						rep stosb            ; fill one byte at a time
						mov ecx, ebx         ; ecx = bytes after the head
						and ebx, 3           ; ebx = tail bytes
						shr ecx, 2           ; ecx = whole dwords
						rep stosd            ; fill four bytes at a time
					fill_end4:
						add ecx, ebx         ; ecx = remaining bytes
						rep stosb            ; fill one byte at a time
					}
					/* clang-format on */
#endif
				}
				*p = 0;
				if (hst_ParseContext(work.label, work.slotname, slot) == 0) {
					goto parse_fail;
				}
				q = work.slotname;
				while (*q != 0) {
					*d++ = *q++;
				}
				*d++ = *s;
				in_label = 0;
				dashes = 0;
				s++;
			}
		}
	}
	if (in_label != 0 && dashes < 2) {
		sprintf(
			msg,
			"hst_ParseText_Fake_2nd_Pass() failed: Syntax Error in Label %i < %s >",
			id - hst_HistoryTextBase - 1,
			work.label
		);
		return 0;
	}
	if (in_label == 1 && dashes == 2) {
		{
			int n = sizeof(work.slotname);
			char* fp = work.slotname;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (fp);
				int fill_len_ = (int) (n);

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
				mov edi, fp          ; edi = destination
				mov ebx, n           ; ebx = byte count
				xor eax, eax         ; fill value 0
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short fill_end5  ; too short for the aligned path: do it all bytewise
				rep stosb            ; fill one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep stosd            ; fill four bytes at a time
			fill_end5:
				add ecx, ebx         ; ecx = remaining bytes
				rep stosb            ; fill one byte at a time
			}
			/* clang-format on */
#endif
		}
		*p = 0;
		if (hst_ParseContext(work.label, work.slotname, slot) == 0) {
			goto parse_fail;
		}
		q = work.slotname;
		while (*q != 0) {
			*d++ = *q++;
		}
	}
	*d = 0;
	return 1;
parse_fail:
	if (slot != 0) {
		slot->x0 = 0;
	}
	return 0;
}

#pragma optimize("y", on)
#else
#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <ctype.h>
#include <string.h>
typedef struct Slot {
	int x0;
	char pad4[0x40];
} Slot;
int sprintf(char* buf, const char* fmt, ...);
Slot* hst_ParseCommandline_1st_Pass(int id);
/* clang-format off */
#include "client_table_names.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
/* clang-format on */

int hst_ParseContext(char*, int*, int*);

/* Attested name in the native syntax diagnostic at 0x601e78. */
/* ADDRESS: GOLD 0x004b28d0 */
/* ADDRESS: GOLDDE 0x004b28d0 */
int hst_ParseText_Fake_2nd_Pass(int outRef, int id)
{
	char buf[0x17d0], msg[0x400], label[0x100], expansion[0x100];
	char *out, *s, *d, *p, *q;
	Slot* slot;
	int in_label, dashes;
	char c;

	out = (char*) outRef;
	memset(buf, 0, sizeof(buf));
	dashes = 0;
	in_label = 0;
	memcpy(buf, out, strlen(out));
	slot = hst_ParseCommandline_1st_Pass(id);
	d = out;
	s = buf;
	if (*s != 0) {
		do {
			if (in_label == 0) {
				c = *s;
				if (c == '_') {
					memset(label, 0, sizeof(label));
					p = label;
					dashes = 0;
					*p++ = *s;
					in_label = 1;
				}
				else {
					*d++ = c;
				}
				++s;
				continue;
			}
			c = *s;
			if (c == ' ') {
				goto syntax_error;
			}
			if (c == '-') {
				++s;
				++dashes;
				*p++ = c;
				if (dashes > 2) {
					goto syntax_error;
				}
				continue;
			}
			if (dashes < 2) {
				*p++ = c;
				++s;
				continue;
			}
			if (dashes == 2) {
				if (isdigit(c) == 0) {
					goto syntax_error;
				}
				if (isdigit(*s) && *s != 0) {
					do {
						*p++ = *s++;
					} while (isdigit(*s) && *s != 0);
				}
				memset(expansion, 0, sizeof(expansion));
				*p = 0;
				if (hst_ParseContext(label, (int*) expansion, (int*) slot) == 0) {
					goto parse_fail;
				}
				q = expansion;
				while (*q != 0) {
					*d++ = *q++;
				}
				memcpy(d++, s, sizeof(*d++));
				dashes = 0;
				++s;
				in_label = 0;
			}
		} while (*s != 0);
	}
	if (in_label != 0 && dashes < 2) {
	syntax_error:
		sprintf(
			msg,
			"hst_ParseText_Fake_2nd_Pass() failed: Syntax Error in Label %i < %s >",
			id - *(int*) 0x601038 - 1,
			label
		);
		return 0;
	}
	if (in_label == 1 && dashes == 2) {
		{
			int n;
			char* dst;
			n = (int) (sizeof(expansion));
			dst = (char*) expansion;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) dst;
				int fill_len_ = (int) (n);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: zero ebx bytes at edi: bytewise up to a 4-byte boundary,
			 * then dwords, then the tail. Inputs: edi destination, ebx byte count.
			 * Clobbers eax, ebx, ecx and edi. Asm because the original likely used an
			 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
			 * (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, dst         ; edi = destination
				mov ebx, n           ; ebx = byte count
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
		*p = 0;
		if (hst_ParseContext(label, (int*) expansion, (int*) slot) == 0) {
			goto parse_fail;
		}
		q = expansion;
		while (*q != 0) {
			*d++ = *q++;
		}
	}
	*d = 0;
	return 1;
parse_fail:
	if (slot != 0) {
		slot->x0 = 0;
	}
	return 0;
}
#endif
#endif
