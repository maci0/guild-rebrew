/* Owned (both targets) by src/Develop/DieGildeAddOn/game/he_NotifyFeudEnded.c. */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void* gm_LookupEntityRecordById(int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
int atoi(char*);
int gm_AmountToUnits(int, unsigned char);
void io_FormatTextBuffer(void*, int, ...);

/* SIZE 0x21c */
typedef struct {
	unsigned short id;
	char pad0[2];
	int key;
	unsigned char active;
	unsigned char side;
	char pad1[0x15a];
	unsigned char cls;
	char pad1b;
	unsigned char kind;
	char pad2[2];
	unsigned char grade;
	char pad3[0xb2];
} Rec21c;

unsigned short gm_RandomMod(int);

/* The original translation unit held this callee in the same file as
 * hst_HandleGeld, and msvc6's same-TU callee analysis is what keeps `w` in edx
 * across the call site below; without the body in view the allocator spills
 * `w` to a callee-saved register (object 267 bytes instead of 264). */
/* ADDRESS: GOLD 0x004adff0 */
/* ADDRESS: GOLDTL 0x004ae130 */
/* ADDRESS: GOLDDETL 0x0049c450 */
/* ADDRESS: GOLDDE 0x004adff0 */
int gm_IsSlotActivePerson(unsigned short slot)
{
	int o;

	o = (slot & 0xffff) * 540;
	if (*(unsigned short*) (gm_EntitySlotTable + o) != 0xffff && *((unsigned char*) gm_EntitySlotTable + 8 + o) > 0 &&
		*((unsigned char*) gm_EntitySlotTable + 2 + o) < 0xa) {
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004ae080 */
/* ADDRESS: GOLDTL 0x004ae1c0 */
/* ADDRESS: GOLDDETL 0x0049c4e0 */
/* ADDRESS: GOLDDE 0x004ae080 */
int gm_IsSlotNpcPerson(int slot)
{
	unsigned char c;
	unsigned char f;

	slot &= 0xffff;
	if (*(unsigned short*) ((int) gm_EntitySlotTable + slot * 540) == 0xffff) {
		return 0;
	}
	c = *(unsigned char*) ((int) gm_EntitySlotTable + 8 + slot * 540);
	if (c <= 0) {
		return 0;
	}
	f = *(unsigned char*) ((int) gm_EntitySlotTable + 2 + slot * 540);
	if (f < 0xa && f != 6 && f != 7) {
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004ae0d0 */
/* ADDRESS: GOLDTL 0x004ae210 */
/* ADDRESS: GOLDDETL 0x0049c530 */
/* ADDRESS: GOLDDE 0x004ae0d0 */
int gm_IsSlotPlayerPerson(int slot)
{
	unsigned char c;
	unsigned char f;

	slot &= 0xffff;
	if (*(unsigned short*) ((int) gm_EntitySlotTable + slot * 540) != 0xffff) {
		c = *(unsigned char*) ((int) gm_EntitySlotTable + 8 + slot * 540);
		if (c > 0) {
			f = *(unsigned char*) ((int) gm_EntitySlotTable + 2 + slot * 540);
			if (f == 6 || f == 7) {
				return 1;
			}
		}
	}
	return 0;
}

#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049c5c0 */
/* ADDRESS: GOLDDE 0x004ae160 */
int hst_HandleBuergermeister(int mode, int* pairs, int idx, char* text, void* out)
{
	char buf[0x200];
	Rec21c* r;
	int i;
	int p;
	int n;

	if (mode == 1) {
		r = gm_LookupEntityRecordById(pairs[idx * 2 + 1]);
		if (r == 0 || r->active == 0 || r->kind != 0xf) {
			return 0;
		}
	}
	else {
		for (i = 0;; i++) {
			if (i >= 768) {
				return 0;
			}
			if (gm_IsSlotActivePerson(i) != 0 && ((Rec21c*) gm_EntitySlotTable)[i].kind == 0xf) {
				break;
			}
		}
		r = &((Rec21c*) gm_EntitySlotTable)[i];
		if (mode == 0) {
			pairs[idx * 2 + 1] = r->key;
		}
		if (r == 0) {
			return 0;
		}
	}
	n = 0x200;
	p = (int) buf;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (p);
		int fill_len_ = (int) (n);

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
		mov edi, p           ; edi = destination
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
	hst_SplitFormatPrefix(text, buf, &p, &n);
	io_FormatTextBuffer(out, (int) buf, r->id);
	return 1;
}
#pragma optimize("", on)

#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049c6e0 */
/* ADDRESS: GOLDDE 0x004ae280 */
int hst_HandleBischof(int mode, int* pairs, int idx, char* text, void* out)
{
	char buf[0x200];
	Rec21c* r;
	int i;
	int p;
	int n;

	if (mode == 1) {
		r = gm_LookupEntityRecordById(pairs[idx * 2 + 1]);
		if (r == 0 || r->active == 0 || r->kind != 0x15) {
			return 0;
		}
	}
	else {
		for (i = 0;; i++) {
			if (i >= 768) {
				return 0;
			}
			if ((gm_IsSlotActivePerson(i) != 0 && ((Rec21c*) gm_EntitySlotTable)[i].kind == 0x1a) ||
				((Rec21c*) gm_EntitySlotTable)[i].kind == 0x15) {
				break;
			}
		}
		r = &((Rec21c*) gm_EntitySlotTable)[i];
		if (mode == 0) {
			pairs[idx * 2 + 1] = r->key;
		}
		if (r == 0) {
			return 0;
		}
	}
	n = 0x200;
	p = (int) buf;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (p);
		int fill_len_ = (int) (n);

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
		mov edi, p           ; edi = destination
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
	hst_SplitFormatPrefix(text, buf, &p, &n);
	io_FormatTextBuffer(out, (int) buf, r->id);
	return 1;
}
#pragma optimize("", on)

#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049c800 */
/* ADDRESS: GOLDDE 0x004ae3a0 */
int hst_HandleRndGildenmeister(int mode, int* pairs, int idx, char* text, void* out)
{
	char buf[0x200];
	Rec21c* r;
	Rec21c* found;
	int sel;
	int j;
	int left;
	int n;
	int p;

	n = 0x200;
	p = (int) buf;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (p);
		int fill_len_ = (int) (n);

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
		mov edi, p           ; edi = destination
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
	{
		int rest;

		hst_SplitFormatPrefix(text, buf, &p, &rest);
		if (rest != 1 || (sel = atoi(text + p)) < 0 || sel > 2) {
			sel = 1;
		}
	}
	if (mode == 1) {
		r = gm_LookupEntityRecordById(pairs[idx * 2 + 1]);
		if (r == 0 || r->active <= 0 || r->grade == 0) {
			return 0;
		}
		goto send;
	}
	if (sel == 0) {
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (gm_IsSlotActivePerson(j) != 0 && ((Rec21c*) gm_EntitySlotTable)[j].grade >= 0x1e &&
				((Rec21c*) gm_EntitySlotTable)[j].grade <= 0x21) {
				r = &((Rec21c*) gm_EntitySlotTable)[j];
				break;
			}
			left--;
			j = (j + 1) % 0x300;
		} while (left != 0);
	}
	else if (sel == 1) {
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (gm_IsSlotNpcPerson(j) != 0 && ((Rec21c*) gm_EntitySlotTable)[j].grade >= 0x1e &&
				((Rec21c*) gm_EntitySlotTable)[j].grade <= 0x21) {
				r = &((Rec21c*) gm_EntitySlotTable)[j];
				break;
			}
			left--;
			j = (j + 1) % 0x300;
		} while (left != 0);
	}
	else {
		found = 0;
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (found == 0 && gm_IsSlotNpcPerson(j) != 0 && ((Rec21c*) gm_EntitySlotTable)[j].grade >= 0x1e &&
				((Rec21c*) gm_EntitySlotTable)[j].grade <= 0x21) {
				found = &((Rec21c*) gm_EntitySlotTable)[j];
			}
			else if (
				gm_IsSlotPlayerPerson(j) != 0 && ((Rec21c*) gm_EntitySlotTable)[j].grade >= 0x1e &&
				((Rec21c*) gm_EntitySlotTable)[j].grade <= 0x21
			) {
				r = &((Rec21c*) gm_EntitySlotTable)[j];
				break;
			}
			left--;
			j = (j + 1) % 0x300;
		} while (left != 0);
		if (r == 0) {
			r = found;
		}
	}
	if (r == 0) {
		return 0;
	}
	if (mode == 0) {
		pairs[idx * 2 + 1] = r->key;
	}
send:
	io_FormatTextBuffer(out, (int) buf, r->id);
	return 1;
}
#pragma optimize("", on)

#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049ca60 */
/* ADDRESS: GOLDDE 0x004ae600 */
int hst_HandleRndAmtstraegerin(int mode, int* pairs, int idx, char* text, void* out)
{
	char buf[0x200];
	Rec21c* r;
	Rec21c* found;
	int sel;
	int j;
	int left;
	int next;
	int n;
	int p;

	n = 0x200;
	p = (int) buf;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (p);
		int fill_len_ = (int) (n);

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
		mov edi, p           ; edi = destination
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
	{
		int rest;

		hst_SplitFormatPrefix(text, buf, &p, &rest);
		if (rest != 1 || (sel = atoi(text + p)) < 0 || sel > 2) {
			sel = 1;
		}
	}
	if (mode == 1) {
		r = gm_LookupEntityRecordById(pairs[idx * 2 + 1]);
		if (r == 0 || r->active <= 0 || r->kind == 0) {
			return 0;
		}
		goto send;
	}
	if (sel == 0) {
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (((Rec21c*) gm_EntitySlotTable)[j].side == 1 && gm_IsSlotActivePerson(j) != 0 &&
				hst_IsCandidateUnlisted(((Rec21c*) gm_EntitySlotTable)[j].key) != 0 &&
				((Rec21c*) gm_EntitySlotTable)[j].kind > 0 && ((Rec21c*) gm_EntitySlotTable)[j].kind != 0xf &&
				((Rec21c*) gm_EntitySlotTable)[j].kind != 0x1a && ((Rec21c*) gm_EntitySlotTable)[j].kind != 0x15) {
				r = &((Rec21c*) gm_EntitySlotTable)[j];
				break;
			}
			next = (j + 1) % 0x300;
			left--;
			j = next;
		} while (left != 0);
	}
	else if (sel == 1) {
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (((Rec21c*) gm_EntitySlotTable)[j].side == 1 && gm_IsSlotNpcPerson(j) != 0 &&
				hst_IsCandidateUnlisted(((Rec21c*) gm_EntitySlotTable)[j].key) != 0 &&
				((Rec21c*) gm_EntitySlotTable)[j].kind > 0 && ((Rec21c*) gm_EntitySlotTable)[j].kind != 0xf &&
				((Rec21c*) gm_EntitySlotTable)[j].kind != 0x1a && ((Rec21c*) gm_EntitySlotTable)[j].kind != 0x15) {
				r = &((Rec21c*) gm_EntitySlotTable)[j];
				break;
			}
			next = (j + 1) % 0x300;
			left--;
			j = next;
		} while (left != 0);
	}
	else {
		found = 0;
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (((Rec21c*) gm_EntitySlotTable)[j].side == 1) {
				if (found == 0 && gm_IsSlotNpcPerson(j) != 0 && ((Rec21c*) gm_EntitySlotTable)[j].kind > 0 &&
					((Rec21c*) gm_EntitySlotTable)[j].kind != 0xf && ((Rec21c*) gm_EntitySlotTable)[j].kind != 0x1a &&
					((Rec21c*) gm_EntitySlotTable)[j].kind != 0x15) {
					if (hst_IsCandidateUnlisted(((Rec21c*) gm_EntitySlotTable)[j].key) != 0) {
						found = &((Rec21c*) gm_EntitySlotTable)[j];
					}
				}
				else if (
					gm_IsSlotPlayerPerson(j) != 0 &&
					hst_IsCandidateUnlisted(((Rec21c*) gm_EntitySlotTable)[j].key) != 0 &&
					((Rec21c*) gm_EntitySlotTable)[j].kind > 0 && ((Rec21c*) gm_EntitySlotTable)[j].kind != 0xf &&
					((Rec21c*) gm_EntitySlotTable)[j].kind != 0x1a && ((Rec21c*) gm_EntitySlotTable)[j].kind != 0x15
				) {
					r = &((Rec21c*) gm_EntitySlotTable)[j];
					break;
				}
			}
			next = (j + 1) % 0x300;
			left--;
			j = next;
		} while (left != 0);
		if (r == 0) {
			r = found;
		}
	}
	if (r == 0) {
		return 0;
	}
	if (mode == 0) {
		pairs[idx * 2 + 1] = r->key;
	}
send:
	io_FormatTextBuffer(out, (int) buf, r->id);
	return 1;
}
#pragma optimize("", on)

#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049cd60 */
/* ADDRESS: GOLDDE 0x004ae900 */
int hst_HandleRndAmtstraeger(int mode, int* pairs, int idx, char* text, void* out)
{
	char buf[0x200];
	Rec21c* r;
	Rec21c* found;
	int sel;
	int j;
	int left;
	int next;
	int n;
	int p;

	n = 0x200;
	p = (int) buf;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (p);
		int fill_len_ = (int) (n);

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
		mov edi, p           ; edi = destination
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
	{
		int rest;

		hst_SplitFormatPrefix(text, buf, &p, &rest);
		if (rest != 1 || (sel = atoi(text + p)) < 0 || sel > 2) {
			sel = 1;
		}
	}
	if (mode == 1) {
		r = gm_LookupEntityRecordById(pairs[idx * 2 + 1]);
		if (r == 0 || r->active <= 0 || r->kind == 0) {
			return 0;
		}
		goto send;
	}
	if (sel == 0) {
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (((Rec21c*) gm_EntitySlotTable)[j].side == 0 && gm_IsSlotActivePerson(j) != 0 &&
				((Rec21c*) gm_EntitySlotTable)[j].kind > 0 && ((Rec21c*) gm_EntitySlotTable)[j].kind != 0xf &&
				((Rec21c*) gm_EntitySlotTable)[j].kind != 0x1a && ((Rec21c*) gm_EntitySlotTable)[j].kind != 0x15 &&
				hst_IsCandidateUnlisted(((Rec21c*) gm_EntitySlotTable)[j].key) != 0) {
				r = &((Rec21c*) gm_EntitySlotTable)[j];
				break;
			}
			next = (j + 1) % 0x300;
			left--;
			j = next;
		} while (left != 0);
	}
	else if (sel == 1) {
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (((Rec21c*) gm_EntitySlotTable)[j].side == 0 && gm_IsSlotNpcPerson(j) != 0 &&
				((Rec21c*) gm_EntitySlotTable)[j].kind > 0 && ((Rec21c*) gm_EntitySlotTable)[j].kind != 0xf &&
				((Rec21c*) gm_EntitySlotTable)[j].kind != 0x1a && ((Rec21c*) gm_EntitySlotTable)[j].kind != 0x15 &&
				hst_IsCandidateUnlisted(((Rec21c*) gm_EntitySlotTable)[j].key) != 0) {
				r = &((Rec21c*) gm_EntitySlotTable)[j];
				break;
			}
			next = (j + 1) % 0x300;
			left--;
			j = next;
		} while (left != 0);
	}
	else {
		found = 0;
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (((Rec21c*) gm_EntitySlotTable)[j].side == 0) {
				if (found == 0 && gm_IsSlotNpcPerson(j) != 0 && ((Rec21c*) gm_EntitySlotTable)[j].kind > 0 &&
					((Rec21c*) gm_EntitySlotTable)[j].kind != 0xf && ((Rec21c*) gm_EntitySlotTable)[j].kind != 0x1a &&
					((Rec21c*) gm_EntitySlotTable)[j].kind != 0x15) {
					if (hst_IsCandidateUnlisted(((Rec21c*) gm_EntitySlotTable)[j].key) != 0) {
						found = &((Rec21c*) gm_EntitySlotTable)[j];
					}
				}
				else if (
					gm_IsSlotPlayerPerson(j) != 0 && ((Rec21c*) gm_EntitySlotTable)[j].kind > 0 &&
					((Rec21c*) gm_EntitySlotTable)[j].kind != 0xf && ((Rec21c*) gm_EntitySlotTable)[j].kind != 0x1a &&
					((Rec21c*) gm_EntitySlotTable)[j].kind != 0x15 &&
					hst_IsCandidateUnlisted(((Rec21c*) gm_EntitySlotTable)[j].key) != 0
				) {
					r = &((Rec21c*) gm_EntitySlotTable)[j];
					break;
				}
			}
			next = (j + 1) % 0x300;
			left--;
			j = next;
		} while (left != 0);
		if (r == 0) {
			r = found;
		}
	}
	if (r == 0) {
		return 0;
	}
	if (mode == 0) {
		pairs[idx * 2 + 1] = r->key;
	}
send:
	io_FormatTextBuffer(out, (int) buf, r->id);
	return 1;
}
#pragma optimize("", on)

#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049d060 */
/* ADDRESS: GOLDDE 0x004aec00 */
int hst_HandleRndAmtsperson(int mode, int* pairs, int idx, char* text, void* out)
{
	char buf[0x200];
	Rec21c* r;
	Rec21c* found;
	int sel;
	int j;
	int left;
	int next;
	int n;
	int p;

	n = 0x200;
	p = (int) buf;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (p);
		int fill_len_ = (int) (n);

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
		mov edi, p           ; edi = destination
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
	{
		int rest;

		hst_SplitFormatPrefix(text, buf, &p, &rest);
		if (rest != 1 || (sel = atoi(text + p)) < 0 || sel > 2) {
			sel = 1;
		}
	}
	if (mode == 2) {
		return 0;
	}
	if (mode == 1) {
		r = gm_LookupEntityRecordById(pairs[idx * 2 + 1]);
		if (r == 0 || r->active <= 0 || r->kind == 0) {
			return 0;
		}
		goto send;
	}
	if (sel == 0) {
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (gm_IsSlotActivePerson(j) != 0 && ((Rec21c*) gm_EntitySlotTable)[j].kind > 0 &&
				((Rec21c*) gm_EntitySlotTable)[j].kind != 0xf && ((Rec21c*) gm_EntitySlotTable)[j].kind != 0x1a &&
				((Rec21c*) gm_EntitySlotTable)[j].kind != 0x15 &&
				hst_IsCandidateUnlisted(((Rec21c*) gm_EntitySlotTable)[j].key) != 0) {
				r = &((Rec21c*) gm_EntitySlotTable)[j];
				break;
			}
			next = (j + 1) % 0x300;
			left--;
			j = next;
		} while (left != 0);
	}
	else if (sel == 1) {
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (gm_IsSlotNpcPerson(j) != 0 && ((Rec21c*) gm_EntitySlotTable)[j].kind > 0 &&
				((Rec21c*) gm_EntitySlotTable)[j].kind != 0xf && ((Rec21c*) gm_EntitySlotTable)[j].kind != 0x1a &&
				((Rec21c*) gm_EntitySlotTable)[j].kind != 0x15 &&
				hst_IsCandidateUnlisted(((Rec21c*) gm_EntitySlotTable)[j].key) != 0) {
				r = &((Rec21c*) gm_EntitySlotTable)[j];
				break;
			}
			next = (j + 1) % 0x300;
			left--;
			j = next;
		} while (left != 0);
	}
	else {
		found = 0;
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (found == 0 && gm_IsSlotNpcPerson(j) != 0 && ((Rec21c*) gm_EntitySlotTable)[j].kind > 0 &&
				((Rec21c*) gm_EntitySlotTable)[j].kind != 0xf && ((Rec21c*) gm_EntitySlotTable)[j].kind != 0x1a &&
				((Rec21c*) gm_EntitySlotTable)[j].kind != 0x15) {
				if (hst_IsCandidateUnlisted(((Rec21c*) gm_EntitySlotTable)[j].key) != 0) {
					found = &((Rec21c*) gm_EntitySlotTable)[j];
				}
			}
			else if (
				gm_IsSlotPlayerPerson(j) != 0 && ((Rec21c*) gm_EntitySlotTable)[j].kind > 0 &&
				((Rec21c*) gm_EntitySlotTable)[j].kind != 0xf && ((Rec21c*) gm_EntitySlotTable)[j].kind != 0x1a &&
				((Rec21c*) gm_EntitySlotTable)[j].kind != 0x15 &&
				hst_IsCandidateUnlisted(((Rec21c*) gm_EntitySlotTable)[j].key) != 0
			) {
				r = &((Rec21c*) gm_EntitySlotTable)[j];
				break;
			}
			next = (j + 1) % 0x300;
			left--;
			j = next;
		} while (left != 0);
		if (r == 0) {
			r = found;
		}
	}
	if (r == 0) {
		return 0;
	}
	if (mode == 0) {
		pairs[idx * 2 + 1] = r->key;
	}
send:
	io_FormatTextBuffer(out, (int) buf, r->id);
	return 1;
}
#pragma optimize("", on)

/* The reference builds a frame (push ebp; mov ebp,esp; sub esp,0x200) and
 * addresses the 0x200 scratch buffer off ebp; section 13 of
 * docs/msvc6-c-shapes.md. */
#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049d610 */
/* ADDRESS: GOLDDE 0x004af1b0 */
int hst_HandleGeld(int mode, int pairs, int idx, char* text, int out)
{
	char buf[0x200];
	unsigned short w;
	char* p;
	int n;
	int r;
	void* e;

	if (mode != 2 || pairs == 0 || idx == 8) {
		return 0;
	}
	e = gm_LookupEntityRecordById(*(int*) ((char*) pairs + idx * 8 + 4));
	if (e == 0) {
		return 0;
	}
	w = *(unsigned short*) e;
	if (gm_IsSlotActivePerson(w) == 0) {
		return 0;
	}
	r = gm_CalcPersonWealth(w);
	n = 0x200;
	p = buf;
	/* The original's zero-fill is the 24-byte hand-written block-fill prelude
	 * (archived docs/msvc6-c-shapes.md section 11, archived docs/codegen-walls.md section 6b);
	 * no msvc6 C spelling emits it.  Reproduced as a block-fill with ordinary
	 * named operands. */
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (p);
		int fill_len_ = (int) (n);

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
		mov edi, p           ; edi = destination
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
	hst_SplitFormatPrefix(text, buf, &n, (int*) &p);
	n = atoi(text + n);
	io_FormatTextBuffer(
		(void*) out,
		(int) buf,
		gm_AmountToUnits((((float) n * 0.01f) * (float) r), gm_ActiveTownIndex),
		gm_ActiveTownIndex
	);
	return 1;
}

#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049d850 */
/* ADDRESS: GOLDDE 0x004af3f0 */
int hst_HandleRndKirchenberuf(int mode, int* pairs, int idx, char* text, void* out)
{
	char buf[0x200];
	Rec21c* r;
	Rec21c* found;
	int sel;
	int j;
	int left;
	int next;
	int n;
	int p;

	n = 0x200;
	p = (int) buf;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (p);
		int fill_len_ = (int) (n);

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
		mov edi, p           ; edi = destination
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
	{
		int rest;

		hst_SplitFormatPrefix(text, buf, &p, &rest);
		if (rest != 1 || (sel = atoi(text + p)) < 0 || sel > 2) {
			sel = 1;
		}
	}
	if (mode == 1) {
		r = gm_LookupEntityRecordById(pairs[idx * 2 + 1]);
		if (r == 0 || r->active <= 0) {
			return 0;
		}
		goto send;
	}
	if (sel == 0) {
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (gm_IsSlotActivePerson(j) != 0 && ((Rec21c*) gm_EntitySlotTable)[j].cls >= 0xd &&
				((Rec21c*) gm_EntitySlotTable)[j].cls <= 0x12 &&
				hst_IsCandidateUnlisted(((Rec21c*) gm_EntitySlotTable)[j].key) != 0) {
				r = &((Rec21c*) gm_EntitySlotTable)[j];
				break;
			}
			next = (j + 1) % 0x300;
			left--;
			j = next;
		} while (left != 0);
	}
	else if (sel == 1) {
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (gm_IsSlotNpcPerson(j) != 0 && ((Rec21c*) gm_EntitySlotTable)[j].cls >= 0xd &&
				((Rec21c*) gm_EntitySlotTable)[j].cls <= 0x12 &&
				hst_IsCandidateUnlisted(((Rec21c*) gm_EntitySlotTable)[j].key) != 0) {
				r = &((Rec21c*) gm_EntitySlotTable)[j];
				break;
			}
			next = (j + 1) % 0x300;
			left--;
			j = next;
		} while (left != 0);
	}
	else {
		found = 0;
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (found == 0 && gm_IsSlotNpcPerson(j) != 0 && ((Rec21c*) gm_EntitySlotTable)[j].cls >= 0xd &&
				((Rec21c*) gm_EntitySlotTable)[j].cls <= 0x12) {
				if (hst_IsCandidateUnlisted(((Rec21c*) gm_EntitySlotTable)[j].key) != 0) {
					found = &((Rec21c*) gm_EntitySlotTable)[j];
				}
			}
			else if (
				gm_IsSlotPlayerPerson(j) != 0 && ((Rec21c*) gm_EntitySlotTable)[j].cls >= 0xd &&
				((Rec21c*) gm_EntitySlotTable)[j].cls <= 0x12 &&
				hst_IsCandidateUnlisted(((Rec21c*) gm_EntitySlotTable)[j].key) != 0
			) {
				r = &((Rec21c*) gm_EntitySlotTable)[j];
				break;
			}
			next = (j + 1) % 0x300;
			left--;
			j = next;
		} while (left != 0);
		if (r == 0) {
			r = found;
		}
	}
	if (r == 0) {
		return 0;
	}
	if (mode == 0) {
		pairs[idx * 2 + 1] = r->key;
	}
send:
	io_FormatTextBuffer(out, (int) buf, r->id);
	return 1;
}
#pragma optimize("", on)

#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049e090 */
/* ADDRESS: GOLDDE 0x004afc30 */
int hst_HandleRndSpieler(int mode, int* pairs, int idx, char* text, void* out)
{
	char buf[0x200];
	int steps[4];
	Rec21c* r;
	int n;
	int p;
	int i;
	int step;
	int left;
	int next;

	r = 0;
	if (mode == 2) {
		return 0;
	}
	n = 0x200;
	p = (int) buf;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (p);
		int fill_len_ = (int) (n);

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
		mov edi, p           ; edi = destination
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
	{
		int rest;

		hst_SplitFormatPrefix(text, buf, &p, &rest);
	}
	if (mode == 1) {
		r = gm_LookupEntityRecordById(pairs[idx * 2 + 1]);
		if (r == 0 || r->active <= 0) {
			return 0;
		}
		goto send;
	}
	for (i = 0; i < 0x300; i++) {
		steps[0] = 3;
		steps[1] = 5;
		steps[2] = 7;
		steps[3] = 11;
		step = steps[gm_RandomMod(4)];
		i = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (gm_IsSlotPlayerPerson(i) != 0 && hst_IsCandidateUnlisted(((Rec21c*) gm_EntitySlotTable)[i].key) != 0) {
				r = &((Rec21c*) gm_EntitySlotTable)[i];
				break;
			}
			next = (i + step) % 0x300;
			left--;
			i = next;
		} while (left != 0);
	}
	if (r == 0) {
		return 0;
	}
	if (mode == 0) {
		pairs[idx * 2 + 1] = r->key;
	}
send:
	io_FormatTextBuffer(out, (int) buf, r->id);
	return 1;
}
#pragma optimize("", on)

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
/* clang-format on */

/* SIZE 0xe */

typedef struct Msg {
	int h0;
	int h4;
	unsigned char kind;
	char p9[3];
	int owner;
	int h10;
	int target;
	GAME_TIMESTAMP when;
	unsigned char flags;
	char p27[9];
	unsigned char count;
	char p31[3];
	int ids[16];
	char p74[8];
	unsigned char code;
	unsigned char one;
	char p7e[0x114 - 0x7e];
} Msg;
/* SIZE 0x114 */

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
/* clang-format on */

void gm_AddTime(GAME_TIMESTAMP*, int, int, int);
void cm_EnqueueStagedPacket(Msg*);

/* In this file for the same reason as hst_HandleGeld: with the bodies of
 * gm_IsSlotActivePerson/1c0/210 in view, c2 keeps the zero in edx across the first
 * call; declared from another file the object is 16 bytes longer. */
/* ADDRESS: GOLDTL 0x004b0780 */
/* ADDRESS: GOLDDETL 0x0049eaa0 */
/* ADDRESS: GOLDDE 0x004b0640 */
int hst_HandleStrafeHinrichtung(int* pairs, int idx, char* text)
{
	int n;
	ENTITY_SLOT* e;
	int codes[4];
	int i;
	int j;
	int key;

	e = gm_LookupEntityRecordById(pairs[idx * 2 + 1]);
	if (e == 0 || gm_IsSlotActivePerson(e->entity_index.u16) == 0) {
		return 0;
	}
	{
		char names[4][8] = {"SHAUFEN", "KOEPFEN", "GALGEN", "KANONE"};

		n = 4;
		codes[0] = 3;
		codes[1] = 0;
		codes[2] = 2;
		codes[3] = 4;
		if (text[0] != '-') {
			return 0;
		}
		for (i = 0; i < 4; i++) {
			if (memcmp(text + 1, names[i], strlen(names[i])) == 0) {
				break;
			}
		}
		if (i >= 4) {
			return 0;
		}
	}
	{
		int list[16];
		Msg msg;

		msg.kind = 5;
		msg.target = -1;
		msg.owner = ((Rec21c*) gm_EntitySlotTable)[gm_LocalPlayerSlot].key;
		msg.flags = 0;
		msg.code = codes[i];
		msg.one = 1;
		list[1] = -1;
		key = e->entity_id.s32;
		list[2] = *(int*) (gm_RichterKatholisch + 4);
		list[0] = key;
		list[3] = *(int*) (gm_RichterEvangelisch + 4);
		for (j = 0; j < 0x300; j++) {
			if (((Rec21c*) gm_EntitySlotTable)[j].key != key && gm_IsSlotNpcPerson(j) != 0) {
				if (((Rec21c*) gm_EntitySlotTable)[j].kind != 0) {
					list[1] = ((Rec21c*) gm_EntitySlotTable)[j].key;
				}
			}
			else if (n < 16 && gm_IsSlotPlayerPerson(j) != 0) {
				list[n] = ((Rec21c*) gm_EntitySlotTable)[j].key;
				n++;
			}
		}
		if (list[1] == -1) {
			list[1] = list[n - 1];
			n--;
		}
		for (j = 0; j < n; j++) {
			msg.ids[j] = list[j];
		}
		for (j = n; j < 16; j++) {
			msg.ids[j] = -1;
		}
		msg.count = n;
		msg.flags = 0x22;
		msg.when = (*(GAME_TIMESTAMP*) &gm_GameTime);
		gm_AddTime(&msg.when, 0x18, 0, 0);
		msg.when.hour = 0xa;
		cm_EnqueueStagedPacket(&msg);
	}
	return 1;
}
unsigned char _dpad_7f4c0c[148];
