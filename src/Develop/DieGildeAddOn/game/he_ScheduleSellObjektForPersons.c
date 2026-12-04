#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
void *memset(void *, int, unsigned int);
int __cdecl gm_IsSlotLivingPerson(int);
int __cdecl cm_SendCopyEntityData(void *);

#include "Develop/client_types.h"
extern unsigned char g_entity_base[];
extern char gm_EntityIdField[];

extern pos14_7f4c00 gm_GameTime;

#pragma pack(2)







#pragma pack()
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
// SIZE 0xe

/* ADDRESS: GOLDTL 0x004b1740 */
/* ADDRESS: GOLDDE 0x0049fa60 */
int __cdecl he_ScheduleSellObjektForPersons(void)
{
	char msg[0xf8];
	GAME_TIMESTAMP stamp;
	char* rec;
	int i;
	int id;

#if defined(REBREW_GOLDDE)
	*(int*) &stamp = *(int*) &gm_GameTime;
	*((int*) &stamp + 1) = gm_GameTimeHour;
	*((int*) &stamp + 2) = gm_GameTimeSliceDword;
	*((short*) &stamp + 6) = gm_GameTimeTailWord;
#else
	stamp = *(GAME_TIMESTAMP*) &gm_GameTime;
#endif
	memset(msg, 0, sizeof(msg));
	stamp.minute = 0;
	i = 0;
	rec = gm_EntityIdField;
	do {
		if (gm_IsSlotLivingPerson(i) != 0) {
			memset(msg, 0, sizeof(msg));
			stamp.hour = (short) (i % 4 + 0xa);
			id = *(int*) rec;
			((HE_MESSAGE_HEADER*) msg)->f_8.s32 = id;
			((HE_MESSAGE_HEADER*) msg)->f_c = id;
			msg[4] = 0x57;
			msg[0x36] = 1;
			*(GAME_TIMESTAMP*) (msg + 0x28) = stamp;
			cm_SendCopyEntityData(msg);
		}
		rec += 0x21c;
		i++;
	} while ((int) rec < ((int) g_entity_base + 0x4));
	return 1;
}
