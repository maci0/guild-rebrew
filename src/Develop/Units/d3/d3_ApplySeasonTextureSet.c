#include "Develop/Units/d3/d3_object.h"
extern char d3_CurrentSeason;

void SelectTextureSet(char*, int, char, int);

/* ADDRESS: GOLDDETL 0x00501020 */
/* ADDRESS: GOLDDE 0x00512e40 */
char d3_ApplySeasonTextureSet(char* obj)
{
	int scene_kind;

	scene_kind = ((D3_OBJECT*) obj)->scene_kind;
	if (scene_kind != 2 && scene_kind != 4) {
		if (scene_kind == 3) { /* NOLINT(bugprone-branch-clone): Both branches preserve the measured native layout. */
			SelectTextureSet(obj, *(int*) (obj + 0x1ec) + 0xf4, d3_CurrentSeason, 1);
		}
		else {
			SelectTextureSet(obj, *(int*) (obj + 0x1ec) + 0xf4, d3_CurrentSeason, 1);
		}
	}
	return 1;
}
