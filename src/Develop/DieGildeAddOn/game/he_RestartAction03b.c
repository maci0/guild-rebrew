/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"

#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

/* SIZE 0xf8 */
struct msg {
	int f0;
	char b4;
	char pad[3];
	int f8;
	int fc;
	char pad2[0x18];
	pos14_7f4c00 pos;
	char b36;
	char pad3[0x21];
	char b58;
	char pad4[3];
	char b5c;
	char pad5[0x9b];
};

/* SIZE 0x21c */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */

char* he_StartHandlungSearch(int, int, int, ...);
void he_FreeAction(char*);
void cm_SendCopyEntityData(struct msg*);

/* ADDRESS: GOLDDETL 0x0052f680 */
/* ADDRESS: GOLDDE 0x00541060 */
void he_RestartMarktSupervisor(void)
{
	struct msg m;
	char* p;

	p = he_StartHandlungSearch(1, 0, 0x3b);
	if (p != 0) {
		he_FreeAction(p);
	}
	m.b4 = 0x3b;
	m.fc = -1;
	m.b36 = 1;
	m.f8 = ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
	m.pos = gm_GameTime;
	cm_SendCopyEntityData(&m);
}
