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
	int idx;
	int bit_lo;
	int bit_hi;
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
	__asm {
		mov edi, clear_destination
		mov ebx, clear_byte_count
		xor eax, eax
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short L63
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	L63:
		add ecx, ebx
		rep stosb
	}
	clear_byte_count = sizeof(total);
	clear_destination = total;
	__asm {
		mov edi, clear_destination
		mov ebx, clear_byte_count
		xor eax, eax
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short L66
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	L66:
		add ecx, ebx
		rep stosb
	}
	clear_byte_count = sizeof(ids);
	clear_destination = ids;
	__asm {
		mov edi, clear_destination
		mov ebx, clear_byte_count
		xor eax, eax
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short L69
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	L69:
		add ecx, ebx
		rep stosb
	}
	ent = lpGebaeudeINST;
	for (off = 0; off < 0xa900; off += 0xa9, ent += 0xa9) {
		if (ent[0] == 0) {
			continue;
		}
		if (*(unsigned short*) (ent + 0x27) == 0xffff) {
			continue;
		}
		idx = ent[0];
		bit_lo = 0;
		rec = &((GebProt_49f6d0*) lpGebaeudePROT)[idx];
		bit_hi = 0;
		if (rec->type > 0x1f) {
			bit_hi = 1 << (rec->type - 0x20);
		}
		else {
			bit_lo = 1 << rec->type;
		}
		if ((bit_lo & 0x744180) == 0 && (bit_hi & 0) == 0) {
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
			ids[kind] = idx;
		}
		else if (((GebProt_49f6d0*) lpGebaeudePROT)[ids[kind]].level < rec->level) {
			ids[kind] = idx;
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
		if (count > 0xf) {
			count = 0xf;
		}
		have = matched[i];
		if (have > 0xf) {
			have = 0xf;
		}
		total[i] = count;
		matched[i] = have;
		if (count >= 1 && ai_EvalRecipePriceRatios(&calc[i])) {
			score = ((float) total[i] + 1.0f - (float) matched[i]) / (float) total[i] *
					((16.0f - (float) matched[i]) * 0.06666667f) * calc[i].avg;
			scores[i] = score;
			if (k == -1) {
				k = i;
			}
			else if (score < scores[k]) {
				k = 1;
			}
			if (best == -1 || scores[best] < score) {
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
	if (calc[best].avg < 1.0f) {
		goto check_target;
	}
	if (matched[best] * 2 + 1 < total[best]) {
		goto random_tie;
	}
check_target:
	if (calc[k].avg > 1.0f) {
		return 0;
	}
	if (matched[k] == 0) {
		return 0;
	}
	tie = 1;
	goto set_result;
random_tie:
	if (tie == 0) {
		tie = (gm_RandomMod(4) & 0xffff) - 1;
	}
	if (tie != -1 && tie != 1) {
		return 0;
	}
set_result:
	*price_order = 0x15;
	*(int*) (price_order + 4) = k + 1;
	*(int*) (price_order + 0x10) = tie;
	return 0x36;
}
