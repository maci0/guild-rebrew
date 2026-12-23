#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/vfs/txt_text_ids.h"
extern int sv_ClickedObjekt;

#if !defined(REBREW_GOLD)
int d3_FindSceneObject(int rootObj, int flags, int matchPtr, char* matchName);
#endif
#include "Develop/Units/d3/d3_gold_scene_lookup.h"
int RegisterStatusText(char*, int, int);
void d2_OpenTransportPanel(char*);

/* ADDRESS: GOLDDETL 0x0057d670 */
/* ADDRESS: GOLDDE 0x0058f510 */
void d2_OpenContactEinkaufPanel(char* e)
{
	int r;

	r = 0;
	if (gm_LocalPlayerSlot != *(unsigned short*) (e + 0x27)) {
		if ((int) d3_FindSceneObject(0, 0x60, 0, "contact_EINKAUF")) {
			r = RegisterStatusText("contact_EINKAUF", (int) txt_TextEntries[8048], 0x10);
		}
		else if ((int) d3_FindSceneObject(0, 0x60, 0, "contact_EINKAUF_METALL")) {
			r = RegisterStatusText("contact_EINKAUF_METALL", (int) txt_TextEntries[8124], 0x10);
		}
		else if ((int) d3_FindSceneObject(0, 0x60, 0, "contact_EINKAUF_SKRIPTE")) {
			r = RegisterStatusText("contact_EINKAUF_SKRIPTE", (int) txt_TextEntries[8106], 0x10);
		}
		else if ((int) d3_FindSceneObject(0, 0x60, 0, "contact_EINKAUF_HOLZ")) {
			r = RegisterStatusText("contact_EINKAUF_HOLZ", (int) txt_TextEntries[8152], 0x10);
		}
		else if ((int) d3_FindSceneObject(0, 0x60, 0, "contact_EINKAUF_STEIN")) {
			r = RegisterStatusText("contact_EINKAUF_STEIN", (int) txt_TextEntries[8126], 0x10);
		}
	}
	if (gm_LocalPlayerSlot != *(unsigned short*) (e + 0x27) && sv_ClickedObjekt != 0 && sv_ClickedObjekt == r) {
		d2_OpenTransportPanel(e);
	}
}
