/* clang-format off */
#include <string.h>
#include <stdio.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/weapon_spec.h"
/* clang-format on */

ENTITY_SLOT* gm_LookupEntityRecordById(int);
int ch_SpawnEntityCharacter(char*, int, int*, int*, int, int*);
WEAPON_SPEC* gm_GetEquippedCombatGear(char*);
char* gm_FindEntityActiveItem(char*);

/* ADDRESS: GOLD 0x004d0920 */
/* ADDRESS: GOLDTL 0x004d1970 */
/* ADDRESS: GOLDDETL 0x004bec60 */
/* ADDRESS: GOLDDE 0x004d0920 */
void* cut_SpawnCombatActor(int entityId, int dummyName)
{
	char* src;
	char* rec;
	char* obj;
	WEAPON_SPEC* gear;
	char* activeItem;
	int i;
	int nameBuf;
	EntityStruct* pool;
	EntityStruct* scan;

	src = (char*) gm_LookupEntityRecordById(entityId);
	i = 0;
	pool = (EntityStruct*) gm_SmallEntityTable;
	scan = pool;
	do {
		if (scan->entity_index == 0xffff) {
			goto found;
		}
		i++;
		scan++;
	} while ((int) scan < (int) (pool + 32));
	return 0;
found:
	rec = (char*) &pool[i];
	pool[i] = *(EntityStruct*) src;
	*(int*) ((char*) gm_SmallEntityTable + i * 0x21c + 0x1ac) = 0;
	*(int*) ((char*) gm_SmallEntityTable + i * 0x21c + 0x184) = 0;
	ch_SpawnEntityCharacter(rec, d3_CurrentContextIndex, 0, 0, 0, (int*) dummyName);
	obj = *(char**) ((char*) gm_SmallEntityTable + i * 0x21c + 0x184);
	*(unsigned char*) (obj + 0x240) = 4;
	obj = *(char**) ((char*) gm_SmallEntityTable + i * 0x21c + 0x184);
	*(unsigned char*) (obj + 0x8d) |= 0x80;
	ch_UpdateHeldObjectAttachment(rec);
	gear = gm_GetEquippedCombatGear(src);
	obj = *(char**) ((char*) gm_SmallEntityTable + i * 0x21c + 0x184);
	*(float*) (obj + 0x1a0) = ((double) gear->f_9 * (2.0 / 7.0));
	obj = *(char**) ((char*) gm_SmallEntityTable + i * 0x21c + 0x184);
	nameBuf = *(int*) (obj + 0x34);
	sprintf((char*) nameBuf, "cmb_%i", *(int*) ((char*) gm_SmallEntityTable + i * 0x21c + 4));
	activeItem = gm_FindEntityActiveItem(src);
	if (activeItem != 0) {
		if (gear->f_58 == 2) {
			*(int*) (activeItem + 0x20) = 6;
		}
		else {
			*(int*) (activeItem + 0x20) = 0x0f;
		}
	}
	return rec;
}
