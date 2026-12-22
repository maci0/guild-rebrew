extern unsigned char g_slot_table[];
extern void* gm_CityEntity;

int gm_LookupEntityRecordById(int);
int gm_CheckEntityAgeLimit(unsigned int);
int gm_IsNpcEntityState(void*);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);

/* ADDRESS: GOLDTL 0x005cf720 */
/* ADDRESS: GOLD 0x005c3510 */
/* ADDRESS: GOLDDETL 0x005b1140 */
/* ADDRESS: GOLDDE 0x005c33c0 */
int gm_MatchesTargetFilter(unsigned int self, unsigned int candidate, unsigned char* p, int unused)
{
	unsigned int off;
	unsigned int idx;
	unsigned int flags;
	int i;
	unsigned short* q;
	float f;
	int b4;
	int b5;
	int b7;
	unsigned int cand;
	unsigned char* pp;

	cand = candidate;
	if ((unsigned short) self == (unsigned short) cand) {
		goto ret0;
	}
	idx = cand & 0xffff;
	off = idx * 0x21c;
	if (*(unsigned short*) (g_slot_table + off) == 0xffff) {
		goto ret0;
	}
	if (g_slot_table[off + 0x1b1] > 0) {
		goto ret0;
	}
	if ((g_slot_table + off) == (unsigned char*) gm_CityEntity) {
		goto ret0;
	}
	pp = p;
	if (!pp) {
		goto ret1;
	}
	flags = *(unsigned int*) (pp + 4);
	if (!flags) {
		goto ret1;
	}
	if (g_slot_table[off + 2] >= 10) {
		goto ret0;
	}
	if (p[0x14] & 2) {
		i = 0;
		q = (unsigned short*) (p + 0x1c);
		do {
			if ((unsigned short) cand == (unsigned short) *q && *q != 0xffff) {
				goto ret0;
			}
			i++;
			q++;
		} while (i < 4);
	}
	if (flags & 0x3ffff) {
		if ((flags & 1) && g_slot_table[off + 9] == 1) {
			goto ret0;
		}
		if ((flags & 2) && !g_slot_table[off + 9]) {
			goto ret0;
		}
		if ((flags & 0x1000) && *(int*) (g_slot_table + off + 0x5c) != -1) {
			i = gm_LookupEntityRecordById(*(int*) (g_slot_table + off + 0x5c));
			if (i && *(unsigned char*) (i + 8) > 0) {
				goto ret0;
			}
		}
		flags = *(unsigned int*) (p + 4);
		if ((flags & 4) &&
			*(short*) (g_slot_table + off + 0x50) != *(short*) (g_slot_table + (self & 0xffff) * 0x21c + 0x50) &&
			*(int*) (g_slot_table + off + 0x5c) != *(int*) (g_slot_table + (self & 0xffff) * 0x21c + 4)) {
			goto ret0;
		}
		if (flags & 8) {
			if (*(short*) (g_slot_table + off + 0x50) == *(short*) (g_slot_table + (self & 0xffff) * 0x21c + 0x50)) {
				goto ret0;
			}
			if (*(int*) (g_slot_table + off + 0x5c) == *(int*) (g_slot_table + (self & 0xffff) * 0x21c + 4)) {
				goto ret0;
			}
		}
		if ((flags & 0x40) && g_slot_table[off + 2] != 1) {
			goto ret0;
		}
		if (flags & 0x10) {
			if (!g_slot_table[off + 0x165]) {
				goto ret0;
			}
			if (g_slot_table[off + 2]) {
				goto ret0;
			}
		}
		if ((flags & 0x100) && g_slot_table[off + 2] != 6 && g_slot_table[off + 2] != 7 &&
			(g_slot_table[off + 2] != 5 && !g_slot_table[off + 0x166]) && !g_slot_table[off + 0x169]) {
			goto ret0;
		}
		if ((flags & 0x200) && !gm_CheckEntityAgeLimit(cand)) {
			goto ret0;
		}
		if ((*(unsigned int*) (pp + 4) & 0x400) && gm_CheckEntityAgeLimit(cand)) {
			goto ret0;
		}
		flags = *(unsigned int*) (p + 4);
		if ((flags & 0x2000) && *(int*) (g_slot_table + off + 0x184)) {
			goto ret0;
		}
		if (flags & 0x4000) {
			if (g_slot_table[off + 2] == 6) {
				goto ret0;
			}
			if (g_slot_table[off + 2] == 7) {
				goto ret0;
			}
			if (g_slot_table[off + 2] == 5) {
				goto ret0;
			}
		}
		if ((flags & 0x8000) && (g_slot_table[off + 2] != 6 && g_slot_table[off + 2] != 7) &&
			g_slot_table[off + 2] != 5) {
			goto ret0;
		}
		if ((flags & 0x800) && !g_slot_table[off + 0x166] && !g_slot_table[off + 0x169]) {
			goto ret0;
		}
		if ((flags & 0x10000) && !*(int*) (g_slot_table + off + 0x170)) {
			goto ret0;
		}
		if ((flags & 0x20000) && (*(unsigned int*) (g_slot_table + off + 0x1c8) & 0x800000)) {
			goto ret0;
		}
		if ((flags & 0x20) && (*(unsigned int*) (g_slot_table + off + 0x1c8) & 0x40000000)) {
			goto ret0;
		}
		if ((flags & 0x80) && !*(int*) (g_slot_table + off + 0x1f0)) {
			goto ret0;
		}
		if (!(flags & 0x40000) && (*(unsigned int*) (g_slot_table + off + 0x1cc) & 0x3000)) {
			goto ret0;
		}
	}
	if (flags & 0xf00000) {
		b5 = ((flags & 0x100000) && (g_slot_table[off + 2] == 6 || g_slot_table[off + 2] == 7));
		b4 = b5;
		b5 = ((flags & 0x200000) && g_slot_table[off + 2] == 5);
		b4 |= b5;
		b4 |= ((flags & 0x400000) && g_slot_table[off + 2] != 5 && gm_IsNpcEntityState(g_slot_table + off) != 0);
		b7 = ((*(unsigned int*) (pp + 4) & 0x800000) && !g_slot_table[off + 2]);
		if (!(b7 | b4)) {
			goto ret0;
		}
	}
	if (*(int*) (p + 0x40)) {
		f = gm_CalcEntityFavor(self & 0xffff, idx, 1);
		if (!(f < *(float*) (pp + 0x44))) {
			if (!(f > *(float*) (pp + 0x48))) {
				goto ret1;
			}
		ret0:
			return 0;
		}
		goto retf;
	}
ret1:
	return 1;
retf:
	return 0;
}
