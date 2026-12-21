/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif

void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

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
	char p37[0x21];
	int v58;
	int v5c;
	int v60;
	char p64[0x94];
} Msg;

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

void cm_SendCopyEntityData(Msg*);

/* ADDRESS: GOLDDETL 0x005bc970 */
/* ADDRESS: GOLDDE 0x005ced50 */
void amt_SendAction0x45(char* owner, char* target, int mode)
{
	Msg msg;

	memset(&msg, 0, sizeof(msg));
	msg.kind = 0x45;
	msg.owner = *(int*) (owner + 4);
	msg.entity = -1;
	msg.timestamp.a = (*(int*) &gm_GameTime);
	msg.timestamp.b = (*(int*) &gm_GameTimeHour);
	msg.timestamp.c = gm_GameTimeSliceDword;
	msg.timestamp.d = gm_GameTimeTailWord;
	msg.flag = 2;
	msg.v58 = *(int*) (owner + 4);
	msg.v5c = *(int*) (target + 4);
	msg.v60 = mode;
	cm_SendCopyEntityData(&msg);
}
