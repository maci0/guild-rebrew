#include <string.h>
#include "Develop/DieGildeAddOn/game/client_data.h"
#pragma pack(push, 1)
typedef struct {
	int x00;
	unsigned short x04;
	int x06;
	int x0a;
} SIM_CLOCK_489920;
#pragma pack(pop)

int __cdecl gm_CanEvaluateMaster(char* e);
int __cdecl gm_RandomMod(unsigned short n);
char* __cdecl gm_QueryEntities(int a, int b, int c, ...);
char* __cdecl gm_NextEntityQueryMatch(void);
void __cdecl gm_AddTime(SIM_CLOCK_489920* clock, int arg2, int arg3, int arg4);
void __cdecl cm_SendCopyEntityData(int msg);

/* ADDRESS: GOLD 0x0048a370 */
/* ADDRESS: GOLDTL 0x00489920 */
/* ADDRESS: GOLDDE 0x004787f0 */
void __cdecl ai_RepairMeisterObjects(char* e)
{
	char* o;
	char* q;

	if (gm_CanEvaluateMaster(e) == 0) {
		return;
	}
	if ((*(unsigned char*) (e + 0x1b4) & 1) == 0) {
		return;
	}
	o = *(char**) (e + 0x16c);
	q = gm_QueryEntities(*(int*) (o + 0x5d), 3, 6, 4, 0x1d, 3, *(unsigned short*) (o + 0x27));
	if (q == 0) {
		return;
	}
	do {
		if ((unsigned char) q[0x12] < (gm_RandomMod(0x20) & 0xffff) + 0x28) {
			char s[0xf8];
			memset(s, 0, sizeof(s));
			o = *(char**) (e + 0x16c);
			*(char*) (s + 4) = 0x10;
			*(int*) (s + 8) = *(int*) (*(unsigned short*) (o + 0x27) * 0x21c + ((int) &gm_GameTime + 0xa4));
			*(int*) (s + 0xc) = *(int*) (o + 1);



			*(char*) (s + 0x36) = 1;
			*(pos14_7f4c00*) (s + 0x28) = gm_GameTime;
			gm_AddTime((SIM_CLOCK_489920*) (s + 0x28), 0, 0, 10);
			*(int*) (s + 0x58) = *(int*) (q + 2);
			*(int*) (s + 0x64) = 5;
			*(int*) (s + 0x84) = 0;
			*(int*) (s + 0x5c) = 100 - *(unsigned char*) (q + 0x12);
			cm_SendCopyEntityData((int) s);
		}
		q = gm_NextEntityQueryMatch();
	} while (q != 0);
}
