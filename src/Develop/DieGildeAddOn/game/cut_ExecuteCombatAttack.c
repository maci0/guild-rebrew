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

unsigned short gm_RandomMod(int);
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

/* ADDRESS: GOLDTL 0x004d89c0 */
/* ADDRESS: GOLDDETL 0x004c56b0 */
/* ADDRESS: GOLDDE 0x004d7360 */
unsigned int cut_ExecuteCombatAttack(int ctx, unsigned int actor, int target)
{
	Ev_4d89c0 ev;
	int scene_supermap;
	WEAPON_SPEC* weapon;
	int item;
	int unit;

	scene_supermap = *(int*) (d3_ActiveScene + 0xb0);
	memset(&ev, 0, sizeof(ev));
	ev.ent = *(unsigned int*) (actor + 4);
	ev.kind = 2;
	ev.target = *(unsigned int*) (target + 4);
	if (*(char*) (actor + 0x1c4) == 1 || *(char*) (actor + 0x1c4) == 2 || *(char*) (actor + 0x1c4) == 3) {
		ev.busy = 1;
	}
	weapon = gm_GetEquippedCombatGear(actor);
	if ((weapon->f_58 != 1 && weapon->f_58 != 2) || (item = gm_FindEntityActiveItem(actor)) == 0 ||
		*(int*) (item + 0x20) > 0) {
		if ((weapon->f_0 != 0x154 && weapon->f_0 != 0x156 && weapon->f_0 != 0x158 && weapon->f_0 != 0x16e &&
			 weapon->f_0 != 0x172 && weapon->f_0 != 0 && weapon->f_0 != 0x176) ||
			!(gm_CalcEntityFlatDistance(actor, *(unsigned int*) ((unit = *(int*) (target + 0x184)) + 0x34)) >
			  weapon->f_c)) {
			if (*(int*) (*(int*) (actor + 0x184) + 0x128) == 0) {
				int roll;
				int building;
				int chance;
				int hit;

				roll = gm_RandomMod(0xff);
				building = *(int*) (actor + 0x16c);
				chance = (weapon->f_4 * 0.01) * *(unsigned char*) (actor + 0x83);
				if (roll > 0xff - chance) {
					hit = 1;
				}
				else {
					hit = 0;
				}
				if (hit) {
					ev.amount = (unsigned int) (cut_RandMod(weapon->f_6.u8 - weapon->f_5.u8) + weapon->f_5.u8) *
								*(float*) (target + 0x1c) * 0.01;
				}
				else {
					ev.amount = 0;
				}
				if (building != 0 && gm_HasActiveSpecialObject(building, 0x2b9)) {
					ev.amount = ev.amount * 1.25f;
				}
				ev.done = 1;
				ev.hit = hit;
				if (*(int*) (cut_ActivePlayerEntity + 4) == cut_CombatActive && weapon->f_58 == 0) {
					int found;
					int count;
					int slot;
					int i;

					found = 0;
					count = *(unsigned char*) ((char*) cut_ActiveBattleContext + 0x30);
					for (i = 0; i < count; i++) {
						if (*(int*) ((char*) cut_ActiveBattleContext + 0x34 + i * 4) != -1 &&
							ctx != (int) (cut_ParticipantSlots + i * 0x35c)) {
							found = (int) (cut_ParticipantSlots + i * 0x35c);
							break;
						}
					}
					slot = gm_FindOrCreateEntitySlot(found, target);
					if (*(int*) (slot + 8) == -1 || cm_GetCommandStatus(*(int*) (slot + 8))) {
						*(int*) (slot + 8) = -1;
						if (*(int*) (slot + 4) == 0) {
							item = gm_FindEntityActiveItem(target);
							if (item != 0 && *(int*) (item + 0x20) > 0) {
								*(int*) (slot + 8) = cut_AssignTargetOrder(found, target, actor, 0, 0);
							}
						}
					}
				}
				cm_RequestChangeBits(*(int*) (actor + 4), 0x1c8, 4, 0x20000000, 0);
				return cm_SendCutCommand55(actor, 2, &ev);
			}
		}
		else {
			int spalte;
			int zeile;
			int hoehe;

			if (*(int*) (*(int*) (actor + 0x184) + 0x128) == 0 && !ev.busy &&
				d3sm_3D2SuperMap(scene_supermap, *(int*) (unit + 0x34) + 0x4c, &spalte, &zeile, &hoehe) != 0 &&
				gm_FindNearestWalkableTile(spalte, zeile, &spalte, &zeile) != 0) {
				return cm_RequestChTalkAction(*(int*) (*(int*) (actor + 0x184) + 0x34), spalte, zeile, 0);
			}
		}
	}
	return 0xffffffff;
}
