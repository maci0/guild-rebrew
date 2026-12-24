#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/ch_action_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/weapon_spec.h"

#include <string.h>
typedef struct {
	int v[9];
} blk24;
/* SIZE 0x24 */

blk24 ch_PickupAnimName = {
	{0x7a657073, 0x2f6c6169, 0x686e6965, 0x646e6561, 0x765f6769, 0x625f6d6f, 0x6e65646f, 0x68656e5f, 0x006e656d}
};

char d3sm_3D2SuperMap(char*, float*, int*, int*, float*);
ENTITY_SLOT* gm_LookupEntityRecordIn32SlotTable(int);
WEAPON_SPEC* gm_GetEquippedCombatGear(char*);
CH_ACTION_RECORD* ch_CreateQueuedAction(char*, void (*)(int), int, int, int);
char* ch_CreateAction(char*, int, ...);
int ch_QueuePlayAnimation(char*, char*, int);
void sb_PlayVoice(char*, char*, int, int, int, int, int);
unsigned int cut_RandMod(unsigned int);
int d3snd_QueueSound(int, int, char*, int, int);
int gm_FindBestBalancedTile(char*, int, int, int, unsigned int*, unsigned int*);
void gm_ResolveDuelHit(int action_context);
void cut_FinishBombThrow(void);
void cut_FinishPotThrow(void);
int gm_RandomMod(unsigned short);

extern int d3_ActiveScene;
extern char* cut_CombatDefenderEntity;
extern int cut_AttackerAttackSampleBank;
extern int cut_DefenderAttackSampleBank;
extern int cut_BombSampleBank;
extern unsigned short* cut_ActivePlayerEntity;
extern int cut_CombatActive;
extern int d2_SharedTempX;
extern int d2_SharedTempY;

/* Dispatches the message task of one order record: looks up the order and its
   entity, picks the dialog page by order kind and entity state, and creates the
   message task. */
/* ADDRESS: GOLDTL 0x004d8200 */
/* ADDRESS: GOLDDETL 0x004c4ef0 */
/* ADDRESS: GOLDDE 0x004d6ba0 */
void cut_StartCombatAttack(int* p)
{
	float height;
	int save;
	char* map;
	WEAPON_SPEC* r;
	char* q;
	char* c;
	CH_ACTION_RECORD* task;
	ENTITY_SLOT* rec;
	int i;
	int ext;
	ENTITY_SLOT* ent;

	map = *(char**) (((char*) d3_ActiveScene) + 0xb0);
	if (p[1] == 0) {
		return;
	}
	if (p[0] == -1) {
		return;
	}
	rec = gm_LookupEntityRecordIn32SlotTable(p[0]);
	r = gm_GetEquippedCombatGear((char*) rec);
	save = rec->home_building.s32;
	ent = gm_LookupEntityRecordIn32SlotTable(p[4]);
	if (ent != 0) {
		ent->f_24 = p[10];
	}
	if (r != 0) {
		if (r->f_0 == 0x174) {
			goto block_174;
		}
		if (r->f_0 == 0x176) {
			goto check_174;
		}
	}
	if (*((char*) p + 0x1d) != 0) {
		q = rec->character_instance.p;
		c = *(char**) (q + 0x128);
		if (c == 0 || c[9] == '-' || c[9] == ':') {
			goto make_task;
		}
	}
	goto check_174;
make_task:
	if ((unsigned short) gm_RandomMod(10) > 8) {
		if (*(int*) (save + 4) == *(int*) (cut_CombatDefenderEntity + 4)) {
			d3snd_QueueSound(rec->entity_index.u16, cut_AttackerAttackSampleBank, "_K_C2C_ANGRIFF", -1, 500);
		}
		else {
			d3snd_QueueSound(rec->entity_index.u16, cut_DefenderAttackSampleBank, "_K_C2C_ANGRIFF", -1, 500);
		}
	}
	i = p[8];
	ext = p[9];
	if (i != 0) {
		ent->f_24 -= ext;
	}
	if (r == 0) {
		ch_QueuePlayAnimation(rec->character_instance.p, "kampf/schlagen1", 1);
	}
	else {
		if (r->f_0 == 0) {
			if (i != 0) {
				task = ch_CreateQueuedAction(rec->character_instance.p, gm_ResolveDuelHit, 8, 0x2e, 1);
			}
			else {
				task = ch_CreateQueuedAction(rec->character_instance.p, gm_ResolveDuelHit, 2, 0x2e, 1);
			}
		}
		else if (i != 0) {
			task = ch_CreateQueuedAction(rec->character_instance.p, gm_ResolveDuelHit, 6, 0x2e, 1);
		}
		else {
			task = ch_CreateQueuedAction(rec->character_instance.p, gm_ResolveDuelHit, 2, 0x2e, 1);
		}
		task->unbekannt_178 = 1.4f;
		task->f_17c.ip = (int*) ent;
		task->f_180.u16p = (unsigned short*) rec;
		task->f_184 = ext;
		task->f_188 = *(int*) (save + 4);
		strcpy(((char*) task) + 0xf0, ((char*) r) + 0x11);
		if ((r->f_0 == 0x16e || r->f_0 == 0x172) && i != 0) {
			p[0] = -1;
			p[1] = 0;
		}
	}
	ch_CreateAction(rec->character_instance.p, 0x3b, cut_RandMod(0x1e) + 0x8c);
check_174:
	if (r->f_0 != 0x174) {
		goto check_pot_throw;
	}
block_174:
	if (p[8] == 0) {
		goto check_pot_throw;
	}
	task = ch_CreateQueuedAction(rec->character_instance.p, (void (*)(int)) cut_FinishBombThrow, 6, 0x2e, 1);
	task->f_17c.ip = (int*) ent;
	task->f_180.u16p = (unsigned short*) rec;
	task->f_184 = p[5];
	task->f_188 = p[6];
	q = ((char*) task) + 0xf0;
	*(blk24*) q = ch_PickupAnimName;
	if (*(int*) (((char*) cut_ActivePlayerEntity) + 4) == cut_CombatActive) {
		unsigned int tileX;
		int tileY;
		if (!d3sm_3D2SuperMap(
				map,
				(float*) (*(int*) (rec->character_instance.p + 0x34) + 0x4c),
				&d2_SharedTempX,
				&d2_SharedTempY,
				&height
			)) {
			return;
		}
		gm_FindBestBalancedTile((char*) rec, d2_SharedTempX, d2_SharedTempY, 8, &tileX, (unsigned int*) &tileY);
		cm_RequestChTalkAction((char*) *(int*) (rec->character_instance.p + 0x34), tileX, tileY, 0);
		p[0] = -1;
		p[1] = 0;
	}
check_pot_throw:
	if (r->f_0 != 0x176) {
		return;
	}
	if (*((char*) p + 0x1d) == 0) {
		return;
	}
	task = ch_CreateQueuedAction(rec->character_instance.p, (void (*)(int)) cut_FinishPotThrow, 5, 0x2e, 1);
	task->f_17c.u16p = (unsigned short*) rec;
	task->f_180.s32 = p[5];
	task->f_184 = p[6];
	task->f_188 = *(int*) (save + 4);
	strcpy(((char*) task) + 0xf0, ((char*) r) + 0x11);
	ch_CreateAction(rec->character_instance.p, 0x3b, cut_RandMod(0x1e) + 0x8c);
	sb_PlayVoice((char*) cut_BombSampleBank, "topfwerfen_s", 1, 0x3f, 0x7f, 0, 0);
	p[0] = -1;
	p[1] = 0;
}
char cut_ShufflePoolLimit[4] = {0x01, 0x00, 0x00, 0x00};
