/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */

/* SIZE 0xf8 */
typedef struct {
	int h0;
	unsigned char kind;
	char p5[3];
	int owner;
	int entity;
	char p10[0x18];
	pos14_7f4c00 timestamp;

	unsigned char flag;
	char p37[0xc1];
} Msg;

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
extern pos14_7f4c00 gm_GameTime;

void cm_SendCopyEntityData(Msg*);

/* ADDRESS: GOLDDETL 0x005c0b40 */
/* ADDRESS: GOLDDE 0x005d2f20 */
int gm_ObjSendMsg0xa4(char* obj)
{
	Msg msg;

	msg.kind = 0xa4;
	msg.owner = *(int*) (obj + 4);
	msg.entity = -1;
	msg.timestamp.a = (*(int*) &gm_GameTime);
	msg.timestamp.b = (*(int*) &gm_GameTimeHour);
	msg.timestamp.c = gm_GameTimeSliceDword;
	msg.timestamp.d = gm_GameTimeTailWord;
	msg.flag = 1;
	cm_SendCopyEntityData(&msg);
	return 1;
}
