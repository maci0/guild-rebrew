#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Unassigned/unassigned.h"
extern char d3_Universes[];

#include "Develop/Units/d3/client_scene_transform.h"

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00402720 */
int __cdecl ch_CountCharactersNear(int a1, int a2, float* position, float tolerance)
{
	int count;
	void** p;
	void* e;

	count = 0;
	p = ch_CharacterSlots;
	do {
		e = *p;
		if (e != 0) {
			if (a1 == -1 ||
			    *(int*) ((char*) e + 0x88) == (int) (d3_Universes + a1 * 0x3e0)) {
				if (a2 != 0 ||
				    *(int*) (*(int*) ((char*) e + 0x34) + 0x218) != 1) {
					if (CompareVector3WithinTolerance((float*) (*(char**) ((char*) e + 0x34) + 0x4c),
					                 position, tolerance) != 0) {
						count++;
					}
				}
			}
		}
		p++;
	} while ((int) p < ((int) ch_CharacterSlots + 0xc00));
	return count;
}
#else
/* ADDRESS: GOLDTL 0x00402c00 */
/* ADDRESS: GOLDDE 0x00402490 */
int __cdecl ch_CountCharactersNear(int a1, int a2, float* pos, float tolerance)
{
	int count;
	void** cursor;
	void* obj;

	count = 0;
	cursor = ch_CharacterSlots;
	do {
		obj = *cursor;
		if (obj != 0) {
			if (a1 == -1 ||
			    *(int*) ((char*) obj + 0x88) == (int) (d3_Universes + a1 * 0x3dc)) {
				if (a2 != 0 ||
				    *(int*) (*(int*) ((char*) obj + 0x34) + 0x218) != 1) {
					if (CompareVector3WithinTolerance((float*) (*(char**) ((char*) obj + 0x34) + 0x4c),
					                 pos, tolerance) != 0) {
						count++;
					}
				}
			}
		}
		cursor++;
	} while ((int) cursor < ((int) &ch_CharacterSlots + 0xc00));
	return count;
}
#endif
