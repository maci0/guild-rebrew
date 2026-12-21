/* clang-format off */
#include "Develop/client_types.h"


#include <string.h>
/* clang-format on */

/* SIZE 0xe */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x18];
	pos14_7f4c00 name;
	unsigned char x36;
	char pad37[0x21];
	int x58;
	int x5c;
	int x60;
	char pad64[0x94];
} Packet;
/* SIZE 0xf8 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

void io_FormatTextBuffer(void*, int, ...);
int d2_ShowModalMessageBox(char*, int);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int);
void cm_SendCopyEntityData(Packet*);

/* ADDRESS: GOLDDETL 0x00575c20 */
/* ADDRESS: GOLDDE 0x00587700 */
int d2_SendFriedhofUpgradeWorkerCmd(char* building, unsigned short* worker, int level)
{
	Packet pkt;
	char buf[0x400];
	OBJECT_INSTANCE* entry;

	io_FormatTextBuffer(buf, 0x413a, *worker);
	if (d2_ShowModalMessageBox(buf, 1) != 0) {
		entry = gm_QueryEntities(*(int*) (building + 0x5d), 1, 0, 0x211);
		memset(&pkt, 0, sizeof(pkt));
		pkt.type = 0x8f;
		pkt.x36 = 1;
		pkt.x8 = *(int*) (gm_EntitySlotTable + gm_LocalPlayerSlot * 540 + 4);
		pkt.xc = *(int*) (building + 1);
		pkt.name = (*&gm_GameTime);
		if (entry != 0) {
			pkt.x60 = entry->entity_id.s32;
		}
		else {
			pkt.x60 = -1;
		}
		pkt.x58 = ((ENTITY_SLOT*) worker)->entity_id.s32;
		pkt.x5c = level;
		cm_SendCopyEntityData(&pkt);
		return 1;
	}
	return 0;
}
