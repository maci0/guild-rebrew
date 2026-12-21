/* SIZE 0xf8 */
/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
/* clang-format on */
struct msg {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int player;
	int target;
	char pad10[0x18];
	pos14_7f4c00 when;
	unsigned char mode;
	char pad37[0x21];
	int who;
	int amount;
	char pad60[0x98];
};

extern pos14_7f4c00 gm_GameTime;
extern char* gm_CityEntity;

extern float flt_0_7;

unsigned short gm_RandomMod(int);
void* he_StartHandlungSearch(int, ...);
char* gm_StartFilteredEntitySearch(int, ...);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* clang-format on */
int gm_CalculateGebaeudeValue(char*, int);
float gm_RandomFloat01(void);
void cm_SendCopyEntityData(struct msg*);

/* ADDRESS: GOLDDETL 0x0052f2b0 */
/* ADDRESS: GOLDDE 0x00540c90 */
void he_TriggerLeaseOffer(void)
{
	char* cand[3];
	GM_LAW_ENTRY info;
	struct msg m;
	char* a;
	char* b;
	char* c;
	char* pick;
	int n;
	int amount;
	int idx;

	if (gm_GameTime.a < 8) {
		return;
	}
	if (gm_RandomMod(4) != 0) {
		return;
	}
	if (he_StartHandlungSearch(1, 0, 0x67) != 0) {
		return;
	}
	a = gm_StartFilteredEntitySearch(1, 0, 0x20);
	b = gm_StartFilteredEntitySearch(1, 0, 0x1e);
	c = gm_StartFilteredEntitySearch(1, 0, 0x1f);
	n = 0;
	if (a != 0 && ((BUILDING_RECORD*) a)->slot_index.s16 == *(short*) gm_CityEntity) {
		cand[n++] = a;
	}
	if (b != 0 && ((BUILDING_RECORD*) b)->slot_index.s16 == *(short*) gm_CityEntity) {
		cand[n++] = b;
	}
	if (c != 0 && ((BUILDING_RECORD*) c)->slot_index.s16 == *(short*) gm_CityEntity) {
		cand[n++] = c;
	}
	if (n == 0) {
		return;
	}
	idx = gm_RandomMod(n);
	gm_GetLawEntry(7, &info);
	pick = cand[idx];
	amount = (int) ((*(int*) (pick + 0x65) + *(int*) (pick + 0x69)) * (((5 - info.value) * 0.1f + flt_0_7) * flt_0_5));
	m.kind = 0x67;
	m.when = gm_GameTime;
	m.player = *(int*) (gm_CityEntity + 4);
	m.target = *(int*) (pick + 1);
	m.who = *(int*) (pick + 1);
	m.amount = *(int*) (pick + 0x69) + amount;
	if (m.amount <= 0) {
		n = gm_CalculateGebaeudeValue(pick, 0x64);
		m.amount = (int) ((gm_RandomFloat01() + 1.0f) * n);
	}
	m.mode = 2;
	cm_SendCopyEntityData(&m);
}
