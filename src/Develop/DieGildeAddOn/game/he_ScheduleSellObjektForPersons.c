/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
/* clang-format on */
void* memset(void*, int, unsigned int);
int gm_IsSlotLivingPerson(int);
int cm_SendCopyEntityData(void*);

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern unsigned char g_entity_base[];
extern char gm_EntityIdField[];

#pragma pack(2)

#pragma pack()
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
/* SIZE 0xe */

/* ADDRESS: GOLDTL 0x004b1740 */
/* ADDRESS: GOLDDETL 0x0049fa60 */
/* ADDRESS: GOLDDE 0x004b1600 */
/* ADDRESS: GOLD 0x004b1600 */
int he_ScheduleSellObjektForPersons(void)
{
	char msg[0xf8];
	GAME_TIMESTAMP stamp;
	char* rec;
	int i;
	int id;

#if defined(REBREW_GOLDDETL)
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
			((HE_MESSAGE_HEADER*) msg)->f_c.s32 = id;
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
