/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x004597f0 */
/* ADDRESS: GOLDDETL 0x0044efb0 */
void d3_RemoveSkyLayer(char* owner, char* n)
{
	char* p;

	if (owner == 0 || n == 0) {
		return;
	}
	p = *(char**) (owner + 0x24);
	if (p == n) {
		*(char**) (owner + 0x24) = *(char**) (n + 0x20);
	}
	else {
		while (p != 0 && *(char**) (p + 0x20) != n) {
			p = *(char**) (p + 0x20);
		}
		if (p != 0 && *(char**) (p + 0x20) == n) {
			*(char**) (p + 0x20) = *(char**) (n + 0x20);
		}
	}
	d3_ReleaseTexture(*(int*) (n + 0x1c));
	m_FreeTracked(n);
}
