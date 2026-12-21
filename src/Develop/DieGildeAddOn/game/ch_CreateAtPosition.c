/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

void ch_DestroyCharacter(void*);

/* ADDRESS: GOLDDETL 0x004030c0 */
/* ADDRESS: GOLDDE 0x00403390 */
char* ch_CreateAtPosition(char* resource, float* position)
{
	char* p;

	p = ch_Create();
	if (ch_CreateMesh(p, resource, position) == 0) {
		ch_DestroyCharacter(p);
		return 0;
	}
	return p;
}
