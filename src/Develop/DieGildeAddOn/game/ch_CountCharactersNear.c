#include "Develop/DieGildeAddOn/game/game_data.h"
extern char d3_Universes[];

#include "Develop/Units/d3/client_scene_transform.h"

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00402720 */
/* ADDRESS: GOLDDE 0x00402720 */
int ch_CountCharactersNear(int universe_index, int include_stationary, float* position, float tolerance)
{
	int count;
	void** p;
	void* e;

	count = 0;
	p = ch_CharacterSlots;
	do {
		e = *p;
		if (e != 0) {
			if (universe_index == -1 || *(int*) ((char*) e + 0x88) == (int) (d3_Universes + universe_index * 0x3e0)) {
				if (include_stationary != 0 || *(int*) (*(int*) ((char*) e + 0x34) + 0x218) != 1) {
					if (CompareVector3WithinTolerance(
							(float*) (*(char**) ((char*) e + 0x34) + 0x4c),
							position,
							tolerance
						) != 0) {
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
/* ADDRESS: GOLDDETL 0x00402490 */
int ch_CountCharactersNear(int universe_index, int include_stationary, float* position, float tolerance)
{
	int count;
	void** cursor;
	void* obj;

	count = 0;
	cursor = ch_CharacterSlots;
	do {
		obj = *cursor;
		if (obj != 0) {
			if (universe_index == -1 || *(int*) ((char*) obj + 0x88) == (int) (d3_Universes + universe_index * 0x3dc)) {
				if (include_stationary != 0 || *(int*) (*(int*) ((char*) obj + 0x34) + 0x218) != 1) {
					if (CompareVector3WithinTolerance(
							(float*) (*(char**) ((char*) obj + 0x34) + 0x4c),
							position,
							tolerance
						) != 0) {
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
