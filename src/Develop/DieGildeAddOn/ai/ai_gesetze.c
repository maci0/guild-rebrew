/* clang-format off */
#include <stdlib.h>
#include "DieGildeAddOn/game/game_storage.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
/* clang-format on */

#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#define MIN(a, b) (((a) < (b)) ? (a) : (b))

typedef struct AI_LAW_ENTITY_VIEW {
	char unknown_000[0xac];
	float mood;
	char unknown_0b0[0x164 - 0xb0];
	unsigned char stat_category;
} AI_LAW_ENTITY_VIEW;

int gm_RandomMod(int);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
void* gm_GetGuildHall(int);
void* gm_ff_Objekt(int, int, int, int, int);
int gm_SumQueryEntryValues(int, char);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);

/* ADDRESS: GOLDTL 0x004903c0 */
/* ADDRESS: GOLDDETL 0x0047f270 */
/* ADDRESS: GOLDDE 0x00490e00 */
/* ADDRESS: GOLD 0x00490df0 */
int aig_eval_RechtsprechungHaerte(char* obj, int unused, int* out)
{
	float skill;
	float rechtschaffenheit_score;
	float sicherheit_score;
	float gemeinheit_score;
	float sum;
	float q;
	int kind;
	int n;
	int e;
	GM_LAW_ENTRY info;

	kind = gm_MapEntityStatRange((unsigned char) obj[0x164]);
	skill = gm_GetEntitySkill(obj, 4);
	n = sim_GetAverageTalent(4) & 0xff;
	sum = (skill - (n + 1.0f) * 0.003968254f) * 0.023809524f;
	rechtschaffenheit_score = (*(float*) (obj + 0xf4) - 2.0) * *(float*) (obj + 0xfc);
	gemeinheit_score = (*(float*) (obj + 0x100) - 2.0) * *(float*) (obj + 0x108);
	sicherheit_score = (*(float*) (obj + 0x10c) - 2.0) * *(float*) (obj + 0x114);
	e = gm_SumStraftatSeverity(*(int*) (obj + 4));
	if (kind == 0xb || kind == 0xc) {
		sum += 6.0f;
	}
	else if (kind == 9 || kind == 7) {
		sum += 2.0f;
	}
	else {
		sum += 4.0f;
	}
	q = e / sum;
	gm_GetLawEntry(0, &info);
	if (q > 1.0f) {
		if (sicherheit_score > rechtschaffenheit_score && info.value < 2) {
			*out = (gm_RandomMod(2) & 0xffff) + info.value + 1;
			return 1;
		}
		if (q > 1.4f) {
			*out = 4;
			return 1;
		}
	}
	else {
		if (rechtschaffenheit_score > gemeinheit_score && info.value > 2) {
			*out = info.value - (gm_RandomMod(3) & 0xffff) - 1;
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x00490580 */
/* ADDRESS: GOLDDETL 0x0047f430 */
/* ADDRESS: GOLDDE 0x00490fc0 */
int aig_eval_Folter(char* entity, int unused, int* choice)
{
	float rechtschaffenheit_score;
	int n;
	float sicherheit_score;
	float gemeinheit_score;
	GM_LAW_ENTRY info;
	float m;
	int job;
	char* p;
	float r;

	job = gm_MapEntityStatRange(*(unsigned char*) (entity + 0x164));
	m = (gm_GetEntitySkill(entity, 4) - (sim_GetAverageTalent(4) + 1.0f) * 0.003968254f) * 0.023809524f;
	rechtschaffenheit_score = ((*(float*) (entity + 0xf4) - 2.0) * *(float*) (entity + 0xfc));
	gemeinheit_score = ((*(float*) (entity + 0x100) - 2.0) * *(float*) (entity + 0x108));
	sicherheit_score = ((*(float*) (entity + 0x10c) - 2.0) * *(float*) (entity + 0x114));
	n = gm_SumStraftatSeverity(*(int*) (entity + 4));
	if (job == 0xb || job == 0xc) {
		m = m + 7.0f;
	}
	else if (job == 9 || job == 1 || job == 3 || job == 2) {
		m = m + 3.0f;
	}
	else {
		m = m + 5.0f;
	}
	m = n / ((0x28 - *(unsigned short*) (entity + 0xa)) * 0.1f + m);
	gm_GetLawEntry(1, &info);
	if (m > 1.0f && info.value == 0) {
		if (m > 1.4f || sicherheit_score > rechtschaffenheit_score) {
			*choice = 1;
			return 1;
		}
		return 0;
	}
	if (m < 0.5f && info.value == 1 && (gemeinheit_score > rechtschaffenheit_score || *(unsigned char*) (entity + 0x166) == 0x11)) {
		*choice = 0;
		return 1;
	}
	p = amt_FindOfficeHolderByType(0x11);
	if (p != 0) {
		r = gm_CalcEntityFavor(*(unsigned short*) p, *(unsigned short*) entity, 1);
		if (info.value == 1) {
			if (r > 0.75f) {
				*choice = 0;
				return 1;
			}
		}
		else if (info.value == 0 && r < 0.25f) {
			*choice = 1;
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004907c0 */
/* ADDRESS: GOLDDETL 0x0047f670 */
/* ADDRESS: GOLDDE 0x00491200 */
int aig_eval_Stadtglauben(char* entity, int unused, int* out)
{
	GM_LAW_ENTRY st;

	gm_GetLawEntry(2, &st);
	if (entity[0xc] == 0 && st.value == 1) {
		if (*(float*) (entity + 0x1d0) < 0.4f) {
			*out = 2;
		}
		else {
			*out = 0;
		}
		return 1;
	}
	if (entity[0xc] == 1 && st.value == 0) {
		if (*(float*) (entity + 0x1d0) < 0.4f) {
			*out = 2;
		}
		else {
			*out = 1;
		}
		return 1;
	}
	if (st.value == 2 && *(float*) (entity + 0x1d0) > 0.8f) {
		*out = (entity[0xc] != 0);
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004912d0 */
/* ADDRESS: GOLDDETL 0x0047f750 */
/* ADDRESS: GOLDDE 0x004912e0 */
int aig_eval_Pamphlete(char* entity, int unused, int* out)
{
	GM_LAW_ENTRY info;
	float m;
	float t;
	float rechtschaffenheit_score;
	float sicherheit_score;
	float gemeinheit_score;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (entity + 0x164));
	t = gm_GetEntitySkill(entity, 4);
	m = (t - (sim_GetAverageTalent(4) + 1.0f) * 0.003968254f) * 0.023809524f;
	rechtschaffenheit_score = ((*(float*) (entity + 0xf4) - 2.0) * *(float*) (entity + 0xfc));
	gemeinheit_score = ((*(float*) (entity + 0x100) - 2.0) * *(float*) (entity + 0x108));
	sicherheit_score = ((*(float*) (entity + 0x10c) - 2.0) * *(float*) (entity + 0x114));
	if (job == 7) {
		m = m * 1.1f;
	}
	else if (job == 11 || job == 12) {
		m = m * 0.9f;
	}
	gm_GetLawEntry(3, &info);
	if (m < 1.0f && info.value == 0) {
		if (!(sicherheit_score > rechtschaffenheit_score)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(m > 1.0) || info.value != 1 || !(gemeinheit_score > rechtschaffenheit_score)) {
		return 0;
	}
	*out = 0;
	return info.value;
}

/* ADDRESS: GOLD 0x00491420 */
/* ADDRESS: GOLDTL 0x004909f0 */
/* ADDRESS: GOLDDETL 0x0047f8a0 */
/* ADDRESS: GOLDDE 0x00491430 */
int aig_eval_Beleidigung(char* entity, int unused, int* out)
{
	float rechtschaffenheit_score;
	float sicherheit_score;
	float gemeinheit_score;
	float score;
	int curVal;
	GM_LAW_ENTRY info;

	(void) unused;
	gm_MapEntityStatRange((unsigned char) entity[0x164]);
	score = (gm_GetEntitySkill(entity, 3) - ((sim_GetAverageTalent(3) & 0xff) + 1.0f) * 0.00396825420f) *
			0.0238095243f;
	rechtschaffenheit_score = ((*(float*) (entity + 0xf4) - 2.0) * *(float*) (entity + 0xfc));
	gemeinheit_score = ((*(float*) (entity + 0x100) - 2.0) * *(float*) (entity + 0x108));
	sicherheit_score = ((*(float*) (entity + 0x10c) - 2.0) * *(float*) (entity + 0x114));
	score = score * 1.1f;
	gm_GetLawEntry(4, &info);
	curVal = info.value;
	if (score < 1.0f && curVal == 0) {
		if (sicherheit_score > rechtschaffenheit_score) {
			*out = 1;
			return 1;
		}
		return 0;
	}
	if (score > 1.0 && curVal == 1) {
		if (gemeinheit_score > rechtschaffenheit_score) {
			*out = 0;
			return curVal;
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x00490b20 */
/* ADDRESS: GOLDDETL 0x0047f9d0 */
/* ADDRESS: GOLDDE 0x00491560 */
int aig_eval_Mietpreise(AI_LAW_ENTITY_VIEW* entity, int unused, int* out)
{
	GM_LAW_ENTRY st;
	int target;
	int clamped;
	int jobCategory;

	target = ((3.0f - entity->mood) * 5.0f);
	if (target < 4) {
		clamped = target;
	}
	else {
		clamped = 4;
	}
	jobCategory = gm_MapEntityStatRange(entity->stat_category);
	if ((jobCategory == 8 || jobCategory == 9) && clamped > 1) {
		clamped = 1;
	}
	gm_GetLawEntry(5, &st);
	if (clamped != st.value) {
		*out = clamped;
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004915e0 */
/* ADDRESS: GOLDTL 0x00490bb0 */
/* ADDRESS: GOLDDETL 0x0047fa60 */
/* ADDRESS: GOLDDE 0x004915f0 */
int aig_eval_Baupreise(char* entity, int unused, int* out)
{
	GM_LAW_ENTRY info;
	int n;
	int level;

	n = ((*(float*) (entity + 0xac) - 2.0f) * 5.0f);
	if (n < 4) {
		level = n;
	}
	else {
		level = 4;
	}
	gm_GetLawEntry(6, &info);
	if (level != info.value) {
		*out = level;
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0047fac0 */
/* ADDRESS: GOLDTL 0x00490c10 */
/* ADDRESS: GOLDDE 0x00491650 */
int aig_eval_Pachtpreise(AI_LAW_ENTITY_VIEW* entity, int unused, int* out)
{
	GM_LAW_ENTRY law;
	int v;
	int t;

	gm_MapEntityStatRange(entity->stat_category);
	v = ((entity->mood - 2.0f) * 5.0f);
	t = v < 4 ? (int) ((entity->mood - 2.0f) * 5.0f) : 4;
	if (t < 1) {
		t = 1;
	}
	gm_GetLawEntry(7, &law);
	if (t != law.value) {
		*out = t;
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x00490c90 */
/* ADDRESS: GOLDDETL 0x0047fb40 */
/* ADDRESS: GOLDDE 0x004916d0 */
int aig_eval_Umsatzsteuer(char* entity, int unused, int* outResult)
{
	GM_LAW_ENTRY law;
	int mode;
	int targetVal;
	int guildItem;
	int treasuryStock;
	float levelRatio;
	float scaledVal;
	int rangeSpan;

	mode = gm_MapEntityStatRange(*(unsigned char*) (entity + 0x164));
	if (*(int*) &gm_ClockTimestampNow >= 4) {
		gm_GetLawEntry(9, &law);
		levelRatio = sim_eval_StadtAusbau();
		rangeSpan = law.maximum - law.minimum;
		if (levelRatio < 0.33f) {
			scaledVal = rangeSpan * 0.22f + law.minimum;
		}
		else if (levelRatio < 0.66) {
			scaledVal = rangeSpan * 0.44f + law.minimum;
		}
		else {
			scaledVal = rangeSpan * 0.66f + law.minimum;
		}
		targetVal = scaledVal;
		if (mode != 1 && mode != 2 && mode != 3 && mode != 5) {
			targetVal--;
		}
		guildItem = (int) gm_GetGuildHall(1);
		guildItem = (int) gm_ff_Objekt(*(int*) ((char*) guildItem + 0x5d), 2, 6, 0, 0x115);
		treasuryStock = gm_SumQueryEntryValues(*(int*) ((char*) guildItem + 0x14), (gm_ActiveTownIndex));
		if (treasuryStock < 3 * (int) (amt_GetAmtCost() * 0.25f)) {
			targetVal = targetVal + 1 + (gm_RandomMod(3) & 0xffff);
		}
		if (law.value - 3 > targetVal) {
			*outResult = law.value - (gm_RandomMod(3) & 0xffff) - 1;
			*outResult = law.minimum > *outResult ? law.minimum : *outResult;
			return 1;
		}
		if (law.value + 3 < targetVal) {
			*outResult = (gm_RandomMod(3) & 0xffff) + law.value + 1;
			*outResult = law.maximum < *outResult ? law.maximum : *outResult;
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x00491850 */
/* ADDRESS: GOLDTL 0x00490e20 */
/* ADDRESS: GOLDDETL 0x0047fcd0 */
/* ADDRESS: GOLDDE 0x00491860 */
int aig_eval_Gildensteuer(char* actor, int unused, int* outValue)
{
	GM_LAW_ENTRY lawInfo;
	int mode;
	int cnt;
	int r;
	int cur;
	OBJECT_INSTANCE* p;
	float f;
	int d;
	int owner;

	mode = gm_MapEntityStatRange(*(unsigned char*) (actor + 0x164));
	cnt = 0;
	if (*(int*) &gm_ClockTimestampNow >= 10) {
		if (gm_StartFilteredEntitySearch(1, 5, 0x17)) {
			cnt = 1;
		}
		if (gm_StartFilteredEntitySearch(1, 5, 0x18)) {
			cnt++;
		}
		if (gm_StartFilteredEntitySearch(1, 5, 0x19)) {
			cnt++;
		}
		if (gm_StartFilteredEntitySearch(1, 5, 0x1a)) {
			cnt++;
		}
		if (cnt != 0) {
			gm_GetLawEntry(10, &lawInfo);
			f = sim_eval_StadtAusbau();
			d = lawInfo.maximum - lawInfo.minimum;
			if (f < 0.33f) {
				r = (d * 0.22f + lawInfo.minimum);
			}
			else if (f < 0.66) {
				r = (d * 0.44f + lawInfo.minimum);
			}
			else {
				r = (d * 0.66f + lawInfo.minimum);
			}
			if (mode == 1 || mode == 2 || mode == 3 || mode == 5) {
				r--;
			}
			owner = (int) gm_GetGuildHall(1);
			p = gm_ff_Objekt(((BUILDING_RECORD*) owner)->object_list_head.s32, 2, 6, 0, 0x115);
			cur = gm_SumQueryEntryValues(p->children, (gm_ActiveTownIndex));
			if (cur < amt_GetAmtCost() * 3) {
				r = r + 1 + (gm_RandomMod(3) & 0xffff);
			}
			if (lawInfo.value - 3 > r) {
				*outValue = lawInfo.value - (gm_RandomMod(2) & 0xffff) - 1;
				*outValue = lawInfo.minimum > *outValue ? lawInfo.minimum : *outValue;
				return 1;
			}
			if (lawInfo.value + 3 < r) {
				*outValue = (gm_RandomMod(2) & 0xffff) + lawInfo.value + 1;
				*outValue = lawInfo.maximum < *outValue ? lawInfo.maximum : *outValue;
				return 1;
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x00491000 */
/* ADDRESS: GOLDDETL 0x0047feb0 */
/* ADDRESS: GOLDDE 0x00491a40 */
int aig_eval_Kirchenzehnt(AI_LAW_ENTITY_VIEW* entity, int unused, int* out)
{
	GM_LAW_ENTRY st;
	int r;
	int d;
	int x;
	int c;

	r = gm_MapEntityStatRange(entity->stat_category);
	gm_GetLawEntry(0xb, &st);
	d = st.maximum - st.minimum;
	if (r == 7) {
		x = ((entity->mood - 2.0) * d + st.minimum);
		c = MIN(MAX(st.minimum, x), st.maximum);
		if (c > st.value) {
			*out = c;
			return 1;
		}
	}
	else {
		x = ((3.0f - entity->mood) * d + st.minimum);
		c = MIN(MAX(st.minimum, x), st.maximum);
		if (c < st.value) {
			*out = c;
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x00491b10 */
/* ADDRESS: GOLDTL 0x004910e0 */
/* ADDRESS: GOLDDETL 0x0047ff90 */
/* ADDRESS: GOLDDE 0x00491b20 */
int aig_eval_Zoll(AI_LAW_ENTITY_VIEW* entity, int unused, int* out)
{
	GM_LAW_ENTRY st;
	int range;
	int difference;

	range = gm_MapEntityStatRange(entity->stat_category);
	if ((*(int*) &gm_ClockTimestampNow) < 4) {
		return 0;
	}
	gm_GetLawEntry(0xc, &st);
	difference = st.maximum - st.minimum;
	if (range == 8) {
		if (st.value > (int) (difference * 0.33f + st.minimum)) {
			*out = st.minimum + (unsigned short) gm_RandomMod(3);
			return 1;
		}
	}
	else {
		if (st.value < (int) (difference * 0.66f + st.minimum)) {
			*out = st.maximum - (unsigned short) gm_RandomMod(3);
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x00491be0 */
/* ADDRESS: GOLDTL 0x004911b0 */
/* ADDRESS: GOLDDETL 0x00480060 */
/* ADDRESS: GOLDDE 0x00491bf0 */
int aig_eval_Erbschaftsteuer(AI_LAW_ENTITY_VIEW* entity, int unused, int* out)
{
	GM_LAW_ENTRY st;
	float v;
	int d;
	int x;

	v = MAX(MIN((3.0f - entity->mood) * (*(float*) ((char*) entity + 0x1c) * (1.0f / 700.0f)), 1.0f), 0.0f);
	gm_GetLawEntry(0xd, &st);
	d = st.maximum - st.minimum;
	x = (d * v + st.minimum);
	if (abs(x - st.value) > 3) {
		*out = x;
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLD 0x00491ca0 */
/* ADDRESS: GOLDTL 0x00491270 */
/* ADDRESS: GOLDDETL 0x00480120 */
/* ADDRESS: GOLDDE 0x00491cb0 */
int aig_eval_Wucherzinssatz(AI_LAW_ENTITY_VIEW* entity, int unused, int* out)
{
	GM_LAW_ENTRY st;
	int r;
	int d;

	r = gm_MapEntityStatRange(entity->stat_category);
	if ((*(int*) &gm_ClockTimestampNow) < 4) {
		return 0;
	}
	gm_GetLawEntry(0xe, &st);
	d = st.maximum - st.minimum;
	if (r == 9) {
		if (st.value < (int) (d * 0.55f + st.minimum)) {
			*out = st.maximum - (unsigned short) gm_RandomMod(6);
			return 1;
		}
	}
	else {
		if (st.value > (int) (d * 0.45f + st.minimum)) {
			*out = st.minimum + (unsigned short) gm_RandomMod(6);
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004801f0 */
/* ADDRESS: GOLDDE 0x00491d80 */
int aig_eval_Amtseinkommen(char* entity, char* unused, int* out)
{
	GM_LAW_ENTRY info;
	char* p;
	int v;
	int t;
	int lvl;

	if ((*(int*) &gm_ClockTimestampNow) < 4) {
		return 0;
	}
	gm_GetLawEntry(0xf, &info);
	sim_eval_StadtAusbau();
	p = gm_GetGuildHall(1);
	p = gm_ff_Objekt(*(int*) (p + 0x5d), 2, 6, 0, 0x115);
	v = gm_SumQueryEntryValues(*(int*) (p + 0x14), (gm_ActiveTownIndex));
	t = amt_GetAmtCost();
	if (v < t * 3) {
		lvl = 4;
	}
	else if (v > t * 12) {
		lvl = 0;
	}
	else if (v > t * 8) {
		lvl = 1;
	}
	else {
		lvl = (v <= t * 6) + 2;
	}
	if (abs(info.value - lvl) < 2) {
		return 0;
	}
	if (lvl > info.value) {
		lvl = info.value + 1;
	}
	else if (lvl < info.value) {
		lvl = info.value - 1;
	}
	*out = max(min(lvl, info.maximum), info.minimum);
	return 1;
}

/* ADDRESS: GOLDDETL 0x004802f0 */
/* ADDRESS: GOLDDE 0x00491e80 */
int aig_eval_Bestechung(char* entity, int unused, int* out)
{
	GM_LAW_ENTRY info;
	double a;
	double b;
	float m;
	float x;
	float rechtschaffenheit_score;
	float sicherheit_score;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (entity + 0x164));
	a = *(float*) (entity + 0xd0) - 2.0;
	b = *(float*) (entity + 0xdc) - 2.0;
	m = (a > b ? a : b);
	rechtschaffenheit_score = (*(float*) (entity + 0xf4) - 2.0) * *(float*) (entity + 0xfc);
	sicherheit_score = (*(float*) (entity + 0x10c) - 2.0) * *(float*) (entity + 0x114);
	if (job == 11 || job == 12) {
		x = m * 1.2f;
	}
	else if (job == 7) {
		x = m * 0.8f;
	}
	else {
		x = m * 1.1f;
	}
	gm_GetLawEntry(0x10, &info);
	if (x < 0.5f && info.value == 0) {
		if (!(rechtschaffenheit_score > sicherheit_score)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(x > 0.5) || info.value != 1 || !(sicherheit_score > rechtschaffenheit_score)) {
		return 0;
	}
	*out = 0;
	return info.value;
}

/* ADDRESS: GOLD 0x00491fa0 */
/* ADDRESS: GOLDTL 0x00491570 */
/* ADDRESS: GOLDDETL 0x00480420 */
/* ADDRESS: GOLDDE 0x00491fb0 */
int aig_eval_Parfuems(char* entity, int unused, int* out)
{
	GM_LAW_ENTRY st;
	float gemeinheit_score;
	float rechtschaffenheit_score;
	float sicherheit_score;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (entity + 0x164));
	gemeinheit_score = (*(float*) (entity + 0x100) - 2.0);
	rechtschaffenheit_score = (*(float*) (entity + 0xf4) - 2.0) * *(float*) (entity + 0xfc);
	sicherheit_score = (*(float*) (entity + 0x10c) - 2.0) * *(float*) (entity + 0x114);
	if (job == 5 || job == 6) {
		gemeinheit_score = gemeinheit_score * 1.5f;
	}
	else if (job == 7) {
		gemeinheit_score = gemeinheit_score * 0.9f;
	}
	gm_GetLawEntry(0x11, &st);
	if (gemeinheit_score < 0.5f && st.value == 0) {
		if (!(rechtschaffenheit_score > sicherheit_score)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(gemeinheit_score > 0.5) || st.value != 1 || !(sicherheit_score > rechtschaffenheit_score)) {
		return 0;
	}
	*out = 0;
	return st.value;
}

/* ADDRESS: GOLD 0x004920b0 */
/* ADDRESS: GOLDTL 0x00491680 */
/* ADDRESS: GOLDDETL 0x00480530 */
/* ADDRESS: GOLDDE 0x004920c0 */
int aig_eval_Traenke(char* entity, int unused, int* out)
{
	GM_LAW_ENTRY st;
	float gemeinheit_score;
	float rechtschaffenheit_score;
	float sicherheit_score;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (entity + 0x164));
	gemeinheit_score = (*(float*) (entity + 0x100) - 2.0);
	rechtschaffenheit_score = (*(float*) (entity + 0xf4) - 2.0) * *(float*) (entity + 0xfc);
	sicherheit_score = (*(float*) (entity + 0x10c) - 2.0) * *(float*) (entity + 0x114);
	if (job == 5 || job == 6) {
		gemeinheit_score = gemeinheit_score * 1.5f;
	}
	else if (job == 7) {
		gemeinheit_score = gemeinheit_score * 0.9f;
	}
	gm_GetLawEntry(0x12, &st);
	if (gemeinheit_score < 0.5f && st.value == 0) {
		if (!(rechtschaffenheit_score > sicherheit_score)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(gemeinheit_score > 0.5) || st.value != 1 || !(sicherheit_score > rechtschaffenheit_score)) {
		return 0;
	}
	*out = 0;
	return st.value;
}

/* ADDRESS: GOLDDETL 0x00480640 */
/* ADDRESS: GOLDDE 0x004921d0 */
int aig_eval_Drohung(char* actor, int unused, int* out)
{
	GM_LAW_ENTRY info;
	float skill_val;
	float weight;
	float axis_good;
	float axis_evil;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (actor + 0x164));
	skill_val = gm_GetEntitySkill(actor, 4);
	skill_val = (skill_val - (sim_GetAverageTalent(4) + 1.0f) * 0.003968254f) * 0.023809524f;
	axis_good = ((*(float*) (actor + 0xf4) - 2.0) * *(float*) (actor + 0xfc));
	axis_evil = ((*(float*) (actor + 0x10c) - 2.0) * *(float*) (actor + 0x114));
	weight = skill_val * 0.8f;
	gm_GetLawEntry(0x13, &info);
	if (weight < 1.0f && info.value == 0) {
		if (!(axis_good > axis_evil)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(weight > 1.0) || info.value != 1 || !(axis_evil > axis_good)) {
		return 0;
	}
	*out = 0;
	return info.value;
}

/* ADDRESS: GOLDTL 0x004918a0 */
/* ADDRESS: GOLDDETL 0x00480750 */
/* ADDRESS: GOLDDE 0x004922e0 */
/* ADDRESS: GOLD 0x004922d0 */
int aig_eval_Duell(char* entity, int unused, int* out)
{
	float rechtschaffenheit_score;
	float sicherheit_score;
	float gemeinheit_score;
	float score;
	float partial;
	int curVal;
	GM_LAW_ENTRY info;

	(void) unused;
	gm_MapEntityStatRange((unsigned char) entity[0x164]);
	partial = (gm_GetEntitySkill(entity, 3) - ((float) sim_GetAverageTalent(3) + 1.0f) * 0.003968254197388887f) *
			  0.02380952425301075f;
	rechtschaffenheit_score = ((*(float*) (entity + 0xf4) - 2.0) * *(float*) (entity + 0xfc));
	gemeinheit_score = ((*(float*) (entity + 0x100) - 2.0) * *(float*) (entity + 0x108));
	sicherheit_score = ((*(float*) (entity + 0x10c) - 2.0) * *(float*) (entity + 0x114));
	score = (partial * 1.1f);
	gm_GetLawEntry(0x14, &info);
	curVal = info.value;
	if (score < 1.0f && curVal == 0) {
		if (sicherheit_score > rechtschaffenheit_score) {
			*out = 1;
			return 1;
		}
		return 0;
	}
	if (score > 1.0 && curVal == 1) {
		if (gemeinheit_score > rechtschaffenheit_score) {
			*out = 0;
			return curVal;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x00480880 */
/* ADDRESS: GOLDDE 0x00492410 */
int aig_eval_Verpruegeln(char* entity, int unused, int* out)
{
	GM_LAW_ENTRY info;
	float m;
	float x;
	float rechtschaffenheit_score;
	float sicherheit_score;
	float gemeinheit_score;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (entity + 0x164));
	m = gm_GetEntitySkill(entity, 3);
	m = (m - (sim_GetAverageTalent(3) + 1.0f) * 0.003968254f) * 0.023809524f;
	rechtschaffenheit_score = ((*(float*) (entity + 0xf4) - 2.0) * *(float*) (entity + 0xfc));
	gemeinheit_score = ((*(float*) (entity + 0x100) - 2.0) * *(float*) (entity + 0x108));
	sicherheit_score = ((*(float*) (entity + 0x10c) - 2.0) * *(float*) (entity + 0x114));
	x = m * 1.1f;
	gm_GetLawEntry(0x15, &info);
	if (x < 1.0f && info.value == 0) {
		if (!(sicherheit_score > rechtschaffenheit_score)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(x > 1.0) || info.value != 1 || !(gemeinheit_score > rechtschaffenheit_score)) {
		return 0;
	}
	*out = 0;
	return info.value;
}

/* ADDRESS: GOLDDETL 0x004809b0 */
/* ADDRESS: GOLDDE 0x00492540 */
int aig_eval_Erpressung(char* entity, int unused, int* out)
{
	GM_LAW_ENTRY info;
	float m;
	float x;
	float rechtschaffenheit_score;
	float sicherheit_score;
	float gemeinheit_score;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (entity + 0x164));
	m = gm_GetEntitySkill(entity, 4);
	m = (m - (sim_GetAverageTalent(4) + 1.0f) * 0.003968254f) * 0.023809524f;
	rechtschaffenheit_score = ((*(float*) (entity + 0xf4) - 2.0) * *(float*) (entity + 0xfc));
	gemeinheit_score = ((*(float*) (entity + 0x100) - 2.0) * *(float*) (entity + 0x108));
	sicherheit_score = ((*(float*) (entity + 0x10c) - 2.0) * *(float*) (entity + 0x114));
	if (job == 11 || job == 12) {
		x = m * 1.1f;
	}
	else {
		x = m * 0.9f;
	}
	gm_GetLawEntry(0x16, &info);
	if (x < 1.0f && info.value == 0) {
		if (!(sicherheit_score > rechtschaffenheit_score)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(x > 1.0) || info.value != 1 || !(gemeinheit_score > rechtschaffenheit_score)) {
		return 0;
	}
	*out = 0;
	return info.value;
}

/* ADDRESS: GOLDDETL 0x00480af0 */
/* ADDRESS: GOLDDE 0x00492680 */
int aig_eval_Diebstahl(char* entity, int unused, int* out)
{
	GM_LAW_ENTRY info;
	float m;
	float x;
	float rechtschaffenheit_score;
	float sicherheit_score;
	float gemeinheit_score;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (entity + 0x164));
	m = gm_GetEntitySkill(entity, 2);
	m = (m - (sim_GetAverageTalent(2) + 1.0f) * 0.003968254f) * 0.023809524f;
	rechtschaffenheit_score = ((*(float*) (entity + 0xf4) - 2.0) * *(float*) (entity + 0xfc));
	gemeinheit_score = (*(float*) (entity + 0x100) - 2.0) * *(float*) (entity + 0x108);
	sicherheit_score = (*(float*) (entity + 0x10c) - 2.0) * *(float*) (entity + 0x114);
	if (job == 11) {
		x = m * 1.3f;
	}
	else {
		x = m * 0.9f;
	}
	gm_GetLawEntry(0x17, &info);
	if (x < 1.0f && info.value == 0) {
		if (!(sicherheit_score > rechtschaffenheit_score)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(x > 1.0) || info.value != 1 || !(gemeinheit_score > rechtschaffenheit_score)) {
		return 0;
	}
	*out = 0;
	return info.value;
}

/* ADDRESS: GOLDDETL 0x00480c30 */
/* ADDRESS: GOLDDE 0x004927c0 */
int aig_eval_Sabotage(char* entity, int unused, int* out)
{
	GM_LAW_ENTRY info;
	float m;
	float x;
	float rechtschaffenheit_score;
	float sicherheit_score;
	float gemeinheit_score;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (entity + 0x164));
	m = gm_GetEntitySkill(entity, 2);
	x = (m - (sim_GetAverageTalent(2) + 1.0f) * 0.003968254f) * 0.023809524f;
	rechtschaffenheit_score = ((*(float*) (entity + 0xf4) - 2.0) * *(float*) (entity + 0xfc));
	gemeinheit_score = ((*(float*) (entity + 0x100) - 2.0) * *(float*) (entity + 0x108));
	sicherheit_score = ((*(float*) (entity + 0x10c) - 2.0) * *(float*) (entity + 0x114));
	if (job == 11 || job == 12) {
		x *= 1.1f;
	}
	gm_GetLawEntry(0x18, &info);
	if (x < 1.0f && info.value == 0) {
		if (!(sicherheit_score > rechtschaffenheit_score)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(x > 1.0) || info.value != 1 || !(gemeinheit_score > rechtschaffenheit_score)) {
		return 0;
	}
	*out = 0;
	return info.value;
}

/* ADDRESS: GOLDDETL 0x00480d70 */
/* ADDRESS: GOLDDE 0x00492900 */
int aig_eval_Raeubertum(char* actor, int unused, int* out)
{
	GM_LAW_ENTRY info;
	float skill_val;
	float weight;
	float axis_good;
	float axis_evil;
	float axis_neutral;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (actor + 0x164));
	skill_val = gm_GetEntitySkill(actor, 3);
	skill_val = (skill_val - (sim_GetAverageTalent(3) + 1.0f) * 0.003968254f) * 0.023809524f;
	axis_good = ((*(float*) (actor + 0xf4) - 2.0) * *(float*) (actor + 0xfc));
	axis_neutral = (*(float*) (actor + 0x100) - 2.0) * *(float*) (actor + 0x108);
	axis_evil = (*(float*) (actor + 0x10c) - 2.0) * *(float*) (actor + 0x114);
	if (job == 12) {
		weight = skill_val * 1.3f;
	}
	else {
		weight = skill_val * 0.9f;
	}
	gm_GetLawEntry(0x19, &info);
	if (weight < 1.0f && info.value == 0) {
		if (!(axis_evil > axis_good)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(weight > 1.0) || info.value != 1 || !(axis_neutral > axis_good)) {
		return 0;
	}
	*out = 0;
	return info.value;
}

/* ADDRESS: GOLDDETL 0x00480eb0 */
/* ADDRESS: GOLDDE 0x00492a40 */
int aig_eval_Entfuehrung(char* entity, int unused, int* out)
{
	GM_LAW_ENTRY info;
	float m;
	float x;
	float rechtschaffenheit_score;
	float sicherheit_score;
	float gemeinheit_score;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (entity + 0x164));
	m = gm_GetEntitySkill(entity, 2);
	m = (m - (sim_GetAverageTalent(2) + 1.0f) * 0.003968254f) * 0.023809524f;
	rechtschaffenheit_score = ((*(float*) (entity + 0xf4) - 2.0) * *(float*) (entity + 0xfc));
	gemeinheit_score = (*(float*) (entity + 0x100) - 2.0) * *(float*) (entity + 0x108);
	sicherheit_score = (*(float*) (entity + 0x10c) - 2.0) * *(float*) (entity + 0x114);
	if (job == 11) {
		x = m * 1.3f;
	}
	else {
		x = m * 0.9f;
	}
	gm_GetLawEntry(0x1a, &info);
	if (x < 1.0f && info.value == 0) {
		if (!(sicherheit_score > rechtschaffenheit_score)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(x > 1.0) || info.value != 1 || !(gemeinheit_score > rechtschaffenheit_score)) {
		return 0;
	}
	*out = 0;
	return info.value;
}

/* ADDRESS: GOLDDETL 0x00480ff0 */
/* ADDRESS: GOLDDE 0x00492b80 */
int ai_EvaluateLaw0x08(char* entity, int unused, int* out)
{
	GM_LAW_ENTRY info;
	float m;
	float s;
	float x;
	float rechtschaffenheit_score;
	float sicherheit_score;
	float gemeinheit_score;
	int cnt;
	int owned;
	int i;
	unsigned char* rec;

	s = gm_GetEntitySkill(entity, 2);
	m = (s - (sim_GetAverageTalent(2) + 1.0f) * 0.003968254f) * 0.023809524f;
	rechtschaffenheit_score = ((*(float*) (entity + 0xf4) - 2.0) * *(float*) (entity + 0xfc));
	gemeinheit_score = ((*(float*) (entity + 0x100) - 2.0) * *(float*) (entity + 0x108));
	sicherheit_score = ((*(float*) (entity + 0x10c) - 2.0) * *(float*) (entity + 0x114));
	cnt = 0;
	owned = 0;
	rec = spiel_BuildingStateData.lpGebaeudeINST;
	for (i = 0; i < 0x100; i++, rec += 0xa9) {
		if (rec[0] == 0x4b || rec[0] == 0x4c || rec[0] == 0x4d) {
			cnt++;
			if (entity[2] != 5) {
				break;
			}
			if (*(unsigned short*) (rec + 0x27) == *(unsigned short*) entity) {
				owned = 1;
				break;
			}
		}
	}
	if (cnt == 0) {
		return 0;
	}
	gm_GetLawEntry(8, &info);
	if (entity[2] == 5) {
		if (owned) {
			if (info.value != 1) {
				return 0;
			}
			*out = 0;
			return 1;
		}
		if (info.value != 0) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (entity[2] == 3) {
		x = m * 1.2f;
	}
	else {
		x = m * 0.8f;
	}
	if (x < 1.0f && info.value == 0) {
		if (!(sicherheit_score > rechtschaffenheit_score)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(x > 1.0) || info.value != 1 || !(gemeinheit_score > rechtschaffenheit_score)) {
		return 0;
	}
	*out = 0;
	return info.value;
}

/* ADDRESS: GOLDDETL 0x004811c0 */
/* ADDRESS: GOLDDE 0x00492d50 */
int ai_EvalStrafrechtLaw1b(char* entity, int unused, int* out)
{
	GM_LAW_ENTRY info;
	float m;
	float x;
	float rechtschaffenheit_score;
	float sicherheit_score;
	float gemeinheit_score;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (entity + 0x164));
	m = gm_GetEntitySkill(entity, 2);
	m = (m - (sim_GetAverageTalent(2) + 1.0f) * 0.003968254f) * 0.023809524f;
	rechtschaffenheit_score = ((*(float*) (entity + 0xf4) - 2.0) * *(float*) (entity + 0xfc));
	gemeinheit_score = (*(float*) (entity + 0x100) - 2.0) * *(float*) (entity + 0x108);
	sicherheit_score = (*(float*) (entity + 0x10c) - 2.0) * *(float*) (entity + 0x114);
	if (job == 13) {
		x = m * 1.4f;
	}
	else {
		x = m * 0.9f;
	}
	gm_GetLawEntry(0x1b, &info);
	if (x < 1.0f && info.value == 0) {
		if (!(sicherheit_score > rechtschaffenheit_score)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(x > 1.0) || info.value != 1 || !(gemeinheit_score > rechtschaffenheit_score)) {
		return 0;
	}
	*out = 0;
	return info.value;
}

/* ADDRESS: GOLDDETL 0x00481300 */
/* ADDRESS: GOLDDE 0x00492e90 */
int ai_EvaluateLaw0x1c(char* entity, int unused, int* out)
{
	GM_LAW_ENTRY info;
	float m;
	float x;
	float rechtschaffenheit_score;
	float sicherheit_score;
	float gemeinheit_score;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (entity + 0x164));
	m = gm_GetEntitySkill(entity, 2);
	m = (m - (sim_GetAverageTalent(2) + 1.0f) * 0.003968254f) * 0.023809524f;
	rechtschaffenheit_score = ((*(float*) (entity + 0xf4) - 2.0) * *(float*) (entity + 0xfc));
	gemeinheit_score = (*(float*) (entity + 0x100) - 2.0) * *(float*) (entity + 0x108);
	sicherheit_score = (*(float*) (entity + 0x10c) - 2.0) * *(float*) (entity + 0x114);
	if (job == 14) {
		x = m * 1.4f;
	}
	else {
		x = m * 0.9f;
	}
	gm_GetLawEntry(0x1c, &info);
	if (x < 1.0f && info.value == 0) {
		if (!(sicherheit_score > rechtschaffenheit_score)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(x > 1.0) || info.value != 1 || !(gemeinheit_score > rechtschaffenheit_score)) {
		return 0;
	}
	*out = 0;
	return info.value;
}
