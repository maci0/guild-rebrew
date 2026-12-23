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
extern void* cut_ActiveBattleContext;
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

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x4c56b0: addresses read from its body (D18) */
#elif defined(REBREW_GOLD)
#else
#endif
/* ADDRESS: GOLDTL 0x004d89c0 */
/* ADDRESS: GOLDDETL 0x004c56b0 */
/* ADDRESS: GOLDDE 0x004d7360 */
unsigned int cut_ExecuteCombatAttack(int ctx, unsigned int actorArg, int targetEnt)
{
	Ev_4d89c0 ev;
	unsigned int scene_supermap;
	unsigned short roll;
	WEAPON_SPEC* p;
	int weapon_id_hit_chance_or_slot;
	int target_or_actor_building;
	int actor;
	int item;
	int hit;
	int i;
	char actor_order_kind;
	int found;

	actor = actorArg;
	target_or_actor_building = targetEnt;
	scene_supermap = *(unsigned int*) (d3_ActiveScene + 0xb0);
	memset(&ev, 0, sizeof(ev));
	actor_order_kind = *(char*) (actor + 0x1c4);
	ev.target = *(unsigned int*) (target_or_actor_building + 4);
	ev.ent = *(unsigned int*) (actor + 4);
	ev.kind = 2;
	if (actor_order_kind == 1) { /* NOLINT(bugprone-branch-clone): preserve the native order-kind tests. */
		ev.busy = 1;
	}
	else if (actor_order_kind == 2) {
		ev.busy = 1;
	}
	else if (actor_order_kind == 3) {
		ev.busy = 1;
	}
	p = gm_GetEquippedCombatGear(actor);
	if (p->f_58 == 1 || p->f_58 == 2) {
		if ((item = gm_FindEntityActiveItem(actor)) != 0 && *(int*) (item + 0x20) <= 0) {
			goto fail;
		}
	}
	weapon_id_hit_chance_or_slot = p->f_0;
	if (weapon_id_hit_chance_or_slot != 0x154 && weapon_id_hit_chance_or_slot != 0x156 &&
		weapon_id_hit_chance_or_slot != 0x158 && weapon_id_hit_chance_or_slot != 0x16e &&
		weapon_id_hit_chance_or_slot != 0x172 && weapon_id_hit_chance_or_slot != 0 &&
		weapon_id_hit_chance_or_slot != 0x176) {
		goto melee;
	}
	target_or_actor_building = *(int*) (targetEnt + 0x184);
	if (!(p->f_c < gm_CalcEntityFlatDistance(actor, *(unsigned int*) (target_or_actor_building + 0x34)))) {
		goto melee;
	}
	if (*(int*) (*(int*) (actor + 0x184) + 0x128) != 0) {
		goto fail;
	}
	if (ev.busy) {
		goto fail;
	}
	if (d3sm_3D2SuperMap(
			scene_supermap,
			*(int*) (target_or_actor_building + 0x34) + 0x4c,
			(int*) &actorArg,
			(int*) &targetEnt,
			&ctx
		) == 0) {
		goto fail;
	}
	if (gm_FindNearestWalkableTile(actorArg, targetEnt, (int*) &actorArg, (int*) &targetEnt) != 0) {
		return cm_RequestChTalkAction(*(int*) (*(int*) (actor + 0x184) + 0x34), actorArg, targetEnt, 0);
	}
	goto fail;
melee:
	if (*(int*) (*(int*) (actor + 0x184) + 0x128) != 0) {
		goto fail;
	}
	roll = gm_RandomMod(0xff);
	target_or_actor_building = *(int*) (actor + 0x16c);
	weapon_id_hit_chance_or_slot = (*((unsigned char*) p + 4) * (*(unsigned char*) (actor + 0x83) * 0.01));
	if (roll > 0xff - weapon_id_hit_chance_or_slot) {
		hit = 1;
		ev.amount =
			((unsigned int) (cut_RandMod(*((unsigned char*) p + 6) - *((unsigned char*) p + 5)) +
							 *((unsigned char*) p + 5)) *
			 *(float*) (targetEnt + 0x1c) * 0.01);
	}
	else {
		hit = 0;
		ev.amount = 0;
	}
	if (target_or_actor_building != 0 && gm_HasActiveSpecialObject(target_or_actor_building, 0x2b9)) {
		ev.amount = (ev.amount * flt_1_25);
	}
	ev.done = 1;
	ev.hit = hit;
	if (*(int*) (cut_ActivePlayerEntity + 4) == cut_CombatActive && p->f_58 == 0) {
		found = 0;
		i = 0;
		while (i < *(unsigned char*) ((char*) cut_ActiveBattleContext + 0x30)) {
			if (*(int*) ((char*) cut_ActiveBattleContext + 0x34 + i * 4) != -1 &&
				ctx != (int) (cut_ParticipantSlots + i * 0x35c)) {
				found = (int) (cut_ParticipantSlots + i * 0x35c);
				break;
			}
			i++;
		}
		weapon_id_hit_chance_or_slot = gm_FindOrCreateEntitySlot(found, targetEnt);
		if (*(int*) (weapon_id_hit_chance_or_slot + 8) == -1 ||
			cm_GetCommandStatus(*(int*) (weapon_id_hit_chance_or_slot + 8))) {
			*(unsigned int*) (weapon_id_hit_chance_or_slot + 8) = 0xffffffff;
			if (*(int*) (weapon_id_hit_chance_or_slot + 4) == 0) {
				item = gm_FindEntityActiveItem(targetEnt);
				if (item != 0 && *(int*) (item + 0x20) > 0) {
					*(unsigned int*) (weapon_id_hit_chance_or_slot + 8) =
						cut_AssignTargetOrder(found, targetEnt, actor, 0, 0);
				}
			}
		}
	}
	cm_RequestChangeBits(*(unsigned int*) (actor + 4), 0x1c8, 4, 0x20000000, 0);
	return cm_SendCutCommand55(actor, 2, &ev);
fail:
	return 0xffffffff;
}
