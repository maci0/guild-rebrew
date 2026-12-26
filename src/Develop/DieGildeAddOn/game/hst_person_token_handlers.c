/* Owned (both targets) by src/Develop/DieGildeAddOn/game/he_NotifyFeudEnded.c. */
/* clang-format off */
#include <stdlib.h>
#include <string.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_actions.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

void* gm_LookupEntityRecordById(int);
int gm_AmountToUnits(int, unsigned char);
void io_FormatTextBuffer(void*, int, ...);
unsigned short gm_RandomMod(int);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
int gm_CalculateGebaeudeValue(void*, int);
void* gm_GetGuildHall(int);
void* gm_QueryEntities(int, int, ...);
void* gm_NextEntityQueryMatch(void);
void cm_SendCopyEntityData(void*);
void cm_RequestCopyEntityData(int, int, int, int);
void cm_RequestTransferCurrencyNoKill(int, int, int, int);
int gm_AccumulateTyped2(char*);
float gm_GetEntityHealth(char*);
void cm_AppendPacketFieldValue(int, int, int, char*);
void cm_RequestChangeAttribute(void);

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

void gm_AddTime(GAME_TIMESTAMP*, int, int, int);
void cm_EnqueueStagedPacket(Msg*);

/* The original translation unit held this callee in the same file as hst_HandleGeld, and msvc6's
 * same-TU callee analysis keeps `w` in edx across the call site below; without the body in view `w`
 * spills to a callee-saved register (object 267 bytes instead of 264). */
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

/* --- gm_slot_kind_checks.c --- */
/* clang-format on */

/* ADDRESS: GOLD 0x004ae030 */
/* ADDRESS: GOLDTL 0x004ae170 */
/* ADDRESS: GOLDDETL 0x0049c490 */
/* ADDRESS: GOLDDE 0x004ae030 */
int gm_IsSlotLivingPerson(int slot)
{
	unsigned char c;
	unsigned char f;

	slot &= 0xffff;
	if (*(unsigned short*) (((unsigned char*) gm_EntitySlotTable) + slot * 540) != 0xffff) {
		c = (((unsigned char*) gm_EntitySlotTable) + 8)[slot * 540];
		if (c > 0) {
			f = (((unsigned char*) gm_EntitySlotTable) + 2)[slot * 540];
			if (f == 6 || f == 7 || f == 5) {
				return 1;
			}
		}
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

/* --- gm_slot_kind_checks.c --- */
/* ADDRESS: GOLD 0x004ae120 */
/* ADDRESS: GOLDTL 0x004ae260 */
/* ADDRESS: GOLDDETL 0x0049c580 */
/* ADDRESS: GOLDDE 0x004ae120 */
int gm_IsLivingPersonKind0(int slot)
{
	int o;

	o = (slot & 0xffff) * 540;
	if (*(unsigned short*) ((int) gm_EntitySlotTable + o) != 0xffff &&
		*(unsigned char*) ((int) gm_EntitySlotTable + 8 + o) > 0 &&
		*(unsigned char*) ((int) gm_EntitySlotTable + 2 + o) == 0) {
		return 1;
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
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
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
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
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
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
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
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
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
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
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
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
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

/* --- hst_SelectRichestPerson.c --- */
/* clang-format on */

#pragma optimize("y", off)
/* ADDRESS: GOLD 0x4aef10 */
/* ADDRESS: GOLDDETL 0x0049d370 */
/* ADDRESS: GOLDDE 0x004aef10 */
int hst_SelectRichestPerson(int mode, int* pairs, int idx, char* text, void* out)
{
	char buf[0x200];
	int best;
	int want;
	int n;
	int sel;
	int i;
	int v;
	Rec21c* r;

	best = -10000000;
	want = 0;
	n = 0x200;
	/* Block scope lets the fill pointer and the parse position share the
	 * reference's [ebp-8] slot (same shape as hst_HandleRndReich). */
	{
		int dst;

		dst = (int) buf;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (dst);
			int fill_len_ = (int) (n);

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
	{
		int p;
		int rest;

		hst_SplitFormatPrefix(text, buf, &p, &rest);
		if (rest != 1) {
			return 0;
		}
		sel = atoi(text + p);
	}
	if (sel < 0 || sel > 2) {
		return 0;
	}
	n = 1;
	if (sel == 0) {
		n = 0;
	}
	else {
		want = sel != 1;
	}
	if (mode == 2) {
		return 0;
	}
	r = 0;
	if (mode == 1) {
		r = gm_LookupEntityRecordById(pairs[idx * 2 + 1]);
		if (r == 0 || r->active <= 0) {
			return 0;
		}
		goto send;
	}
	for (i = 0; i < 768; i++) {
		if (gm_IsSlotActivePerson(i) != 0 &&
			(n == 0 || (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].gender) == want)) {
			v = gm_CalcPersonWealth(i);
			if (v > best && hst_IsCandidateUnlisted((*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_id)) != 0) {
				best = v;
				r = ((Rec21c*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]);
			}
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

/* --- hst_HandleBestesWirtshaus.c --- */
/* The reference builds a frame (push ebp; mov ebp,esp; sub esp,0x204) and
 * addresses the 0x200 scratch buffer off ebp; section 13 of
 * archived docs/msvc6-c-shapes.md. */
#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049d4f0 */
/* ADDRESS: GOLDDE 0x004af090 */
int hst_HandleBestesWirtshaus(int mode, int tbl, int idx, char* token_text, int text_out)
{
	char buf[0x200];
	BUILDING_RECORD* entity = 0;
	int bestScore = -1;
	BUILDING_RECORD* e;

	if (mode == 2) {
		return 0;
	}
	if (mode == 1) {
		gm_ResolveEntityById((void**) (&entity), 0, 0, *(int*) ((char*) tbl + idx * 8 + 4));
		if (entity == 0) {
			return 0;
		}
	}
	else {
		int score;

		e = gm_StartFilteredEntitySearch(1, 5, 0x16);
		while (e != 0) {
			score = gm_CalculateGebaeudeValue(e, e->condition_percent.s8);
			if (score > bestScore) {
				entity = e;
				bestScore = score;
			}
			e = gm_FindNextFilteredEntity();
		}
		if (entity == 0) {
			return 0;
		}
		if (mode == 0) {
			*(int*) ((char*) tbl + idx * 8 + 4) = entity->entity_id.s32;
		}
	}
	/* The original keeps the scratch buffer pointer and its length in the dead a2/a3 argument homes
	 * ([ebp+0xc], [ebp+0x10]) and passes their addresses to gm_IsSlotNpcPerson, so no extra frame
	 * slot is allocated here; separate locals are spilled instead (object 0x208 frame instead of
	 * 0x204). */
	tbl = (int) buf;
	idx = 0x200;
	/* The original's zero-fill is the 24-byte hand-written block-fill prelude (archived
	 * docs/msvc6-c-shapes.md section 11, archived docs/codegen-walls.md section 6b); recorded C
	 * probes did not emit it. Reproduced with ordinary named operands. */
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (tbl);
		int fill_len_ = (int) (idx);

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
		mov edi, tbl         ; edi = destination
		mov ebx, idx         ; ebx = byte count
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
	hst_SplitFormatPrefix(token_text, buf, &tbl, &idx);
	io_FormatTextBuffer((void*) text_out, (int) buf, entity);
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
	/* The original's zero-fill is the 24-byte hand-written block-fill prelude (archived
	 * docs/msvc6-c-shapes.md section 11, archived docs/codegen-walls.md section 6b); no msvc6 C
	 * spelling emits it. Reproduced with ordinary named operands. */
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (p);
		int fill_len_ = (int) (n);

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
#pragma optimize("", on)

/* --- hst_HandleStadtkasse.c --- */
/* The reference builds a frame (push ebp; mov ebp,esp; sub esp,0x20c) and addresses the 0x200
 * scratch buffer off ebp; section 13 of archived docs/msvc6-c-shapes.md.
 *
 * The out-length of gm_IsSlotNpcPerson lives in the dead a4 argument home ([ebp+0x14]) while the
 * frame keeps only three slots. msvc6 only packs it there when the local is declared in its own
 * block after the block-fill (declaring it with the other locals spends a fourth slot and grows the
 * frame to 0x210); the same block shape keeps the caller's copy of a4 in esi, so the tail adds the
 * length in edx instead of reusing esi. */
#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049d720 */
/* ADDRESS: GOLDDE 0x004af2c0 */
int hst_HandleStadtkasse(int unused1, int unused2, int unused3, char* token_text, int text_out)
{
	char buf[0x200];
	char* p;
	int v = 0;
	int len;
	void* e;
	unsigned short k;

	e = gm_GetGuildHall(1);
	if (e == 0) {
		return 0;
	}
	e = gm_QueryEntities(*(int*) ((char*) e + 0x5d), 2, 6, 0, 0x115);
	if (e == 0) {
		return 0;
	}
	e = gm_QueryEntities(*(int*) ((char*) e + 0x14), 1, 5);
	while (e != 0) {
		k = *(unsigned short*) e;
		if (((OBJECT_PROTOTYPE*) (*(int*) &lpObjektePROT))[k].kind == 9) {
			v = *(int*) ((char*) e + 0xe);
			break;
		}
		e = gm_NextEntityQueryMatch();
	}
	len = 0x200;
	p = buf;
	/* The original's zero-fill is the 24-byte hand-written block-fill prelude (archived
	 * docs/msvc6-c-shapes.md section 11, archived docs/codegen-walls.md section 6b); recorded C
	 * probes did not emit it. Reproduced with ordinary named operands. */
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
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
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
	{
		int n;

		hst_SplitFormatPrefix(token_text, buf, &n, (int*) &p);
		n = atoi(token_text + n);
		io_FormatTextBuffer(
			(void*) text_out,
			(int) buf,
			gm_AmountToUnits((((float) n * 0.01f) * (float) v), gm_ActiveTownIndex),
			gm_ActiveTownIndex
		);
	}
	return 1;
}
#pragma optimize("", on)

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
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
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

/* --- hst_HandleRndReich.c --- */
#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049db20 */
/* ADDRESS: GOLDDE 0x004af6c0 */
int hst_HandleRndReich(int mode, int* pairs, int idx, char* text, void* out)
{
	char buf[0x200];
	int score[5];
	int found;
	unsigned short ids[5];
	int n;
	int sel;
	int i;
	int k;
	int v;
	int t;
	unsigned short w;
	Rec21c* r;
	int (*test)(int);

	score[0] = -10000000;
	score[1] = -10000000;
	score[2] = -10000000;
	score[3] = -10000000;
	score[4] = -10000000;
	found = 0;
	ids[0] = 0xffff;
	ids[1] = 0xffff;
	ids[2] = 0xffff;
	ids[3] = 0xffff;
	ids[4] = 0xffff;
	if (mode == 2) {
		return 0;
	}
	/* The fill pointer and the parse position live in separate blocks, so
	 * they share the reference's [ebp-0x10] slot; at function scope the asm
	 * operand lists weight the address-taken position above ids. */
	{
		int dst;

		n = 0x200;
		dst = (int) buf;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (dst);
			int fill_len_ = (int) (n);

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
	{
		int p;
		int rest;

		hst_SplitFormatPrefix(text, buf, &p, &rest);
		if (rest != 1 || (sel = atoi(text + p)) < 0 || sel > 2) {
			sel = 1;
		}
		if (sel == 0) {
			test = (int (*)(int)) gm_IsSlotActivePerson;
		}
		else if (sel == 1) {
			test = gm_IsSlotNpcPerson;
		}
		else {
			test = gm_IsSlotPlayerPerson;
		}
	}
	if (mode == 1) {
		r = gm_LookupEntityRecordById(pairs[idx * 2 + 1]);
		if (r == 0 || r->active <= 0) {
			return 0;
		}
		goto send;
	}
	for (i = 0; i < 768; i++) {
		if (test(i) != 0) {
			v = gm_CalcPersonWealth(i);
			if (v > score[4] &&
				hst_IsCandidateUnlisted((*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_id)) != 0) {
				score[4] = v;
				found |= 1;
				ids[4] = (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_index);
				for (k = 3; k >= 0; k--) {
					if (score[k + 1] > score[k]) {
						t = score[k];
						w = ids[k];
						score[k] = score[k + 1];
						score[k + 1] = t;
						ids[k] = ids[k + 1];
						ids[k + 1] = w;
					}
				}
			}
		}
	}
	if (found == 0) {
		return 0;
	}
	r = (Rec21c*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[ids[gm_RandomMod(5)]];
	if (mode == 0) {
		pairs[idx * 2 + 1] = r->key;
	}
send:
	io_FormatTextBuffer(out, (int) buf, r->id);
	return 1;
}
#pragma optimize("", on)

/* --- hst_HandleRndNpcEinwohner.c --- */
/* The reference builds a frame (push ebp; mov ebp,esp; sub esp,0x20c) and
 * addresses the 0x200 scratch buffer off ebp; section 13 of
 * archived docs/msvc6-c-shapes.md. */
#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049dd30 */
/* ADDRESS: GOLDDE 0x004af8d0 */
int hst_HandleRndNpcEinwohner(int selectionMode, int pairs, int idx, char* text, int out)
{
	char buf[0x200];
	char* entityRecord = 0;
	int wantGender = 0;
	int n = 0x200;
	char* p = buf;
	char* slotCursor;
	int i;
	int parsedOption;
	int flag;

	/* The original's zero-fill is the 24-byte hand-written block-fill prelude (archived
	 * docs/msvc6-c-shapes.md section 11, archived docs/codegen-walls.md section 6b); recorded C
	 * probes did not emit it. Reproduced with ordinary named operands. */
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (p);
		int fill_len_ = (int) (n);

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
		int len;

		hst_SplitFormatPrefix(text, buf, (int*) &p, &len);
		if (len != 1) {
			return 0;
		}
		parsedOption = atoi(text + (int) p);
	}
	if (parsedOption < 0 || parsedOption > 2) {
		return 0;
	}
	flag = 1;
	if (parsedOption == 0) {
		flag = 0;
	}
	else {
		wantGender = (parsedOption != 1);
	}
	if (selectionMode == 1) {
		entityRecord = gm_LookupEntityRecordById(*(int*) ((char*) pairs + idx * 8 + 4));
		if (entityRecord == 0 || *(unsigned char*) (entityRecord + 8) <= 0) {
			return 0;
		}
	}
	else {
		i = 0;
		slotCursor = gm_EntityIdField;
		while ((int) slotCursor < (int) (gm_EntityIdField + 0x65400)) {
			if (hst_IsCandidateUnlisted(*(int*) slotCursor) != 0) {
				entityRecord = slotCursor - 4;
				if (flag == 0 || *(unsigned char*) (slotCursor + 5) == wantGender) {
					if (gm_IsLivingPersonKind0(i) != 0) {
						break;
					}
					entityRecord = 0;
				}
			}
			slotCursor += 0x21c;
			i++;
		}
		if (entityRecord == 0) {
			return 0;
		}
	}
	if (selectionMode == 0) {
		*(int*) ((char*) pairs + idx * 8 + 4) = *(int*) (entityRecord + 4);
	}
	io_FormatTextBuffer((void*) out, (int) buf, *(unsigned short*) entityRecord);
	return 1;
}
#pragma optimize("", on)

/* --- hst_HandleRndHandelsherr.c --- */
#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049de80 */
/* ADDRESS: GOLD 0x004afa20 */
/* ADDRESS: GOLDDE 0x004afa20 */
int hst_HandleRndHandelsherr(int mode, int* pairs, int idx, char* text, void* out)
{
	char buf[0x200];
	int score[5];
	int found;
	unsigned short ids[5];
	int n;
	int i;
	int k;
	int v;
	int t;
	unsigned short w;
	Rec21c* r;

	score[0] = -10000000;
	score[1] = -10000000;
	score[2] = -10000000;
	score[3] = -10000000;
	score[4] = -10000000;
	found = 0;
	ids[0] = 0xffff;
	ids[1] = 0xffff;
	ids[2] = 0xffff;
	ids[3] = 0xffff;
	ids[4] = 0xffff;
	if (mode == 2) {
		return 0;
	}
	n = 0x200;
	/* Block scope lets the fill pointer and the parse position share one
	 * frame slot (same shape as hst_HandleRndReich). */
	{
		int dst;

		dst = (int) buf;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (dst);
			int fill_len_ = (int) (n);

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
	{
		int p;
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
	for (i = 0; i < 768; i++) {
		if (((Rec21c*) gm_EntitySlotTable)[i].cls >= 0x13 && ((Rec21c*) gm_EntitySlotTable)[i].cls <= 0x45 &&
			(((Rec21c*) gm_EntitySlotTable)[i].cls < 0x1f || ((Rec21c*) gm_EntitySlotTable)[i].cls > 0x21) &&
			(((Rec21c*) gm_EntitySlotTable)[i].cls < 0x28 || ((Rec21c*) gm_EntitySlotTable)[i].cls > 0x2d) &&
			(((Rec21c*) gm_EntitySlotTable)[i].cls < 0x34 || ((Rec21c*) gm_EntitySlotTable)[i].cls > 0x39) &&
			gm_IsSlotActivePerson(i) != 0) {
			v = gm_CalcPersonWealth(i);
			if (v > score[4] && hst_IsCandidateUnlisted(((Rec21c*) gm_EntitySlotTable)[i].key) != 0) {
				score[4] = v;
				found |= 1;
				ids[4] = ((Rec21c*) gm_EntitySlotTable)[i].id;
				for (k = 3; k >= 0; k--) {
					if (score[k + 1] > score[k]) {
						t = score[k];
						w = ids[k];
						score[k] = score[k + 1];
						score[k + 1] = t;
						ids[k] = ids[k + 1];
						ids[k + 1] = w;
					}
				}
			}
		}
	}
	if (found == 0) {
		return 0;
	}
	r = &((Rec21c*) gm_EntitySlotTable)[ids[gm_RandomMod(5)]];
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
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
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

/* --- hst_HandleFest.c --- */
/* ADDRESS: GOLDDETL 0x0049e230 */
/* ADDRESS: GOLDDE 0x004afdd0 */
int hst_HandleFest(int sel, int id, char* arg)
{
	char m[0xf8];

	if (*arg != '-') {
		return 0;
	}
	if (atoi(arg + 1) > 0) {
		memset(m, 0, sizeof(m));
		m[4] = 0x53;
		((HE_MESSAGE_HEADER*) m)->f_8.s32 = *(int*) (gm_CityEntity + 4);
		((HE_MESSAGE_HEADER*) m)->f_c.s32 = -1;
		m[0x36] = 1;
		m[0x58] = 0;
		*(pos14_7f4c00*) (m + 0x28) = (*&gm_GameTime);
		((HE_MESSAGE_HEADER*) m)->game_time_hour.s16 = 0xc;
		*(int*) (m + 0x2e) = 0;
		cm_SendCopyEntityData(m);
	}
	return 1;
}

/* --- hst_HandleBelagerungStart.c --- */
/* ADDRESS: GOLDDETL 0x0049e2e0 */
/* ADDRESS: GOLDDE 0x004afe80 */
int hst_HandleBelagerungStart(void)
{
	char m[0xf8];
	char* p;

	memset(m, 0, sizeof(m));
	m[4] = 0x7f;
	*(pos14_7f4c00*) (m + 0x28) = (*&gm_GameTime);
	((HE_MESSAGE_HEADER*) m)->f_c.s32 = -1;
	((HE_MESSAGE_HEADER*) m)->game_time_hour.s16 = 8;
	*(int*) (m + 0x2e) = 0;
	m[0x36] = 1;
	for (p = gm_EntityIdField; (int) p < (int) (gm_EntityIdField + 0x65400); p += 0x21c) {
		if (p[-2] == 6 || p[-2] == 7) {
			((HE_MESSAGE_HEADER*) m)->f_8.s32 = *(int*) p;
			*(int*) (m + 0x58) = *(int*) p;
			cm_SendCopyEntityData(m);
		}
	}
	return 1;
}

/* --- hst_HandleAufstand.c --- */
/* ADDRESS: GOLDDETL 0x0049e390 */
/* ADDRESS: GOLDDE 0x004aff30 */
int hst_HandleAufstand(void)
{
	char msg[0xf8];

	memset(msg, 0, sizeof(msg));
	msg[4] = 0x7d;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (gm_CityEntity + 4);
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
	msg[0x36] = 1;
	*(int*) (msg + 0x58) = 1;
	*(pos14_7f4c00*) (msg + 0x28) = (*&gm_GameTime);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s16 = 8;
	*(int*) (msg + 0x2e) = 0;
	cm_SendCopyEntityData(msg);
	return 1;
}

/* --- hst_CmdBrand.c --- */
/* ADDRESS: GOLDDETL 0x0049e420 */
/* ADDRESS: GOLDDE 0x004affc0 */
int hst_CmdBrand(void)
{
	char m[0xf8];

	memset(m, 0, sizeof(m));
	m[4] = 0x4e;
	((HE_MESSAGE_HEADER*) m)->f_8.s32 = *(int*) (gm_CityEntity + 4);
	((HE_MESSAGE_HEADER*) m)->f_c.s32 = -1;
	*(int*) (m + 0x58) = -1;
	m[0x36] = 1;
	*(int*) (m + 0x9c) = 1000;
	*(pos14_7f4c00*) (m + 0x28) = (*&gm_GameTime);
	((HE_MESSAGE_HEADER*) m)->game_time_hour.s16 = 7;
	cm_SendCopyEntityData(m);
	return 1;
}

/* --- hst_HandleWirbelsturm.c --- */
/* ADDRESS: GOLDDETL 0x0049e4b0 */
/* ADDRESS: GOLDDE 0x004b0050 */
int hst_HandleWirbelsturm(void)
{
	char m[0xf8];

	memset(m, 0, sizeof(m));
	m[4] = 0x50;
	((HE_MESSAGE_HEADER*) m)->f_8.s32 = *(int*) (gm_CityEntity + 4);
	((HE_MESSAGE_HEADER*) m)->f_c.s32 = -1;
	*(int*) (m + 0x58) = -1;
	m[0x36] = 2;
	*(int*) (m + 0x9c) = 1000;
	*(pos14_7f4c00*) (m + 0x28) = (*&gm_GameTime);
	((HE_MESSAGE_HEADER*) m)->game_time_hour.s16 = 0x10;
	cm_SendCopyEntityData(m);
	return 1;
}

/* --- hst_CmdStadtkasse.c --- */
/* Native body ends at 0x4b03d6; the stored 448-byte extent adds 10 alignment NOPs. */
/* ADDRESS: GOLDTL 0x004b0220 */
/* ADDRESS: GOLDDETL 0x0049e540 */
/* ADDRESS: GOLDDE 0x004b00e0 */
int hst_CmdStadtkasse(int unused1, int unused2, char* argText)
{
	if (*argText != '-') {
		return 0;
	}
	{
		int sign[2] = {-1, 1};
		char word[2][6] = {"MINUS", "PLUS"};
		float factor;
		int type;
		int i;
		int amount;
		int dir;
		char* cursor;
		char* e;
		OBJECT_INSTANCE* q;
		OBJECT_INSTANCE* item;

		cursor = argText + 1;
		for (i = 0; i < 2; i++) {
			if (memcmp(cursor, word[i], strlen(word[i])) == 0) {
				break;
			}
		}
		if (i >= 2) {
			return 0;
		}
		dir = sign[i];
		cursor += strlen(word[i]);
		if (*cursor != '_') {
			return 0;
		}
		cursor++;
		argText = (char*) atoi(cursor);
		if ((int) argText <= 0) {
			return 1;
		}
		e = gm_GetGuildHall(1);
		if (e == 0) {
			return 0;
		}
		q = gm_QueryEntities(((BUILDING_RECORD*) e)->object_list_head.s32, 2, 6, 0, 0x115);
		if (q == 0) {
			return 0;
		}
		item = gm_QueryEntities(q->children, 1, 5);
		if (item == 0) {
			return 1;
		}
		while (1) {
			type = g_item_def_table[item->type.u16 * 0x41];
			if (type == 9) {
				break;
			}
			item = gm_NextEntityQueryMatch();
			if (item == 0) {
				return 1;
			}
		}
		amount = item->quantity;
		if (amount <= 0) {
			return 1;
		}
		if (dir == -1) {
			factor = (int) argText * 0.01f;
			cm_RequestTransferCurrencyNoKill(-1, q->entity_id.s32, 0, (factor * amount));
		}
		else if (dir == 1) {
			factor = (int) argText * 0.01f;
			cm_RequestTransferCurrencyNoKill(q->entity_id.s32, -1, 0, (factor * amount));
		}
		return 1;
	}
	return 0;
}

/* --- hst_HandleVermoegenSteuer.c --- */
/* ADDRESS: GOLDDETL 0x0049e700 */
/* ADDRESS: GOLDDE 0x004b02a0 */
int hst_HandleVermoegenSteuer(int sel, int id, char* arg)
{
	void* city;
	OBJECT_INSTANCE* obj;
	float scale;
	int i;

	city = gm_GetGuildHall(1);
	if (city == 0) {
		return 0;
	}
	obj = gm_QueryEntities(((BUILDING_RECORD*) city)->object_list_head.s32, 2, 6, 0, 0x115);
	if (obj == 0) {
		return 0;
	}
	if (*arg != '-') {
		return 0;
	}
	scale = (float) atoi(arg + 1) * 0.01f;
	for (i = 0; i < 0x300; i++) {
		if (gm_IsSlotActivePerson(i) != 0) {
			cm_RequestTransferCurrencyNoKill(
				obj->entity_id.s32,
				*(int*) (gm_EntityIdField + i * 0x21c),
				0,
				((float) gm_CalcPersonWealth(*(unsigned short*) (gm_EntityIdField + i * 0x21c - 4)) * scale)
			);
		}
	}
	return 1;
}

/* --- hst_HandleVermoegen.c --- */
/* ADDRESS: GOLD 0x004b0360 */
/* ADDRESS: GOLDTL 0x004b04a0 */
/* ADDRESS: GOLDDETL 0x0049e7c0 */
/* ADDRESS: GOLDDE 0x004b0360 */
int hst_HandleVermoegen(int* entries, int index, char* text)
{
	int sign[2] = {-1, 1};
	char names[2][6] = {"MINUS", "PLUS"};
	ENTITY_SLOT* e;
	float f;
	int amount;
	int i;

	if (entries == 0 || index >= 8) {
		return 0;
	}
	e = gm_LookupEntityRecordById(entries[index * 2 + 1]);
	if (e == 0) {
		return 0;
	}
	if (*text != '-') {
		return 0;
	}
	text++;
	for (i = 0; i < 2; i++) {
		if (memcmp(text, names[i], strlen(names[i])) == 0) {
			break;
		}
	}
	if (i >= 2) {
		return 0;
	}
	text += strlen(names[i]);
	if (*text != '_') {
		return 0;
	}
	text++;
	f = atoi(text) * 0.01f;
	amount = (gm_AccumulateTyped2((char*) e) * f);
	if (sign[i] == -1) {
		cm_RequestTransferCurrencyNoKill(-1, e->entity_id.s32, 0, amount);
	}
	else {
		cm_RequestTransferCurrencyNoKill(e->entity_id.s32, -1, 0, amount);
	}
	return 1;
}

/* --- hst_HandleAnsehenBeiAmtstraegern.c --- */
/* ADDRESS: GOLD 0x004b04a0 */
/* ADDRESS: GOLDTL 0x004b05e0 */
/* ADDRESS: GOLDDETL 0x0049e900 */
/* ADDRESS: GOLDDE 0x004b04a0 */
int hst_HandleAnsehenBeiAmtstraegern(int* record, int index, char* text)
{
	ENTITY_SLOT* e;
	int n;
	int i;

	if (record == 0 || index >= 8) {
		return 0;
	}
	e = gm_LookupEntityRecordById(record[index * 2 + 1]);
	if (e == 0) {
		return 0;
	}
	if (*text != '-') {
		return 0;
	}
	{
		int sign[2] = {-1, 1};
		char names[2][6] = {"MINUS", "PLUS"};

		text++;
		for (i = 0; i < 2; i++) {
			if (memcmp(text, names[i], strlen(names[i])) == 0) {
				break;
			}
		}
		if (i >= 2) {
			return 0;
		}
		text += strlen(names[i]);
		if (*text != '_') {
			return 0;
		}
		text++;
		n = atoi(text) * sign[i] * 2;
	}
	for (i = 0; i < 768; i++) {
		if (gm_IsSlotActivePerson(i) != 0 &&
			(gm_EntitySlotTable[i * 540 + 0x166] != 0 || gm_EntitySlotTable[i * 540 + 0x169] != 0)) {
			cm_RequestCopyEntityData(e->entity_id.s32, *(int*) (gm_EntitySlotTable + i * 540 + 4), n, 1);
		}
	}
	return 1;
}

/* --- hst_HandleKillPlayer.c --- */
/* ADDRESS: GOLD 0x004b05e0 */
/* ADDRESS: GOLDTL 0x004b0720 */
/* ADDRESS: GOLDDETL 0x0049ea40 */
/* ADDRESS: GOLDDE 0x004b05e0 */
int hst_HandleKillPlayer(char* record, int index)
{
	char* p;

	if (record != 0 && index < 8) {
		p = gm_LookupEntityRecordById(*(int*) (record + index * 8 + 4));
		if (p != 0) {
			gm_ApplyEntityHealthDelta(((ENTITY_SLOT*) p)->entity_index.s16, -(gm_GetEntityHealth(p) + 1.0f));
			return 1;
		}
	}
	return 0;
}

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

/* --- hst_HandleStrafeKerker.c --- */
/* ADDRESS: GOLD 0x004b08e0 */
/* ADDRESS: GOLDTL 0x004b0a20 */
/* ADDRESS: GOLDDETL 0x0049ed40 */
/* ADDRESS: GOLDDE 0x004b08e0 */
int hst_HandleStrafeKerker(int* record, int slot, char* arg)
{
	char c = 0;
	char* e;

	if (*arg != '-') {
		return 0;
	}
	c = atoi(arg + 1);
	if (record == 0 || slot >= 8) {
		return 0;
	}
	e = gm_LookupEntityRecordById(record[slot * 2 + 1]);
	if (e == 0) {
		return 0;
	}
	cm_BeginPacketFieldDelta(e, ((ENTITY_SLOT*) e)->entity_id.s32);
	cm_AppendPacketFieldValue(1, 1, 0x1b1, &c);
	cm_RequestChangeAttribute();
	return 1;
}
