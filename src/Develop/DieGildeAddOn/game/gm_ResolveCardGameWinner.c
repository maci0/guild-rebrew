/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x004a82b0 */
/* ADDRESS: GOLDDETL 0x00496600 */
/* ADDRESS: GOLDDE 0x004a8190 */
/* ADDRESS: GOLD 0x004a8190 */
short gm_ResolveCardGameWinner(void)
{
	short result;
	int a[3];
	int b[3];
	int r0;
	int res[3] = {0};
	int flag[3] = {0};
	int c[3];
	int d[3];
	char* tbl;
	int i;
	int x;
	int y;

	r0 = res[0];
	for (i = 0; i < 3; i++) {
		if (*(int*) (gm_CardGameState + i * 0x34 + 0x2c) < 0) {
			tbl = gm_CardGameState;
			*(int*) (tbl + i * 0x34 + 0x34) = res[i] = gm_EvaluateCardHand(i, &a[i], &c[i], &b[i], &d[i]);
			r0 = res[0];
		}
		else {
			flag[i] = 1;
		}
	}
	tbl = gm_CardGameState;
	/* NOLINTBEGIN(bugprone-branch-clone): the native comparison chain has these branches. */
	if (flag[0] != 0) {
		i = 1;
	}
	else if (flag[1] != 0) {
		i = 0;
	}
	else if (r0 == 0 && res[1] == 0) {
		if (gm_GetHighestCard((int*) (tbl + 0xc), 0) > gm_GetHighestCard((int*) (tbl + 0x40), 0)) {
			i = 0;
		}
		else {
			i = 1;
		}
	}
	else if (r0 == 0) {
		i = 1;
	}
	else if (res[1] == 0) {
		i = 0;
	}
	else if (r0 > res[1]) {
		i = 0;
	}
	else if (res[1] > r0) {
		i = 1;
	}
	else {
		switch (r0) {
		case 1:
			if (a[0] > a[1]) {
				i = 0;
			}
			else if (a[1] > a[0]) {
				i = 1;
			}
			else if (b[0] > b[1]) {
				i = 0;
			}
			else {
				i = 1;
			}
			break;
		case 2:
			if (a[0] > a[1]) {
				i = 0;
			}
			else if (a[1] > a[0]) {
				i = 1;
			}
			else if (c[0] > c[1]) {
				i = 0;
			}
			else if (c[1] > c[0]) {
				i = 1;
			}
			else if (b[0] > b[1]) {
				i = 0;
			}
			else {
				i = 1;
			}
			break;
		case 3:
			if (a[0] > a[1]) {
				i = 0;
			}
			else {
				i = 1;
			}
			break;
		case 4:
			if (gm_GetHighestCard((int*) (tbl + 0xc), 0) > gm_GetHighestCard((int*) (tbl + 0x40), 0)) {
				i = 0;
			}
			else {
				i = 1;
			}
			break;
		case 5:
			if (a[0] > a[1]) {
				i = 0;
			}
			else {
				i = 1;
			}
			break;
		case 6:
			if (b[0] > b[1]) {
				i = 0;
			}
			else {
				i = 1;
			}
			break;
		case 7:
			if (a[0] > a[1]) {
				i = 0;
			}
			else {
				i = 1;
			}
			break;
		case 8:
			if (b[0] > b[1]) {
				i = 0;
			}
			else {
				i = 1;
			}
			break;
		}
	}
	/* NOLINTEND(bugprone-branch-clone) */
	if (flag[2] != 0) {
		*(int*) (tbl + 0xbc) = res[i];
		result = i;
		goto done;
	}
	if (res[i] == 0 && res[2] == 0) {
		x = gm_GetHighestCard((int*) (tbl + i * 0x34 + 0xc), 0);
		y = gm_GetHighestCard((int*) (tbl + 0x40), 0);
		if (x <= y) {
			i = 1;
		}
		result = i;
		goto done;
	}
	if (res[i] == 0) {
		*(int*) (tbl + 0xbc) = res[2];
		result = 2;
		goto done;
	}
	if (res[2] == 0) {
		*(int*) (tbl + 0xbc) = res[i];
		result = i;
		goto done;
	}
	if (res[i] > res[2]) {
		*(int*) (tbl + 0xbc) = res[i];
		result = i;
		goto done;
	}
	if (res[2] > res[i]) {
		*(int*) (tbl + 0xbc) = res[2];
		result = 2;
		goto done;
	}
	switch (res[i]) {
	case 1:
		if (a[i] > a[2]) {
			*(int*) (tbl + 0xbc) = res[i];
			result = i;
			goto done;
		}
		if (a[2] > a[i]) {
			*(int*) (tbl + 0xbc) = res[2];
			result = 2;
			goto done;
		}
		if (b[i] > b[2]) {
			*(int*) (tbl + 0xbc) = res[i];
			result = i;
			goto done;
		}
		*(int*) (tbl + 0xbc) = res[2];
		result = 2;
		goto done;
	case 2:
		if (a[i] > a[2]) {
			*(int*) (tbl + 0xbc) = res[i];
			result = i;
			goto done;
		}
		if (a[2] > a[i]) {
			*(int*) (tbl + 0xbc) = res[2];
			result = 2;
			goto done;
		}
		if (c[i] > c[2]) {
			*(int*) (tbl + 0xbc) = res[i];
			result = i;
			goto done;
		}
		if (c[2] > c[i]) {
			*(int*) (tbl + 0xbc) = res[2];
			result = 2;
			goto done;
		}
		if (b[i] > b[2]) {
			*(int*) (tbl + 0xbc) = res[i];
			result = i;
			goto done;
		}
		*(int*) (tbl + 0xbc) = res[2];
		result = 2;
		goto done;
	case 3:
		if (a[i] > a[2]) {
			*(int*) (tbl + 0xbc) = res[i];
			result = i;
			goto done;
		}
		*(int*) (tbl + 0xbc) = res[2];
		result = 2;
		goto done;
	case 4:
		x = gm_GetHighestCard((int*) (tbl + i * 0x34 + 0xc), 0);
		y = gm_GetHighestCard((int*) (tbl + 0x74), 0);
		if (x <= y) {
			i = 2;
		}
		*(int*) (tbl + 0xbc) = res[i];
		result = i;
		goto done;
	case 5:
		if (a[i] > a[2]) {
			*(int*) (tbl + 0xbc) = res[i];
			result = i;
			goto done;
		}
		*(int*) (tbl + 0xbc) = res[2];
		result = 2;
		goto done;
	case 6:
		if (b[i] > b[2]) {
			*(int*) (tbl + 0xbc) = res[i];
			result = i;
			goto done;
		}
		*(int*) (tbl + 0xbc) = res[2];
		result = 2;
		goto done;
	case 7:
		if (a[i] > a[2]) {
			*(int*) (tbl + 0xbc) = res[i];
			result = i;
			goto done;
		}
		*(int*) (tbl + 0xbc) = res[2];
		result = 2;
		goto done;
	case 8:
		if (b[i] > b[2]) {
			*(int*) (tbl + 0xbc) = res[i];
			result = i;
			goto done;
		}
		*(int*) (tbl + 0xbc) = res[2];
		result = 2;
		goto done;
	}
	result = i;
done:
	return result;
}
