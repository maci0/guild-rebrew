#include "Develop/DieGildeAddOn/game/game_data.h"

int strcmpi(const char*, const char*);

/* ADDRESS: GOLD 0x00402a70 */
/* ADDRESS: GOLDTL 0x004032b0 */
/* ADDRESS: GOLDDETL 0x004027e0 */
/* ADDRESS: GOLDDE 0x00402a70 */
void* ch_FindCharacterByName(int a1)
{
	int i;
	void* e;

	i = 0;
	do {
		e = ch_CharacterSlots[i];
		if (e != 0) {
			if (strcmpi((char*) *(int*) ((char*) e + 0x34), (char*) a1) == 0) {
				break;
			}
		}
		i++;
	} while (i < 0x300);
	if (i < 0x300) {
		return ch_CharacterSlots[i];
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x00403300 */
/* ADDRESS: GOLD 0x00402ac0 */
/* ADDRESS: GOLDDETL 0x00402830 */
/* ADDRESS: GOLDDE 0x00402ac0 */
void* ch_FindCharacterByKey(int key)
{
	int i;
	void* p;

	for (i = 0; i < 0x300; i++) {
		p = ch_CharacterSlots[i];
		if (p != 0 && *(int*) ((char*) p + 0x34) == key) {
			return ch_CharacterSlots[i];
		}
	}
	return 0;
}
