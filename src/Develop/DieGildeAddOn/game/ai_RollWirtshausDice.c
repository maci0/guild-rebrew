#include "Develop/DieGildeAddOn/game/game_data.h"
extern unsigned short gm_RandomMod(int);
extern float gm_RandomFloat01(void);
/* Cumulated probability of the six faces for each skill tier. */
const float ai_DiceFaceProbabilities[5][6] = {
	{0.2f, 0.3787f, 0.5444f, 0.711f, 0.8999f, 1.0f},
	{0.19f, 0.3565f, 0.5222f, 0.6898f, 0.8666f, 1.0f},
	{0.1678f, 0.3343f, 0.5f, 0.6676f, 0.8444f, 1.0f},
	{0.1456f, 0.311f, 0.4888f, 0.6442f, 0.8222f, 1.0f},
	{0.1234f, 0.2998f, 0.4666f, 0.622f, 0.8111f, 1.0f},
};

/* ADDRESS: GOLDTL 0x004929e0 */
/* ADDRESS: GOLDDETL 0x00481890 */
/* ADDRESS: GOLDDE 0x00493420 */
void ai_RollWirtshausDice(char* gameContext, char* playerEntity, int initialRoll)
{
	unsigned char* dice;
	unsigned char* diceCount;
	char* entity;
	float* tab;
	float* p;
	unsigned char skillTier;
	int mode;
	int i;
	int n0;
	int n1;
	int n2;
	int tier;
	int sum;
	int off;
	int val;
	float skill;

	if (playerEntity == *(char**) (gameContext + 0xc)) {
		dice = (unsigned char*) (gameContext + 0x18);
		diceCount = (unsigned char*) (gameContext + 0x10);
	}
	else if (playerEntity == *(char**) (gameContext + 0x30)) {
		dice = (unsigned char*) (gameContext + 0x3c);
		diceCount = (unsigned char*) (gameContext + 0x34);
	}
	else {
		{
			char* playerEntity;
			dice = (unsigned char*) *(volatile char**) &playerEntity;
		}
		{
			char* playerEntity;
			diceCount = (unsigned char*) *(volatile char**) &playerEntity;
		}
	}
	entity = playerEntity;
	skill = gm_GetEntitySkill(entity, 2);
	skillTier = ((int) (skill * 100.0f) / 20);
	if (skillTier >= 4) {
		skillTier = 4;
	}
	if (initialRoll != 0) {
		float r1;
		mode = gm_RandomMod(3);
		*diceCount = 3;
		if (skill > 0.8888f) {
			tier = (gm_RandomMod(0x10) == 0) ? 3 : 2;
		}
		else if (skill > 0.5555f) {
			tier = (gm_RandomMod(0x10) == 0) ? 2 : 1;
		}
		else if (skill > 0.3333f) {
			tier = (gm_RandomMod(4) == 0) ? 1 : 0;
		}
		else {
			tier = (gm_RandomMod(8) == 0) ? 1 : 0;
		}
		r1 = gm_RandomFloat01();
		for (i = 0; i < 6; i++) {
			if (r1 <= ai_DiceFaceProbabilities[skillTier][i]) {
				n0 = i + 1;
				break;
			}
		}
		r1 = gm_RandomFloat01();
		for (i = 0; i < 6; i++) {
			if (r1 <= ai_DiceFaceProbabilities[skillTier][i]) {
				n1 = i + 1;
				break;
			}
		}
		r1 = gm_RandomFloat01();
		for (i = 0; i < 6; i++) {
			if (r1 <= ai_DiceFaceProbabilities[skillTier][i]) {
				n2 = i + 1;
				break;
			}
		}
		dice[0] = n0;
		dice[1] = n1;
		dice[2] = n2;
		if (n0 == n1 && n0 == n2) {
			return;
		}
		if (tier == 0) {
			return;
		}
		if (mode == 0) {
			i = 0;
			while (i < 3 && tier != 0) {
				dice[i] = dice[i] + 1 > 6 ? 6 : dice[i] + 1;
				i++;
				tier--;
			}
		}
		else if (mode == 1) {
			int minIdx;
			val = 6;
			minIdx = -1;
			for (i = 0; i < 3; i++) {
				if (val > dice[i]) {
					minIdx = i;
					val = dice[i];
				}
			}
			if (minIdx <= -1) {
				return;
			}
			dice[minIdx] = dice[minIdx] + tier > 6 ? 6 : dice[minIdx] + tier;
		}
		else {
			int idx = gm_RandomMod(3);
			dice[idx] = dice[idx] + tier > 6 ? 6 : dice[idx] + tier;
		}
	}
	else {
		float r2;
		int die;
		skill = gm_GetEntitySkill(entity, 0);
		r2 = gm_RandomFloat01();
		i = 0;
		sum = 0;
		val = *diceCount;
		while (i < val) {
			sum += dice[i];
			i++;
		}
		if (skill > 0.66) {
			if (sum > 12) {
				off = -1;
			}
			else if (sum < 6) {
				off = 1;
			}
			else {
				off = gm_RandomMod(3) - 1;
			}
		}
		else if (skill > 0.44) {
			if (sum > 13) {
				off = -1;
			}
			else if (sum < 5) {
				off = 1;
			}
			else {
				off = gm_RandomMod(3) - 1;
			}
		}
		else {
			if (sum > 14) {
				off = -1;
			}
			else if (sum < 4) {
				off = 1;
			}
			else {
				off = gm_RandomMod(3) - 1;
			}
		}
		tab = ai_DiceFaceProbabilities[skillTier];
		for (i = 0, p = tab; i < 6; i++, p++) {
			if (r2 <= *p) {
				val = off + i + 1;
				if (6 <= val) {
					goto clamp_hi;
				}
				if (val > 1) {
					if (val < 6) {
						goto clamp_store;
					}
				clamp_hi:
					val = 6;
				}
				else {
					val = 1;
				}
			clamp_store:
				die = val;
				break;
			}
		}
		dice[*diceCount] = die;
		*diceCount = *diceCount + 1;
	}
}
