#include "Develop/DieGildeAddOn/game/ai_credit_method_records.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char* lpGebaeudePROT;
typedef struct {
	unsigned char kind;
	unsigned char unknown01[0x246];
	unsigned char level;
	unsigned char unknown248[5];
} BUILDING_ROW;
extern char* lpGebaeudeINST;
extern char gm_ActiveTownIndex;
extern int gm_ResidenceBuildingMaskLo;
extern int gm_ResidenceBuildingMaskHi;
extern float flt_0_66;
extern float flt_neg_0_5;
#include "Develop/DieGildeAddOn/game/building_prototype.h"
HE_ACTION_RECORD* he_StartHandlungSearch(int, ...);
HE_ACTION_RECORD* he_fn_Handlung(void);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, ...);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
int gm_CheckPrivilege(int, int, int);
int ai_StartKreditNehmen(int code, short* target, char* ent, char* out1, char* out2);
int gm_CalculateGebaeudeValue(char*, int);
int gm_GetSeasonTreasury(char*, char);
int gm_BuyBuilding(int, int, int, char*, int);

/* ADDRESS: GOLDTL 0x00497990 */
/* ADDRESS: GOLDDETL 0x00486410 */
/* ADDRESS: GOLDDE 0x00497fa0 */
int ai_StartWohnsitzKaufen(int a1, char* entityRec, int phaseFlag, char* decisionMsg, int a5)
{
	extern float flt_0_25;
	int A;
	int i;
	unsigned char* e;
	HE_ACTION_RECORD* t;
	int bits_lo;
	int bits_hi;
	int q[4];
	int B;
	int r;
	int v;
	char buf[0x220];
	BUILDING_PROTOTYPE* prot;

	if (entityRec[2] == 3) {
		return 0;
	}
	for (i = 0; i < 0x88; i++) {
		((int*) buf)[i] = 0;
	}
	*(int*) buf = 1;
	if (phaseFlag == 0) {
		if (*decisionMsg != 0) {
			return 0;
		}
	}
	else if (phaseFlag == 1) {
		unsigned char b = *decisionMsg;
		if (b != 5 && b != 4) {
			return 0;
		}
	}
	if (he_StartHandlungSearch(2, 0, 0xd, 2, *(unsigned short*) entityRec) != 0) {
		return 0;
	}
	e = (unsigned char*) lpGebaeudeINST;
	for (i = 0; i < 0x100; i++, e += 0xa9) {
		if (*e != 0) {
			unsigned char b;
			bits_lo = 0;
			b = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e].category;
			prot = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e];
			bits_hi = 0;
			if (prot->category > 0x1f) {
				bits_hi = (1U << (prot->category - 0x20));
			}
			else {
				bits_lo = (1U << prot->category);
			}
			if (*(unsigned short*) (e + 0x27) == *(unsigned short*) entityRec) {
				if ((gm_ResidenceBuildingMaskLo & bits_lo) != 0) {
					goto found;
				}
				if ((gm_ResidenceBuildingMaskHi & bits_hi) != 0) {
					goto found;
				}
			}
		}
	}
	return 0;
found:
	A = (gm_GetSeasonTreasury(entityRec, gm_ActiveTownIndex) * flt_0_66);
	r = gm_CheckPrivilege(1, (int) entityRec, (int) buf);
	q[0] = (r == 2 || r == 4);
	r = gm_CheckPrivilege(5, (int) entityRec, (int) buf);
	q[1] = (r == 2 || r == 4);
	r = gm_CheckPrivilege(9, (int) entityRec, (int) buf);
	q[2] = (r == 2 || r == 4);
	r = gm_CheckPrivilege(0xc, (int) entityRec, (int) buf);
	q[3] = (r == 2 || r == 4);
	t = (HE_ACTION_RECORD*) *(int*) (entityRec + 0x170);
	if (t != 0) {
		for (i = 0; i <= ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[t->kind.u8].level - 1; i++) {
			q[i] = 0;
		}
	}
	if (*decisionMsg == 0) {
		e = (unsigned char*) gm_StartFilteredEntitySearch(1, 6);
		if (*decisionMsg != 0) {
			goto ret16;
		}
	loop1:
		if (e == 0) {
			goto end1;
		}
		{
			if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e].category == 2 && (e[0x5a] & 2) != 0) {
				if (*e == 4 && q[0] != 0) {
					goto act1;
				}
				if (*e == 5 && q[1] != 0) {
					goto act1;
				}
				if (*e == 6 && q[2] != 0) {
					goto act1;
				}
				if (*e == 7 && q[3] != 0) {
					goto act1;
				}
				goto next_ent;
			act1:
				t = he_StartHandlungSearch(1, 0, 0x1b);
				if (t != 0) {
					do {
						if (t->f_ac.s32 == *(int*) (e + 1)) {
							goto found1;
						}
						t = he_fn_Handlung();
					} while (t != 0);
					goto next_ent;
				found1:
					B = t->f_b0;
					if (A < B) {
						v = gm_CalculateGebaeudeValue((char*) e, *(signed char*) (e + 0x5c));
						if ((float) (B - A) / (float) B < (float) (B - v) / (float) v * flt_neg_0_5 + flt_0_25) {
							r = B - A;
							((AI_CREDIT_SHORTFALL_REQUEST*) decisionMsg)->credit_shortfall = r;
							((AI_CREDIT_SHORTFALL_REQUEST*) decisionMsg)->kind = 0x12;
							return ai_StartKreditNehmen(
								0x10,
								(short*) entityRec,
								(char*) phaseFlag,
								decisionMsg,
								(char*) a5
							);
						}
						return 0;
					}
					*decisionMsg = 4;
					*(int*) (decisionMsg + 4) = *(int*) (e + 1);
					*(int*) (decisionMsg + 8) = 1;
				}
			}
		next_ent:
			e = (unsigned char*) gm_FindNextFilteredEntity();
			if (*decisionMsg == 0) {
				goto loop1;
			}
			return 0x10;
		}
	end1:
		if (*decisionMsg != 0) {
			goto ret16;
		}
		return 0;
	}
	else {
		if (*(unsigned char*) decisionMsg != 5) {
			return 0;
		}
		if ((*(int*) (decisionMsg + 4) == 4 && q[0] == 0) || (*(int*) (decisionMsg + 4) == 5 && q[1] == 0) ||
			(*(int*) (decisionMsg + 4) == 6 && q[2] == 0) || (*(int*) (decisionMsg + 4) == 7 && q[3] == 0)) {
			return 0;
		}
		e = (unsigned char*) gm_StartFilteredEntitySearch(1, 6);
		if (*(unsigned char*) decisionMsg != 5) {
			goto ret16;
		}

	loop2:
		if (e == 0) {
			if (*(unsigned char*) decisionMsg == 5) {
				return 0;
			}
			goto ret16;
		}
		if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e].category == *(int*) (decisionMsg + 4)) {
			t = he_StartHandlungSearch(1, 0, 0x1b);
			if (t != 0) {
				do {
					if (t->f_ac.s32 == *(int*) (e + 1)) {
						goto found2;
					}
					t = he_fn_Handlung();
				} while (t != 0);
				goto next_ent2;
			found2:
				B = t->f_b0;
				if (A < B) {
					i = gm_CalculateGebaeudeValue((char*) e, *(signed char*) (e + 0x5c));
					if ((float) (B - A) / (float) B < (float) (B - i) / (float) i * flt_neg_0_5 + flt_0_25) {
						r = B - A;
						((AI_CREDIT_SHORTFALL_REQUEST*) decisionMsg)->credit_shortfall = r;
						((AI_CREDIT_SHORTFALL_REQUEST*) decisionMsg)->kind = 0x12;
						return ai_StartKreditNehmen(
							0x10,
							(short*) entityRec,
							(char*) phaseFlag,
							decisionMsg,
							(char*) a5
						);
					}
					return 0;
				}
				*decisionMsg = 4;
				*(int*) (decisionMsg + 4) = *(int*) (e + 1);
				*(int*) (decisionMsg + 8) = 1;
			}
		}
	next_ent2:
		e = (unsigned char*) gm_FindNextFilteredEntity();
		if (*(unsigned char*) decisionMsg == 5) {
			goto loop2;
		}
		return 0x10;
	end2:
		if (*(unsigned char*) decisionMsg == 5) {
			return 0;
		}
		goto ret16;
	}
ret16:
	return 0x10;
}

/* ADDRESS: GOLD 0x00498460 */
/* ADDRESS: GOLDTL 0x00497e60 */
/* ADDRESS: GOLDDETL 0x004868e0 */
/* ADDRESS: GOLDDE 0x00498470 */
int ai_RunWohnsitzKaufen(int a1, char* a2)
{
	HE_ACTION_RECORD* t;

	if (*(unsigned char*) a2 != 4) {
		return 0;
	}
	t = he_StartHandlungSearch(1, 0, 0x1b);
	while (t != 0 && t->f_ac.s32 != *(int*) (a2 + 4)) {
		t = he_fn_Handlung();
	}
	if (t == 0) {
		return 0;
	}
	gm_BuyBuilding(*(int*) (a2 + 4), *(int*) (a1 + 4), t->f_b0, (char*) t, 1);
	return 0x10;
}
