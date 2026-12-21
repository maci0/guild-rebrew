#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

#if defined(REBREW_GOLD)
extern unsigned char* lpGebaeudeINST;
#endif

/* SIZE 0xb4; recipe calculation record (see ai_EvalRecipePriceRatios). */
typedef struct Calc {
	int id;
	int count;
	int goods[10];
	int need[10];
	int price[10];
	float ratio[10];
	float avg;
	int best;
	int worst;
} Calc;

/* lpGebaeudePROT row (0x24d bytes). */
typedef struct {
	unsigned char type;
	char pad1[0x246];
	unsigned char level;
	char pad248[5];
} GebProt_49f6d0;

int gm_MapBuildingCatToGuildSlot(int);
int ai_EvalRecipePriceRatios(Calc*);
unsigned short gm_RandomMod(int);

/* ADDRESS: GOLDTL 0x0049f6d0 */
/* ADDRESS: GOLDDETL 0x0048e100 */
/* ADDRESS: GOLDDE 0x0049fc90 */
unsigned int ai_StartZunftPreismanipulation(
	int parent_method,
	unsigned short* actorEntity,
	int* selection_mode,
	char* price_order
)
{
	Calc calc[7];
	int matched[7];
	int total[7];
	int ids[7];
	float scores[7];
	unsigned char* ent;
	GebProt_49f6d0* rec;
	int off;
	int i;
	int kind;
	unsigned __int64 bits;
	int k;
	int best;
	int tie;
	float score;
	int clear_byte_count;
	int* clear_destination;

	if (parent_method != 0 || selection_mode != 0) {
		return 0;
	}
	if (gm_CheckZunftPreismanipulation((char*) actorEntity) != 1) {
		return 0;
	}
	clear_byte_count = sizeof(matched);
	clear_destination = matched;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (clear_destination);
		int fill_len_ = (int) (clear_byte_count);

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
		mov edi, clear_destination ; edi = destination
		mov ebx, clear_byte_count  ; ebx = byte count
		xor eax, eax               ; fill value 0
		lea ecx, [edi+edi*2]       ; ecx = 3 * destination
		and ecx, 3                 ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx               ; bytes left after the head
		jle short L63              ; too short for the aligned path: do it all bytewise
		rep stosb                  ; fill one byte at a time
		mov ecx, ebx               ; ecx = bytes after the head
		and ebx, 3                 ; ebx = tail bytes
		shr ecx, 2                 ; ecx = whole dwords
		rep stosd                  ; fill four bytes at a time
	L63:
		add ecx, ebx               ; ecx = remaining bytes
		rep stosb                  ; fill one byte at a time
	}
	/* clang-format on */
#endif
	clear_byte_count = sizeof(total);
	clear_destination = total;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (clear_destination);
		int fill_len_ = (int) (clear_byte_count);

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
		mov edi, clear_destination ; edi = destination
		mov ebx, clear_byte_count  ; ebx = byte count
		xor eax, eax               ; fill value 0
		lea ecx, [edi+edi*2]       ; ecx = 3 * destination
		and ecx, 3                 ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx               ; bytes left after the head
		jle short L66              ; too short for the aligned path: do it all bytewise
		rep stosb                  ; fill one byte at a time
		mov ecx, ebx               ; ecx = bytes after the head
		and ebx, 3                 ; ebx = tail bytes
		shr ecx, 2                 ; ecx = whole dwords
		rep stosd                  ; fill four bytes at a time
	L66:
		add ecx, ebx               ; ecx = remaining bytes
		rep stosb                  ; fill one byte at a time
	}
	/* clang-format on */
#endif
	clear_byte_count = sizeof(ids);
	clear_destination = ids;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (clear_destination);
		int fill_len_ = (int) (clear_byte_count);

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
		mov edi, clear_destination ; edi = destination
		mov ebx, clear_byte_count  ; ebx = byte count
		xor eax, eax               ; fill value 0
		lea ecx, [edi+edi*2]       ; ecx = 3 * destination
		and ecx, 3                 ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx               ; bytes left after the head
		jle short L69              ; too short for the aligned path: do it all bytewise
		rep stosb                  ; fill one byte at a time
		mov ecx, ebx               ; ecx = bytes after the head
		and ebx, 3                 ; ebx = tail bytes
		shr ecx, 2                 ; ecx = whole dwords
		rep stosd                  ; fill four bytes at a time
	L69:
		add ecx, ebx               ; ecx = remaining bytes
		rep stosb                  ; fill one byte at a time
	}
	/* clang-format on */
#endif
	for (off = 0; off < 0xa900; off += 0xa9) {
		ent = lpGebaeudeINST + off;
		if (ent[0] == 0) {
			continue;
		}
		if (*(unsigned short*) (ent + 0x27) == 0xffff) {
			continue;
		}
		rec = &((GebProt_49f6d0*) lpGebaeudePROT)[ent[0]];
		bits = 0;
		if (rec->type > 0x1f) {
			bits = (unsigned __int64) (1u << (rec->type - 0x20)) << 32;
		}
		else {
			bits = 1u << rec->type;
		}
		if (((unsigned int) bits & 0x744180) == 0 && ((unsigned int) (bits >> 32) & 0) == 0) {
			continue;
		}
		kind = gm_MapBuildingCatToGuildSlot(rec->type);
		if (kind == 0 || kind > 7) {
			continue;
		}
		kind--;
		if (*(unsigned short*) (ent + 0x27) == actorEntity[0]) {
			matched[kind] += rec->level;
		}
		total[kind] += rec->level;
		if (ids[kind] == 0) { /* NOLINT(bugprone-branch-clone): preserve native candidate selection order. */
			ids[kind] = ent[0];
		}
		else if (((GebProt_49f6d0*) lpGebaeudePROT)[ids[kind]].level < rec->level) {
			ids[kind] = ent[0];
		}
	}
	k = -1;
	best = -1;
	for (i = 0; i < 7; i++) {
		int count;
		int have;

		scores[i] = -1.0f;
		calc[i].id = ids[i];
		calc[i].count = 0;
		count = total[i];
		if (count >= 0xf) {
			count = 0xf;
		}
		have = matched[i];
		if (have >= 0xf) {
			have = 0xf;
		}
		total[i] = count;
		matched[i] = have;
		if (count > 0 && ai_EvalRecipePriceRatios(&calc[i])) {
			score = ((float) total[i] + 1.0f - (float) matched[i]) / (float) total[i] *
					((16.0f - (float) matched[i]) * 0.06666667f) * calc[i].avg;
			scores[i] = score;
			if (k == -1) {
				k = i;
			}
			else if (score < scores[k]) {
				k = 1;
			}
			if (best == -1) { /* NOLINT(bugprone-branch-clone): native tests best == -1 first, like k. */
				best = i;
			}
			else if (scores[best] < score) {
				best = i;
			}
		}
	}
	if (k == -1 || best == -1 || k == best) {
		return 0;
	}
	tie = 0;
	if (calc[k].avg > 1.0f || matched[k] == 0) {
		if (calc[best].avg < 1.0f) {
			return 0;
		}
		if (matched[best] * 2 + 1 >= total[best]) {
			return 0;
		}
		tie = -1;
	}
	if (calc[best].avg < 1.0f || matched[best] * 2 + 1 >= total[best]) {
		if (calc[k].avg > 1.0f) {
			return 0;
		}
		if (matched[k] == 0) {
			return 0;
		}
		tie = 1;
	}
	else if (tie == 0) {
		tie = (gm_RandomMod(4) & 0xffff) - 1;
	}
	if (tie == -1 || tie == 1) {
		*price_order = 0x15;
		*(int*) (price_order + 4) = k + 1;
		*(int*) (price_order + 0x10) = tie;
		return 0x36;
	}
	return 0;
}
