#include "Develop/DieGildeAddOn/game/entity_slot.h"
unsigned short __cdecl gm_RandomMod(unsigned short n);
int __cdecl gm_CollectFrequentCrimeTargets(int* ids, int* d, unsigned short id);
int __cdecl gm_CollectTopStraftaten(int* ids, int* counts, unsigned short id);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int id);
int __cdecl he_HasNoActiveAction0x2e(char* a, char* b);
float __cdecl gm_CalcEntityFavor(unsigned int a0, unsigned int a1, unsigned int a2);

/* ADDRESS: GOLD 0x004aa6a0 */
/* ADDRESS: GOLDTL 0x004aa7c0 */
/* ADDRESS: GOLDDE 0x00498b00 */
int __cdecl ai_SelectDrohenTarget(char* entity, char* res, char* out)
{
	int d[32];
	int ids[32];
	int vb[2]; /* holds the double result of gm_CalcEntityFavor; an aligned double local forces an EBP frame */
	int remaining;
	int i;
	int count;
	int r;
	ENTITY_SLOT* target;

	if (*(int*) (entity + 0x194) < 2) {
		return 0;
	}
#if defined(REBREW_GOLD)
	count = gm_CollectTopStraftaten(ids, d, *(unsigned short*) entity);
#else
	count = gm_CollectFrequentCrimeTargets(ids, d, *(unsigned short*) entity);
#endif
	if (!count) {
		return 0;
	}
	i = gm_RandomMod(count);
	remaining = count;
	do {
		target = gm_LookupEntityRecordById(ids[i]);
		if (!target) {
			return 0;
		}
		if (!he_HasNoActiveAction0x2e(entity, (char *) target)) {
			return 0;
		}
		*(double*) vb = gm_CalcEntityFavor(*(unsigned short*) entity, target->entity_index.u16, 1);
		r = gm_RandomMod(0x3d) & 0xffff;
		if ((double) r + 20.0 > *(double*) vb) {
			r = gm_RandomMod(4) & 0xffff;
			if (d[i] < r + 2) {
				out[0] = 7;
				*(int*) (out + 4) = target->entity_id.s32;
				*(int*) (out + 0x10) = target->entity_index.u16;
				*(int*) (res + 8) = (gm_RandomMod(*(unsigned short*) &d[i]) & 0xffff) + 1;
				*(int*) (res + 0x10) = gm_RandomMod(3) & 0xffff;
				return 1;
			}
		}
		remaining--;
		i = (i + 1) % count;
	} while (remaining);
	return 0;
}
