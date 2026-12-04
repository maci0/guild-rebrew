#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern unsigned char gm_ActiveTownIndex;
extern unsigned char gm_ActiveTownIndex;
extern char gm_TownTable[];
extern char gm_TownTable[];



void __cdecl io_FormatTextBuffer(void*, int, ...);
void __cdecl he_PostEntityMessage(int, int, void*, int, int, void*);
int __cdecl gm_RandomMod(int);

/* ADDRESS: GOLDDE 0x00596eb0 */
void __cdecl he_NotifyFeudEnded(ENTITY_SLOT* subject, ENTITY_SLOT* recipient)
{
	char t;

	t = recipient->entity_state.c;
	if (t == 6 || t == 7) {
		io_FormatTextBuffer(io_MessageFormatBuf, 0x132f, subject->entity_index.u16,
		    (gm_RandomMod(3) & 0xffff)
		        + (recipient->gender.c ? 0x1333 : 0x1330),
		    recipient->entity_index.u16,
		    (gm_RandomMod(3) & 0xffff) + 0x1336,
		    &((unsigned int*)gm_TownTable)[gm_ActiveTownIndex * 189]);
		he_PostEntityMessage(recipient->entity_id.s32, -1, io_MessageFormatBuf, 1, 0x5ec, (void*) 0);
	}
}
