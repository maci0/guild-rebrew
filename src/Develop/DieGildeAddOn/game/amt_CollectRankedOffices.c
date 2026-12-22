#include "Develop/DieGildeAddOn/game/aemter.h"
#include "Develop/DieGildeAddOn/game/client_data.h"

#include <string.h>

typedef struct {
	int type;
	float score;
	unsigned char rank;
	char pad9[3];
} OFFICE_PICK;

/* Inferred name; Gold4e733d..4e7369 clears n*4 bytes before initializing the 12-byte entries. */
/* ADDRESS: GOLD 0x004e7320 */
/* ADDRESS: GOLDDE 0x004e7320 */
int amt_CollectRankedOffices(char* who, int n, OFFICE_PICK* picks, int* full_out)
{
	OFFICE_SLOT* slot;
	union {
		int i;
		float f;
	} u;
	int count;
	int full;
	int j;
	int k;
	int t;
	int better;
	unsigned char need;

	count = full = 0;
	if (n <= 0) {
		return 0;
	}
	u.i = n * 4;
	{
		int n2;
		n2 = (int) (*(volatile int*) &u.i);
#ifdef NOASM
		{
			char* fill_dst_ = (char*) picks;
			int fill_len_ = (int) n2;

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
			mov edi, picks       ; edi = destination
			mov ebx, n2          ; ebx = byte count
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
	j = n - 1;
	if (j >= 0) {
		do {
			picks[j].score = -100.0f;
			picks[j].type = 0;
			picks[j].rank = 0;
			j--;
		} while (j >= 0);
	}
	slot = (OFFICE_SLOT*) amt_OfficeSlots;
	while (1) {
		if ((int) slot >= (int) ((OFFICE_SLOT*) amt_OfficeSlots + 30)) {
			break;
		}
		u.f = 0.0f;
		if (slot->status == 3) {
			t = slot->mamt;
			if (amt_GetOfficeAffinity((unsigned char*) who, t, &u.f) != 0) {
				if (slot->pcount >= 4) {
					full = 1;
				}
				else {
					better = 0;
					j = n - 1;
					while (j >= 0) {
						if (better) {
							break;
						}
						if (picks[j].type == t) {
							better = 1;
						}
						j--;
					}
					if (!better) {
						j = n - 1;
						need = (unsigned char) amt_OfficeRoleTemplates[t].role_level;
						better = 0;
						while (j >= 0) {
							if (picks[j].rank < need) {
								j--;
								continue;
							}
							if (picks[j].rank != need || !(picks[j].score <= u.f)) {
								better = 1;
								break;
							}
							j--;
						}
						if (j == -1) {
							j = 0;
							if (picks[0].rank < need || (picks[0].rank == need && picks[0].score <= u.f)) {
								better = 1;
							}
						}
						if (better) {
							count++;
							for (k = n - 1; k > j; k--) {
								picks[k].rank = picks[k - 1].rank;
								picks[k].score = picks[k - 1].score;
								picks[k].type = picks[k - 1].type;
							}
							picks[j].rank = amt_OfficeRoleTemplates[slot->mamt].role_level;
							picks[j].score = u.f;
							picks[j].type = slot->mamt;
						}
					}
				}
			}
		}
		slot++;
	}
	if (full_out != 0) {
		*full_out = full;
	}
	return count < n ? count : n;
}
