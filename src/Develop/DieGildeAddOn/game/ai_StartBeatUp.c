#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern float flt_0_0085;
extern float flt_0_22;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int ai_FeudTargetEntity;

int gm_GetSeasonTreasury(char*, char);
int gm_CalcPersonWealth(unsigned short);
int gm_CheckPrivilege(int, char*, int*);
int gm_QueryEntities(int, int, int, int, int);
int ai_SelectBestMethod(int, unsigned short, int, void*, void*);
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
unsigned short gm_RandomMod(int);
float gm_RandomFloat01(void);
int ai_SelectRankedCandidates(char*, int, int*, int, float, unsigned short*);
int he_HasNoActiveEvent04b(char*, char*);
int he_HasNoActiveAction0x2e(char*, char*);

typedef struct {
	char type;
	char pad[3];
	int a;
	int b;
	int pad2;
	int pad3;
	float value;
} AI_BEATUP_MSG;

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x488080: addresses read from its body (D18) */
#define ADDR_F00500 0x126e900
#else
#define ADDR_F00500 0xf00500
#endif
/* ADDRESS: GOLDTL 0x00499640 */
/* ADDRESS: GOLDDE 0x00488080 */
int ai_StartBeatUp(int unused0, char* e, int busy, AI_BEATUP_MSG* out1, AI_BEATUP_MSG* out2)
{
	int vb;
	int va;
	int idx;
	AI_BEATUP_MSG msg0;
	AI_BEATUP_MSG msg1;
	int mask;
	GM_LAW_ENTRY rec;
	int buf[0x88];
	char* entry;
	int r;
	float v;
	char kind;
	AI_BEATUP_MSG* dst;

	va = gm_GetSeasonTreasury(e, gm_ActiveTownIndex);
	if (busy != 0) {
		goto fail;
	}
	memset(buf, 0, sizeof(buf));
	buf[0] = 1;
	vb = ((float) gm_CalcPersonWealth(*(unsigned short*) e) * flt_0_0085);
	if ((gm_CheckPrivilege(0x1b, e, buf) & 2) != 0) {
		vb /= 2;
	}
	if ((float) va * flt_0_22 < (float) vb) {
		goto fail;
	}
	kind = e[2];
	if (*(int*) (e + 0x170) == 0) {
		if (kind == 3) {
			goto check_flag;
		}
		msg0.type = 5;
		msg0.a = 4;
		msg0.b = 1;
		msg1.type = 0;
		msg1.a = 0;
		msg1.b = 0;
	}
	else {
		if (kind == 3) {
			goto check_flag;
		}
		goto query;
	check_flag:
		if ((*(unsigned char*) (e + 0x1e8) & 2) == 0) {
			return 0;
		}
		goto main_lbl;
	query:
		if (gm_QueryEntities(*(int*) (*(char**) (e + 0x170) + 0x5d), 2, 6, 0, 0x14) == 0) {
			msg0.type = 2;
			msg0.a = 0x14;
			msg0.b = 1;
			msg0.value = 0.22f;
			msg1.type = 4;
			msg1.a = *(int*) (*(char**) (e + 0x170) + 1);
			msg1.b = 1;
		}
		else {
			goto main_lbl;
		}
	}
send:
	r = ai_SelectBestMethod(0x18, *(unsigned short*) e, 1, &msg0, &msg1);
	if (r == 0) {
		goto fail;
	}
	*out1 = msg0;
	*out2 = msg1;
	return r;
fail:
	return 0;
main_lbl:
	gm_GetLawEntry(0x15, &rec);
	if (rec.value != 0) {
		if (gm_RandomMod(3) == 0 && ai_FeudTargetEntity == 0) {
			goto fail;
		}
	}
	if (*(char*) out1 != 0) {
		goto fail;
	}
	mask = ADDR_F00500;
	v = (float) (gm_RandomMod(0x20) & 0xffff) + 32.0f;
	if (ai_SelectRankedCandidates(e, 1, &mask, 0, v, (unsigned short*) &idx) == 0) {
		goto fail;
	}
	entry = (char*) gm_EntitySlotTable + ((idx & 0xffff) * sizeof(ENTITY_SLOT));
	if (*(int*) (entry + 0x194) < 2) {
		goto fail;
	}
	v = gm_CalcSkillDuelScore(e, entry, 3);
	if (gm_RandomFloat01() + v >= 1.0f) {
		goto he_checks;
	}
	if (1) {
		msg0.type = 0x0e;
		msg0.a = 3;
		msg0.b = 1;
		msg0.value = 0.0f;
		msg1.type = 0;
		msg1.a = 0;
		msg1.b = 0;
		r = ai_SelectBestMethod(0x18, *(unsigned short*) e, 0, &msg0, &msg1);
		if (r == 0) {
			goto fail;
		}
		goto copy_out;
	}
he_checks:
	if (he_HasNoActiveEvent04b(entry, e) == 0) {
		goto fail;
	}
	if (he_HasNoActiveAction0x2e(entry, e) == 0) {
		goto fail;
	}
	out1->type = 7;
	out1->a = *(int*) (entry + 4);
	out1->value = (rec.value * 2 + 1);
	out1->pad3 = vb;
	out1->b = 1;
	return 0x18;
copy_out:
	*out1 = msg0;
	*out2 = msg1;
	return r;
}
