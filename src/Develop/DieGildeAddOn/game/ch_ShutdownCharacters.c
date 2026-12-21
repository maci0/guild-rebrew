/* SIZE 0x194 */
typedef struct {
	char pad0[9];
	char kind;
	char pada[0xf4 - 0xa];
	void* data;
	char padf8[0x194 - 0xf8];
} Slot;

char* ch_ActionQueuePool = 0;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
void ch_DestroyCharacter(char* e);

/* ADDRESS: GOLDDETL 0x0040aed0 */
/* ADDRESS: GOLDDE 0x0040b1a0 */
void ch_ShutdownCharacters(void)
{
	int i;
	char** p;
	void** d;

	if (ch_PathGridMap != 0) {
		ch_FreeMap(ch_PathGridMap);
	}
	if ((*(Slot**) &ch_ActionQueuePool) != 0) {
		for (i = 0; i < 2000; i++) {
			if ((*(Slot**) &ch_ActionQueuePool)[i].kind == 0x2d && (*(Slot**) &ch_ActionQueuePool)[i].data != 0) {
				d = &(*(Slot**) &ch_ActionQueuePool)[i].data;
				m_FreeTracked(*d);
				*d = 0;
			}
		}
	}
	p = ((char**) ch_CharacterSlots);
	do {
		if (*p != 0) {
			ch_DestroyCharacter(*p);
		}
		p++;
	} while ((int) p < (int) &((char**) ch_CharacterSlots)[0x300]);
	if ((*(Slot**) &ch_ActionQueuePool) != 0) {
		m_FreeTracked((*(Slot**) &ch_ActionQueuePool));
		(*(Slot**) &ch_ActionQueuePool) = 0;
	}
}
