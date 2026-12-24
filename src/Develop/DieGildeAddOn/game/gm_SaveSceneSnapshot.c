#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

/* The scene object field that holds its building moved by 4 bytes in the T&L editions. */
#ifdef REBREW_GOLD
extern unsigned char* lpGebaeudeINST;
#define SCENE_OBJECT_BUILDING 0x200
#define SAVE_SCENE d3_WriteSceneFile
#else
#define SCENE_OBJECT_BUILDING 0x204
#define SAVE_SCENE d3_SaveScene
#endif

void d3_SelectSceneContext(int, int);
void SAVE_SCENE(int, int);

/* ADDRESS: GOLDDETL 0x00507df0 */
/* ADDRESS: GOLD 0x00519b80 */
/* ADDRESS: GOLDDE 0x00519b50 */
int gm_SaveSceneSnapshot(int a)
{
	int save;
	int i;
	char* e;

	save = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	for (i = 0; i < 0x100; i++) {
		if (((char*) lpGebaeudeINST)[i * 0xa9] != 0 && *(char**) (((char*) lpGebaeudeINST) + i * 0xa9 + 0x61) != 0) {
			*(int*) (*(char**) (((char*) lpGebaeudeINST) + i * 0xa9 + 0x61) + SCENE_OBJECT_BUILDING) =
				*(int*) (((char*) lpGebaeudeINST) + i * 0xa9 + 1);
		}
	}
	SAVE_SCENE(0, a);
	for (i = 0; i < 0x100; i++) {
		e = ((char*) lpGebaeudeINST) + i * 0xa9;
		if (*e != 0 && ((BUILDING_RECORD*) e)->scene_object.p != 0) {
			*(char**) (((BUILDING_RECORD*) e)->scene_object.p + SCENE_OBJECT_BUILDING) = e;
		}
	}
	d3_SelectSceneContext(save, 1);
	return 1;
}
#if defined(REBREW_SERVER)
unsigned char _dpad_869480[674836];
#elif !defined(REBREW_GOLD)
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_8f9480[82080];
unsigned char _dpad_90d524[2924];
#endif
