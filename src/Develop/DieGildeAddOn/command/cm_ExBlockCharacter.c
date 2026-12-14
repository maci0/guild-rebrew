#include "Develop/DieGildeAddOn/command/cm_block_character_cmd.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* game_data.h declares this for the other clients only. */
#if defined(REBREW_GOLD)
extern char gm_InWorldHud;
#endif

ENTITY_SLOT* gm_LookupEntityRecordById(int);
void main_ExitToFrameHandler(int);
void amt_ReleaseEntityOffices(char*, int);

/* ADDRESS: GOLD 0x004ccb10 */
/* ADDRESS: GOLDTL 0x004cd690 */
/* ADDRESS: GOLDDE 0x004bae70 */
int cm_ExBlockCharacter(CM_BLOCK_CHARACTER_CMD* x, char* out)
{
	ENTITY_SLOT* e;
	int v;

	e = gm_LookupEntityRecordById(x->f_10);
	if (out != 0) {
		out[0] = 2;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	if (e == 0) {
		return 1;
	}
	v = e->f_1b1.u8 + x->f_14;
	e->f_1b1.u8 = MIN(MAX(v, 0), 0xff);
	e->f_1b1.u8 = MAX(0, e->f_1b1.u8);
	if (e->entity_index.u16 == gm_LocalPlayerSlot && gm_InWorldHud != 0 && e->f_1b1.u8 > 0) {
		main_ExitToFrameHandler((int) d2_RunWorldHudLoop);
	}
	amt_ReleaseEntityOffices((char*) e, x->f_18);
	if (out != 0) {
		out[0] = 1;
	}
	return 0;
}
