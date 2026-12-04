#include <string.h>
#include "Develop/DieGildeAddOn/game/ambient_animal_slot.h"
#include "Develop/Units/d3/d3_object.h"

#include "Develop/DieGildeAddOn/game/ch_character_record.h"
extern char ch_AmbientLivestockNames[][32];

void __cdecl d3_TransformPoint(char*, char*, float*);
#include "Develop/DieGildeAddOn/game/ch_motion.h"
char* __cdecl ch_CreateAction(char*, int, int);


/* ADDRESS: GOLD 0x004bbf00 */
/* ADDRESS: GOLDTL 0x004bc410 */
/* ADDRESS: GOLDDE 0x004aa360 */
void __cdecl ch_SpawnAmbientLivestock(AMBIENT_ANIMAL_SLOT* entry, int kind)
{
	float pos[4];
	char buf[0x80];
	char* ent;
	char* obj;

	sprintf(buf, "dummy_%s", ch_AmbientLivestockNames[kind]);
	ent = d3_PickRandomSceneObjectByName(buf);
	if (ent == 0)
		return;
	d3_TransformPoint(ent, ent + 0x4c, pos);
	if (kind == 3)
		strcpy(buf, "kuh_KUH");
	else if (kind == 7)
		strcpy(buf, "pferd_PFERD");
	else if (kind == 6)
		strcpy(buf, "schwein_SCHWEIN");
	obj = ch_CreateAtPosition(buf, pos);
	entry->objekt = obj;
	if (obj != 0) {
		((CH_CHARACTER_RECORD*) obj)->f_1a0 = 1.0f;
		entry->pos[0] = pos[0];
		entry->pos[1] = pos[1];
		entry->pos[2] = pos[2];
		entry->kind = kind;
		*(int*) (entry->objekt + 4) = 2;
		*(int*) (*(char**) (entry->objekt + 0x34) + 0x224) = 0;
		ch_CreateAction(entry->objekt, 0x38, 1);
	}
}
