#include <math.h>
#include <string.h>
#include "Develop/DieGildeAddOn/game/game_timestamp.h"


typedef struct {
	char pad0[0x164];
	unsigned char stat;
	char pad1[0x174 - 0x165];
	int day;
	char pad2[0x21c - 0x178];
} Ent;

extern unsigned char g_slot_table[];
#define ACTION_ENTITIES ((Ent*)g_slot_table)
#define ACTION_CLOCK (*(pos14_7f4c00*)0x770ae0)

int gm_GetOppositeStatIndex(int stat);
int gm_MapEntityStatRange(int stat);
float gm_GetEntitySkill(Ent* e, int k);
int gm_CompareGameTime(GAME_TIMESTAMP* a, GAME_TIMESTAMP* b);
int gm_GetElapsedMinutes(GAME_TIMESTAMP* a, GAME_TIMESTAMP* b);
void gm_AddTime(GAME_TIMESTAMP* t, int a, int b, int c);

/* Inferred name; native Gold action completion fraction and timestamp. */
/* ADDRESS: GOLD 0x00504510 */
float gm_EstimateActionCompletion(int idx, GAME_TIMESTAMP* out)
{
	extern unsigned char g_entity_type_bytes[];
	int r;
	int k;
	int n;
	int d;
	int h;
	float v;
	float num;

	r = gm_GetOppositeStatIndex(g_entity_type_bytes[idx * 540]);
	if (r == 0 || r >= 6) {
		return 0.0f;
	}
	k = gm_MapEntityStatRange(g_entity_type_bytes[idx * 540]);
	if (k == 0xb) {
		v = gm_GetEntitySkill((Ent*) (g_slot_table + idx * 540), 2);
	}
	else if (k == 0xc) {
		v = gm_GetEntitySkill((Ent*) (g_slot_table + idx * 540), 3);
	}
	else if (k == 0xa) {
		v = gm_GetEntitySkill((Ent*) (g_slot_table + idx * 540), 3);
	}
	else if (k == 8) {
		v = gm_GetEntitySkill((Ent*) (g_slot_table + idx * 540), 0);
	}
	else if (k == 9) {
		v = gm_GetEntitySkill((Ent*) (g_slot_table + idx * 540), 4);
	}
	else {
		v = gm_GetEntitySkill((Ent*) (g_slot_table + idx * 540), 1);
	}
	if (!(v > 0.25f)) {
		v = 0.25f;
	}
	num = (float) r * 16.0f + 72.0f;
	r = (num / (v + 1.0f));
	{
		GAME_TIMESTAMP a;
		GAME_TIMESTAMP b;
		GAME_TIMESTAMP z;
		memset(&a, 0, sizeof(a));
		memset(&b, 0, sizeof(b));
		memset(&z, 0, sizeof(z));

		a.unit_0 = ((double) r * 0.041666666666666664);
		a.hour = (int) fmod(r, 24.0);
		if ((float) a.hour > 21.0f) {
			a.unit_0++;
			a.hour = (int) ((float) a.hour - 21.0f + 7.0f);
		}
		else if ((float) a.hour < 7.0f) {
			a.hour += 6;
		}
		d = ((Ent*) 0x770b80)[idx].day;
		h = ACTION_CLOCK.b;
		b.unit_0 = d;
		b.hour = h;
		if (gm_CompareGameTime(&b, &a) < 0) {
			r = gm_GetElapsedMinutes(&z, &b);
			return (float) r / (n = gm_GetElapsedMinutes(&z, &a),
								gm_AddTime(&a, ACTION_CLOCK.a * 24 + (unsigned short) h, 0, 0),
								gm_AddTime(&a, -(unsigned short) h - d * 24, 0, 0),
								*out = a,
								(float) n);
		}
	}
	return 1.0f;
}
