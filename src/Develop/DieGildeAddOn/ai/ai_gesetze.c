/* clang-format off */
#include <stdlib.h>
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

#define MAXV(a, b) (((a) > (b)) ? (a) : (b))
#define MINV(a, b) (((a) < (b)) ? (a) : (b))
#define MAXF(a, b) (((a) > (b)) ? (a) : (b))
#define MINF(a, b) (((a) < (b)) ? (a) : (b))

typedef struct Ent {
	char pad0[0xac];
	float mood;
	char padb0[0x164 - 0xb0];
	unsigned char job;
} Ent;

typedef struct AI_LAW_ENTITY AI_LAW_ENTITY;

struct AI_LAW_ENTITY {
	unsigned char pad_000[0xac];
	float fac;
	unsigned char pad_0b0[0xb4];
	unsigned char f164;
};

typedef struct BUF_490c10 BUF_490c10;

struct BUF_490c10 {
	char pad_00[0x18];
	int idx;
	char pad_1c[0x8];
};

int gm_RandomMod(int);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
extern int gm_GameTime;
int gm_GetGuildHall(int);
int gm_QueryEntities(int, int, int, int, int);
int gm_SumQueryEntryValues(int, char);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
extern unsigned char* lpGebaeudeINST;

/* ADDRESS: GOLDTL 0x004903c0 */
/* ADDRESS: GOLDDETL 0x0047f270 */
/* ADDRESS: GOLDDE 0x00490e00 */
/* ADDRESS: GOLD 0x00490df0 */
int ai_EvaluateLaw0x00(char* obj, int unused, int* out)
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
	n = ((int (*)(int)) gm_GetCitySkillAverage)(4) & 0xff;
	sum = (skill - ((float) n + 1.0f) * 0.003968254f) * 0.023809524f;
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
	q = (float) e / sum;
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
int ai_EvaluateLaw0x01(char* e, int unused, int* choice)
{
	float y;
	int n;
	float z;
	float w;
	GM_LAW_ENTRY info;
	float m;
	int job;
	char* p;
	float r;

	job = gm_MapEntityStatRange(*(unsigned char*) (e + 0x164));
	m = (gm_GetEntitySkill(e, 4) - (gm_GetCitySkillAverage(4) + 1.0f) * 0.003968254f) * 0.023809524f;
	y = ((*(float*) (e + 0xf4) - 2.0) * *(float*) (e + 0xfc));
	w = ((*(float*) (e + 0x100) - 2.0) * *(float*) (e + 0x108));
	z = ((*(float*) (e + 0x10c) - 2.0) * *(float*) (e + 0x114));
	n = gm_SumStraftatSeverity(*(int*) (e + 4));
	if (job == 0xb || job == 0xc) {
		m = m + 7.0f;
	}
	else if (job == 9 || job == 1 || job == 3 || job == 2) {
		m = m + 3.0f;
	}
	else {
		m = m + 5.0f;
	}
	m = (float) n / ((float) (0x28 - (int) *(unsigned short*) (e + 0xa)) * 0.1f + m);
	gm_GetLawEntry(1, &info);
	if (m > 1.0f && info.value == 0) {
		if (m > 1.4f || z > y) {
			*choice = 1;
			return 1;
		}
		return 0;
	}
	if (m < 0.5f && info.value == 1 && (w > y || *(unsigned char*) (e + 0x166) == 0x11)) {
		*choice = 0;
		return 1;
	}
	p = amt_FindOfficeHolderByType(0x11);
	if (p != 0) {
		r = gm_CalcEntityFavor(*(unsigned short*) p, *(unsigned short*) e, 1);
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
int ai_EvaluateConfessionLaw(char* entity, int unused, int* out)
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
int ai_EvaluateLaw0x03(char* entity, int unused, int* out)
{
	GM_LAW_ENTRY info;
	float m;
	float t;
	float y;
	float z;
	float w;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (entity + 0x164));
	t = gm_GetEntitySkill(entity, 4);
	m = (t - (gm_GetCitySkillAverage(4) + 1.0f) * 0.003968254f) * 0.023809524f;
	y = ((*(float*) (entity + 0xf4) - 2.0) * *(float*) (entity + 0xfc));
	w = ((*(float*) (entity + 0x100) - 2.0) * *(float*) (entity + 0x108));
	z = ((*(float*) (entity + 0x10c) - 2.0) * *(float*) (entity + 0x114));
	if (job == 7) {
		m = m * 1.1f;
	}
	else if (job == 11 || job == 12) {
		m = m * 0.9f;
	}
	gm_GetLawEntry(3, &info);
	if (m < 1.0f && info.value == 0) {
		if (!(z > y)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(m > 1.0) || info.value != 1 || !(w > y)) {
		return 0;
	}
	*out = 0;
	return info.value;
}

/* ADDRESS: GOLD 0x00491420 */
/* ADDRESS: GOLDTL 0x004909f0 */
/* ADDRESS: GOLDDETL 0x0047f8a0 */
/* ADDRESS: GOLDDE 0x00491430 */
int ai_EvaluateLaw0x04(char* entity, int unused, int* out)
{
	float rechtschaffenheit_score;
	float sicherheit_score;
	float gemeinheit_score;
	float score;
	int curVal;
	GM_LAW_ENTRY info;

	(void) unused;
	gm_MapEntityStatRange((unsigned char) entity[0x164]);
	score = (gm_GetEntitySkill(entity, 3) -
			 ((float) (((int (*)(int)) gm_GetCitySkillAverage)(3) & 0xff) + 1.0f) * 0.00396825420f) *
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
int ai_EvaluateLaw0x05(Ent* entity, int unused, int* out)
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
	jobCategory = gm_MapEntityStatRange(entity->job);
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
int ai_EvaluateBuildingCostLaw(char* e, int unused, int* out)
{
	GM_LAW_ENTRY info;
	int n;
	int level;

	n = ((*(float*) (e + 0xac) - 2.0f) * 5.0f);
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
int ai_CheckLaw0x07(AI_LAW_ENTITY* entity, int unused, int* out)
{
	BUF_490c10 buf;
	int v;
	int t;

	gm_MapEntityStatRange((unsigned char) entity->f164);
	v = (int) ((entity->fac - 2.0f) * 5.0f);
	t = v < 4 ? (int) ((entity->fac - 2.0f) * 5.0f) : 4;
	if (t < 1) {
		t = 1;
	}
	gm_GetLawEntry(7, &buf);
	if (t != buf.idx) {
		*out = t;
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x00490c90 */
/* ADDRESS: GOLDDETL 0x0047fb40 */
/* ADDRESS: GOLDDE 0x004916d0 */
int ai_EvaluateLaw0x09(char* entity, int unused, int* outResult)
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
	if (gm_GameTime >= 4) {
		gm_GetLawEntry(9, &law);
		levelRatio = gm_GetBuildingLevelRatio();
		rangeSpan = law.maximum - law.minimum;
		if (levelRatio < 0.33f) {
			scaledVal = (float) rangeSpan * 0.22f + law.minimum;
		}
		else if (levelRatio < 0.66) {
			scaledVal = (float) rangeSpan * 0.44f + law.minimum;
		}
		else {
			scaledVal = (float) rangeSpan * 0.66f + law.minimum;
		}
		targetVal = scaledVal;
		if (mode != 1 && mode != 2 && mode != 3 && mode != 5) {
			targetVal--;
		}
		guildItem = gm_GetGuildHall(1);
		guildItem = gm_QueryEntities(*(int*) ((char*) guildItem + 0x5d), 2, 6, 0, 0x115);
		treasuryStock = gm_SumQueryEntryValues(*(int*) ((char*) guildItem + 0x14), (*(char*) &gm_ActiveTownIndex));
		if (treasuryStock < 3 * (int) ((float) amt_CalcTotalOfficeSalaries() * 0.25f)) {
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
int ai_EvaluateLaw0x0a(char* actor, int unused, int* outValue)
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
	if (gm_GameTime >= 10) {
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
			f = gm_GetBuildingLevelRatio();
			d = lawInfo.maximum - lawInfo.minimum;
			if (f < 0.33f) {
				r = ((float) d * 0.22f + lawInfo.minimum);
			}
			else if (f < 0.66) {
				r = ((float) d * 0.44f + lawInfo.minimum);
			}
			else {
				r = ((float) d * 0.66f + lawInfo.minimum);
			}
			if (mode == 1 || mode == 2 || mode == 3 || mode == 5) {
				r--;
			}
			owner = gm_GetGuildHall(1);
			p = gm_QueryEntities(((BUILDING_RECORD*) owner)->object_list_head.s32, 2, 6, 0, 0x115);
			cur = gm_SumQueryEntryValues(p->children, (*(char*) &gm_ActiveTownIndex));
			if (cur < amt_CalcTotalOfficeSalaries() * 3) {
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
int ai_EvaluateLaw0x0b(Ent* e, int unused, int* out)
{
	GM_LAW_ENTRY st;
	int r;
	int d;
	int x;
	int c;

	r = gm_MapEntityStatRange(e->job);
	gm_GetLawEntry(0xb, &st);
	d = st.maximum - st.minimum;
	if (r == 7) {
		x = ((e->mood - 2.0) * d + st.minimum);
		c = MINV(MAXV(st.minimum, x), st.maximum);
		if (c > st.value) {
			*out = c;
			return 1;
		}
	}
	else {
		x = ((3.0f - e->mood) * d + st.minimum);
		c = MINV(MAXV(st.minimum, x), st.maximum);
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
int ai_EvaluateLaw0x0c(Ent* entity, int unused, int* out)
{
	GM_LAW_ENTRY st;
	int range;
	int difference;

	range = gm_MapEntityStatRange(entity->job);
	if ((*(int*) &gm_GameTime) < 4) {
		return 0;
	}
	gm_GetLawEntry(0xc, &st);
	difference = st.maximum - st.minimum;
	if (range == 8) {
		if (st.value > (int) (difference * 0.33f + st.minimum)) {
			*out = st.minimum + ((unsigned short (*)(int)) gm_RandomMod)(3);
			return 1;
		}
	}
	else {
		if (st.value < (int) (difference * 0.66f + st.minimum)) {
			*out = st.maximum - ((unsigned short (*)(int)) gm_RandomMod)(3);
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x00491be0 */
/* ADDRESS: GOLDTL 0x004911b0 */
/* ADDRESS: GOLDDETL 0x00480060 */
/* ADDRESS: GOLDDE 0x00491bf0 */
int ai_EvaluateLaw0x0d(Ent* e, int unused, int* out)
{
	GM_LAW_ENTRY st;
	float v;
	int d;
	int x;

	v = MAXF(MINF((3.0f - e->mood) * (*(float*) ((char*) e + 0x1c) * (1.0f / 700.0f)), 1.0f), 0.0f);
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
int ai_EvaluateLaw0x0e(Ent* entity, int unused, int* out)
{
	GM_LAW_ENTRY st;
	int r;
	int d;

	r = gm_MapEntityStatRange(entity->job);
	if ((*(int*) &gm_GameTime) < 4) {
		return 0;
	}
	gm_GetLawEntry(0xe, &st);
	d = st.maximum - st.minimum;
	if (r == 9) {
		if (st.value < (int) (d * 0.55f + st.minimum)) {
			*out = st.maximum - ((unsigned short (*)(int)) gm_RandomMod)(6);
			return 1;
		}
	}
	else {
		if (st.value > (int) (d * 0.45f + st.minimum)) {
			*out = st.minimum + ((unsigned short (*)(int)) gm_RandomMod)(6);
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004801f0 */
/* ADDRESS: GOLDDE 0x00491d80 */
int ai_EvalSteuernLaw0f(char* entity, char* unused, int* out)
{
	GM_LAW_ENTRY info;
	char* p;
	int v;
	int t;
	int lvl;

	if ((*(int*) &gm_GameTime) < 4) {
		return 0;
	}
	gm_GetLawEntry(0xf, &info);
	gm_GetBuildingLevelRatio();
	p = gm_GetGuildHall(1);
	p = gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x115);
	v = gm_SumQueryEntryValues(*(int*) (p + 0x14), (*(char*) &gm_ActiveTownIndex));
	t = amt_CalcTotalOfficeSalaries();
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
int ai_EvaluateLaw0x10(char* e, int unused, int* out)
{
	GM_LAW_ENTRY info;
	double a;
	double b;
	float m;
	float x;
	float y;
	float z;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (e + 0x164));
	a = *(float*) (e + 0xd0) - 2.0;
	b = *(float*) (e + 0xdc) - 2.0;
	m = (a > b ? a : b);
	y = (*(float*) (e + 0xf4) - 2.0) * *(float*) (e + 0xfc);
	z = (*(float*) (e + 0x10c) - 2.0) * *(float*) (e + 0x114);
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
		if (!(y > z)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(x > 0.5) || info.value != 1 || !(z > y)) {
		return 0;
	}
	*out = 0;
	return info.value;
}

/* ADDRESS: GOLD 0x00491fa0 */
/* ADDRESS: GOLDTL 0x00491570 */
/* ADDRESS: GOLDDETL 0x00480420 */
/* ADDRESS: GOLDDE 0x00491fb0 */
int ai_EvaluateLaw0x11(char* entity, int unused, int* out)
{
	GM_LAW_ENTRY st;
	float w;
	float y;
	float z;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (entity + 0x164));
	w = (*(float*) (entity + 0x100) - 2.0);
	y = (*(float*) (entity + 0xf4) - 2.0) * *(float*) (entity + 0xfc);
	z = (*(float*) (entity + 0x10c) - 2.0) * *(float*) (entity + 0x114);
	if (job == 5 || job == 6) {
		w = w * 1.5f;
	}
	else if (job == 7) {
		w = w * 0.9f;
	}
	gm_GetLawEntry(0x11, &st);
	if (w < 0.5f && st.value == 0) {
		if (!(y > z)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(w > 0.5) || st.value != 1 || !(z > y)) {
		return 0;
	}
	*out = 0;
	return st.value;
}

/* ADDRESS: GOLD 0x004920b0 */
/* ADDRESS: GOLDTL 0x00491680 */
/* ADDRESS: GOLDDETL 0x00480530 */
/* ADDRESS: GOLDDE 0x004920c0 */
int ai_EvaluateLaw0x12(char* entity, int unused, int* out)
{
	GM_LAW_ENTRY st;
	float w;
	float y;
	float z;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (entity + 0x164));
	w = (*(float*) (entity + 0x100) - 2.0);
	y = (*(float*) (entity + 0xf4) - 2.0) * *(float*) (entity + 0xfc);
	z = (*(float*) (entity + 0x10c) - 2.0) * *(float*) (entity + 0x114);
	if (job == 5 || job == 6) {
		w = w * 1.5f;
	}
	else if (job == 7) {
		w = w * 0.9f;
	}
	gm_GetLawEntry(0x12, &st);
	if (w < 0.5f && st.value == 0) {
		if (!(y > z)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(w > 0.5) || st.value != 1 || !(z > y)) {
		return 0;
	}
	*out = 0;
	return st.value;
}

/* ADDRESS: GOLDDETL 0x00480640 */
/* ADDRESS: GOLDDE 0x004921d0 */
int ai_EvalStrafrechtLaw13(char* actor, int unused, int* out)
{
	GM_LAW_ENTRY info;
	float skill_val;
	float weight;
	float axis_good;
	float axis_evil;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (actor + 0x164));
	skill_val = gm_GetEntitySkill(actor, 4);
	skill_val = (skill_val - (gm_GetCitySkillAverage(4) + 1.0f) * 0.003968254f) * 0.023809524f;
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
int ai_EvaluateLaw0x14(char* entity, int unused, int* out)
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
	partial = (gm_GetEntitySkill(entity, 3) - ((float) gm_GetCitySkillAverage(3) + 1.0f) * 0.003968254197388887f) *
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
int ai_CheckLaw0x15(char* entity, int unused, int* out)
{
	GM_LAW_ENTRY info;
	float m;
	float x;
	float y;
	float z;
	float w;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (entity + 0x164));
	m = gm_GetEntitySkill(entity, 3);
	m = (m - (gm_GetCitySkillAverage(3) + 1.0f) * 0.003968254f) * 0.023809524f;
	y = ((*(float*) (entity + 0xf4) - 2.0) * *(float*) (entity + 0xfc));
	w = ((*(float*) (entity + 0x100) - 2.0) * *(float*) (entity + 0x108));
	z = ((*(float*) (entity + 0x10c) - 2.0) * *(float*) (entity + 0x114));
	x = m * 1.1f;
	gm_GetLawEntry(0x15, &info);
	if (x < 1.0f && info.value == 0) {
		if (!(z > y)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(x > 1.0) || info.value != 1 || !(w > y)) {
		return 0;
	}
	*out = 0;
	return info.value;
}

/* ADDRESS: GOLDDETL 0x004809b0 */
/* ADDRESS: GOLDDE 0x00492540 */
int ai_EvaluateLaw0x16(char* e, int unused, int* out)
{
	GM_LAW_ENTRY info;
	float m;
	float x;
	float y;
	float z;
	float w;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (e + 0x164));
	m = gm_GetEntitySkill(e, 4);
	m = (m - (gm_GetCitySkillAverage(4) + 1.0f) * 0.003968254f) * 0.023809524f;
	y = ((*(float*) (e + 0xf4) - 2.0) * *(float*) (e + 0xfc));
	w = ((*(float*) (e + 0x100) - 2.0) * *(float*) (e + 0x108));
	z = ((*(float*) (e + 0x10c) - 2.0) * *(float*) (e + 0x114));
	if (job == 11 || job == 12) {
		x = m * 1.1f;
	}
	else {
		x = m * 0.9f;
	}
	gm_GetLawEntry(0x16, &info);
	if (x < 1.0f && info.value == 0) {
		if (!(z > y)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(x > 1.0) || info.value != 1 || !(w > y)) {
		return 0;
	}
	*out = 0;
	return info.value;
}

/* ADDRESS: GOLDDETL 0x00480af0 */
/* ADDRESS: GOLDDE 0x00492680 */
int ai_EvalStrafrechtLaw17(char* e, int unused, int* out)
{
	GM_LAW_ENTRY info;
	float m;
	float x;
	float y;
	float z;
	float w;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (e + 0x164));
	m = gm_GetEntitySkill(e, 2);
	m = (m - (gm_GetCitySkillAverage(2) + 1.0f) * 0.003968254f) * 0.023809524f;
	y = ((*(float*) (e + 0xf4) - 2.0) * *(float*) (e + 0xfc));
	w = (*(float*) (e + 0x100) - 2.0) * *(float*) (e + 0x108);
	z = (*(float*) (e + 0x10c) - 2.0) * *(float*) (e + 0x114);
	if (job == 11) {
		x = m * 1.3f;
	}
	else {
		x = m * 0.9f;
	}
	gm_GetLawEntry(0x17, &info);
	if (x < 1.0f && info.value == 0) {
		if (!(z > y)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(x > 1.0) || info.value != 1 || !(w > y)) {
		return 0;
	}
	*out = 0;
	return info.value;
}

/* ADDRESS: GOLDDETL 0x00480c30 */
/* ADDRESS: GOLDDE 0x004927c0 */
int ai_EvaluateLaw0x18(char* e, int unused, int* out)
{
	GM_LAW_ENTRY info;
	float m;
	float x;
	float y;
	float z;
	float w;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (e + 0x164));
	m = gm_GetEntitySkill(e, 2);
	x = (m - (gm_GetCitySkillAverage(2) + 1.0f) * 0.003968254f) * 0.023809524f;
	y = ((*(float*) (e + 0xf4) - 2.0) * *(float*) (e + 0xfc));
	w = ((*(float*) (e + 0x100) - 2.0) * *(float*) (e + 0x108));
	z = ((*(float*) (e + 0x10c) - 2.0) * *(float*) (e + 0x114));
	if (job == 11 || job == 12) {
		x *= 1.1f;
	}
	gm_GetLawEntry(0x18, &info);
	if (x < 1.0f && info.value == 0) {
		if (!(z > y)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(x > 1.0) || info.value != 1 || !(w > y)) {
		return 0;
	}
	*out = 0;
	return info.value;
}

/* ADDRESS: GOLDDETL 0x00480d70 */
/* ADDRESS: GOLDDE 0x00492900 */
int ai_EvalStrafrechtLaw19(char* actor, int unused, int* out)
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
	skill_val = (skill_val - (gm_GetCitySkillAverage(3) + 1.0f) * 0.003968254f) * 0.023809524f;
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
int ai_CheckLaw0x1a(char* entity, int unused, int* out)
{
	GM_LAW_ENTRY info;
	float m;
	float x;
	float y;
	float z;
	float w;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (entity + 0x164));
	m = gm_GetEntitySkill(entity, 2);
	m = (m - (gm_GetCitySkillAverage(2) + 1.0f) * 0.003968254f) * 0.023809524f;
	y = ((*(float*) (entity + 0xf4) - 2.0) * *(float*) (entity + 0xfc));
	w = (*(float*) (entity + 0x100) - 2.0) * *(float*) (entity + 0x108);
	z = (*(float*) (entity + 0x10c) - 2.0) * *(float*) (entity + 0x114);
	if (job == 11) {
		x = m * 1.3f;
	}
	else {
		x = m * 0.9f;
	}
	gm_GetLawEntry(0x1a, &info);
	if (x < 1.0f && info.value == 0) {
		if (!(z > y)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(x > 1.0) || info.value != 1 || !(w > y)) {
		return 0;
	}
	*out = 0;
	return info.value;
}

/* ADDRESS: GOLDDETL 0x00480ff0 */
/* ADDRESS: GOLDDE 0x00492b80 */
int ai_EvaluateLaw0x08(char* e, int unused, int* out)
{
	GM_LAW_ENTRY info;
	float m;
	float s;
	float x;
	float y;
	float z;
	float w;
	int cnt;
	int owned;
	int i;
	unsigned char* rec;

	s = gm_GetEntitySkill(e, 2);
	m = (s - (gm_GetCitySkillAverage(2) + 1.0f) * 0.003968254f) * 0.023809524f;
	y = ((*(float*) (e + 0xf4) - 2.0) * *(float*) (e + 0xfc));
	w = ((*(float*) (e + 0x100) - 2.0) * *(float*) (e + 0x108));
	z = ((*(float*) (e + 0x10c) - 2.0) * *(float*) (e + 0x114));
	cnt = 0;
	owned = 0;
	rec = lpGebaeudeINST;
	for (i = 0; i < 0x100; i++, rec += 0xa9) {
		if (rec[0] == 0x4b || rec[0] == 0x4c || rec[0] == 0x4d) {
			cnt++;
			if (e[2] != 5) {
				break;
			}
			if (*(unsigned short*) (rec + 0x27) == *(unsigned short*) e) {
				owned = 1;
				break;
			}
		}
	}
	if (cnt == 0) {
		return 0;
	}
	gm_GetLawEntry(8, &info);
	if (e[2] == 5) {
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
	if (e[2] == 3) {
		x = m * 1.2f;
	}
	else {
		x = m * 0.8f;
	}
	if (x < 1.0f && info.value == 0) {
		if (!(z > y)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(x > 1.0) || info.value != 1 || !(w > y)) {
		return 0;
	}
	*out = 0;
	return info.value;
}

/* ADDRESS: GOLDDETL 0x004811c0 */
/* ADDRESS: GOLDDE 0x00492d50 */
int ai_EvalStrafrechtLaw1b(char* e, int unused, int* out)
{
	GM_LAW_ENTRY info;
	float m;
	float x;
	float y;
	float z;
	float w;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (e + 0x164));
	m = gm_GetEntitySkill(e, 2);
	m = (m - (gm_GetCitySkillAverage(2) + 1.0f) * 0.003968254f) * 0.023809524f;
	y = ((*(float*) (e + 0xf4) - 2.0) * *(float*) (e + 0xfc));
	w = (*(float*) (e + 0x100) - 2.0) * *(float*) (e + 0x108);
	z = (*(float*) (e + 0x10c) - 2.0) * *(float*) (e + 0x114);
	if (job == 13) {
		x = m * 1.4f;
	}
	else {
		x = m * 0.9f;
	}
	gm_GetLawEntry(0x1b, &info);
	if (x < 1.0f && info.value == 0) {
		if (!(z > y)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(x > 1.0) || info.value != 1 || !(w > y)) {
		return 0;
	}
	*out = 0;
	return info.value;
}

/* ADDRESS: GOLDDETL 0x00481300 */
/* ADDRESS: GOLDDE 0x00492e90 */
int ai_EvaluateLaw0x1c(char* e, int unused, int* out)
{
	GM_LAW_ENTRY info;
	float m;
	float x;
	float y;
	float z;
	float w;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (e + 0x164));
	m = gm_GetEntitySkill(e, 2);
	m = (m - (gm_GetCitySkillAverage(2) + 1.0f) * 0.003968254f) * 0.023809524f;
	y = ((*(float*) (e + 0xf4) - 2.0) * *(float*) (e + 0xfc));
	w = (*(float*) (e + 0x100) - 2.0) * *(float*) (e + 0x108);
	z = (*(float*) (e + 0x10c) - 2.0) * *(float*) (e + 0x114);
	if (job == 14) {
		x = m * 1.4f;
	}
	else {
		x = m * 0.9f;
	}
	gm_GetLawEntry(0x1c, &info);
	if (x < 1.0f && info.value == 0) {
		if (!(z > y)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(x > 1.0) || info.value != 1 || !(w > y)) {
		return 0;
	}
	*out = 0;
	return info.value;
}
