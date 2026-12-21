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
	int v64;
	int v68;
	char p6c[0x8c];
} Msg;

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

void cm_SendCopyEntityData(Msg*);

/* ADDRESS: GOLDDETL 0x0056b510 */
/* ADDRESS: GOLDDE 0x0057ced0 */
int d2_SendAlchemyResearch(char* e, int* list)
{
	int x;
	int y;
	Msg msg;

	if (he_GetActionProgress(e, &x, (float*) &y, 0) != 0) {
		return 0;
	}
	memset(&msg, 0, sizeof(msg));
	msg.kind = 0x95;
	msg.owner = *(int*) (gm_EntitySlotTable + *(unsigned short*) (e + 0x27) * 540 + 4);
	msg.entity = *(int*) (e + 1);
	msg.timestamp.a = (*(int*) &gm_GameTime);
	msg.timestamp.b = (*(int*) &gm_GameTimeHour);
	msg.timestamp.c = gm_GameTimeSliceDword;
	msg.timestamp.d = gm_GameTimeTailWord;
	msg.flag = 1;
	msg.v58 = *list;
	msg.v64 = *list;
	cm_SendCopyEntityData(&msg);
	return 1;
}
