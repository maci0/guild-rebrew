#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern char io_MessageFormatBuf[];
extern char g_6ab4b8[];



int  __cdecl main_GetLanguage(void);
unsigned short __cdecl gm_RandomMod(int);
void __cdecl io_FormatTextBuffer(void*, int, int, int, void*, int);
void __cdecl he_PostEntityMessage(int, int, void*, int, int, void*);

/* ADDRESS: GOLDDE 0x005978e0 */
void __cdecl he_NotifyHeimsuchung(void* subject, void* recipient, void* target)
{
	switch (main_GetLanguage()) {
	case 0:
	case 2:
		io_FormatTextBuffer(io_MessageFormatBuf, 0x409b, gm_RandomMod(3) + 0x409c,
		    ((ENTITY_SLOT*) subject)->entity_index.u16, target, ((ENTITY_SLOT*) subject)->entity_index.u16);
		break;
	case 1:
		io_FormatTextBuffer(io_MessageFormatBuf, 0x409b, gm_RandomMod(3) + 0x409c,
		    ((ENTITY_SLOT*) subject)->entity_index.u16, (void*) ((ENTITY_SLOT*) subject)->entity_index.u16, (int) target);
		break;
	}
	he_PostEntityMessage(*(int*) ((char*) recipient + 4), -1, io_MessageFormatBuf, 1, 0x5fb, g_6ab4b8);
}
