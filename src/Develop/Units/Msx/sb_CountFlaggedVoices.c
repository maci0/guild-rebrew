#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* ADDRESS: GOLDTL 0x00425940 */
int sb_CountFlaggedVoices(void)
{
	int count;
	int i;
	int base;
	char* p;

	count = 0;
	base = *(int*) &sb_Voices;
	if (base != 0) {
		i = sb_VoiceCount;
		if (i > 0) {
			p = (char*) (base + 0x14);
			for (; i != 0; i--) {
				if (*(unsigned char*) p & 0x10) {
					count++;
				}
				p += 0x30;
			}
		}
	}
	return count;
}
