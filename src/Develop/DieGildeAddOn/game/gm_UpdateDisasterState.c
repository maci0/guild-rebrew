#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/client_types.h"

#include <string.h>
extern Rec24_99f5a0 gm_DisasterState;
extern char* gm_CityEntity;

#pragma pack(push, 2)
typedef struct Time14 {
	int day;
	unsigned short hour;
	int min;
	int sec;
} Time14;
#pragma pack(pop)

unsigned short gm_RandomMod(int);
double gm_RandomFloat01(void);
int he_StartHandlungSearch(int, int, int);
void gm_AddTime(Time14* t, int hours, int minutes, int seconds);
void cm_SendCopyEntityData(void* msg);
int cm_SendRandomEventState(void* msg);

extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;

#pragma optimize("y", off)

#define ADDR_99F5A0 ((int) &gm_DisasterState)
#define ADDR_99F5BC ((int) ((char*) &gm_DisasterState + 0x1c))
#if defined(REBREW_GOLD)
extern int gm_CurrentYear;
#define ADDR_7F4C00 ((int) &gm_CurrentYear)
#else
#define ADDR_7F4C00 ((int) &gm_GameTime)
#endif
/* ADDRESS: GOLD 0x004f9220 */
/* ADDRESS: GOLDTL 0x004fb7a0 */
/* ADDRESS: GOLDDETL 0x004e73f0 */
/* ADDRESS: GOLDDE 0x004f9220 */
int gm_UpdateDisasterState()
{
	int st[9];
	volatile int copyInfo[3];
	volatile int sel[16];
	unsigned char ev[0xf8];
	int msg[10];
	int phase;
	int nextPhase;
	float f;
	void* copyDst;
	void* copySrc;
	int copySize;

	if (gm_DisasterState.head != 1) {
		return;
	}
	memcpy(st, (void*) ADDR_99F5A0, sizeof(st));
	phase = *(int*) ADDR_99F5BC;
	if (phase > 0) {
		if (phase == 1) {
			if (he_StartHandlungSearch(1, 0, 0x59)) {
				return;
			}
		}
		else if (phase == 2) {
			if (he_StartHandlungSearch(1, 0, 0x4e)) {
				return;
			}
		}
		else if (phase == 3) {
			if (he_StartHandlungSearch(1, 0, 0x50)) {
				return;
			}
		}
		st[7] = 0;
		*(float*) (st + 5) = 0.0f;
		goto send_state;
	}
	f = gm_RandomFloat01() * *(float*) (st + 4) + *(float*) (st + 3) + *(float*) (st + 5);
	*(float*) (st + 5) = f;
	if (!(f > *(float*) (st + 6))) {
		goto send_state;
	}
	memset(ev, 0, sizeof(ev));
	st[1] += 1;
	st[2] = gm_GameTime;
	copySize = 2;
	if (st[8] >= 4) {
		*(volatile int*) &st[8] = 0;
		st[7] = 3;
		goto state3;
	}
	else if (st[8] == 0) {
		st[7] = 3;
		goto state3;
	}
	sel[15] = copySize;
	sel[14] = copySize;
	sel[8] = 1;
	sel[7] = 1;
	sel[1] = 0;
	sel[0] = 0;
	if (st[8] == 1) {
		sel[2] = 1;
		sel[3] = 1;
		sel[4] = 1;
		sel[5] = 1;
		sel[6] = 1;
		sel[9] = copySize;
		sel[10] = copySize;
		sel[11] = copySize;
		sel[12] = copySize;
		sel[13] = copySize;
	}
	else if (st[8] == 2) {
		sel[6] = 0;
		sel[5] = 0;
		sel[4] = 0;
		sel[3] = 0;
		sel[2] = 0;
		sel[9] = copySize;
		sel[10] = copySize;
		sel[11] = copySize;
		sel[12] = copySize;
		sel[13] = copySize;
	}
	else {
		sel[6] = 0;
		sel[5] = 0;
		sel[4] = 0;
		sel[3] = 0;
		sel[2] = 0;
		sel[9] = 1;
		sel[10] = 1;
		sel[11] = 1;
		sel[12] = 1;
		sel[13] = 1;
	}
	nextPhase = sel[gm_RandomMod(0x10) & 0xffff];
	nextPhase += 1;
	st[7] = nextPhase;
	if (nextPhase == 1) {
		ev[4] = 'Y';
		((HE_MESSAGE_HEADER*) ev)->f_8.s32 = *(int*) (gm_CityEntity + 4);
		((HE_MESSAGE_HEADER*) ev)->game_time = gm_GameTime;
		((HE_MESSAGE_HEADER*) ev)->f_c.s32 = -1;
		((HE_MESSAGE_HEADER*) ev)->game_time_hour.s32 = gm_GameTimeHour;
		((HE_MESSAGE_HEADER*) ev)->game_time_slice = gm_GameTimeSliceDword;
		((HE_MESSAGE_HEADER*) ev)->game_time_tail.u16 = gm_GameTimeTailWord;
		ev[0x36] = copySize;
		*(int*) (ev + 0x58) = (gm_RandomMod(3) & 0xffff) * 3;
		((HE_MESSAGE_HEADER*) ev)->game_time = gm_GameTime;
		((HE_MESSAGE_HEADER*) ev)->game_time_hour.s32 = gm_GameTimeHour;
		((HE_MESSAGE_HEADER*) ev)->game_time_slice = gm_GameTimeSliceDword;
		((HE_MESSAGE_HEADER*) ev)->game_time_tail.u16 = gm_GameTimeTailWord;
		((Time14*) (ev + 0x28))->min = 0;
		if ((unsigned short) gm_GameTimeHour < 0x17 && (unsigned short) gm_GameTimeHour >= 7) {
			gm_AddTime((Time14*) (ev + 0x28), gm_RandomMod(4) & 0xffff, (gm_RandomMod(copySize) & 0xffff) * 30, 0);
		}
		else {
			gm_AddTime(
				(Time14*) (ev + 0x28),
				(gm_RandomMod(4) & 0xffff) + 7,
				(gm_RandomMod(copySize) & 0xffff) * 30,
				0
			);
		}
		cm_SendCopyEntityData(ev);
	}
	else if (nextPhase == 2) {
		ev[4] = 'N';
		((HE_MESSAGE_HEADER*) ev)->f_c.s32 = -1;
		*(int*) (ev + 0x58) = -1;
		((HE_MESSAGE_HEADER*) ev)->f_8.s32 = *(int*) (gm_CityEntity + 4);
		((HE_MESSAGE_HEADER*) ev)->game_time = gm_GameTime;
		((HE_MESSAGE_HEADER*) ev)->game_time_hour.s32 = gm_GameTimeHour;
		((HE_MESSAGE_HEADER*) ev)->game_time_slice = gm_GameTimeSliceDword;
		ev[0x36] = 1;
		((HE_MESSAGE_HEADER*) ev)->game_time_tail.u16 = gm_GameTimeTailWord;
		*(int*) (ev + 0x9c) = 1000;
		((Time14*) (ev + 0x28))->min = 0;
		if ((unsigned short) gm_GameTimeHour >= 0x17) {
			gm_AddTime(
				(Time14*) (ev + 0x28),
				(gm_RandomMod(4) & 0xffff) + 7,
				(gm_RandomMod(copySize) & 0xffff) * 30,
				0
			);
		}
		else {
			gm_AddTime((Time14*) (ev + 0x28), gm_RandomMod(4) & 0xffff, (gm_RandomMod(copySize) & 0xffff) * 30, 0);
		}
		cm_SendCopyEntityData(ev);
	}
	else if (nextPhase == 3) {
	state3:
		ev[4] = 'P';
		((HE_MESSAGE_HEADER*) ev)->f_8.s32 = *(int*) (gm_CityEntity + 4);
		((HE_MESSAGE_HEADER*) ev)->game_time = gm_GameTime;
		((HE_MESSAGE_HEADER*) ev)->f_c.s32 = -1;
		((HE_MESSAGE_HEADER*) ev)->game_time_hour.s32 = gm_GameTimeHour;
		((HE_MESSAGE_HEADER*) ev)->game_time_slice = gm_GameTimeSliceDword;
		((HE_MESSAGE_HEADER*) ev)->game_time_tail.u16 = gm_GameTimeTailWord;
		ev[0x36] = copySize;
		*(int*) (ev + 0x58) = -1;
		*(int*) (ev + 0x9c) = 1000;
		if ((unsigned short) gm_GameTimeHour >= 0x17) {
			gm_AddTime(
				(Time14*) (ev + 0x28),
				(gm_RandomMod(4) & 0xffff) + 7,
				(gm_RandomMod(copySize) & 0xffff) * 30,
				0
			);
		}
		else {
			gm_AddTime((Time14*) (ev + 0x28), gm_RandomMod(4) & 0xffff, (gm_RandomMod(copySize) & 0xffff) * 30, 0);
		}
		cm_SendCopyEntityData(ev);
	}
	st[8] = st[7];
send_state:
	copyInfo[2] = sizeof(st);
	copyInfo[0] = (int) st;
	copyInfo[1] = (int) msg;
	copyDst = (void*) copyInfo[1];
	copySrc = (void*) copyInfo[0];
	copySize = copyInfo[2];
	memcpy(copyDst, copySrc, copySize);
	msg[9] = 0x73657420;
	cm_SendRandomEventState(msg);
}
