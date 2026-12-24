#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern char io_MessageFormatBuf[];
extern char g_774e80[];
char str_NACHRICHTEN_FRIEDHOF_00[] = "_NACHRICHTEN_FRIEDHOF_00";

char* strcat(char*, const char*);
#pragma intrinsic(strcat)
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, char*);

/* ADDRESS: GOLDDETL 0x00597a00 */
/* ADDRESS: GOLDDE 0x005a9a30 */
void he_NotifyHauchDesVerfalls(ENTITY_SLOT* recipient, ENTITY_SLOT* entity, unsigned short* id, int includeDetails)
{
	io_FormatTextBuffer(io_MessageFormatBuf, 0x40ad, 0x40a3, entity->entity_index.u16, entity->home_building.s32, *id);
	if (includeDetails != 0) {
		io_FormatTextBuffer(g_774e80, 0x40ae, (entity->gender.u8 != 0 ? 0x230 : 0x20d) + entity->role_id.u8);
		strcat(io_MessageFormatBuf, g_774e80);
	}
	he_PostEntityMessage(recipient->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5fa, str_NACHRICHTEN_FRIEDHOF_00);
}
