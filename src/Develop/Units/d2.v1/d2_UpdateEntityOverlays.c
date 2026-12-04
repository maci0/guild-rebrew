#include "Develop/Units/d2.v1/d2_gui.h"
typedef struct
{
	char pad[0x188];
	char active;
	char tail[0x93];
} Ent21c;
// SIZE 0x21c

extern int gm_SmallEntityTable[];

void __cdecl d2_OpenEntityStatusPopup(int, Ent21c*);

/* ADDRESS: GOLDDE 0x004bd0e0 */
void __cdecl d2_UpdateEntityOverlays(int context)
{
	Ent21c* entity;

	d2_CloseAllEntityStatusPopups();
	for (entity = (Ent21c*) gm_SmallEntityTable; (int) entity < (int) ((Ent21c*) gm_SmallEntityTable + 32); entity++) {
		if (entity->active != 0) {
			d2_OpenEntityStatusPopup(context, entity);
		}
	}
}
