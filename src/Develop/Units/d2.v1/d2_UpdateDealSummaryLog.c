/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

/* SIZE 0x10 */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_record.h"
/* clang-format on */
struct offer {
	int id;
	int pad4;
	int kind;
	float val;
};

/* SIZE 0x38 */
struct deal {
	int state;
	int pad4;
	struct offer e[3];
};

/* SIZE 0x21c */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

extern char* gm_CityEntity;
extern int d2_DealSummaryDirty;
extern volatile int gm_GameTicks;

void d2_SetForm(int, int);
void d2_SetFormVisibility(int, int);

int io_AppendText(char*, ...);

/* ADDRESS: GOLDDETL 0x0056dcc0 */
/* ADDRESS: GOLDDE 0x0057f690 */
void d2_UpdateDealSummaryLog(char* w)
{
	int i;
	int cnt;
	BUILDING_RECORD* o;
	int j;
	int msg;

	cnt = 0;
	if (*(unsigned int*) (w + 0x70) + 0x15e > gm_GameTicks) {
		return;
	}
	*(unsigned int*) (w + 0x70) = gm_GameTicks;
	d2_SetForm(*(int*) (w + 0x74), 0);
	for (i = 0; i < 3; i++) {
		if (((struct deal*) d2_KanoneHitTable)[i].state != i) {
			continue;
		}
		d2_DealSummaryDirty = 1;
		for (j = 0; j < 3; j++) {
			gm_ResolveEntityById((void**) (&o), 0, 0, ((struct deal*) d2_KanoneHitTable)[i].e[j].id);
			if (o == 0) {
				break;
			}
			msg = 0x4071;
			if (((struct deal*) d2_KanoneHitTable)[i].e[j].kind == 1) {
				msg = 0x4073;
				if (!(((struct deal*) d2_KanoneHitTable)[i].e[j].val > 25.0f)) {
					msg = 0x4072;
				}
			}
			if (j != 0) {
				io_AppendText((char*) ((int) "$A"));
			}
			else {
				io_AppendText((char*) ((int) "$C"));
			}
			if (o->slot_index.u16 != 0xffff &&
				&((ENTITY_RECORD*) gm_EntitySlotTable)[o->slot_index.u16] != ((ENTITY_RECORD*) gm_CityEntity)) {
				io_AppendText((char*) (0x406d), o->slot_index.u16, o, msg);
			}
			else {
				io_AppendText((char*) (0x406c), o, msg);
			}
			cnt++;
		}
		if (cnt != 0) {
			d2_DealSummaryDirty = 0;
			((struct deal*) d2_KanoneHitTable)[i].state = -1;
			d2_SetFormVisibility(*(int*) (w + 0x74), 1);
			return;
		}
		if (d2_DealSummaryDirty != 0) {
			d2_DealSummaryDirty = 0;
			((struct deal*) d2_KanoneHitTable)[i].state = -1;
			io_AppendText((char*) ((int) "$C"));
			io_AppendText((char*) (0x406e));
			d2_SetFormVisibility(*(int*) (w + 0x74), 1);
			return;
		}
	}
	d2_SetFormVisibility(*(int*) (w + 0x74), 0);
	d2_DealSummaryDirty = 0;
}
