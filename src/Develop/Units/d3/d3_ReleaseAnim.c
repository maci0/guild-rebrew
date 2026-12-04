#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include "Develop/Units/d3/d3_anim.h"
extern unsigned int d3_AnimCacheBudget;

unsigned int __cdecl d3_GetAnimSize(char*);

/* Drops a reference to an animation; an unreferenced one stays cached
 * while the cache has room, otherwise it is unlinked and freed. */
#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00434b70 */
void __cdecl d3_ReleaseAnim(char* a, char force)
{
	char* e;
	unsigned int n;
	unsigned int size;

	while (--((D3_ANIM*) a)->f_14c <= 0) {
		n = 0;
		if (force) {
			*(char**) (((D3_ANIM*) a)->f_160 + 0x164) = ((D3_ANIM*) a)->f_164;
			*(char**) (((D3_ANIM*) a)->f_164 + 0x160) = ((D3_ANIM*) a)->f_160;
			for (; (int) n < ((D3_ANIM*) a)->f_148; n++) {
				if (*(void**) (((D3_ANIM*) a)->f_15c + n * 0xc0 + 0xbc) != 0) {
					m_FreeTracked(*(void**) (((D3_ANIM*) a)->f_15c + n * 0xc0 + 0xbc));
					*(void**) (((D3_ANIM*) a)->f_15c + n * 0xc0 + 0xbc) = 0;
				}
				if (*(void**) (((D3_ANIM*) a)->f_15c + n * 0xc0 + 0xb4) != 0) {
					m_FreeTracked(*(void**) (((D3_ANIM*) a)->f_15c + n * 0xc0 + 0xb4));
					*(void**) (((D3_ANIM*) a)->f_15c + n * 0xc0 + 0xb4) = 0;
				}
				if (*(void**) (((D3_ANIM*) a)->f_15c + n * 0xc0 + 0xb8) != 0) {
					m_FreeTracked(*(void**) (((D3_ANIM*) a)->f_15c + n * 0xc0 + 0xb8));
					*(void**) (((D3_ANIM*) a)->f_15c + n * 0xc0 + 0xb8) = 0;
				}
			}
			m_FreeTracked(((D3_ANIM*) a)->f_15c);
			((D3_ANIM*) a)->f_15c = 0;
			m_FreeTracked(a);
			return;
		}
		((D3_ANIM*) a)->f_14c = 0;
		for (e = *(char**) 0xfc26e0; e != (char*) 0xfe7440; e = *(char**) (e + 0x160)) {
			if (*(int*) (e + 0x14c) == 0) {
				n += d3_GetAnimSize(e);
			}
		}
		size = d3_GetAnimSize(a);
		if (size + n <= d3_AnimCacheBudget) {
			return;
		}
		if (d3_ReleaseUnusedAnimations(d3_AnimCacheBudget - size, n)) {
			return;
		}
		force = 1;
	}
}
#else
/* ADDRESS: GOLDTL 0x00434760 */
/* ADDRESS: GOLDDE 0x0042dd20 */
void __cdecl d3_ReleaseAnim(char* a, char force)
{
	char* e;
	unsigned int n;
	unsigned int size;

	while (--((D3_ANIM*) a)->f_14c <= 0) {
		n = 0;
		if (force) {
			*(char**) (((D3_ANIM*) a)->f_160 + 0x164) = ((D3_ANIM*) a)->f_164;
			*(char**) (((D3_ANIM*) a)->f_164 + 0x160) = ((D3_ANIM*) a)->f_160;
			for (; (int) n < ((D3_ANIM*) a)->f_148; n++) {
				if (*(void**) (((D3_ANIM*) a)->f_15c + n * 0xc0 + 0xbc) != 0) {
					m_FreeTracked(*(void**) (((D3_ANIM*) a)->f_15c + n * 0xc0 + 0xbc));
					*(void**) (((D3_ANIM*) a)->f_15c + n * 0xc0 + 0xbc) = 0;
				}
				if (*(void**) (((D3_ANIM*) a)->f_15c + n * 0xc0 + 0xb4) != 0) {
					m_FreeTracked(*(void**) (((D3_ANIM*) a)->f_15c + n * 0xc0 + 0xb4));
					*(void**) (((D3_ANIM*) a)->f_15c + n * 0xc0 + 0xb4) = 0;
				}
				if (*(void**) (((D3_ANIM*) a)->f_15c + n * 0xc0 + 0xb8) != 0) {
					m_FreeTracked(*(void**) (((D3_ANIM*) a)->f_15c + n * 0xc0 + 0xb8));
					*(void**) (((D3_ANIM*) a)->f_15c + n * 0xc0 + 0xb8) = 0;
				}
			}
			m_FreeTracked(((D3_ANIM*) a)->f_15c);
			((D3_ANIM*) a)->f_15c = 0;
			m_FreeTracked(a);
			return;
		}
		((D3_ANIM*) a)->f_14c = 0;
		for (e = *(char**) ((char*)&g_1042320); e != d3_AnimListSentinel; e = *(char**) (e + 0x160)) {
			if (*(int*) (e + 0x14c) == 0) {
				n += d3_GetAnimSize(e);
			}
		}
		size = d3_GetAnimSize(a);
		if (size + n <= d3_AnimCacheBudget) {
			return;
		}
		if (d3_ReleaseUnusedAnimations(d3_AnimCacheBudget - size, n)) {
			return;
		}
		force = 1;
	}
}
#endif
