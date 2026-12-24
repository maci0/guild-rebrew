/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

/* Offsets of the layer list head in its owner and of the link in a layer */
#ifdef REBREW_GOLD
#define SKY_LAYERS 0xac0
#define SKY_NEXT 0x28
#else
#define SKY_LAYERS 0x24
#define SKY_NEXT 0x20
#endif

/* ADDRESS: GOLDTL 0x004597f0 */
/* ADDRESS: GOLDDETL 0x0044efb0 */
/* ADDRESS: GOLDDE 0x0045d800 */
void d3_RemoveSkyLayer(char* owner, char* n)
{
	char* p;

	if (owner == 0 || n == 0) {
		return;
	}
	p = *(char**) (owner + SKY_LAYERS);
	if (p == n) {
		*(char**) (owner + SKY_LAYERS) = *(char**) (n + SKY_NEXT);
	}
	else {
		while (p != 0 && *(char**) (p + SKY_NEXT) != n) {
			p = *(char**) (p + SKY_NEXT);
		}
		if (p != 0 && *(char**) (p + SKY_NEXT) == n) {
			*(char**) (p + SKY_NEXT) = *(char**) (n + SKY_NEXT);
		}
	}
	d3_ReleaseTexture(*(int*) (n + 0x1c));
	m_FreeTracked(n);
}
