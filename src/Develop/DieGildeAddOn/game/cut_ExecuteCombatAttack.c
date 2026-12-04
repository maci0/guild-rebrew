#include "Develop/DieGildeAddOn/game/weapon_spec.h"
void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)

/* SIZE 0x2c: event record passed to cm_SendCutCommand55 */
typedef struct {
	unsigned int ent;
	unsigned int kind;
	unsigned int p8;
	unsigned int pc;
	unsigned int target;
	unsigned int p14;
	unsigned int p18;
	unsigned char busy;
	unsigned char done;
	char p1e[2];
	int hit;
	int amount;
	unsigned int p28;
} Ev_4d89c0;

extern int d3_ActiveScene;
extern char* cut_ActiveBattleContext;
extern int cut_ActivePlayerEntity;
extern int cut_CombatActive;
extern double dbl_0_01;
extern float flt_1_25;

int __cdecl gm_RandomMod(int);
unsigned char __cdecl d3sm_3D2SuperMap(int, int, int*, int*, int*);
int __cdecl cm_GetCommandStatus(int);
void __cdecl cm_RequestChangeBits(int, int, int, int, int);
int __cdecl cm_RequestChTalkAction(int, int, int, int);
int __cdecl cm_SendCutCommand55(int, int, Ev_4d89c0*);
WEAPON_SPEC* __cdecl gm_GetEquippedCombatGear(int);
int __cdecl gm_FindEntityActiveItem(int);
int __cdecl gm_FindOrCreateEntitySlot(int, int);
int __cdecl gm_FindNearestWalkableTile(int, int, int*, int*);
float __cdecl gm_CalcEntityFlatDistance(int, unsigned int);
int __cdecl cut_AssignTargetOrder(int, int, int, int, int);
int __cdecl cut_RandMod(int);
int __cdecl gm_HasActiveSpecialObject(int, int);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4c56b0: addresses read from its body (D18) */
#define ADDR_9B0E20 0x128888b
#elif defined(REBREW_GOLD)
#define ADDR_9B0E20 0x92cae0
#else
#define ADDR_9B0E20 0x9b0e20
#endif
/* ADDRESS: GOLDTL 0x004d89c0 */
/* ADDRESS: GOLDDE 0x004c56b0 */
unsigned int __cdecl cut_ExecuteCombatAttack(int ctx, unsigned int actorArg, int targetEnt)
{
	Ev_4d89c0 ev;
	unsigned int v7;
	unsigned int roll;
	int actor;
	WEAPON_SPEC* p;
	int v8;
	int v9;
	int w;
	int hit;
	int i;
	char v2;

	v7 = *(unsigned int*) (d3_ActiveScene + 0xb0);
	memset(&ev, 0, sizeof(ev));
	ev.ent = *(unsigned int*) (actorArg + 4);
	v2 = *(char*) (actorArg + 0x1c4);
	actor = actorArg;
	ev.kind = 2;
	ev.target = *(unsigned int*) (targetEnt + 4);
	if (v2 == 1 || v2 == 2 || v2 == 3)
		ev.busy = 1;
	p = gm_GetEquippedCombatGear(actorArg);
	if ((p->f_58 == 1 || p->f_58 == 2)
	    && (w = gm_FindEntityActiveItem(actor)) != 0
	    && *(int*) (w + 0x20) <= 0)
		goto fail;
	v8 = p->f_0;
	if (v8 == 0x154 || v8 == 0x156 || v8 == 0x158 || v8 == 0x16e
	    || v8 == 0x172 || v8 == 0 || v8 == 0x176) {
		v9 = *(int*) (targetEnt + 0x184);
		if (p->f_c < gm_CalcEntityFlatDistance(actor, *(unsigned int*) (v9 + 0x34))) {
			if (*(int*) (*(int*) (actor + 0x184) + 0x128) != 0)
				goto fail;
			if (ev.busy)
				goto fail;
			if (d3sm_3D2SuperMap(v7, *(int*) (v9 + 0x34) + 0x4c, (int*) &actorArg, &targetEnt, &ctx) == 0)
				goto fail;
			if (gm_FindNearestWalkableTile(actorArg, targetEnt, (int*) &actorArg, &targetEnt) == 0)
				goto fail;
			return cm_RequestChTalkAction(*(int*) (*(int*) (actor + 0x184) + 0x34), actorArg, targetEnt, 0);
		}
	}
	if (*(int*) (*(int*) (actor + 0x184) + 0x128) != 0)
		goto fail;
	roll = (unsigned short) gm_RandomMod(0xff);
	actorArg = *(unsigned char*) (actor + 0x83);
	v9 = *(int*) (actor + 0x16c);
	v8 = (*((unsigned char*) p + 4) * 0.01 * (int) actorArg);
	if ((int) roll <= 0xff - v8) {
		hit = 0;
		ev.amount = 0;
	} else {
		hit = 1;
		ev.amount = ((unsigned int) (cut_RandMod(*((unsigned char*) p + 6) - *((unsigned char*) p + 5))
		    + *((unsigned char*) p + 5)) * *(float*) (targetEnt + 0x1c) * 0.01);
	}
	if (v9 != 0 && gm_HasActiveSpecialObject(v9, 0x2b9))
		ev.amount = (ev.amount * flt_1_25);
	ev.done = 1;
	ev.hit = hit;
	if (*(int*) (cut_ActivePlayerEntity + 4) == cut_CombatActive && p->f_58 == 0) {
		v9 = 0;
		for (i = 0; i < *(unsigned char*) (cut_ActiveBattleContext + 0x30); i++) {
			if (*(int*) (cut_ActiveBattleContext + 0x34 + i * 4) != -1 && ctx != ADDR_9B0E20 + i * 0x35c) {
				v9 = ADDR_9B0E20 + i * 0x35c;
				break;
			}
		}
		v8 = gm_FindOrCreateEntitySlot(v9, targetEnt);
		if (*(int*) (v8 + 8) == -1 || cm_GetCommandStatus(*(int*) (v8 + 8))) {
			*(unsigned int*) (v8 + 8) = 0xffffffff;
			if (*(int*) (v8 + 4) == 0) {
				w = gm_FindEntityActiveItem(targetEnt);
				if (w != 0 && *(int*) (w + 0x20) > 0)
					*(unsigned int*) (v8 + 8) = cut_AssignTargetOrder(v9, targetEnt, actor, 0, 0);
			}
		}
	}
	cm_RequestChangeBits(*(unsigned int*) (actor + 4), 0x1c8, 4, 0x20000000, 0);
	return cm_SendCutCommand55(actor, 2, &ev);
fail:
	return 0xffffffff;
}
