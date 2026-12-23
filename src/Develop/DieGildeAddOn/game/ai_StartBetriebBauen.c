#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#pragma optimize("y", off)

int gm_MapBuildingCatToGuildSlot(int);
int gm_CheckStatLevel(int, int);
int gm_GetOppositeStatIndex(int);
int gm_GetTypeProductValue(int);
int gm_JobToBuildingType(int);
int gm_MapEntityStatRange(int);
int gm_MapZunftToBuildingCategory(int);
int gm_CalculateGebaeudeValue(unsigned char*, int);
int gm_CalcBuildingCost(short*, int);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);
static const float flt_neg_0_5 = -0.5f;

/* ADDRESS: GOLDTL 0x00498670 */
/* ADDRESS: GOLDDETL 0x004870e0 */
/* ADDRESS: GOLDDE 0x00498c70 */
/* ADDRESS: GOLD 0x00498c60 */
int ai_StartBetriebBauen(int target_action, short* ent, int mode, Cmd* out1, Cmd* out2)
{
	Cmd o1;
	Cmd o2;
	Cmd c1;
	Cmd c2;
	unsigned char* p;
	int slot;
	int count;
	int ones;
	int sum;
	int idx;
	int tmp;
	Cmd* clear_destination;
	int clear_byte_count;
	int cap;
	int ratio;
	int act;
	int type;
	int v;
	int t;

	sum = 0;
	ones = 0;
	count = 0;
	cap = (*((char*) ent + 2) == 5) + 2;
	slot = 0;
	if (*((char*) ent + 2) == 3) {
		return 0;
	}
	if (target_action != 0) {
		return 0;
	}
	if (mode == 0) {
		if (out1->kind != 0) {
			return 0;
		}
	}
	else if (mode == 1 && out1->kind != 5) {
		return 0;
	}
	v = gm_GetSeasonTreasury(ent, gm_ActiveTownIndex);
	ratio = ((float) v * 0.660000026f);
	c2.kind = 0;
	c2.f1 = 0;
	c2.f2 = 0;
	for (idx = 0; idx < 0x100; idx++) {
		if (((BUILDING_RECORD*) lpGebaeudeINST)[idx].type.u8 != 0 &&
			((BUILDING_RECORD*) lpGebaeudeINST)[idx].slot_index.s16 == *ent) {
			p = (unsigned char*) &(
				(BUILDING_PROTOTYPE*) lpGebaeudePROT
			)[((BUILDING_RECORD*) lpGebaeudeINST)[idx].type.u8];
			type = gm_MapBuildingCatToGuildSlot(((BUILDING_PROTOTYPE*) p)->category);
			if (type > 0 && type < 0x10) {
				sum += ((BUILDING_PROTOTYPE*) p)->level;
				count++;
				if (((BUILDING_PROTOTYPE*) p)->level == 1) {
					ones++;
				}
			}
		}
	}
	if (sum != 0) {
		unsigned char* other;

		other = *(unsigned char**) ((char*) ent + 0x170);
		if (other == 0 || (*other != 7 && (tmp = (int) ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*other].level -
												 (int) ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[4].level + 1,
										   (float) tmp / (float) sum < 0.33f))) {
			{
				Cmd* clear_destination;
				int clear_byte_count;

				clear_byte_count = 0x18;
				clear_destination = &o1;
#ifdef NOASM
				{
					char* fill_dst_ = (char*) (clear_destination);
					int fill_len_ = (int) (clear_byte_count);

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
				mov edi, clear_destination ; edi = destination
				mov ebx, clear_byte_count  ; ebx = byte count
				xor eax, eax               ; fill value 0
				lea ecx, [edi+edi*2]       ; ecx = 3 * destination
				and ecx, 3                 ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx               ; bytes left after the head
				jle short L104             ; too short for the aligned path: do it all bytewise
				rep stosb                  ; fill one byte at a time
				mov ecx, ebx               ; ecx = bytes after the head
				and ebx, 3                 ; ebx = tail bytes
				shr ecx, 2                 ; ecx = whole dwords
				rep stosd                  ; fill four bytes at a time
			L104:
				add ecx, ebx               ; ecx = remaining bytes
				rep stosb                  ; fill one byte at a time
			}
			/* clang-format on */
#endif
			}
			clear_byte_count = 0x18;
			clear_destination = &o1; /* native clears o1 twice and leaves o2 as is */
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (clear_destination);
				int fill_len_ = (int) (clear_byte_count);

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
				mov edi, clear_destination ; edi = destination
				mov ebx, clear_byte_count  ; ebx = byte count
				xor eax, eax               ; fill value 0
				lea ecx, [edi+edi*2]       ; ecx = 3 * destination
				and ecx, 3                 ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx               ; bytes left after the head
				jle short L107             ; too short for the aligned path: do it all bytewise
				rep stosb                  ; fill one byte at a time
				mov ecx, ebx               ; ecx = bytes after the head
				and ebx, 3                 ; ebx = tail bytes
				shr ecx, 2                 ; ecx = whole dwords
				rep stosd                  ; fill four bytes at a time
			L107:
				add ecx, ebx               ; ecx = remaining bytes
				rep stosb                  ; fill one byte at a time
			}
			/* clang-format on */
#endif
			t = ai_StartWohnsitzBauen(0x13, ent, 0, &o1, &o2);
			if (t != 0) {
				*out1 = o1;
				*out2 = o2;
				return t;
			}
		}
	}
	if (out1->kind != 0) {
		return 0;
	}
	for (idx = 0; idx < 0x100; idx++) {
		p = (unsigned char*) &((BUILDING_RECORD*) lpGebaeudeINST)[idx];
		if (*p != 0 && *(short*) (p + 0x27) == *ent && (p[0x5a] & 0x41) == 0) {
			BUILDING_PROTOTYPE* proto;

			proto = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(int) *p];
			if (proto->level < proto->level_limit) {
				v = gm_MapBuildingCatToGuildSlot(proto->category);
				t = gm_CheckStatLevel(*(unsigned short*) ent, v);
				if (t != 0) {
					t = gm_GetOppositeStatIndex(t);
					t = t / 2 + t % 2;
					if (t > proto->level && v != 7) {
						tmp = ((float) gm_GetTypeProductValue(*p + 1) * 0.3f);
						if (ratio < tmp) {
							if ((float) (tmp - ratio) / (float) tmp < 0.25f) {
								out1->f2 = tmp - ratio;
								out1->kind = 0x12;
								return ai_StartKreditNehmen(0x13, ent, mode, out1, out2);
							}
							return 0;
						}
						out1->kind = 5;
						out1->f1 = *p + 1;
						out1->f2 = 1;
						out2->kind = 4;
						out2->f1 = *(int*) (p + 1);
						out2->f2 = 1;
						return 0x13;
					}
					else if (v == 7 && t > proto->level) {
						slot = *p + 1;
					}
				}
			}
		}
	}
	if ((*(unsigned int*) ((char*) ent + 0x1c8) & 0x1000000) != 0) {
		return 0;
	}
	if (count > 3) {
		return 0;
	}
	if (ones > 0 && slot == 0) {
		if (ones > cap) {
			return 0;
		}
		if ((int) gm_GameTime.a % 8 != *(unsigned int*) ((char*) ent + 4) % 8) {
			return 0;
		}
	}
	if (slot == 0) {
		slot = gm_JobToBuildingType(*(unsigned char*) ((char*) ent + 0x164));
		if (slot == 0) {
			return 0;
		}
	}
	c1.kind = 5;
	c1.f1 = slot;
	c1.f2 = 1;
	c2.kind = 0;
	c2.f1 = 0;
	c2.f2 = 0;
	act = ai_PrepareBuildSite(0, ent, mode, &c1, &c2, 1);
	if (act != 0) {
		v = gm_CalcBuildingCost(ent, c1.f1);
		if (ratio >= v) {
			goto accept;
		}
		if ((float) (v - ratio) / (float) v < 0.25f) {
			out1->f2 = v - ratio;
			out1->kind = 0x12;
			return ai_StartKreditNehmen(0, ent, mode, out1, out2);
		}
		return 0;
	}
	{
		int limit;
		int price;
		int value;
		HE_ACTION_RECORD* e;

		v = gm_MapEntityStatRange(*(unsigned char*) ((char*) ent + 0x164));
		t = gm_MapZunftToBuildingCategory(v);
		limit = gm_GetOppositeStatIndex(*(unsigned char*) ((char*) ent + 0x164));
		limit = limit % 2 + limit / 2;
		if (t == 0x10) {
			limit = 3;
		}
		c1.kind = 0;
		c2.kind = 0;
		p = (unsigned char*) gm_StartFilteredEntitySearch(1, 5, t);
		while (c1.kind == 0 && p != 0) {
			if ((int) ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(int) *p].level <= limit && (p[0x5a] & 2) != 0) {
				e = he_StartHandlungSearch(1, 0, 0x1b);
				while (e != 0) {
					if (e->f_ac.s32 == *(int*) (p + 1)) {
						price = e->f_b0;
						if (ratio < price) {
							value = gm_CalculateGebaeudeValue(p, (char) p[0x5c]);
							ratio = price - ratio;
							if ((float) ratio / (float) price <
								(((float) (price - value) / (float) value) * flt_neg_0_5 + 0.25f)) {
								out1->f2 = ratio;
								out1->kind = 0x12;
								return ai_StartKreditNehmen(0x13, ent, mode, out1, out2);
							}
							return 0;
						}
						c1.kind = 4;
						c1.f1 = *(int*) (p + 1);
						c1.f2 = 1;
						c2.kind = 8;
						c2.f1 = e->serial;
						break;
					}
					e = he_fn_Handlung();
				}
			}
			p = (unsigned char*) gm_FindNextFilteredEntity();
		}
		if (c1.kind == 4 && c2.kind == 8) {
		accept:
			*out1 = c1;
			*out2 = c2;
			return 0x13;
		}
	}
	return 0;
}
unsigned char _dpad_85ab90[54464];
