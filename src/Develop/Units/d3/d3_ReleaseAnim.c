#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_anim.h"
#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

/* Drops a reference to an animation; an unreferenced one stays cached
 * while the cache has room, otherwise it is unlinked and freed. */
#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00434b70 */
/* ADDRESS: GOLDDE 0x00434b70 */
void d3_ReleaseAnim(char* a, char force)
{
	char* e;
	unsigned int n;
	unsigned int size;

	while (--((D3_ANIM*) a)->reference_count <= 0) {
		n = 0;
		if (force) {
			*(char**) (((D3_ANIM*) a)->next + 0x164) = ((D3_ANIM*) a)->previous;
			*(char**) (((D3_ANIM*) a)->previous + 0x160) = ((D3_ANIM*) a)->next;
			for (; (int) n < ((D3_ANIM*) a)->frame_count; n++) {
				if (*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xbc) != 0) {
					m_FreeTracked(*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xbc));
					*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xbc) = 0;
				}
				if (*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xb4) != 0) {
					m_FreeTracked(*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xb4));
					*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xb4) = 0;
				}
				if (*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xb8) != 0) {
					m_FreeTracked(*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xb8));
					*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xb8) = 0;
				}
			}
			m_FreeTracked(((D3_ANIM*) a)->frame_data);
			((D3_ANIM*) a)->frame_data = 0;
			m_FreeTracked(a);
			return;
		}
		((D3_ANIM*) a)->reference_count = 0;
		for (e = d3_AnimListHead; e != (char*) d3_AnimListSentinel; e = *(char**) (e + 0x160)) {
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
/* ADDRESS: GOLDDETL 0x0042dd20 */
void d3_ReleaseAnim(char* a, char force)
{
	char* e;
	unsigned int n;
	unsigned int size;

	while (--((D3_ANIM*) a)->reference_count <= 0) {
		n = 0;
		if (force) {
			*(char**) (((D3_ANIM*) a)->next + 0x164) = ((D3_ANIM*) a)->previous;
			*(char**) (((D3_ANIM*) a)->previous + 0x160) = ((D3_ANIM*) a)->next;
			for (; (int) n < ((D3_ANIM*) a)->frame_count; n++) {
				if (*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xbc) != 0) {
					m_FreeTracked(*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xbc));
					*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xbc) = 0;
				}
				if (*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xb4) != 0) {
					m_FreeTracked(*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xb4));
					*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xb4) = 0;
				}
				if (*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xb8) != 0) {
					m_FreeTracked(*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xb8));
					*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xb8) = 0;
				}
			}
			m_FreeTracked(((D3_ANIM*) a)->frame_data);
			((D3_ANIM*) a)->frame_data = 0;
			m_FreeTracked(a);
			return;
		}
		((D3_ANIM*) a)->reference_count = 0;
		for (e = *(char**) ((char*) &d3_AnimListHead); e != d3_AnimListSentinel; e = *(char**) (e + 0x160)) {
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
