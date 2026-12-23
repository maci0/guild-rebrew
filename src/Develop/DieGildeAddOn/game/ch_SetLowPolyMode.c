/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/ch_motion.h"


#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
int d3_GetContextIndex(int p);
void d3_SelectSceneContext(int a, int b);
void d3_RemoveObjectAnim(int h);

void ch_LeaveLowPolyUnchanged(char* e);

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
#define ch_LeaveLowPolyUnchanged ((void (*)(char*)) am_RunBuergermeisterUpgrade)
#endif

/* ADDRESS: GOLDDETL 0x00402860 */
/* ADDRESS: GOLDDE 0x00402af0 */
void ch_SetLowPolyMode(unsigned char mode)
{
	int saved;
	char** p;
	char* e;

	saved = d3_CurrentContextIndex;
	p = ((char**) ch_CharacterSlots);
	do {
		e = *p;
		if (e != 0) {
			d3_SelectSceneContext(d3_GetContextIndex(*(int*) (e + 0x88)), 1);
			if (mode == 2) {
				if (*(int*) (e + 0x22c) != 0) {
					d3_RemoveObjectAnim(*(int*) (e + 0x22c));
					d3_DestroyObject((D3_OBJECT*) (*(int*) (e + 0x22c)));
					*(int*) (e + 0x22c) = 0;
				}
			}
			else if ((mode == 0 || mode == 1) && *(int*) (e + 0x22c) == 0) {
				ch_LeaveLowPolyUnchanged(e);
				ch_Updatelowpoly(e);
			}
		}
		p++;
	} while ((int) p < (int) (((char**) ch_CharacterSlots) + 0x300));
	ch_LowPolyMode = 2 - mode;
	d3_SelectSceneContext(saved, 1);
}
