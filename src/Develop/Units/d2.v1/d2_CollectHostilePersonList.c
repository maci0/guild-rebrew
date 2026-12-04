#include <string.h>

float __cdecl gm_CalcEntityFavor(unsigned int a0, unsigned int a1, unsigned int a2);
int __cdecl d2_BuildPersonStatusDesc(void*);
int __cdecl gm_MatchesTargetFilter(unsigned short, unsigned short, unsigned char*, int);

#if defined(REBREW_GOLDDE)
#define HOSTILE_ENTITY_BEGIN 0x79cd40
#define HOSTILE_ENTITY_END 0x802140
#else
#define HOSTILE_ENTITY_BEGIN 0x7f4ca0
#define HOSTILE_ENTITY_END 0x85a0a0
#endif

/* ADDRESS: GOLDTL 0x005cb860 */
/* ADDRESS: GOLDDE 0x005ad2f0 */
unsigned int __cdecl d2_CollectHostilePersonList(short* a0, unsigned int maxCount, int* a2, void* a3)
{
	unsigned char* c;
	int* e;
	int* p;
	float d;
	unsigned int found;
	unsigned int keep;
	unsigned int i;
	unsigned int kind;
	int tmp;
	double previous;

	found = 0;
	if (!maxCount) {
		for (c = (unsigned char*) HOSTILE_ENTITY_BEGIN; (int) c < HOSTILE_ENTITY_END; c += 0x21c) {
			if (c == (unsigned char*) a0)
				continue;
			if (*(short*) c == -1)
				continue;
			if ((unsigned char) (c[2] - 2) > 5)
				continue;
			d = gm_CalcEntityFavor((unsigned short) *a0, *(unsigned short*) c, 1);
			if (d <= 33.0f || *(int*) (c + 0x210) == *(int*) ((char*) a0 + 4))
				found++;
		}
		return found;
	}
	memset(a2, 0, maxCount * 0x38);
	for (i = 0; i < maxCount; i++)
		a2[i * 14 + 11] = 100;
	for (c = (unsigned char*) HOSTILE_ENTITY_BEGIN; (int) c < HOSTILE_ENTITY_END; c += 0x21c) {
		if (c == (unsigned char*) a0)
			continue;
		if (*(short*) c == -1)
			continue;
		if ((unsigned char) (c[2] - 2) > 5)
			continue;
		if (*(int*) (c + 0x210) != *(int*) ((char*) a0 + 4)) {
			d = gm_CalcEntityFavor((unsigned short) *a0, *(unsigned short*) c, 1);
			if (d > 33.0f)
				continue;
		} else {
			d = 0.0f;
		}
		e = &a2[(maxCount - 1) * 14];
		if (!(d < (float) e[11]))
			continue;
		e[0] = (int) c;
		e[11] = d;
		found++;
		i = maxCount - 1;
		if (i) {
			p = &e[-3];
			do {
				if (p[14] < *p) {
					previous = *p;
					tmp = p[-11];
					p[-11] = p[3];
					*p = p[14];
					p[3] = tmp;
					p[14] = previous;
				}
				p -= 14;
				i--;
			} while (i);
		}
	}
	keep = found;
	if (found >= maxCount) {
		keep = maxCount;
		found = maxCount;
	}
	if ((int) keep < 1)
		return keep;
	for (i = 0; i < keep; i++) {
		d2_BuildPersonStatusDesc(&a2[i * 14]);
		a2[i * 14 + 12] = gm_MatchesTargetFilter(*a0, *(short*) *(&a2[i * 14]), a3, 0);
	}
	return keep;
}
