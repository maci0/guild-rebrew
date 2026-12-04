


#include "Develop/DieGildeAddOn/command/cm_block_character_cmd.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))

#include "Develop/DieGildeAddOn/game/game_player.h"
extern char gm_InWorldHud;

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
void __cdecl main_ExitToFrameHandler(void*);
void __cdecl d2_RunWorldHudLoop(void);
void __cdecl amt_ReleaseEntityOffices(unsigned char*, int);

/* ADDRESS: GOLDDE 0x004bae70 */
int __cdecl cm_ExBlockCharacter(CM_BLOCK_CHARACTER_CMD* x, char* out)
{
	unsigned char* e;
	int v;

	e = gm_LookupEntityRecordById(x->f_10);
	if (out != 0) {
		out[0] = 2;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	if (e == 0)
		return 1;
	v = e[0x1b1] + x->f_14;
	e[0x1b1] = MIN(MAX(v, 0), 0xff);
	e[0x1b1] = MAX(0, e[0x1b1]);
	if (((ENTITY_SLOT*) e)->entity_index.u16 == gm_LocalPlayerSlot && gm_InWorldHud != 0 && e[0x1b1] > 0)
		main_ExitToFrameHandler(d2_RunWorldHudLoop);
	amt_ReleaseEntityOffices(e, x->f_18);
	if (out != 0)
		out[0] = 1;
	return 0;
}
