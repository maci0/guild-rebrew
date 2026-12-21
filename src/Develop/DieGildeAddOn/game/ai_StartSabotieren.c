#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>
typedef struct Stat {
	int v[9];
} Stat;
/* SIZE 0x24 */

typedef struct Msg {
	unsigned char kind;
	char pad1[3];
	int a;
	int b;
	int c;
	int d;
	float f;
} Msg;
/* SIZE 0x18 */

typedef struct SABOTAGE_TARGET_FILTER {
	int mask_low;
	int mask_high;
} SABOTAGE_TARGET_FILTER;
/* SIZE 0x8 */

extern char* ai_FeudTargetEntity;

int gm_GetSeasonTreasury(char* e, unsigned char flag);
#include "Develop/DieGildeAddOn/game/client_method_selector.h"
int gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2, int filter_word_3);
#include "Develop/DieGildeAddOn/game/game_law.h"
unsigned short gm_RandomMod(int a);
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
void gm_ResolveEntityById(int* out, int existing, int static_ptr, int id);
int he_HasNoActiveAction0x88(char* obj, char* e);
int gm_CalculateGebaeudeValue(int* p, int n);
int gm_CalcPersonWealth(unsigned short id);
int gm_CheckPrivilege(int a, char* e, void* buf);
float gm_RandomFloat01(void);
int he_HasNoActiveEvent04b(char* obj, char* e);
int he_HasNoActiveAction0x2e(char* obj, char* e);
int he_HasNoActiveAction0x62(int* p);

/* ADDRESS: GOLD 0x00499650 */
/* ADDRESS: GOLDTL 0x00499090 */
/* ADDRESS: GOLDDETL 0x00487ad0 */
/* ADDRESS: GOLDDE 0x00499660 */
int ai_StartSabotieren(int who, char* entity, int busy, Msg* out1, Msg* out2)
{
	int targetRec;
	int sabotage_cost;
	int season_treasury;
	int id;
	Msg b1;
	Msg b2;
	Stat st;
	int buf[0x88];
	char* owner;
	SABOTAGE_TARGET_FILTER target_filter;
	int r;

	season_treasury = gm_GetSeasonTreasury(entity, gm_ActiveTownIndex);
	if (busy != 0) {
		return 0;
	}
	if (*(int*) (entity + 0x170) == 0 && entity[2] != 3) {
		b1.kind = 0;
		b1.a = 0;
		b1.b = 0;
		b2.kind = 0;
		b2.a = 0;
		b2.b = 0;
		r = ai_SelectBestMethod(0x17, *(unsigned short*) entity, 1, &b1, &b2);
		if (r != 0) {
			*out1 = b1;
			*out2 = b2;
		}
		return r;
	}
	if (entity[2] == 3) {
		if ((entity[0x1e8] & 2) == 0) {
			return 0;
		}
	}
	else if (gm_QueryEntities(*(int*) (*(int*) (entity + 0x170) + 0x5d), 2, 6, 0, 0x14) == 0) {
		b1.kind = 2;
		b1.a = 0x14;
		b1.b = 1;
		b1.f = 0.22f;
		b2.kind = 4;
		b2.a = *(int*) (*(int*) (entity + 0x170) + 1);
		b2.b = 1;
		r = ai_SelectBestMethod(0x17, *(unsigned short*) entity, 1, &b1, &b2);
		if (r != 0) {
			*out1 = b1;
			*out2 = b2;
		}
		return r;
	}
	gm_GetLawEntry(0x18, &st);
	if (st.v[6] != 0 && gm_RandomMod(4) == 0 && ai_FeudTargetEntity == 0) {
		return 0;
	}
	if (out1->kind == 0) {
		target_filter.mask_low = 0x344015;
		target_filter.mask_high = 1;
		id = -1;
		if (ai_FeudTargetEntity != 0) {
			((int (*)(char* p, int kind, SABOTAGE_TARGET_FILTER f, int c, float r, int* out))
				 ai_FindEntityInFavorRange)(ai_FeudTargetEntity, 4, target_filter, 0, 100.0f, &id);
		}
		if (id != -1 ||
			((
				int (*)(char* p, int kind, SABOTAGE_TARGET_FILTER f, int c, float r, int* out)
			) ai_FindEntityInFavorRange)(entity, 6, target_filter, 0, (float) gm_RandomMod(0x20) + 19.0f, &id) != 0) {
			gm_ResolveEntityById(&targetRec, 0, 0, id);
			if (targetRec != 0) {
				if (((BUILDING_RECORD*) targetRec)->slot_index.u16 != 0xffff) {
					if (he_HasNoActiveAction0x88(
							gm_EntitySlotTable + ((BUILDING_RECORD*) targetRec)->slot_index.u16 * 0x21c,
							entity
						) != 0) {
						memset(buf, 0, 0x220);
						buf[0] = 1;
						sabotage_cost =
							((float) gm_CalculateGebaeudeValue((int*) targetRec, 100) * 0.05f +
							 (float) gm_CalcPersonWealth(*(unsigned short*) entity) * 0.02f);
						owner = gm_EntitySlotTable + ((BUILDING_RECORD*) targetRec)->slot_index.u16 * 0x21c;
						if ((gm_CheckPrivilege(0x1b, entity, buf) & 2) != 0) {
							sabotage_cost = sabotage_cost / 2;
						}
						if (!((float) season_treasury * 0.44f < (float) sabotage_cost)) {
							if (!(gm_CalcSkillDuelScore(entity, owner, 2) + gm_RandomFloat01() >= 1.0f)) {
								b1.kind = 0xe;
								b1.a = 2;
								b1.b = 1;
								b1.f = 0;
								b2.kind = 0;
								b2.a = 0;
								b2.b = 0;
								r = ai_SelectBestMethod(0x17, *(unsigned short*) entity, 0, &b1, &b2);
								if (r != 0) {
									*out1 = b1;
									*out2 = b2;
								}
								return r;
							}
							if (he_HasNoActiveEvent04b(
									gm_EntitySlotTable + ((BUILDING_RECORD*) targetRec)->slot_index.u16 * 0x21c,
									entity
								) != 0) {
								if (he_HasNoActiveAction0x2e(
										gm_EntitySlotTable + ((BUILDING_RECORD*) targetRec)->slot_index.u16 * 0x21c,
										entity
									) != 0) {
									if (he_HasNoActiveAction0x62((int*) targetRec) != 0) {
										if (he_HasNoActiveAction0x88(
												gm_EntitySlotTable +
													((BUILDING_RECORD*) targetRec)->slot_index.u16 * 0x21c,
												entity
											) != 0) {
											out1->kind = 4;
											out1->a = ((BUILDING_RECORD*) targetRec)->entity_id.s32;
											out1->d = sabotage_cost;
											out1->b = 1;
											out1->f = (st.v[6] * 2 + 1);
											return 0x17;
										}
									}
								}
							}
						}
					}
				}
			}
		}
	}
	return 0;
}
