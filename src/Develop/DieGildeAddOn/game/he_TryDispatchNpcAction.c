/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

/* SIZE 0x21c */
struct house {
	unsigned short id;
	unsigned char type;
	char pad3;
	int handle;
	char pad8[0x168];
	char* who;
	char pad174[0x7c];
	int flag;
	char pad1f4[0x28];
};

/* SIZE 0x8 */
typedef struct F8 {
	int mask;
	int b;
} F8;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
/* clang-format on */
/* clang-format off */
extern unsigned short gm_GameTimeHour;
extern unsigned char* lpGebaeudeINST;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

unsigned int gm_FindEntityCandidatesInRange(
	unsigned short* actor,
	unsigned int requestedCount,
	unsigned int* queryFlags,
	float minimumScore,
	float maximumScore,
	unsigned short* outIds
);
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
double gm_RandomFloat01(void);

void cm_RequestChangeBits(int, int, int, int, int);
unsigned short gm_RandomMod(int);
int cm_RequestSpawnBuildingCharacter(int, int, int);

#include "Develop/DieGildeAddOn/game/hourly_weather.h"
/* ADDRESS: GOLDDETL 0x0053fac0 */
/* ADDRESS: GOLDDE 0x00551440 */
int he_TryDispatchNpcAction(char* s, int n, int m)
{
	int tgt;
	int flt[2];
	int x;
	struct house* h;
	int idx;
	F8 f;

	tgt = -1;
	flt[0] = 0x20a0;
	flt[1] = 0x402c20;
	if (n + (gm_HourlyWeatherSlots.snow_effect != 0) + (gm_HourlyWeatherSlots.rain_effect != 0 ? 2 : 0) * 2 >= 10) {
		goto fail;
	}
	if (s[9] != 0) {
		goto fail;
	}
	if (gm_GameTimeHour < 11) {
		goto fail;
	}
	if ((float) (n - m) / (n + 1) < 0.66f) {
		flt[0] = 0x402c20;
		flt[1] = 0x20a0;
	}
	if (gm_FindEntityCandidatesInRange(
			&((struct house*) gm_EntitySlotTable)[gm_LocalPlayerSlot],
			1,
			&flt[0],
			0.0f,
			100.0f,
			(unsigned short*) &x
		) == 0 &&
		gm_FindEntityCandidatesInRange(
			&((struct house*) gm_EntitySlotTable)[gm_LocalPlayerSlot],
			1,
			&flt[1],
			0.0f,
			100.0f,
			(unsigned short*) &x
		) == 0) {
		goto fail;
	}
	f.mask = 0xa7f4c3a0;
	h = &((struct house*) gm_EntitySlotTable)[(unsigned short) x];
	f.b = 1;
	if (h->who != 0) {
		tgt = *(int*) (h->who + 1);
	}
	else {
		if (((int (*)(struct house*, int, F8, int, float, int*)) ai_FindEntityInFavorRange)(
				&((struct house*) gm_EntitySlotTable)[gm_LocalPlayerSlot],
				0,
				f,
				0,
				100.0f,
				&tgt
			) == 0) {
			goto fail;
		}
	}
	if (!(gm_RandomFloat01() > n * 0.1f)) {
		goto fail;
	}
	gm_ResolveEntityById((void**) (&n), 0, 0, tgt);
	if (n != 0) {
		idx = (n - (*(int*) &lpGebaeudeINST)) / 0xa9;
		cm_RequestChangeBits(h->handle, 0x1c8, 4, 0x40000000, 0);
		*(int*) s = h->handle;
		*(int*) (s + 4) = tgt;
		s[8] = 1;
		s[9] = 9;
		if (h->flag != 0) {
			s[9] = 0x29;
		}
		s[0xa] = ai_SmallCellSearchSteps[gm_RandomMod(0x10)];
		s[0xb] = idx;
		s[0xc] = -1;
		return cm_RequestSpawnBuildingCharacter(h->handle, tgt, -1);
	}
fail:
	return -1;
}
