#include "Develop/DieGildeAddOn/game/game_timestamp.h"

#include <math.h>
#include <string.h>
extern pos14_7f4c00 gm_CurrentYear;

typedef struct {
	char pad0[0x164];
	unsigned char stat;
	char pad1[0x174 - 0x165];
	int day;
	char pad2[0x21c - 0x178];
} Ent;

extern unsigned char g_slot_table[];
#define ACTION_ENTITIES ((Ent*) g_slot_table)
#define ACTION_CLOCK (gm_CurrentYear)

int gm_GetOppositeStatIndex(int stat);
int gm_MapEntityStatRange(int stat);
float gm_GetEntitySkill(Ent* e, int k);
int gm_CompareGameTime(GAME_TIMESTAMP* first_time, GAME_TIMESTAMP* second_time);
int gm_GetElapsedMinutes(GAME_TIMESTAMP* a, GAME_TIMESTAMP* b);
void gm_AddTime(GAME_TIMESTAMP* t, int a, int b, int c);

extern pos14_7f4c00 gm_CurrentYear;
/* Inferred name; native Gold action completion fraction and timestamp. */
/* ADDRESS: GOLD 0x00504510 */
/* ADDRESS: GOLDDE 0x00504510 */
float gm_CalcActionCompletionTime(int idx, GAME_TIMESTAMP* out)
{
	int r;
	int k;
	int d;
	int h;
	int eb;
	float v;
	float num;

	r = gm_GetOppositeStatIndex(ACTION_ENTITIES[idx].stat);
	if (r == 0 || r >= 6) {
		return 0.0f;
	}
	k = gm_MapEntityStatRange(ACTION_ENTITIES[idx].stat);
	if (k == 0xb) {
		v = gm_GetEntitySkill(&ACTION_ENTITIES[idx], 2);
	}
	else if (k == 0xc) {
		v = gm_GetEntitySkill(&ACTION_ENTITIES[idx], 3);
	}
	else if (k == 0xa) {
		v = gm_GetEntitySkill(&ACTION_ENTITIES[idx], 3);
	}
	else if (k == 8) {
		v = gm_GetEntitySkill(&ACTION_ENTITIES[idx], 0);
	}
	else if (k == 9) {
		v = gm_GetEntitySkill(&ACTION_ENTITIES[idx], 4);
	}
	else {
		v = gm_GetEntitySkill(&ACTION_ENTITIES[idx], 1);
	}
	if (!(v > 0.25f)) {
		v = 0.25f;
	}
	num = (float) r * 16.0f + 72.0f;
	k = (num / (v + 1.0f));
	{
		GAME_TIMESTAMP a;
		GAME_TIMESTAMP b;
		GAME_TIMESTAMP z;
		memset(&a, 0, sizeof(a));
		memset(&b, 0, sizeof(b));
		memset(&z, 0, sizeof(z));

		a.unit_0 = ((double) k * 0.041666666666666664);
		a.hour = (int) fmod(k, 24.0);
		if ((float) a.hour > 21.0f) {
			a.unit_0++;
			a.hour = (int) ((float) a.hour - 21.0f + 7.0f);
		}
		else if ((float) a.hour < 7.0f) {
			a.hour += 6;
		}
		d = ACTION_ENTITIES[idx].day;
		h = gm_CurrentYear.b;
		b.unit_0 = d;
		b.hour = h;
		if (gm_CompareGameTime(&b, &a) < 0) {
			eb = gm_GetElapsedMinutes(&z, &b);
			k = gm_GetElapsedMinutes(&z, &a);
			num = (float) k;
			v = (float) eb / num;
			gm_AddTime(&a, gm_CurrentYear.a * 24 + (unsigned short) h, 0, 0);
			gm_AddTime(&a, -(unsigned short) h - d * 24, 0, 0);
			*out = a;
			return v;
		}
	}
	return 1.0f;
}
