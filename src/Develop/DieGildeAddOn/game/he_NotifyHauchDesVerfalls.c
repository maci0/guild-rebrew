


#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern char io_MessageFormatBuf[];
extern char g_774e80[];
char str_NACHRICHTEN_FRIEDHOF_00[] = "_NACHRICHTEN_FRIEDHOF_00";

char* __cdecl strcat(char*, const char*);
#pragma intrinsic(strcat)
void __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl he_PostEntityMessage(int, int, char*, int, int, char*);

/* ADDRESS: GOLDDE 0x00597a00 */
void __cdecl he_NotifyHauchDesVerfalls(ENTITY_SLOT* recipient, ENTITY_SLOT* entity, unsigned short* id, int includeDetails)
{
	io_FormatTextBuffer(io_MessageFormatBuf, 0x40ad, 0x40a3, entity->entity_index.u16, entity->home_building.s32, *id);
	if (includeDetails != 0) {
		io_FormatTextBuffer(g_774e80, 0x40ae, (entity->gender.u8 != 0 ? 0x230 : 0x20d) + entity->active.u8);
		strcat(io_MessageFormatBuf, g_774e80);
	}
	he_PostEntityMessage(recipient->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5fa, str_NACHRICHTEN_FRIEDHOF_00);
}
unsigned char _dpad_6ab52c[20] = {
    0x48, 0x52, 0x49, 0x43, 0x48, 0x54, 0x45, 0x4e, 0x5f, 0x44, 0x4f, 0x4d, 0x49, 0x5a, 0x49, 0x4c,
    0x5f, 0x30, 0x33, 0x00
};
unsigned char _dpad_6ab541[23] = {
    0x4e, 0x41, 0x43, 0x48, 0x52, 0x49, 0x43, 0x48, 0x54, 0x45, 0x4e, 0x5f, 0x44, 0x4f, 0x4d, 0x49,
    0x5a, 0x49, 0x4c, 0x5f, 0x30, 0x31, 0x00
};

