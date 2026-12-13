#include "Develop/DieGildeAddOn/game/game_data.h"
extern unsigned short gm_RandomMod(int);
extern float gm_RandomFloat01(void);

/* ADDRESS: GOLDTL 0x004929e0 */
/* ADDRESS: GOLDDE 0x00481890 */
void ai_RollWirtshausDice(char* gameContext, char* playerEntity, int initialRoll)
{
	unsigned char* dice;
	unsigned char* diceCount;
	unsigned char skillTier;
	int off;
	float* tab;
	float* p;
	int mode;
	int i;
	int tier;
	int n0;
	int n1;
	int n2;
	int sum;
	int val;
	float skill;
	float r1;
	float r2;

	if (playerEntity == *(char**) (gameContext + 0xc)) {
		dice = (unsigned char*) (gameContext + 0x18);
		diceCount = (unsigned char*) (gameContext + 0x10);
	}
	else if (playerEntity == *(char**) (gameContext + 0x30)) {
		dice = (unsigned char*) (gameContext + 0x3c);
		diceCount = (unsigned char*) (gameContext + 0x34);
	}
	else {
		dice = *(unsigned char* volatile*) &playerEntity;
		diceCount = *(unsigned char* volatile*) &playerEntity;
	}
	skill = gm_GetEntitySkill(playerEntity, 2);
	skillTier = ((int) (skill * 100.0f) / 20);
	if (skillTier >= 4) {
		skillTier = 4;
	}
	if (initialRoll != 0) {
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
		i = 0;
		tab = (float*) 0x6641e8 + skillTier;
		p = tab;
		do {
			i++;
			if (r1 <= *p) {
				n0 = i;
				break;
			}
			p++;
		} while (i < 6);
		r1 = gm_RandomFloat01();
		i = 0;
		p = tab;
		while (i < 6) {
			if (r1 <= *p) {
				n1 = i + 1;
				break;
			}
			i++;
			p++;
		}
		r1 = gm_RandomFloat01();
		i = 0;
		p = tab;
		while (i < 6) {
			if (r1 <= *p) {
				n2 = i + 1;
				break;
			}
			i++;
			p++;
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
			for (i = 0; i < 3 && tier != 0; i++, tier--) {
				dice[i] = (dice[i] + 1 > 6) ? 6 : dice[i] + 1;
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
			dice[minIdx] = (dice[minIdx] + tier > 6) ? 6 : dice[minIdx] + tier;
		}
		else {
			int idx = gm_RandomMod(3);
			dice[idx] = (dice[idx] + tier > 6) ? 6 : dice[idx] + tier;
		}
	}
	else {
		unsigned char die;
		skill = gm_GetEntitySkill(playerEntity, 0);
		r2 = gm_RandomFloat01();
		for (i = 0, sum = 0; i < *diceCount; i++) {
			sum += dice[i];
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
		i = 0;
		tab = (float*) 0x6641e8 + skillTier;
		p = tab;
		while (i < 6) {
			if (r2 <= *p) {
				val = off + i + 1;
				if (val >= 6) {
					val = 6;
				}
				if (val <= 1) {
					val = 1;
				}
				die = val;
				break;
			}
			i++;
			p++;
		}
		dice[*diceCount] = die;
		*diceCount = *diceCount + 1;
	}
}
