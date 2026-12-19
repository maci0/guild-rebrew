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
 * 0x138. The reference stores -1 to aufgabe->timer as an immediate and keeps every
 * cm_RequestChTalkAction/cm_SendUpdateCutsceneEntitySlot (GOLDTL 0x004c67c0) call tail separate; here the state -1 test is
 * spelled ~aufgabe->type == 0, the two case-6 tails evaluate ent34(ziel_objekt) into anzahl
 * ahead of the call, and three argument sites spell ent34 out in place (the
 * case-4 aufgabe->c0c == 1 CompareVector argument and the two case-2 sites below),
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

static int ent34(char* entity_zeiger)
{
	return *(int*) (*(int*) (entity_zeiger + 0x184) + 0x34);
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
void gm_UpdateTaskProgress(char* kontext)
{
	char talk_buf_b[0x30];
	char talk_buf_a[0x30];
	char talk_buf_c[0x30];
	char talk_buf_d[0x30];
	int kampf_slot_oder_spalte;
	int treffer_chance_oder_zeile;
	int ziel_entity_oder_null;
	int i;
	MsgRec nachricht;
	float welt_vec[4];
	int kampf_kontext_oder_hoehe;
	int angriff_bereit_oder_wurf;
	char* ziel;
	char* szenen_basis;
	WEAPON_SPEC* waffe;
	int begehbare_zeile;
	int begehbare_spalte;
	char* ziel_objekt;
	TaskRec* aufgabe;
	char* entity_zeiger;
	unsigned int flags_u;
	int anzahl;

	ziel_entity_oder_null = 0;
	szenen_basis = (char*) *(int*) (d3_ActiveScene + 0xb0);
	i = ziel_entity_oder_null;
	for (; i < 0x10; i++) {
		if (cut_CombatCancelledEntity) {
			return;
		}
		aufgabe = (TaskRec*) (kontext + 0x94) + i;
		if (aufgabe) {
			nachricht = *(MsgRec*) aufgabe;
		}
		if (aufgabe->state != 0 && aufgabe->type != -1) {
			ziel_objekt = (aufgabe->state == 5) ? gm_LookupEntityRecordById(aufgabe->type)
												: gm_LookupEntityRecordIn32SlotTable(aufgabe->type);
			waffe = (WEAPON_SPEC*) gm_GetEquippedCombatGear(ziel_objekt);
			if (!ziel_objekt || !*((unsigned char*) ziel_objekt + 8)) {
				if (waffe) {
					aufgabe->type = -1;
					aufgabe->state = 0;
					return;
				}
			}
			switch (aufgabe->state) {
			case 5:
				if (aufgabe->timer != 1 && !cm_GetCommandStatus(aufgabe->timer)) {
					break;
				}
				aufgabe->timer = -1;
				nachricht.f[0] = *(int*) (ziel_objekt + 4);
				nachricht.f[1] = 0;
				cm_SendCutCommand55(ziel_objekt, 7, nachricht.f);
				aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
				break;
			case 1:
				if (aufgabe->timer != 1 && !cm_GetCommandStatus(aufgabe->timer)) {
					break;
				}
				aufgabe->timer = -1;
				if (!aufgabe->c0c) {
					if (!gm_FindNearestWalkableTile(aufgabe->f10, aufgabe->f14, &begehbare_spalte, &begehbare_zeile)) {
						break;
					}
					sprintf(talk_buf_a, (char*) ((int) str_cmb_i), *(int*) (ziel_objekt + 4));
					aufgabe->c0c = 1;
					cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
					aufgabe->timer = cm_RequestChTalkAction(talk_buf_a, begehbare_spalte, begehbare_zeile, 0);
				}
				else {
					d3_GridPointToWorld((int) szenen_basis, aufgabe->f10, aufgabe->f14, welt_vec);
					if (!CompareVector3WithinTolerance(
							welt_vec,
							(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
							30.0f
						)) {
						break;
					}
					nachricht.f[0] = *(int*) (ziel_objekt + 4);
					nachricht.f[1] = 0;
					cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
					aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
				}
				break;
			case 2:
				if (aufgabe->timer != 1 && !cm_GetCommandStatus(aufgabe->timer)) {
					break;
				}
				aufgabe->timer = -1;
				ziel = gm_LookupEntityRecordIn32SlotTable(aufgabe->f10);
				if (ziel) {
					if (!*((unsigned char*) ziel + 8) ||
						*(int*) ((*(int*) (((ENTITY_SLOT*) ziel)->character_instance.s32 + 0x34)) + 0x218) == 1 ||
						ziel_objekt == 0 || *((unsigned char*) ziel_objekt + 8) == 0) {
						nachricht.f[0] = *(int*) (ziel_objekt + 4);
						nachricht.f[1] = 0;
						cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
						aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
						break;
					}
				}
				if (waffe->f_58 == 1 || waffe->f_58 == 2) {
					anzahl = (int) gm_FindEntityActiveItem(ziel_objekt);
					if (anzahl && *(int*) (anzahl + 0x20) <= 0) {
						nachricht.f[0] = *(int*) (ziel_objekt + 4);
						nachricht.f[1] = 0;
						aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
						break;
					}
				}
				angriff_bereit_oder_wurf = 1;
				/* NOLINTNEXTLINE(misc-redundant-expression): native dual compare. */
				if (waffe->f_0 != 0x174 && waffe->f_0 == 0x176) {
					if (ziel) {
						anzahl = *(int*) (*(int*) (ziel + 0x184) + 0x34);
						if (gm_CalcEntityFlatDistance(ziel_objekt, anzahl) > waffe->f_c) {
							angriff_bereit_oder_wurf = 0;
						}
						if (!aufgabe->c0c && gm_CalcEntityFlatDistance(ziel_objekt, anzahl) < waffe->f_c * 0.1) {
							angriff_bereit_oder_wurf = 0;
						}
					}
					else {
						if (gm_GetEntityGridDistance(ziel_objekt, aufgabe->f14, aufgabe->f18) > waffe->f_c) {
							angriff_bereit_oder_wurf = 0;
						}
						if (!aufgabe->c0c &&
							gm_GetEntityGridDistance(ziel_objekt, aufgabe->f14, aufgabe->f18) < waffe->f_c * 0.1) {
							angriff_bereit_oder_wurf = 0;
						}
					}
					goto after_dist;
				}
				else if (waffe->f_0 != 0x174) {
					if (ziel) {
						if (gm_CalcEntityFlatDistance(ziel_objekt, *(int*) (*(int*) (ziel + 0x184) + 0x34)) >
							waffe->f_c) {
							angriff_bereit_oder_wurf = 0;
						}
					}
					else {
						if (gm_GetEntityGridDistance(ziel_objekt, aufgabe->f14, aufgabe->f18) > waffe->f_c) {
							angriff_bereit_oder_wurf = 0;
						}
					}
					goto after_dist;
				}
				else {
					angriff_bereit_oder_wurf = 0;
					if (!aufgabe->c1d && !aufgabe->c0c) {
						if (gm_FindNearestWalkableTile(
								aufgabe->f14,
								aufgabe->f18,
								&begehbare_spalte,
								&begehbare_zeile
							)) {
							aufgabe->f14 = begehbare_spalte;
							aufgabe->f18 = begehbare_zeile;
							cm_RequestChTalkAction(
								(char*) *(int*) (*(int*) (ziel_objekt + 0x184) + 0x34),
								aufgabe->f14,
								aufgabe->f18,
								0
							);
						}
						aufgabe->c0c = 1;
					}
					else if (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x128) == 0 && aufgabe->c0c) {
						d3_GridPointToWorld((int) szenen_basis, aufgabe->f14, aufgabe->f18, welt_vec);
						angriff_bereit_oder_wurf =
							CompareVector3WithinTolerance(
								welt_vec,
								(float*) ((*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34)) + 0x4c),
								120.0f
							) != 0;
					}
				}
			after_dist:
				if (angriff_bereit_oder_wurf != *((unsigned char*) aufgabe + 0x1d) ||
					*(int*) (*(int*) (ziel_objekt + 0x184) + 0x128) == 0) {
					*((unsigned char*) aufgabe + 0x1d) = angriff_bereit_oder_wurf;
					if (angriff_bereit_oder_wurf) {
						if (waffe->f_58 == 2) {
							angriff_bereit_oder_wurf = 1;
						}
						else {
							anzahl = *(int*) (ziel_objekt + 0x16c);
							angriff_bereit_oder_wurf = gm_RandomMod(0xff) & 0xffff;
							if (anzahl == *(int*) ((int) &cut_CombatAttackerEntity)) {
								treffer_chance_oder_zeile =
									((double) *((unsigned char*) waffe + 4) * dbl_0_01 *
									 (double) *((unsigned char*) ziel_objekt + 0x83) *
									 *(float*) ((int) &cut_CombatDamageScale));
							}
							else {
								treffer_chance_oder_zeile =
									((double) *((unsigned char*) waffe + 4) * dbl_0_01 *
									 (double) *((unsigned char*) ziel_objekt + 0x83));
							}
							if (angriff_bereit_oder_wurf > 0xff - treffer_chance_oder_zeile) {
								angriff_bereit_oder_wurf = 1;
							}
							else {
								angriff_bereit_oder_wurf = 0;
								aufgabe->f24 = 0;
								goto after_prob;
							}
						}
						{
							flags_u = cut_RandMod(*((unsigned char*) waffe + 6) - *((unsigned char*) waffe + 5));
							flags_u += *((unsigned char*) waffe + 5);
							if (!ziel) {
								aufgabe->f24 = ((double) flags_u * *(double*) ADDR_664F20);
							}
							else {
								aufgabe->f24 = ((double) flags_u * ((ENTITY_SLOT*) ziel)->scale.f32 * dbl_0_01);
							}
						}
					after_prob:
						aufgabe->f20 = angriff_bereit_oder_wurf;
						if (angriff_bereit_oder_wurf && *(int*) (ziel_objekt + 0x16c) &&
							gm_HasActiveSpecialObject((void*) *(int*) (ziel_objekt + 0x16c), 0x2b9)) {
							aufgabe->f24 = (aufgabe->f24 * flt_1_25);
						}
						if (*(int*) (cut_ActivePlayerEntity + 4) == cut_CombatActive && waffe->f_58 == 0 && ziel) {
							kampf_kontext_oder_hoehe = *(int*) ((int) &cut_ActiveBattleContext);
							anzahl = *((unsigned char*) kampf_kontext_oder_hoehe + 0x30);
							entity_zeiger = 0;
							for (flags_u = 0; (int) flags_u < anzahl; flags_u++) {
								if (*(int*) (kampf_kontext_oder_hoehe + 0x34 + flags_u * 4) != -1 &&
									kontext != (char*) (((int) cut_ParticipantSlots) + flags_u * 0x35c)) {
									entity_zeiger = (char*) (((int) cut_ParticipantSlots) + flags_u * 0x35c);
									break;
								}
							}
							kampf_slot_oder_spalte = (int) gm_FindOrCreateEntitySlot(entity_zeiger, ziel);
							if (*(int*) ((char*) kampf_slot_oder_spalte + 8) == -1 ||
								cm_GetCommandStatus(*(int*) ((char*) kampf_slot_oder_spalte + 8))) {
								*(int*) ((char*) kampf_slot_oder_spalte + 8) = -1;
								if (*(int*) ((char*) kampf_slot_oder_spalte + 4) == 0) {
									anzahl = (int) gm_FindEntityActiveItem(ziel);
									if (anzahl && *(int*) (anzahl + 0x20) >= 1) {
										cm_RequestChangeBits(*(int*) (ziel_objekt + 4), 0x1c8, 4, 0x20000000, 0);
										*(int*) ((char*) kampf_slot_oder_spalte + 8) =
											cut_AssignTargetOrder(entity_zeiger, ziel, ziel_objekt, 0, 0);
									}
								}
							}
						}
					}
				}
				if (waffe->f_58 == 0) {
					if (aufgabe->c1d) {
						goto lvl3;
					}
					if (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x128) != 0) {
						goto tail1;
					}
					if (aufgabe->c1c) {
						goto tail1;
					}
					if (!d3sm_3D2SuperMap(
							szenen_basis,
							(float*) (*(int*) (*(int*) (ziel + 0x184) + 0x34) + 0x4c),
							&begehbare_spalte,
							&begehbare_zeile,
							&kampf_kontext_oder_hoehe
						)) {
						break;
					}
					aufgabe->f14 = begehbare_spalte;
					aufgabe->f18 = begehbare_zeile;
					sprintf(talk_buf_d, (char*) ((int) str_cmb_i), *(int*) (ziel_objekt + 4));
					aufgabe->timer = cm_RequestChTalkAction(
						talk_buf_d,
						begehbare_spalte,
						begehbare_zeile,
						(char*) (*(int*) (*(int*) (ziel + 0x184) + 0x34))
					);
				}
				else if (waffe->f_58 == 1 || waffe->f_0 == 0x176) {
					if (aufgabe->c1d) {
						goto lvl3;
					}
					if (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x128) != 0) {
						goto tail1;
					}
					if (aufgabe->c1c) {
						goto tail1;
					}
					if (!d3sm_3D2SuperMap(
							szenen_basis,
							(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
							&kampf_slot_oder_spalte,
							&treffer_chance_oder_zeile,
							&kampf_kontext_oder_hoehe
						)) {
						break;
					}
					if (ziel) {
						if (!d3sm_3D2SuperMap(
								szenen_basis,
								(float*) ((*(int*) (((ENTITY_SLOT*) ziel)->character_instance.s32 + 0x34)) + 0x4c),
								&aufgabe->f14,
								&aufgabe->f18,
								&kampf_kontext_oder_hoehe
							)) {
							break;
						}
					}
					if (gm_FindBestBalancedTile(
							ziel_objekt,
							aufgabe->f14,
							aufgabe->f18,
							(waffe->f_c / *(float*) (szenen_basis + 0x10) * dbl_0_9),
							&begehbare_spalte,
							&begehbare_zeile
						)) {
						aufgabe->timer = cm_RequestChTalkAction(
							(char*) *(int*) (*(int*) (ziel_objekt + 0x184) + 0x34),
							begehbare_spalte,
							begehbare_zeile,
							0
						);
					}
				}
			tail1:
				if (!aufgabe->c1d) {
					goto tail1_body;
				}
			lvl3:
				if (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x128) != 0) {
					goto tail1_body;
				}
				if (waffe->f_58 != 2 || !aufgabe->f20) {
					goto tail2;
				}
				cm_RequestChangeBits(*(int*) (ziel_objekt + 4), 0x1c8, 4, 0x20000000, 0);
				cm_SendCutCommand55(ziel_objekt, 2, aufgabe);
				nachricht.f[0] = *(int*) (ziel_objekt + 4);
				nachricht.f[1] = 0;
				if (!d3sm_3D2SuperMap(
						szenen_basis,
						(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
						(int*) ((int) &d2_SharedTempX),
						(int*) ((int) &d2_SharedTempY),
						&kampf_kontext_oder_hoehe
					)) {
					break;
				}
				if (gm_FindBestBalancedTile(
						ziel_objekt,
						*(int*) ((int) &d2_SharedTempX),
						*(int*) ((int) &d2_SharedTempY),
						0xc,
						(unsigned int*) &begehbare_spalte,
						(unsigned int*) &begehbare_zeile
					)) {
					aufgabe->timer = cm_RequestChTalkAction(
						(char*) *(int*) (*(int*) (ziel_objekt + 0x184) + 0x34),
						begehbare_spalte,
						begehbare_zeile,
						0
					);
				}
				aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
				goto tail1_body;
			tail2:
				cm_RequestChangeBits(*(int*) (ziel_objekt + 4), 0x1c8, 4, 0x20000000, 0);
				aufgabe->timer = cm_SendCutCommand55(ziel_objekt, 2, aufgabe);
			tail1_body:
				if (waffe->f_0 != 0x16e && waffe->f_0 != 0x172) {
					break;
				}
				if (!aufgabe->f20) {
					break;
				}
				if (!d3sm_3D2SuperMap(
						szenen_basis,
						(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
						(int*) ((int) &d2_SharedTempX),
						(int*) ((int) &d2_SharedTempY),
						&kampf_kontext_oder_hoehe
					)) {
					break;
				}
				if (gm_FindBestBalancedTile(
						ziel_objekt,
						*(int*) ((int) &d2_SharedTempX),
						*(int*) ((int) &d2_SharedTempY),
						0xc,
						(unsigned int*) &begehbare_spalte,
						(unsigned int*) &begehbare_zeile
					)) {
					aufgabe->timer = cm_RequestChTalkAction(
						(char*) *(int*) (*(int*) (ziel_objekt + 0x184) + 0x34),
						begehbare_spalte,
						begehbare_zeile,
						0
					);
				}
				nachricht.f[0] = *(int*) (ziel_objekt + 4);
				nachricht.f[1] = 0;
				aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
				goto after2;
			case 3:
				if (aufgabe->timer != 1 && !cm_GetCommandStatus(aufgabe->timer)) {
					break;
				}
				aufgabe->timer = -1;
				if (!aufgabe->c0c) {
					if (!CompareVector3WithinTolerance(
							welt_vec,
							(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
							50.0f
						)) {
						if (gm_FindNearestWalkableTile(
								aufgabe->f10,
								aufgabe->f14,
								&begehbare_spalte,
								&begehbare_zeile
							)) {
							sprintf(talk_buf_c, (char*) ((int) str_cmb_i), *(int*) (ziel_objekt + 4));
							aufgabe->c0c = 1;
							aufgabe->timer = cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
							aufgabe->timer = cm_RequestChTalkAction(talk_buf_c, begehbare_spalte, begehbare_zeile, 0);
						}
					}
				}
				d3_GridPointToWorld((int) szenen_basis, aufgabe->f10, aufgabe->f14, welt_vec);
				if (!CompareVector3WithinTolerance(
						welt_vec,
						(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
						50.0f
					)) {
					break;
				}
				cm_SendCutCommand55(ziel_objekt, 1, nachricht.f);
				nachricht.f[1] = 0;
				nachricht.f[0] = *(int*) (ziel_objekt + 4);
				aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
				break;
			case 6:
				if (aufgabe->timer != 1 && !cm_GetCommandStatus(aufgabe->timer)) {
					break;
				}
				aufgabe->timer = -1;
				if (!d3_FindSceneObject(0, 0x40, 0, (char*) &aufgabe->f10)) {
					cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
					nachricht.f[0] = *(int*) (ziel_objekt + 4);
					nachricht.f[1] = 0;
					aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
				}
				anzahl = *(int*) (*(int*) (ziel_objekt + 0x184) + 0x128);
				if (!*((unsigned char*) aufgabe + 0x22)) {
					if (!anzahl) {
						aufgabe->c0c = 1;
						cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
						if (!gm_FindNearestWalkableTile(
								*((unsigned char*) aufgabe + 0x20),
								*((unsigned char*) aufgabe + 0x21),
								&begehbare_spalte,
								&begehbare_zeile
							)) {
							break;
						}
						aufgabe->timer = cm_RequestChTalkAction(
							(char*) *(int*) (*(int*) (ziel_objekt + 0x184) + 0x34),
							begehbare_spalte,
							begehbare_zeile,
							0
						);
					}
					else {
						d3_GridPointToWorld(
							(int) szenen_basis,
							*((unsigned char*) aufgabe + 0x20),
							*((unsigned char*) aufgabe + 0x21),
							welt_vec
						);
						if (!CompareVector3WithinTolerance(
								welt_vec,
								(float*) ((*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34)) + 0x4c),
								50.0f
							)) {
							break;
						}
						cm_SendCutCommand55(ziel_objekt, 4, nachricht.f);
						*((unsigned char*) nachricht.f + 0x22) = 1;
						aufgabe->timer = cm_SendCutCommand51(*(int*) (kontext + 0x10), nachricht.f);
					}
				}
				else if (*((unsigned char*) aufgabe + 0x22) == 1) {
					if (anzahl) {
						break;
					}
					if (*(int*) (ziel_objekt + 0x16c) == *(int*) ((int) &cut_CombatDefenderEntity)) {
						entity_zeiger = d3_FindSceneObject(0, 0x100, 0, (char*) ((int) str_dummy_sp_OFF_WARENSAVE));
					}
					else {
						entity_zeiger = d3_FindSceneObject(0, 0x100, 0, (char*) ((int) str_dummy_sp_DEF_WARENSAVE));
					}
					d3_TransformPoint(entity_zeiger, (float*) (entity_zeiger + 0x4c), welt_vec);
					if (!d3sm_3D2SuperMap(
							szenen_basis,
							welt_vec,
							&begehbare_spalte,
							&begehbare_zeile,
							&kampf_kontext_oder_hoehe
						)) {
						break;
					}
					if (!gm_FindNearestWalkableTile(
							begehbare_spalte,
							begehbare_zeile,
							&begehbare_spalte,
							&begehbare_zeile
						)) {
						break;
					}
					*((unsigned char*) nachricht.f + 0x20) = begehbare_spalte;
					*((unsigned char*) nachricht.f + 0x21) = begehbare_zeile;
					*((unsigned char*) nachricht.f + 0x22) = 2;
					cm_SendCutCommand51(*(int*) (kontext + 0x10), nachricht.f);
					aufgabe->timer = cm_RequestChTalkAction(
						(char*) *(int*) (*(int*) (ziel_objekt + 0x184) + 0x34),
						begehbare_spalte,
						begehbare_zeile,
						0
					);
				}
				else if (*((unsigned char*) aufgabe + 0x22) == 2) {
					d3_GridPointToWorld(
						(int) szenen_basis,
						*((unsigned char*) aufgabe + 0x20),
						*((unsigned char*) aufgabe + 0x21),
						welt_vec
					);
					if (!CompareVector3WithinTolerance(
							welt_vec,
							(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
							50.0f
						)) {
						break;
					}
					cm_SendCutCommand55(ziel_objekt, 5, nachricht.f);
					nachricht.f[0] = *(int*) (ziel_objekt + 4);
					nachricht.f[1] = 0;
					aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
				}
				break;
			case 4:
				if (aufgabe->timer != 1 && !cm_GetCommandStatus(aufgabe->timer)) {
					break;
				}
				aufgabe->timer = -1;
				entity_zeiger = d3_FindSceneObject(0, 0x40, 0, (char*) &aufgabe->f10);
				if (entity_zeiger) {
					ziel_entity_oder_null = *(int*) (entity_zeiger + 0x204);
					d3_TransformPoint(entity_zeiger, (float*) (entity_zeiger + 0x4c), welt_vec);
				}
				if (entity_zeiger &&
					(!ziel_entity_oder_null ||
					 (gm_EntitiesDifferByOwnerPtr(ziel_objekt, (char*) ziel_entity_oder_null) &&
					  (*((unsigned char*) ziel_entity_oder_null + 8) == 0 ||
					   !CompareVector3WithinTolerance(
						   welt_vec,
						   (float*) ((*(int*) (*(int*) ((char*) ziel_entity_oder_null + 0x184) + 0x34)) + 0x4c),
						   49.5f
					   ))))) {
					if (!aufgabe->c0c) {
						if (!CompareVector3WithinTolerance(
								welt_vec,
								(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
								49.5f
							)) {
							if (gm_FindNearestWalkableTile(
									aufgabe->f20,
									aufgabe->f24,
									&begehbare_spalte,
									&begehbare_zeile
								)) {
								aufgabe->c0c = 1;
								aufgabe->f20 = begehbare_spalte;
								aufgabe->f24 = begehbare_zeile;
								cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
								aufgabe->timer = cm_RequestChTalkAction(
									(char*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34)),
									begehbare_spalte,
									begehbare_zeile,
									0
								);
								goto after2;
							}
						}
					}
					if (aufgabe->c0c == 1 && *(int*) (*(int*) (ziel_objekt + 0x184) + 0x128) == 0 &&
						!CompareVector3WithinTolerance(
							welt_vec,
							(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
							49.5f
						)) {
						aufgabe->c0c = 0;
						goto after2;
					}
					if (!CompareVector3WithinTolerance(
							welt_vec,
							(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
							49.5f
						)) {
						break;
					}
					cm_SendCutCommand55(ziel_objekt, 3, nachricht.f);
					nachricht.f[0] = *(int*) (ziel_objekt + 4);
					nachricht.f[1] = 0;
					aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
					break;
				}
				else {
					d3_TransformPoint(entity_zeiger, (float*) (entity_zeiger + 0x4c), welt_vec);
					if (gm_EntitiesDifferByOwnerPtr(ziel_objekt, (char*) *(int*) (entity_zeiger + 0x204))) {
						if (*((unsigned char*) ziel_entity_oder_null + 8) > 0) {
							if (CompareVector3WithinTolerance(
									welt_vec,
									(float*) (*(int*) (*(int*) (ziel_entity_oder_null + 0x184) + 0x34) + 0x4c),
									49.5f
								)) {
								aufgabe->timer = cut_ExecuteCombatAttack(
									(int) kontext,
									(unsigned int) ziel_objekt,
									*(int*) (entity_zeiger + 0x204)
								);
								goto after2;
							}
						}
						else {
							goto case4b_msg;
						}
					}
					if (*((unsigned char*) ziel_entity_oder_null + 8) > 0) {
						break;
					}
				case4b_msg:
					nachricht.f[0] = *(int*) (ziel_objekt + 4);
					nachricht.f[1] = 0;
					aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
					break;
				}
				break;
			case 7:
				if (aufgabe->timer != 1 && !cm_GetCommandStatus(aufgabe->timer)) {
					break;
				}
				aufgabe->timer = -1;
				if (!aufgabe->c0c) {
					if (!gm_FindNearestWalkableTile(aufgabe->f10, aufgabe->f14, &begehbare_spalte, &begehbare_zeile)) {
						break;
					}
					sprintf(talk_buf_b, (char*) ((int) str_cmb_i), *(int*) (ziel_objekt + 4));
					aufgabe->c0c = 1;
					cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
					aufgabe->timer = cm_RequestChTalkAction(talk_buf_b, begehbare_spalte, begehbare_zeile, 0);
				}
				else {
					d3_GridPointToWorld((int) szenen_basis, aufgabe->f10, aufgabe->f14, welt_vec);
					if (!CompareVector3WithinTolerance(
							welt_vec,
							(float*) (*(int*) (*(int*) (ziel_objekt + 0x184) + 0x34) + 0x4c),
							30.0f
						)) {
						break;
					}
					nachricht.f[0] = *(int*) (ziel_objekt + 4);
					nachricht.f[1] = 0;
					cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
					aufgabe->timer = cm_SendUpdateCutsceneEntitySlot(*(int*) (kontext + 0x10), nachricht.f);
				}
				break;
			case 8:
				if (aufgabe->timer != 1 && !cm_GetCommandStatus(aufgabe->timer)) {
					break;
				}
				aufgabe->timer = -1;
				if (aufgabe->c0c) {
					break;
				}
				aufgabe->c0c = 1;
				aufgabe->timer = cm_SendCutCommand55(ziel_objekt, 6, nachricht.f);
				break;
			after2:;
			}
			*(int*) ((int) &gm_TaskProgressCounter) += 0x1f;
		}
	}
}
