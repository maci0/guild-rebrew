/*
 * Task progression pass.
 *
 * Walks the 0x2c-byte task records of the current round at a0 + 0x94, resolves
 * the target object of each live task and hands it to the per-type progress
 * handler. One loop, eight-way dispatch on the task state.
 *
 * Status: the compiled body is exactly the native 4640 bytes; 616 of those
 * bytes match, and the rebrew verdict is STUB (equal length, below the
 * NEAR_MATCHING threshold). All eight dispatch bodies are transcribed in
 * native body order (5, 1, 2, 3, 6, 4, 7, 8) and the frame matches the native
 * 0x138. The reference stores -1 to p->timer as an immediate and keeps every
 * cm_RequestChTalkAction/cm_SendUpdateCutsceneEntitySlot (GOLDTL 0x004c67c0) call tail separate; here the state -1 test is
 * spelled ~p->type == 0, the two case-6 tails evaluate ent34(obj) into n
 * ahead of the call, and three argument sites spell ent34 out in place (the
 * case-4 p->c0c == 1 CompareVector argument and the two case-2 sites below),
 * so the compiler cannot share those tails either.
 */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/weapon_spec.h"
#include "Develop/Units/d3/d3_object.h"
extern int cut_CombatCancelledEntity; /* 0x00772ea4 */
extern int d3_ActiveScene, cut_CombatActive, cut_ActivePlayerEntity;
extern double dbl_0_01, dbl_0_9;
extern float flt_1_25;
void cm_RequestChangeBits(int, int, int, int, int);
int cm_GetCommandStatus(int);
int cm_SendCutCommand55(void*, int, void*);
int cm_SendUpdateCutsceneEntitySlot(int, void*);
int gm_FindNearestWalkableTile(int, int, int*, int*);
void d3_GridPointToWorld(int, int, int, float*);
char* gm_LookupEntityRecordById(int);
char* gm_LookupEntityRecordIn32SlotTable(int);
WEAPON_SPEC* gm_GetEquippedCombatGear(char*);
unsigned short* gm_FindEntityActiveItem(char*);
float gm_CalcEntityFlatDistance(char*, int);
float gm_GetEntityGridDistance(void*, int, int);
unsigned short gm_RandomMod(int);
unsigned int cut_RandMod(int);
int gm_HasActiveSpecialObject(void*, int);
char* gm_FindOrCreateEntitySlot(char*, char*);
int cut_AssignTargetOrder(char*, char*, char*, int, int);
char d3sm_3D2SuperMap(char*, float*, int*, int*, int*);
int gm_FindBestBalancedTile(char*, int, int, int, unsigned int*, unsigned int*);
char* d3_FindSceneObject(int rootObj, int flags, int matchPtr, char* matchName);
void d3_TransformPoint(char*, float*, float*);
int gm_EntitiesDifferByOwnerPtr(char*, char*);
int cm_SendCutCommand51(int, void*);
int cm_RequestChTalkAction(char*, int, int, char*);
unsigned int cut_ExecuteCombatAttack(int, unsigned int, int);
int sprintf(char*, char*, ...);
int __ftol(void);

typedef struct TaskRec {
	int type;  /* 0x00 */
	int state; /* 0x04 */
	int timer; /* 0x08 */
	char c0c;  /* 0x0c */
	char pad0d[3];
	int f10;  /* 0x10 */
	int f14;  /* 0x14 */
	int f18;  /* 0x18 */
	char c1c; /* 0x1c */
	char c1d; /* 0x1d */
	char pad1e[2];
	int f20;   /* 0x20 */
	int f24;   /* 0x24 */
	int pad28; /* 0x28 */
} TaskRec;

typedef struct MsgRec {
	int f[11];
} MsgRec;

static int ent34(char* e)
{
	return *(int*) (*(int*) (e + 0x184) + 0x34);
}

extern char str_cmb_i[7];
extern unsigned short* cut_CombatAttackerEntity;
extern float cut_CombatDamageScale;
extern void* cut_ActiveBattleContext;
extern char cut_ParticipantSlots[];
extern int d2_SharedTempX;
extern int d2_SharedTempY;
extern unsigned short* cut_CombatDefenderEntity;
extern char str_dummy_sp_OFF_WARENSAVE[23];
extern char str_dummy_sp_DEF_WARENSAVE[23];
extern int gm_TaskProgressCounter;
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x4c59f0: addresses read from its body (D18) */
#define ADDR_664F20 0x617e08
#elif defined(REBREW_GOLD) /* Gold twin GOLD 0x4d76a0: native addresses from 0x4d7804..0x4d8864 */
#define ADDR_664F20 0x5edc78
#else
#define ADDR_664F20 0x664f20
#endif
/* ADDRESS: GOLDTL 0x004d8d00 */
/* ADDRESS: GOLDDETL 0x004c59f0 */
void gm_UpdateTaskProgress(char* context)
{
	char b118[0x30];
	char b88[0x30];
	char bb8[0x30];
	char be8[0x30];
	int combat_slot_or_grid_column;
	int attack_chance_or_grid_row;
	int target_entity_or_zero;
	int i;
	MsgRec msg;
	float vec[4];
	int battle_context_or_height;
	int attack_ready_or_roll;
	char* tgt;
	char* base;
	WEAPON_SPEC* ent;
	int walkable_row;
	int walkable_column;
	char* obj;
	TaskRec* p;
	char* e;
	unsigned int u;
	int n;

	target_entity_or_zero = 0;
	base = (char*) *(int*) (d3_ActiveScene + 0xb0);
	i = target_entity_or_zero;
	for (; i < 0x10; i++) {
		if (cut_CombatCancelledEntity) {
			return;
		}
		p = (TaskRec*) (context + 0x94) + i;
		if (p) {
			msg = *(MsgRec*) p;
		}
		if (p->state != 0 && p->type != -1) {
			obj = (p->state == 5) ? gm_LookupEntityRecordById(p->type) : gm_LookupEntityRecordIn32SlotTable(p->type);
			ent = (WEAPON_SPEC*) gm_GetEquippedCombatGear(obj);
			if (!obj || !*((unsigned char*) obj + 8)) {
				if (ent) {
					p->type = -1;
					p->state = 0;
					return;
				}
			}
			switch (p->state) {
			case 5:
				if (p->timer != 1 && !cm_GetCommandStatus(p->timer)) {
					break;
				}
				p->timer = -1;
				msg.f[0] = *(int*) (obj + 4);
				msg.f[1] = 0;
				cm_SendCutCommand55(obj, 7, msg.f);
				p->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (context + 0x10), msg.f);
				break;
			case 1:
				if (p->timer != 1 && !cm_GetCommandStatus(p->timer)) {
					break;
				}
				p->timer = -1;
				if (!p->c0c) {
					if (!gm_FindNearestWalkableTile(p->f10, p->f14, &walkable_column, &walkable_row)) {
						break;
					}
					sprintf(b88, (char*) ((int) str_cmb_i), *(int*) (obj + 4));
					p->c0c = 1;
					cm_SendCutCommand55(obj, 6, msg.f);
					p->timer = cm_RequestChTalkAction(b88, walkable_column, walkable_row, 0);
				}
				else {
					d3_GridPointToWorld((int) base, p->f10, p->f14, vec);
					if (!CompareVector3WithinTolerance(
							vec,
							(float*) (*(int*) (*(int*) (obj + 0x184) + 0x34) + 0x4c),
							30.0f
						)) {
						break;
					}
					msg.f[0] = *(int*) (obj + 4);
					msg.f[1] = 0;
					cm_SendCutCommand55(obj, 6, msg.f);
					p->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (context + 0x10), msg.f);
				}
				break;
			case 2:
				if (p->timer != 1 && !cm_GetCommandStatus(p->timer)) {
					break;
				}
				p->timer = -1;
				tgt = gm_LookupEntityRecordIn32SlotTable(p->f10);
				if (tgt) {
					if (!*((unsigned char*) tgt + 8) ||
						*(int*) ((*(int*) (((ENTITY_SLOT*) tgt)->character_instance.s32 + 0x34)) + 0x218) == 1 ||
						obj == 0 || *((unsigned char*) obj + 8) == 0) {
						msg.f[0] = *(int*) (obj + 4);
						msg.f[1] = 0;
						cm_SendCutCommand55(obj, 6, msg.f);
						p->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (context + 0x10), msg.f);
						break;
					}
				}
				if (ent->f_58 == 1 || ent->f_58 == 2) {
					n = (int) gm_FindEntityActiveItem(obj);
					if (n && *(int*) (n + 0x20) <= 0) {
						msg.f[0] = *(int*) (obj + 4);
						msg.f[1] = 0;
						p->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (context + 0x10), msg.f);
						break;
					}
				}
				attack_ready_or_roll = 1;
				if (ent->f_0 != 0x174 && ent->f_0 == 0x176) {
					if (tgt) {
						n = *(int*) (*(int*) (tgt + 0x184) + 0x34);
						if (gm_CalcEntityFlatDistance(obj, n) > ent->f_c) {
							attack_ready_or_roll = 0;
						}
						if (!p->c0c && gm_CalcEntityFlatDistance(obj, n) < ent->f_c * 0.1) {
							attack_ready_or_roll = 0;
						}
					}
					else {
						if (gm_GetEntityGridDistance(obj, p->f14, p->f18) > ent->f_c) {
							attack_ready_or_roll = 0;
						}
						if (!p->c0c && gm_GetEntityGridDistance(obj, p->f14, p->f18) < ent->f_c * 0.1) {
							attack_ready_or_roll = 0;
						}
					}
					goto after_dist;
				}
				else if (ent->f_0 != 0x174) {
					if (tgt) {
						if (gm_CalcEntityFlatDistance(obj, *(int*) (*(int*) (tgt + 0x184) + 0x34)) > ent->f_c) {
							attack_ready_or_roll = 0;
						}
					}
					else {
						if (gm_GetEntityGridDistance(obj, p->f14, p->f18) > ent->f_c) {
							attack_ready_or_roll = 0;
						}
					}
					goto after_dist;
				}
				else {
					attack_ready_or_roll = 0;
					if (!p->c1d && !p->c0c) {
						if (gm_FindNearestWalkableTile(p->f14, p->f18, &walkable_column, &walkable_row)) {
							p->f14 = walkable_column;
							p->f18 = walkable_row;
							cm_RequestChTalkAction((char*) *(int*) (*(int*) (obj + 0x184) + 0x34), p->f14, p->f18, 0);
						}
						p->c0c = 1;
					}
					else if (*(int*) (*(int*) (obj + 0x184) + 0x128) == 0 && p->c0c) {
						d3_GridPointToWorld((int) base, p->f14, p->f18, vec);
						attack_ready_or_roll = CompareVector3WithinTolerance(
												   vec,
												   (float*) ((*(int*) (*(int*) (obj + 0x184) + 0x34)) + 0x4c),
												   120.0f
											   ) != 0;
					}
				}
			after_dist:
				if (attack_ready_or_roll != *((unsigned char*) p + 0x1d) ||
					*(int*) (*(int*) (obj + 0x184) + 0x128) == 0) {
					*((unsigned char*) p + 0x1d) = attack_ready_or_roll;
					if (attack_ready_or_roll) {
						if (ent->f_58 == 2) {
							attack_ready_or_roll = 1;
						}
						else {
							n = *(int*) (obj + 0x16c);
							attack_ready_or_roll = gm_RandomMod(0xff) & 0xffff;
							if (n == *(int*) ((int) &cut_CombatAttackerEntity)) {
								attack_chance_or_grid_row =
									((double) *((unsigned char*) ent + 4) * dbl_0_01 *
									 (double) *((unsigned char*) obj + 0x83) *
									 *(float*) ((int) &cut_CombatDamageScale));
							}
							else {
								attack_chance_or_grid_row =
									((double) *((unsigned char*) ent + 4) * dbl_0_01 *
									 (double) *((unsigned char*) obj + 0x83));
							}
							if (attack_ready_or_roll > 0xff - attack_chance_or_grid_row) {
								attack_ready_or_roll = 1;
							}
							else {
								attack_ready_or_roll = 0;
								p->f24 = 0;
								goto after_prob;
							}
						}
						{
							u = cut_RandMod(*((unsigned char*) ent + 6) - *((unsigned char*) ent + 5));
							u += *((unsigned char*) ent + 5);
							if (!tgt) {
								p->f24 = ((double) u * *(double*) ADDR_664F20);
							}
							else {
								p->f24 = ((double) u * ((ENTITY_SLOT*) tgt)->scale.f32 * dbl_0_01);
							}
						}
					after_prob:
						p->f20 = attack_ready_or_roll;
						if (attack_ready_or_roll && *(int*) (obj + 0x16c) &&
							gm_HasActiveSpecialObject((void*) *(int*) (obj + 0x16c), 0x2b9)) {
							p->f24 = (p->f24 * flt_1_25);
						}
						if (*(int*) (cut_ActivePlayerEntity + 4) == cut_CombatActive && ent->f_58 == 0 && tgt) {
							battle_context_or_height = *(int*) ((int) &cut_ActiveBattleContext);
							n = *((unsigned char*) battle_context_or_height + 0x30);
							e = 0;
							for (u = 0; (int) u < n; u++) {
								if (*(int*) (battle_context_or_height + 0x34 + u * 4) != -1 &&
									context != (char*) (((int) cut_ParticipantSlots) + u * 0x35c)) {
									e = (char*) (((int) cut_ParticipantSlots) + u * 0x35c);
									break;
								}
							}
							combat_slot_or_grid_column = (int) gm_FindOrCreateEntitySlot(e, tgt);
							if (*(int*) ((char*) combat_slot_or_grid_column + 8) == -1 ||
								cm_GetCommandStatus(*(int*) ((char*) combat_slot_or_grid_column + 8))) {
								*(int*) ((char*) combat_slot_or_grid_column + 8) = -1;
								if (*(int*) ((char*) combat_slot_or_grid_column + 4) == 0) {
									n = (int) gm_FindEntityActiveItem(tgt);
									if (n && *(int*) (n + 0x20) >= 1) {
										cm_RequestChangeBits(*(int*) (obj + 4), 0x1c8, 4, 0x20000000, 0);
										*(int*) ((char*) combat_slot_or_grid_column + 8) =
											cut_AssignTargetOrder(e, tgt, obj, 0, 0);
									}
								}
							}
						}
					}
				}
				if (ent->f_58 == 0) {
					if (p->c1d) {
						goto lvl3;
					}
					if (*(int*) (*(int*) (obj + 0x184) + 0x128) != 0) {
						goto tail1;
					}
					if (p->c1c) {
						goto tail1;
					}
					if (!d3sm_3D2SuperMap(
							base,
							(float*) (*(int*) (*(int*) (tgt + 0x184) + 0x34) + 0x4c),
							&walkable_column,
							&walkable_row,
							&battle_context_or_height
						)) {
						break;
					}
					p->f14 = walkable_column;
					p->f18 = walkable_row;
					sprintf(be8, (char*) ((int) str_cmb_i), *(int*) (obj + 4));
					p->timer = cm_RequestChTalkAction(
						be8,
						walkable_column,
						walkable_row,
						(char*) (*(int*) (*(int*) (tgt + 0x184) + 0x34))
					);
				} else if (ent->f_58 == 1 || ent->f_0 == 0x176) {
					if (p->c1d) {
						goto lvl3;
					}
					if (*(int*) (*(int*) (obj + 0x184) + 0x128) != 0) {
						goto tail1;
					}
					if (p->c1c) {
						goto tail1;
					}
					if (!d3sm_3D2SuperMap(
							base,
							(float*) (*(int*) (*(int*) (obj + 0x184) + 0x34) + 0x4c),
							&combat_slot_or_grid_column,
							&attack_chance_or_grid_row,
							&battle_context_or_height
						)) {
						break;
					}
					if (tgt) {
						if (!d3sm_3D2SuperMap(
								base,
								(float*) ((*(int*) (((ENTITY_SLOT*) tgt)->character_instance.s32 + 0x34)) + 0x4c),
								&p->f14,
								&p->f18,
								&battle_context_or_height
							)) {
							break;
						}
					}
					if (gm_FindBestBalancedTile(
							obj,
							p->f14,
							p->f18,
							(ent->f_c / *(float*) (base + 0x10) * dbl_0_9),
							&walkable_column,
							&walkable_row
						)) {
						p->timer = cm_RequestChTalkAction(
							(char*) *(int*) (*(int*) (obj + 0x184) + 0x34),
							walkable_column,
							walkable_row,
							0
						);
					}
				}
			tail1:
				if (!p->c1d) {
					goto tail1_body;
				}
			lvl3:
				if (*(int*) (*(int*) (obj + 0x184) + 0x128) != 0) {
					goto tail1_body;
				}
				if (ent->f_58 != 2 || !p->f20) {
					goto tail2;
				}
				cm_RequestChangeBits(*(int*) (obj + 4), 0x1c8, 4, 0x20000000, 0);
				cm_SendCutCommand55(obj, 2, p);
				msg.f[0] = *(int*) (obj + 4);
				msg.f[1] = 0;
				if (!d3sm_3D2SuperMap(
						base,
						(float*) (*(int*) (*(int*) (obj + 0x184) + 0x34) + 0x4c),
						(int*) ((int) &d2_SharedTempX),
						(int*) ((int) &d2_SharedTempY),
						&battle_context_or_height
					)) {
					break;
				}
				if (gm_FindBestBalancedTile(
						obj,
						*(int*) ((int) &d2_SharedTempX),
						*(int*) ((int) &d2_SharedTempY),
						0xc,
						(unsigned int*) &walkable_column,
						(unsigned int*) &walkable_row
					)) {
					p->timer = cm_RequestChTalkAction(
						(char*) *(int*) (*(int*) (obj + 0x184) + 0x34),
						walkable_column,
						walkable_row,
						0
					);
				}
				p->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (context + 0x10), msg.f);
				goto tail1_body;
			tail2:
				cm_RequestChangeBits(*(int*) (obj + 4), 0x1c8, 4, 0x20000000, 0);
				p->timer = cm_SendCutCommand55(obj, 2, p);
			tail1_body:
				if (ent->f_0 != 0x16e && ent->f_0 != 0x172) {
					break;
				}
				if (!p->f20) {
					break;
				}
				if (!d3sm_3D2SuperMap(
						base,
						(float*) (*(int*) (*(int*) (obj + 0x184) + 0x34) + 0x4c),
						(int*) ((int) &d2_SharedTempX),
						(int*) ((int) &d2_SharedTempY),
						&battle_context_or_height
					)) {
					break;
				}
				if (gm_FindBestBalancedTile(
						obj,
						*(int*) ((int) &d2_SharedTempX),
						*(int*) ((int) &d2_SharedTempY),
						0xc,
						(unsigned int*) &walkable_column,
						(unsigned int*) &walkable_row
					)) {
					p->timer = cm_RequestChTalkAction(
						(char*) *(int*) (*(int*) (obj + 0x184) + 0x34),
						walkable_column,
						walkable_row,
						0
					);
				}
				msg.f[0] = *(int*) (obj + 4);
				msg.f[1] = 0;
				p->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (context + 0x10), msg.f);
				goto after2;
			case 3:
				if (p->timer != 1 && !cm_GetCommandStatus(p->timer)) {
					break;
				}
				p->timer = -1;
				if (!p->c0c) {
					if (!CompareVector3WithinTolerance(
							vec,
							(float*) (*(int*) (*(int*) (obj + 0x184) + 0x34) + 0x4c),
							50.0f
						)) {
						if (gm_FindNearestWalkableTile(p->f10, p->f14, &walkable_column, &walkable_row)) {
							sprintf(bb8, (char*) ((int) str_cmb_i), *(int*) (obj + 4));
							p->c0c = 1;
							p->timer = cm_SendCutCommand55(obj, 6, msg.f);
							p->timer = cm_RequestChTalkAction(bb8, walkable_column, walkable_row, 0);
						}
					}
				}
				d3_GridPointToWorld((int) base, p->f10, p->f14, vec);
				if (!CompareVector3WithinTolerance(
						vec,
						(float*) (*(int*) (*(int*) (obj + 0x184) + 0x34) + 0x4c),
						50.0f
					)) {
					break;
				}
				cm_SendCutCommand55(obj, 1, msg.f);
				msg.f[1] = 0;
				msg.f[0] = *(int*) (obj + 4);
				p->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (context + 0x10), msg.f);
				break;
			case 6:
				if (p->timer != 1 && !cm_GetCommandStatus(p->timer)) {
					break;
				}
				p->timer = -1;
				if (!d3_FindSceneObject(0, 0x40, 0, (char*) &p->f10)) {
					cm_SendCutCommand55(obj, 6, msg.f);
					msg.f[0] = *(int*) (obj + 4);
					msg.f[1] = 0;
					p->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (context + 0x10), msg.f);
				}
				n = *(int*) (*(int*) (obj + 0x184) + 0x128);
				if (!*((unsigned char*) p + 0x22)) {
					if (!n) {
						p->c0c = 1;
						cm_SendCutCommand55(obj, 6, msg.f);
						if (!gm_FindNearestWalkableTile(
								*((unsigned char*) p + 0x20),
								*((unsigned char*) p + 0x21),
								&walkable_column,
								&walkable_row
							)) {
							break;
						}
						p->timer = cm_RequestChTalkAction(
							(char*) *(int*) (*(int*) (obj + 0x184) + 0x34),
							walkable_column,
							walkable_row,
							0
						);
					}
					else {
						d3_GridPointToWorld(
							(int) base,
							*((unsigned char*) p + 0x20),
							*((unsigned char*) p + 0x21),
							vec
						);
						if (!CompareVector3WithinTolerance(
								vec,
								(float*) ((*(int*) (*(int*) (obj + 0x184) + 0x34)) + 0x4c),
								50.0f
							)) {
							break;
						}
						cm_SendCutCommand55(obj, 4, msg.f);
						*((unsigned char*) msg.f + 0x22) = 1;
						p->timer = cm_SendCutCommand51(*(int*) (context + 0x10), msg.f);
					}
				}
				else if (*((unsigned char*) p + 0x22) == 1) {
					if (n) {
						break;
					}
					if (*(int*) (obj + 0x16c) == *(int*) ((int) &cut_CombatDefenderEntity)) {
						e = d3_FindSceneObject(0, 0x100, 0, (char*) ((int) str_dummy_sp_OFF_WARENSAVE));
					}
					else {
						e = d3_FindSceneObject(0, 0x100, 0, (char*) ((int) str_dummy_sp_DEF_WARENSAVE));
					}
					d3_TransformPoint(e, (float*) (e + 0x4c), vec);
					if (!d3sm_3D2SuperMap(base, vec, &walkable_column, &walkable_row, &battle_context_or_height)) {
						break;
					}
					if (!gm_FindNearestWalkableTile(walkable_column, walkable_row, &walkable_column, &walkable_row)) {
						break;
					}
					*((unsigned char*) msg.f + 0x20) = walkable_column;
					*((unsigned char*) msg.f + 0x21) = walkable_row;
					*((unsigned char*) msg.f + 0x22) = 2;
					cm_SendCutCommand51(*(int*) (context + 0x10), msg.f);
					p->timer = cm_RequestChTalkAction(
						(char*) *(int*) (*(int*) (obj + 0x184) + 0x34),
						walkable_column,
						walkable_row,
						0
					);
				}
				else if (*((unsigned char*) p + 0x22) == 2) {
					d3_GridPointToWorld((int) base, *((unsigned char*) p + 0x20), *((unsigned char*) p + 0x21), vec);
					if (!CompareVector3WithinTolerance(
							vec,
							(float*) (*(int*) (*(int*) (obj + 0x184) + 0x34) + 0x4c),
							50.0f
						)) {
						break;
					}
					cm_SendCutCommand55(obj, 5, msg.f);
					msg.f[0] = *(int*) (obj + 4);
					msg.f[1] = 0;
					p->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (context + 0x10), msg.f);
				}
				break;
			case 4:
				if (p->timer != 1 && !cm_GetCommandStatus(p->timer)) {
					break;
				}
				p->timer = -1;
				e = d3_FindSceneObject(0, 0x40, 0, (char*) &p->f10);
				if (e) {
					target_entity_or_zero = *(int*) (e + 0x204);
					d3_TransformPoint(e, (float*) (e + 0x4c), vec);
				}
				if (e && (!target_entity_or_zero ||
						  (gm_EntitiesDifferByOwnerPtr(obj, (char*) target_entity_or_zero) &&
						   (*((unsigned char*) target_entity_or_zero + 8) == 0 ||
							!CompareVector3WithinTolerance(
								vec,
								(float*) ((*(int*) (*(int*) ((char*) target_entity_or_zero + 0x184) + 0x34)) + 0x4c),
								49.5f
							))))) {
					if (!p->c0c) {
						if (!CompareVector3WithinTolerance(
								vec,
								(float*) (*(int*) (*(int*) (obj + 0x184) + 0x34) + 0x4c),
								49.5f
							)) {
							if (gm_FindNearestWalkableTile(p->f20, p->f24, &walkable_column, &walkable_row)) {
								p->c0c = 1;
								p->f20 = walkable_column;
								p->f24 = walkable_row;
								cm_SendCutCommand55(obj, 6, msg.f);
								p->timer = cm_RequestChTalkAction(
									(char*) (*(int*) (*(int*) (obj + 0x184) + 0x34)),
									walkable_column,
									walkable_row,
									0
								);
								goto after2;
							}
						}
					}
					if (p->c0c == 1 && *(int*) (*(int*) (obj + 0x184) + 0x128) == 0 &&
						!CompareVector3WithinTolerance(
							vec,
							(float*) (*(int*) (*(int*) (obj + 0x184) + 0x34) + 0x4c),
							49.5f
						)) {
						p->c0c = 0;
						goto after2;
					}
					if (!CompareVector3WithinTolerance(
							vec,
							(float*) (*(int*) (*(int*) (obj + 0x184) + 0x34) + 0x4c),
							49.5f
						)) {
						break;
					}
					cm_SendCutCommand55(obj, 3, msg.f);
					msg.f[0] = *(int*) (obj + 4);
					msg.f[1] = 0;
					p->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (context + 0x10), msg.f);
					break;
				}
				else {
					d3_TransformPoint(e, (float*) (e + 0x4c), vec);
					if (gm_EntitiesDifferByOwnerPtr(obj, (char*) *(int*) (e + 0x204))) {
						if (*((unsigned char*) target_entity_or_zero + 8) > 0) {
							if (CompareVector3WithinTolerance(
									vec,
									(float*) (*(int*) (*(int*) (target_entity_or_zero + 0x184) + 0x34) + 0x4c),
									49.5f
								)) {
								p->timer =
									cut_ExecuteCombatAttack((int) context, (unsigned int) obj, *(int*) (e + 0x204));
								goto after2;
							}
						}
						else {
							goto case4b_msg;
						}
					}
					if (*((unsigned char*) target_entity_or_zero + 8) > 0) {
						break;
					}
				case4b_msg:
					msg.f[0] = *(int*) (obj + 4);
					msg.f[1] = 0;
					p->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (context + 0x10), msg.f);
					break;
				}
				break;
			case 7:
				if (p->timer != 1 && !cm_GetCommandStatus(p->timer)) {
					break;
				}
				p->timer = -1;
				if (!p->c0c) {
					if (!gm_FindNearestWalkableTile(p->f10, p->f14, &walkable_column, &walkable_row)) {
						break;
					}
					sprintf(b118, (char*) ((int) str_cmb_i), *(int*) (obj + 4));
					p->c0c = 1;
					cm_SendCutCommand55(obj, 6, msg.f);
					p->timer = cm_RequestChTalkAction(b118, walkable_column, walkable_row, 0);
				}
				else {
					d3_GridPointToWorld((int) base, p->f10, p->f14, vec);
					if (!CompareVector3WithinTolerance(
							vec,
							(float*) (*(int*) (*(int*) (obj + 0x184) + 0x34) + 0x4c),
							30.0f
						)) {
						break;
					}
					msg.f[0] = *(int*) (obj + 4);
					msg.f[1] = 0;
					cm_SendCutCommand55(obj, 6, msg.f);
					p->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (context + 0x10), msg.f);
				}
				break;
			case 8:
				if (p->timer != 1 && !cm_GetCommandStatus(p->timer)) {
					break;
				}
				p->timer = -1;
				if (p->c0c) {
					break;
				}
				p->c0c = 1;
				p->timer = cm_SendCutCommand55(obj, 6, msg.f);
				break;
			after2:;
			}
			*(int*) ((int) &gm_TaskProgressCounter) += 0x1f;
		}
	}
}
