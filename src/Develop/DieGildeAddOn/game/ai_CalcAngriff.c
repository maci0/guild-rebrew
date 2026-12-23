#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/client_types.h"

#include <stdio.h>
#include <string.h>
extern unsigned char g_entity_base[];

typedef struct {
	unsigned short demand;
	unsigned short supply;
	char pad4[0x14];
} Cell99ef80;

extern pos14_7f4c00 gm_GameTime;
extern char* g_entity_type_table;
extern unsigned char* g_entity_ptr;
extern char* gm_CityEntity;
extern char gm_EntitySlotTable[];
extern char gm_EntityIdField[];
extern unsigned char gm_CrimeGrid[1];

int gm_RandomMod(unsigned short);
char* gm_SearchTable67(int);
char* gm_QueryEntities(int, int, int, int);
char* gm_NextEntityQueryMatch(void);
char* he_StartHandlungSearch(int, int, int, int, int);
char* he_fn_Handlung(void);
int he_HasNoActiveAction0x62(char*);
int gm_PosToStatsGrid(int, int*, int*);
int gm_GetBuildingProtLevel(unsigned char*);
int gm_CalcOwnerAndStockValue(char*, int);
void cm_SendCopyEntityData(char*);

#if defined(REBREW_GOLD)
#define AI_ATTACK_GRID_BEGIN 0x91ae62
#define AI_ATTACK_GRID_END 0x91af22
#define AI_ATTACK_DEMAND_SCALE 0x5eb914
#define AI_ATTACK_LEVEL_SCALE 0x5eb804
#define AI_ATTACK_WEIGHT_SCALE 0x5eb7e8
#elif defined(REBREW_GOLDDETL)
#define AI_ATTACK_GRID_BEGIN 0x947022
#define AI_ATTACK_GRID_END 0x9470e2
#define AI_ATTACK_DEMAND_SCALE 0x615954
#define AI_ATTACK_LEVEL_SCALE 0x615844
#define AI_ATTACK_WEIGHT_SCALE 0x615828
#else
#define AI_ATTACK_GRID_BEGIN 0x99ef82
#define AI_ATTACK_GRID_END 0x99f042
#define AI_ATTACK_DEMAND_SCALE 0x662a34
#define AI_ATTACK_LEVEL_SCALE 0x662924
#define AI_ATTACK_WEIGHT_SCALE 0x662908
#endif

/* ADDRESS: GOLD 0x00481790 */
/* ADDRESS: GOLDTL 0x00480c60 */
/* ADDRESS: GOLDDETL 0x0046fc10 */
/* ADDRESS: GOLDDE 0x004817a0 */
int ai_CalcAngriff(ENTITY_SLOT* attackerRec, int a2)
{
	char msg[0xf8];
	char buf[0x400];
	float w;
	float best;
	float fmax;
	char* attackerName;
	int r;
	Cell99ef80* cell;
	float v;
#if defined(REBREW_GOLD)
	int b;
	int a;
#else
	int a;
	int b;
#endif
	char* cand;
	char* p;
	char* q;
	char* t;
	unsigned short *row, *pc;
	int n;
	int i;
	unsigned char* kind;
	char* rec;

	attackerName = ((char*) attackerRec) + 0x30;
	sprintf(
		buf,
		"ai_CalcAngriff(): Meister %s m\xf6"
		"chte angreifen",
		attackerName
	);
	if (attackerRec->ai_target_entity_id != -1) {
		cand = gm_SearchTable67(attackerRec->ai_target_entity_id);
		if (cand == 0) {
			attackerRec->ai_target_entity_id = -1;
		}
		else if (*(unsigned short*) (cand + 0x27) == *(unsigned short*) (attackerRec->home_building.p + 0x27)) {
			attackerRec->ai_target_entity_id = -1;
		}
	}
	if (attackerRec->ai_target_entity_id == -1) {
		fmax = 0.0f;
#if defined(REBREW_GOLD)
		b = 8;
#endif
		a = 8;
		row = (unsigned short*) AI_ATTACK_GRID_BEGIN;
		b = 8;
		for (; (int) row < AI_ATTACK_GRID_END; row += 12) {
			for (n = 8, pc = row; n != 0; n--, pc += 96) {
				/* pc walks the supply words; demand is pc[-1] */
				v = (float) pc[-1] * *(float*) AI_ATTACK_DEMAND_SCALE + pc[0];
				/* native compares as !(fmax > v) (C3|C0 test), not the
				   NaN-safe <= form */
				if (!(fmax > v)) {
					fmax = v;
				}
			}
		}
		if (fmax == 0.0f) {
			fmax = 1.0f;
		}
		cand = 0;
		n = 0x100;
		for (p = (char*) g_entity_ptr; n != 0; n--, p += 0xa9) {
			if (*(unsigned char*) p == 0) {
				continue;
			}
			kind = (unsigned char*) g_entity_type_table + *(unsigned char*) p + *(unsigned char*) p * 0x24c;
			if (*(unsigned short*) (p + 0x27) == *(unsigned short*) (attackerRec->home_building.p + 0x27)) {
				continue;
			}
			if (*(unsigned short*) (p + 0x27) == 0xffff) {
				continue;
			}
			if (*(unsigned char*) (p + 0x5a) & 1) {
				continue;
			}
			if (*(unsigned short*) (p + 0x27) == *(unsigned short*) gm_CityEntity) {
				continue;
			}
			if (*kind != 0x13 && *kind != 4 && *kind != 0x10) {
				continue;
			}
			if (he_HasNoActiveAction0x62(p) == 0) {
				continue;
			}
			if (*(int*) (p + 0x61) != 0 && gm_PosToStatsGrid(*(int*) (p + 0x61) + 0x4c, &a, &b) != 0) {
				r = (b + a * 8) * 0x18;
				w = 1.0f -
					((float) *(unsigned short*) ((char*) &gm_CrimeGrid[0] + r) * *(float*) AI_ATTACK_DEMAND_SCALE +
					 *(unsigned short*) (AI_ATTACK_GRID_BEGIN + r)) /
						fmax;
			}
			else {
				w = 0.0f;
			}
			w = (*(float*) AI_ATTACK_LEVEL_SCALE - (float) gm_GetBuildingProtLevel((unsigned char*) p)) * w *
				*(double*) AI_ATTACK_WEIGHT_SCALE;
			r = gm_RandomMod(0x64) & 0xffff;
			w = (float) r * w * 0.01;
			if (cand == 0) {
				best = w;
			}
			else {
				v = (float) gm_CalcOwnerAndStockValue(p, 0) * w;
				if ((float) gm_CalcOwnerAndStockValue(cand, 0) * best < v) {
					best = w;
				}
				else {
					continue;
				}
			}
			cand = p;
		}
		attackerRec->ai_target_entity_id = *(int*) (cand + 1);
	}
	if (cand == 0) {
		goto ret0;
	}
	kind = (unsigned char*) g_entity_type_table + *(unsigned char*) cand + *(unsigned char*) cand * 0x24c;
	if (*kind != 0x13 && *kind != 4 && *kind != 0x10) {
	ret0:
		return 0;
	}
	for (q = gm_QueryEntities(*(int*) (attackerRec->home_building.p + 0x5d), 1, 0, 0xca); q != 0;
		 q = gm_NextEntityQueryMatch()) {
		if (*(int*) (q + 0x2a) == *(int*) (cand + 1)) {
			if (*(unsigned char*) (q + 0x37) < (gm_RandomMod(0x32) & 0xffff) + 0x32) {
				break;
			}
			if (a2 >= 3) {
			for (t = he_StartHandlungSearch(2, 0, 0x40, 3, *(int*) (attackerRec->home_building.p + 1)); t != 0;
				 t = he_fn_Handlung()) {
				if (*(int*) (t + 0xac) == *(int*) (cand + 1)) {
					break;
				}
			}
			if (t == 0) {
				for (t = he_StartHandlungSearch(2, 0, 0x3f, 3, *(int*) (attackerRec->home_building.p + 1)); t != 0;
					 t = he_fn_Handlung()) {
					if (*(int*) (t + 0xac) == *(int*) (cand + 1)) {
						break;
					}
				}
			}
			if (t == 0) {
				for (t = he_StartHandlungSearch(2, 0, 0x49, 3, *(int*) (attackerRec->home_building.p + 1)); t != 0;
					 t = he_fn_Handlung()) {
					if (*(int*) (t + 0xac) == *(int*) (cand + 1)) {
						break;
					}
				}
			}
			if (t == 0) {
			sprintf(buf, "ai_CalcAngriff(): Meister %s greift an '%s' ", attackerName, cand + 5);
			memset(msg, 0, sizeof(msg));
			msg[4] = 0x49;
			*(int*) (msg + 8) =
				*(int*) (gm_EntityIdField + *(unsigned short*) (attackerRec->home_building.p + 0x27) * 0x21c);
			*(int*) (msg + 0xc) = *(int*) (attackerRec->home_building.p + 1);
			*(int*) (msg + 0x28) = *(int*) &gm_GameTime;
			*(int*) (msg + 0x2c) = gm_GameTime.b;
			*(int*) (msg + 0x30) = gm_GameTime.c;
			*(short*) (msg + 0x34) = gm_GameTime.d;
			msg[0x36] = 1;
			*(int*) (msg + 0x58) = *(int*) (cand + 1);
			*(int*) (msg + 0x5c) = *(int*) (attackerRec->home_building.p + 1);
			n = a2 < 8 ? a2 : 8;
			i = 0;
			if (n > 0) {
				rec = gm_EntitySlotTable;
				do {
					if ((int) (rec + 0x165) >= ((int) g_entity_base + 0x165)) {
						break;
					}
					if (*(unsigned short*) rec != 0xffff && *(int*) (rec + 0x16c) == attackerRec->home_building.s32 &&
						*(unsigned char*) (rec + 0x165) != 0 && *(int*) (rec + 0x17c) == 0 &&
						*(int*) (rec + 0x184) != 0 &&
						*(int*) (*(int*) (rec + 0x184) + 0x2c) == *(int*) (*(int*) (rec + 0x16c) + 1)) {
						*(int*) (msg + 0x38 + i * 4) = *(int*) (rec + 4);
						i++;
					}
					rec += 0x21c;
				} while (i < n);
			}
			if (i < 8) {
				for (n = i; n < 8; n++) {
					*(int*) (msg + 0x38 + n * 4) = -1;
				}
			}
			if (*(int*) (msg + 0x38) != -1) {
				cm_SendCopyEntityData(msg);
				attackerRec->ai_target_entity_id = -1;
			}
			return 1;
			}
			sprintf(
				buf,
				"ai_CalcAngriff(): Meister %s hat aber noch eine Spionage bei '%s' nicht beendet",
				attackerName,
				cand + 5
			);
			return 1;
			}
			return 0;
		}
	}
	for (t = he_StartHandlungSearch(2, 0, 0x40, 3, *(int*) (attackerRec->home_building.p + 1)); t != 0;
		 t = he_fn_Handlung()) {
		if (*(int*) (t + 0xac) == *(int*) (cand + 1)) {
			break;
		}
	}
	if (t == 0) {
		for (t = he_StartHandlungSearch(2, 0, 0x3f, 3, *(int*) (attackerRec->home_building.p + 1)); t != 0;
			 t = he_fn_Handlung()) {
			if (*(int*) (t + 0xac) == *(int*) (cand + 1)) {
				break;
			}
		}
		if (t == 0) {
			for (t = he_StartHandlungSearch(2, 0, 0x49, 3, *(int*) (attackerRec->home_building.p + 1)); t != 0;
				 t = he_fn_Handlung()) {
				if (*(int*) (t + 0xac) == *(int*) (cand + 1)) {
					break;
				}
			}
			if (t == 0) {
				sprintf(buf, "ai_CalcAngriff(): Meister %s spioniert bei '%s'", attackerName, cand + 5);
				memset(msg, 0, sizeof(msg));
				msg[4] = 0x40;
				*(int*) (msg + 8) =
					*(int*) (gm_EntityIdField + *(unsigned short*) (attackerRec->home_building.p + 0x27) * 0x21c);
				*(int*) (msg + 0xc) = *(int*) (attackerRec->home_building.p + 1);
				*(int*) (msg + 0x28) = *(int*) &gm_GameTime;
				*(int*) (msg + 0x2c) = gm_GameTime.b;
				*(int*) (msg + 0x30) = gm_GameTime.c;
				*(short*) (msg + 0x34) = gm_GameTime.d;
				msg[0x36] = 1;
				*(int*) (msg + 0x58) = *(int*) (cand + 1);
				*(int*) (msg + 0x5c) = *(int*) (attackerRec->home_building.p + 1);
				n = a2 < 8 ? a2 : 8;
				i = 0;
				if (n > 0) {
					rec = gm_EntitySlotTable;
					do {
						if ((int) (rec + 0x165) >= ((int) g_entity_base + 0x165)) {
							break;
						}
						if (*(unsigned short*) rec != 0xffff &&
							*(int*) (rec + 0x16c) == attackerRec->home_building.s32 &&
							*(unsigned char*) (rec + 0x165) != 0 && *(int*) (rec + 0x17c) == 0 &&
							*(int*) (rec + 0x184) != 0 &&
							*(int*) (*(int*) (rec + 0x184) + 0x2c) == *(int*) (*(int*) (rec + 0x16c) + 1)) {
							*(int*) (msg + 0x38 + i * 4) = *(int*) (rec + 4);
							i++;
						}
						rec += 0x21c;
					} while (i < n);
				}
				if (i < 8) {
					for (n = i; n < 8; n++) {
						*(int*) (msg + 0x38 + n * 4) = -1;
					}
				}
				cm_SendCopyEntityData(msg);
				return 1;
			}
		}
	}
	sprintf(buf, "ai_CalcAngriff(): Meister %s hat schon eine Spionage bei '%s' laufen", attackerName, cand + 5);
	return 1;
}
