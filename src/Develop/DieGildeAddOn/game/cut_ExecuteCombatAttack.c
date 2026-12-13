#include "Develop/DieGildeAddOn/game/weapon_spec.h"
void* memset(void*, int, unsigned int);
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
extern char cut_ParticipantSlots[];
extern int cut_ActivePlayerEntity;
extern int cut_CombatActive;
extern float flt_1_25;

int gm_RandomMod(int);
unsigned char d3sm_3D2SuperMap(int, int, int*, int*, int*);
int cm_GetCommandStatus(int);
void cm_RequestChangeBits(int, int, int, int, int);
int cm_RequestChTalkAction(int, int, int, int);
int cm_SendCutCommand55(int, int, Ev_4d89c0*);
WEAPON_SPEC* gm_GetEquippedCombatGear(int);
int gm_FindEntityActiveItem(int);
int gm_FindOrCreateEntitySlot(int, int);
int gm_FindNearestWalkableTile(int, int, int*, int*);
float gm_CalcEntityFlatDistance(int, unsigned int);
int cut_AssignTargetOrder(int, int, int, int, int);
int cut_RandMod(int);
int gm_HasActiveSpecialObject(int, int);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4c56b0: addresses read from its body (D18) */
#elif defined(REBREW_GOLD)
#else
#endif
/* ADDRESS: GOLDTL 0x004d89c0 */
/* ADDRESS: GOLDDE 0x004c56b0 */
unsigned int cut_ExecuteCombatAttack(int ctx, unsigned int actorArg, int targetEnt)
{
	Ev_4d89c0 ev;
	unsigned int v7;
	unsigned short roll;
	WEAPON_SPEC* p;
	int v8;
	int v9;
	int w;
	int hit;
	int i;
	char v2;
	int* list;
	int count;
	int found;

	v7 = *(unsigned int*) (d3_ActiveScene + 0xb0);
	memset(&ev, 0, sizeof(ev));
	v2 = *(char*) (ctx + 0x1c4);
	ev.ent = *(unsigned int*) (ctx + 4);
	ev.kind = 2;
	ev.target = *(unsigned int*) (actorArg + 4);
	if (v2 == 1) {
		ev.busy = 1;
	}
	else if (v2 == 2) {
		ev.busy = 1;
	}
	else if (v2 == 3) {
		ev.busy = 1;
	}
	p = gm_GetEquippedCombatGear(ctx);
	if (p->f_58 == 1 || p->f_58 == 2) {
		if ((w = gm_FindEntityActiveItem(ctx)) == 0 || *(int*) (w + 0x20) <= 0) {
		}
		else {
			goto fail;
		}
	}
	v8 = p->f_0;
	if (v8 != 0x154 && v8 != 0x156 && v8 != 0x158 && v8 != 0x16e && v8 != 0x172 && v8 != 0 && v8 != 0x176) {
		goto melee;
	}
	v9 = *(int*) (actorArg + 0x184);
	if (!(p->f_c < gm_CalcEntityFlatDistance(ctx, *(unsigned int*) (v9 + 0x34)))) {
		goto melee;
	}
	if (*(int*) (*(int*) (ctx + 0x184) + 0x128) != 0) {
		goto fail;
	}
	if (ev.busy) {
		goto fail;
	}
	if (d3sm_3D2SuperMap(v7, *(int*) (v9 + 0x34) + 0x4c, (int*) &ctx, (int*) &actorArg, &targetEnt) == 0) {
		goto fail;
	}
	if (gm_FindNearestWalkableTile(ctx, actorArg, (int*) &ctx, (int*) &actorArg) != 0) {
		return cm_RequestChTalkAction(*(int*) (*(int*) (ctx + 0x184) + 0x34), (int) ctx, (int) actorArg, 0);
	}
	goto fail;
melee:
	if (*(int*) (*(int*) (ctx + 0x184) + 0x128) != 0) {
		goto fail;
	}
	roll = (unsigned short) gm_RandomMod(0xff);
	v8 = *(unsigned char*) (ctx + 0x83);
	v9 = *(int*) (ctx + 0x16c);
	v8 = (v8 * 0.01 * *((unsigned char*) p + 4));
	if ((int) roll > 0xff - v8) {
		hit = 1;
		ev.amount =
			((unsigned int) (cut_RandMod(*((unsigned char*) p + 6) - *((unsigned char*) p + 5)) +
							 *((unsigned char*) p + 5)) *
			 *(float*) (actorArg + 0x1c) * 0.01);
	}
	else {
		hit = 0;
		ev.amount = 0;
	}
	if (v9 != 0 && gm_HasActiveSpecialObject(v9, 0x2b9)) {
		ev.amount = (ev.amount * flt_1_25);
	}
	ev.done = 1;
	ev.hit = hit;
	if (*(int*) (cut_ActivePlayerEntity + 4) == cut_CombatActive && p->f_58 == 0) {
		found = 0;
		count = *(unsigned char*) (cut_ActiveBattleContext + 0x30);
		list = (int*) (cut_ActiveBattleContext + 0x34);
		for (i = 0; i < count;) {
			if (*list != -1 && targetEnt != (int) &cut_ParticipantSlots[i * 0x35c]) {
				found = (int) (cut_ParticipantSlots + i * 0x35c);
				break;
			}
			i++;
			list++;
		}
		v8 = gm_FindOrCreateEntitySlot(found, (int) actorArg);
		if (*(int*) (v8 + 8) == -1 || cm_GetCommandStatus(*(int*) (v8 + 8))) {
			*(unsigned int*) (v8 + 8) = 0xffffffff;
			if (*(int*) (v8 + 4) == 0) {
				w = gm_FindEntityActiveItem((int) actorArg);
				if (w != 0 && *(int*) (w + 0x20) > 0) {
					*(unsigned int*) (v8 + 8) = cut_AssignTargetOrder(found, (int) actorArg, ctx, 0, 0);
				}
			}
		}
	}
	cm_RequestChangeBits(*(unsigned int*) (ctx + 4), 0x1c8, 4, 0x20000000, 0);
	return cm_SendCutCommand55(ctx, 2, &ev);
fail:
	return 0xffffffff;
}
