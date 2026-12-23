#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/command/command_internal.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/net/nt_connection.h"

#include <stdlib.h>
#include <string.h>

/* No subsystem header declares this yet; TU-local prototype kept.
 * Definition gm_AllocClientSpieler.c returns short; callers use unsigned short. */
#include "Develop/DieGildeAddOn/command/cm_alloc_client_spieler_cmd.h"
unsigned short gm_AllocClientSpieler(
	unsigned int,
	int,
	int,
	unsigned short,
	int,
	unsigned int,
	unsigned int,
	unsigned int
);

/* ADDRESS: GOLD 0x004c6cd0 */
/* ADDRESS: GOLDTL 0x004c7870 */
/* ADDRESS: GOLDDETL 0x004b5050 */
/* ADDRESS: GOLDDE 0x004c6cd0 */
int cm_ExAllocClientSpieler(CM_ALLOC_CLIENT_SPIELER_CMD* cmd, char* result)
{
	unsigned int entity;
	ENTITY_TABLE_ENTRY* entry;
	char* r2;
	int off;
	CM_ALLOC_CLIENT_SPIELER_CMD* c;
	unsigned int kind;

	{
		c = cmd;

		if (nt_ClientSocket != -1) {
			gm_NextEntityId = c->entity_id;
		}
		else {
			c->f_45 = rand();
		}
		srv_SeedRandom(*(int*) (((char*) c) + 0x22));
		if (result) {
			kind = 6;
		}
		else {
			kind = 7;
		}
		entity = gm_AllocClientSpieler(
			kind,
			c->mother_id,
			c->father_id,
			c->look.u16,
			0,
			(unsigned char) c->face,
			0,
			(unsigned char) c->hair
		);
	}
	entity = entity & 0xffff;
	if (entity == 0xffff) {
		return 1;
	}
	off = entity * 0x21c;
	cm_LastEntityId = *(int*) (gm_EntitySlotTable + off + 4);
	strncpy(gm_EntitySlotTable + off + 0x30, cmd->name, sizeof(cmd->name));
	entry = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry((gm_EntitySlotTable + off));
	if (entry != 0) {
		entry->f_0 = *(unsigned short*) (gm_EntitySlotTable + off + 0x50);
		strncpy((char*) entry + 2, cmd->family_name, sizeof(cmd->family_name));
		strncpy(gm_EntitySlotTable + off + 0x40, cmd->family_name, sizeof(cmd->family_name));
		r2 = gm_LookupEntityRecordById(*(int*) (gm_EntitySlotTable + off + 0x60));
		if (r2 != 0) {
			strncpy(r2 + 0x40, cmd->family_name, sizeof(cmd->family_name));
		}
		entry->f_88.f32 = -1.0f;
	}
	*(int*) (gm_EntitySlotTable + off + 0x54) = cmd->random_seed;
	*(unsigned char*) (gm_EntitySlotTable + off + 0xc) = cmd->body.u8;
	if (result != (char*) 0) {
		result[0] = 1;
		result[1] = 1;
		*(char**) (result + 6) = gm_EntitySlotTable + off;
	}
	return 0;
}
