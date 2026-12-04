#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern unsigned char gm_ActiveTownIndex;
extern float g_66433c;
extern float g_664160;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int ai_FeudTargetEntity;

int __cdecl gm_GetSeasonTreasury(char*, char);
int __cdecl gm_CalcPersonWealth(unsigned short);
int __cdecl gm_CheckPrivilege(int, char*, int*);
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, int, int, int);
int __cdecl ai_SelectBestMethod(int, unsigned short, int, void*, void*);
int __cdecl gm_GetLawEntry(int, void*);
unsigned short __cdecl gm_RandomMod(int);
float __cdecl gm_RandomFloat01(void);
int __cdecl ai_SelectRankedCandidates(char*, int, int*, int, float, unsigned short*);
float __cdecl gm_CalcSkillDuelScore(char*, char*, int);
int __cdecl he_HasNoActiveEvent04b(char*, char*);
int __cdecl he_HasNoActiveAction0x2e(char*, char*);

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
int __cdecl ai_StartBeatUp(int unused0, char* e, int busy, AI_BEATUP_MSG* out1, AI_BEATUP_MSG* out2)
{
	int vb;
	int va;
	int idx;
	AI_BEATUP_MSG msg0;
	AI_BEATUP_MSG msg1;
	int mask;
	char rec[0x24];
	int buf[0x88];
	char* entry;
	int r;
	float v;
	char kind;

	va = gm_GetSeasonTreasury(e, gm_ActiveTownIndex);
	if (busy != 0) {
		goto fail;
	}
	memset(buf, 0, sizeof(buf));
	buf[0] = 1;
	vb = ((float) gm_CalcPersonWealth(*(unsigned short*) e) * g_66433c);
	if ((gm_CheckPrivilege(0x1b, e, buf) & 2) != 0) {
		vb /= 2;
	}
	if ((float) va * g_664160 < (float) vb) {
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
	} else {
		if (kind == 3) {
			goto check_flag;
		}
		if (gm_QueryEntities(*(int*) (*(char**) (e + 0x170) + 0x5d), 2, 6, 0,
				0x14) != 0) {
			goto main;
		}
		msg0.type = 2;
		msg0.a = 0x14;
		msg0.b = 1;
		msg0.value = 0.22f;
		msg1.type = 4;
		msg1.a = *(int*) (*(char**) (e + 0x170) + 1);
		msg1.b = 1;
	}
send:
	r = ai_SelectBestMethod(0x18, *(unsigned short*) e, 1, &msg0, &msg1);
	if (r == 0) {
		goto fail;
	}
	goto copy_out;
check_flag:
	if ((*(unsigned char*) (e + 0x1e8) & 2) == 0) {
fail:
		return 0;
	}
main:
	gm_GetLawEntry(0x15, rec);
	if (*(int*) (rec + 0x18) != 0) {
		if (gm_RandomMod(3) == 0 && ai_FeudTargetEntity == 0) {
			goto fail;
		}
	}
	if (*(char*) out1 != 0) {
		goto fail;
	}
	mask = ADDR_F00500;
	if (ai_SelectRankedCandidates(e, 1, &mask, 0,
			(float) (gm_RandomMod(0x20) & 0xffff) + 32.0f,
			(unsigned short*) &idx) == 0) {
		goto fail;
	}
	entry = gm_EntitySlotTable + (idx & 0xffff) * 0x21c;
	if (((ENTITY_SLOT*) entry)->f_194.s32 < 2) {
		goto fail;
	}
	v = gm_CalcSkillDuelScore(e, entry, 3);
	if (gm_RandomFloat01() + v < 1.0f) {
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
	if (he_HasNoActiveEvent04b(e, entry) == 0) {
		goto fail;
	}
	if (he_HasNoActiveAction0x2e(e, entry) == 0) {
		goto fail;
	}
	out1->type = 7;
	out1->a = ((ENTITY_SLOT*) entry)->entity_id.s32;
	out1->b = 1;
	out1->pad3 = vb;
	out1->value = (*(int*) (rec + 0x18) * 2 + 1);
	return 0x18;
copy_out:
	*out1 = msg0;
	*out2 = msg1;
	return r;
}
