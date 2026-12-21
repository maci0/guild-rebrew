/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
char* gm_LookupEntityRecordById(int);
int atoi(char*);
/* clang-format off */
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
/* clang-format on */
void cm_AppendPacketFieldValue(int, int, int, char*);
void cm_RequestChangeAttribute(void);

/* ADDRESS: GOLD 0x004b08e0 */
/* ADDRESS: GOLDTL 0x004b0a20 */
/* ADDRESS: GOLDDETL 0x0049ed40 */
/* ADDRESS: GOLDDE 0x004b08e0 */
int hst_HandleStrafeKerker(int* record, int slot, char* arg)
{
	char c = 0;
	char* e;

	if (*arg != '-') {
		return 0;
	}
	c = atoi(arg + 1);
	if (record == 0 || slot >= 8) {
		return 0;
	}
	e = gm_LookupEntityRecordById(record[slot * 2 + 1]);
	if (e == 0) {
		return 0;
	}
	cm_BeginPacketFieldDelta(e, ((ENTITY_SLOT*) e)->entity_id.s32);
	cm_AppendPacketFieldValue(1, 1, 0x1b1, &c);
	cm_RequestChangeAttribute();
	return 1;
}
