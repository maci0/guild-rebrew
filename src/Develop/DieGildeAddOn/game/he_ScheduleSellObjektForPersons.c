#include "Develop/DieGildeAddOn/game/game_timestamp.h"
void *memset(void *, int, unsigned int);
int __cdecl gm_IsSlotLivingPerson(int);
int __cdecl cm_SendCopyEntityData(void *);

#include "Develop/client_types.h"

extern pos14_7f4c00 gm_GameTime;

#pragma pack(2)







#pragma pack()
// SIZE 0xe

/* ADDRESS: GOLDTL 0x004b1740 */
/* ADDRESS: GOLDDE 0x0049fa60 */
int __cdecl he_ScheduleSellObjektForPersons(void)
{
#if defined(REBREW_GOLDDE)
#define HE_SELL_PERSON_START 0x79cd44
#define HE_SELL_PERSON_END 0x802144
#else
#define HE_SELL_PERSON_START 0x7f4ca4
#define HE_SELL_PERSON_END 0x85a0a4
#endif
	char msg[0xf8];
	GAME_TIMESTAMP stamp;
	char* rec;
	int i;
	int id;

#if defined(REBREW_GOLDDE)
	*(int*) &stamp = *(int*) 0x79cca0;
	*((int*) &stamp + 1) = *(int*) 0x79cca4;
	*((int*) &stamp + 2) = *(int*) 0x79cca8;
	*((short*) &stamp + 6) = *(short*) 0x79ccac;
#else
	stamp = *(GAME_TIMESTAMP*) &gm_GameTime;
#endif
	memset(msg, 0, sizeof(msg));
	stamp.minute = 0;
	i = 0;
	rec = (char*) HE_SELL_PERSON_START;
	do {
		if (gm_IsSlotLivingPerson(i) != 0) {
			memset(msg, 0, sizeof(msg));
			stamp.hour = (short) (i % 4 + 0xa);
			id = *(int*) rec;
			*(int*) (msg + 8) = id;
			*(int*) (msg + 0xc) = id;
			msg[4] = 0x57;
			msg[0x36] = 1;
			*(GAME_TIMESTAMP*) (msg + 0x28) = stamp;
			cm_SendCopyEntityData(msg);
		}
		rec += 0x21c;
		i++;
	} while ((int) rec < HE_SELL_PERSON_END);
	return 1;
#undef HE_SELL_PERSON_START
#undef HE_SELL_PERSON_END
}
