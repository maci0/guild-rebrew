/* SIZE 0x21c */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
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

Rec21c* gm_LookupEntityRecordById(int);
void io_FormatTextBuffer(void*, int, ...);
int atoi(char*);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
unsigned short gm_RandomMod(int);

#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049de80 */
/* ADDRESS: GOLD 0x004afa20 */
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
		/* clang-format off */
		__asm {
		mov edi, dst
		mov ebx, n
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
