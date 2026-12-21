/* clang-format off */
#include <string.h>
/* clang-format on */

typedef struct Ent {
	char pad0[4];
	int f4;
	char pad8[0x16c - 8];
	int owner;
	char pad170[0x1c5 - 0x170];
	unsigned char level;
	char pad1c6[0x21c - 0x1c6];
} Ent;
/* SIZE 0x21c */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
/* clang-format on */

void io_FormatTextBuffer(char*, int);
int d2_RunCityScrollMapDialog(int, int*, char*, int, int);
unsigned short* gm_StartFilteredEntitySearch(int, ...);

int cm_AppendPacketFieldDelta(unsigned char, unsigned char, unsigned short, char*);
void cm_RequestChangeAttribute(void);

/* ADDRESS: GOLDDETL 0x005be3a0 */
/* ADDRESS: GOLDDE 0x005d0780 */
int gm_ObjHalveWorkerLevel(char* cmd, char* arg)
{
	char val;
	int desc[20];
	char name[0x100];
	int obj;
	int ok;
	int i;

	ok = 0;
	if (cmd[2] == 6) {
		memset(desc, 0, sizeof(desc));
		memset(desc + 7, 0xff, 8 * sizeof(int));
		io_FormatTextBuffer(name, 0x9b);
		desc[0] = 1;
		desc[1] = -1;
		desc[4] = 4;
		desc[2] = 0x90010;
		desc[3] = 0;
		obj = d2_RunCityScrollMapDialog(1, desc, name, 0, 0);
		if (obj == 0) {
			goto end;
		}
		ok = 1;
	}
	else {
		obj = (int) gm_StartFilteredEntitySearch(1, 1, *(int*) (arg + 4));
		if (obj == 0) {
			goto end;
		}
		ok = 1;
	}
	for (i = 0; i < 768; i++) {
		if ((*(int*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].ptr_16c) == obj) {
			val = (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].level_1c5) % 2 +
				  (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].level_1c5) / 2;
			cm_BeginPacketFieldDelta(
				(char*) ((Ent*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]),
				(*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_id)
			);
			cm_AppendPacketFieldDelta(
				1,
				1,
				((char*) &(*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].level_1c5) - cm_PacketDeltaBase),
				&val
			);
			cm_RequestChangeAttribute();
		}
	}
end:
	return ok;
}
