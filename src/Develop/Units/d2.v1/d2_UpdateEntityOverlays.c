/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
typedef struct {
	char pad[0x188];
	char active;
	char tail[0x93];
} Ent21c;
/* SIZE 0x21c */

extern char gm_SmallEntityTable[];

void d2_OpenEntityStatusPopup(int, Ent21c*);

/* ADDRESS: GOLDDETL 0x004bd0e0 */
/* ADDRESS: GOLDDE 0x004ced80 */
void d2_UpdateEntityOverlays(int context)
{
	Ent21c* entity;

	d2_CloseAllEntityStatusPopups();
	for (entity = (Ent21c*) gm_SmallEntityTable; (int) entity < (int) ((Ent21c*) gm_SmallEntityTable + 32); entity++) {
		if (entity->active != 0) {
			d2_OpenEntityStatusPopup(context, entity);
		}
	}
}
