/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#if defined(REBREW_GOLD)
extern int gm_AllEntitiesControllable;
#endif
extern unsigned int d3_FriedhofChatLastTick;
extern volatile int gm_GameTicks;
extern float flt_0_9;
extern char s_6a99c4[];

double gm_RandomFloat01(void);
unsigned short gm_RandomMod(int);
int evt_LoadGfxScript(char*);
void evt_CallScriptFunction(int, int, int, int, int);

/* ADDRESS: GOLDDETL 0x005761b0 */
void d3_TriggerFriedhofChatScript(void)
{
	int va;
	char* list[32];
	int n;
	int vb;
	int i;
	int k;
	int s;
	char* e;
	char* e1;
	char* e2;

	e2 = 0;
	n = 0;
	vb = -1;
	va = 0;
	if ((unsigned int) gm_GameTicks < d3_FriedhofChatLastTick + 4500) {
		return;
	}
	d3_FriedhofChatLastTick = gm_GameTicks;
	if (gm_AllEntitiesControllable == 0 && (float) gm_RandomFloat01() < flt_0_9) {
		return;
	}
	for (i = 0; i < 32; i++) {
		e = ch_ContextCharacters[i];
		if (e != 0 && e[2] == 0x14 && *(char**) (e + 0x184) != 0 &&
			*(int*) (*(char**) (e + 0x184) + 0x88) == d3_ActiveScene) {
			list[n++] = e;
		}
	}
	if (n == 0) {
		return;
	}
	e1 = list[gm_RandomMod(n)];
	if (n > 1) {
		k = gm_RandomMod(n);
		e2 = list[k];
		if (e2 == e1) {
			e2 = list[(k + 1) % n];
		}
	}
	if (e1 != 0) {
		if (e1[9] == 1) {
			va = (*(unsigned int*) (e1 + 4) & 1) + 3;
		}
		else {
			va = *(unsigned int*) (e1 + 4) % 3;
		}
	}
	if (e2 != 0) {
		if (e2[9] == 1) {
			vb = (*(unsigned int*) (e2 + 4) & 1) + 3;
		}
		else {
			vb = *(unsigned int*) (e2 + 4) % 3;
		}
	}
	s = evt_LoadGfxScript(s_6a99c4);
	if (s != 0) {
		evt_CallScriptFunction(s, 3, *(int*) (e1 + 0x184), va, vb);
	}
}
