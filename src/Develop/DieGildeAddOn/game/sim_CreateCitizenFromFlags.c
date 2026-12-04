#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"

#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern unsigned char g_slot_table[2];
unsigned short __cdecl sim_FindAndMatchParents(unsigned int);
short __cdecl gm_CreateCharacterEntity(int, int, int, int, char*, int, int, int);
unsigned short* __cdecl sim_StartEntityQueryByType(unsigned char*);
int __cdecl init_SpawnBuildingCharacter(int, int, int, int, int);

/* Inferred name; native Gold citizen creation controlled by flags. */
/* ADDRESS: GOLD 0x004fddb0 */
char* __cdecl sim_CreateCitizenFromFlags(unsigned char flags, int a2, int a3, int a4, int a5,
	char* queryEntity)
{
	int i;
	char* rec;
	char* s;

	if (flags & 1) {
		i = sim_FindAndMatchParents(a3) & 0xffff;
		if (i != 0xffff && (flags & 2)) {
			*(char*)&((ENTITY_RECORD_VIEW*)g_slot_table)[i].active = a5;
			*(char*)&((ENTITY_RECORD_VIEW*)g_slot_table)[i].stat_category = a4;
		}
	} else {
		i = gm_CreateCharacterEntity(a2, -1, -1, a3, 0, a4 & 0xff, a5 & 0xff, 2) & 0xffff;
	}
	if (i == 0xffff) {
		return 0;
	}
	rec = ((char*)&((ENTITY_RECORD_VIEW*)g_slot_table)[i]);
	if (!(flags & 4)) {
		return rec;
	}
	{
		if (queryEntity != 0) {
			s = (char*) sim_StartEntityQueryByType((unsigned char*) queryEntity);
			if (s != 0) {
				init_SpawnBuildingCharacter(((ENTITY_SLOT*) rec)->entity_id.s32, *(int*) (queryEntity + 1),
					*(int*) (s + 2), 0, 0);
			}
		}
	}
	return rec;
}
