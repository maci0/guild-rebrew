/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* clang-format on */

typedef struct {
	char data[0x5c];
	int active;
	int x60;
	int x64;
} Sub68;
/* SIZE 0x68 */

typedef struct {
	int id;
	int flags;
	float s[3];
	int x14;
	Sub68 sub[3];
	int used[3];
	int h[3];
	void* fn;
	void* ctx;
} Slot170;
/* SIZE 0x170 */

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern Slot170_7731b8 gm_CannonTowers[8];

void gm_PruneInvalidEntitySlots(void)
{
	int i;
	unsigned char* r;

	for (i = 0; i < 8; i++) {
		if (((Slot170*) gm_CannonTowers)[i].id != -1) {
			gm_ResolveEntityById((void**) (&r), 0, 0, ((Slot170*) gm_CannonTowers)[i].id);
			if ((r == 0 && ((Slot170*) gm_CannonTowers)[i].flags == 0) ||
				(((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*r].category != 0x1e &&
				 ((Slot170*) gm_CannonTowers)[i].flags == 0)) {
				cm_SendSlotReleaseById(((Slot170*) gm_CannonTowers)[i].id);
			}
		}
	}
}
