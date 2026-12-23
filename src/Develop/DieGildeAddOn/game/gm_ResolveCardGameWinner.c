/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x004a82b0 */
/* ADDRESS: GOLDDETL 0x00496600 */
/* ADDRESS: GOLDDE 0x004a8190 */
short gm_ResolveCardGameWinner(void)
{
	short result;
	int a[3];
	int b[3];
	int res[3] = {0};
	int flag[3] = {0};
	int c[3];
	int d[3];
	char* tbl;
	int r0;
	int r1;
	int r2;
	int i;
	int x;
	int y;

	tbl = gm_CardGameState;
	for (i = 0; i < 3; i++) {
		if (*(int*) (tbl + i * 0x34 + 0x2c) < 0) {
			res[i] = gm_EvaluateCardHand(i, &a[i], &c[i], &b[i], &d[i]);
			*(int*) (tbl + i * 0x34 + 0x34) = res[i];
			tbl = gm_CardGameState;
		}
		else {
			flag[i] = 1;
		}
	}
	r0 = res[0];
	r1 = res[1];
	r2 = res[2];
	if (flag[0] != 0) {
		i = 1;
	}
	else if (flag[1] != 0) {
		i = 0;
	}
	else if (r0 == 0) {
		if (r1 == 0) {
			i = gm_GetHighestCard((int*) (tbl + 0x40), 0) >= gm_GetHighestCard((int*) (tbl + 0xc), 0);
		}
		else {
			i = 1;
		}
	}
	else {
		if (r1 == 0) {
			i = 0;
		}
		else if (r1 < r0) {
			i = 0;
		}
		else if (r1 > r0) {
			i = 1;
		}
		else {
			switch (r0) {
			case 1:
				if (a[0] > a[1]) {
					i = 0;
				}
				else if (a[1] <= a[0]) {
					i = b[0] <= b[1];
				}
				else {
					i = 1;
				}
				break;
			case 2:
				/* NOLINTBEGIN(bugprone-branch-clone): native tests each pair in turn. */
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
				else {
					i = b[0] <= b[1];
				}
				/* NOLINTEND(bugprone-branch-clone) */
				break;
			case 3:
			case 5:
			case 7:
				i = a[0] <= a[1];
				break;
			case 4:
				i = gm_GetHighestCard((int*) (tbl + 0xc), 0) <= gm_GetHighestCard((int*) (tbl + 0x40), 0);
				break;
			case 6:
			case 8:
				i = b[0] <= b[1];
				break;
			}
		}
	}
	if (flag[2] != 0) {
		*(int*) (tbl + 0xbc) = res[i];
		{
			result = i;
			return result;
		}
	}
	if (res[i] == 0 && r2 == 0) {
		x = gm_GetHighestCard((int*) (tbl + i * 0x34 + 0xc), 0);
		y = gm_GetHighestCard((int*) (tbl + 0x40), 0);
		if (x <= y) {
			i = 1;
		}
		{
			result = i;
			goto done;
		}
	}
	if (res[i] == 0) {
		*(int*) (tbl + 0xbc) = r2;
		{
			result = 2;
			goto done;
		}
	}
	if (r2 != 0 && r2 >= res[i]) {
		if (r2 > res[i]) {
			*(int*) (tbl + 0xbc) = r2;
			{
				result = 2;
				goto done;
			}
		}
		if (r2 == res[i]) {
			switch (res[i]) {
			case 1:
				if (a[2] < a[i]) {
					*(int*) (tbl + 0xbc) = res[i];
					{
						result = i;
						goto done;
					}
				}
				else if (a[2] > a[i]) {
					*(int*) (tbl + 0xbc) = r2;
					{
						result = 2;
						goto done;
					}
				}
				else {
					if (b[i] > b[2]) {
						*(int*) (tbl + 0xbc) = res[i];
						{
							result = i;
							goto done;
						}
					}
					else {
						*(int*) (tbl + 0xbc) = r2;
						{
							result = 2;
							goto done;
						}
					}
				}
			case 2:
				if (a[2] < a[i]) {
					*(int*) (tbl + 0xbc) = res[i];
					{
						result = i;
						goto done;
					}
				}
				else if (a[2] > a[i]) {
					*(int*) (tbl + 0xbc) = r2;
					{
						result = 2;
						goto done;
					}
				}
				else if (c[2] < c[i]) {
					*(int*) (tbl + 0xbc) = res[i];
					{
						result = i;
						goto done;
					}
				}
				else if (c[2] > c[i]) {
					*(int*) (tbl + 0xbc) = r2;
					{
						result = 2;
						goto done;
					}
				}
				else if (b[i] <= b[2]) {
					*(int*) (tbl + 0xbc) = r2;
					{
						result = 2;
						goto done;
					}
				}
				else {
					*(int*) (tbl + 0xbc) = res[i];
					{
						result = i;
						goto done;
					}
				}
			case 3:
			case 5:
			case 7:
				if (a[i] <= a[2]) {
					*(int*) (tbl + 0xbc) = r2;
					{
						result = 2;
						goto done;
					}
				}
				*(int*) (tbl + 0xbc) = res[i];
				{
					result = i;
					goto done;
				}
			case 4:
				x = gm_GetHighestCard((int*) (tbl + i * 0x34 + 0xc), 0);
				y = gm_GetHighestCard((int*) (tbl + 0x74), 0);
				if (x <= y) {
					i = 2;
				}
				*(int*) (tbl + 0xbc) = res[i];
				{
					result = i;
					goto done;
				}
			case 6:
			case 8:
				if (b[i] <= b[2]) {
					*(int*) (tbl + 0xbc) = r2;
					{
						result = 2;
						goto done;
					}
				}
				*(int*) (tbl + 0xbc) = res[i];
				{
					result = i;
					goto done;
				}
			}
			{
				result = i;
				goto done;
			}
		}
		*(int*) (tbl + 0xbc) = r2;
		{
			result = 2;
			goto done;
		}
	}
	*(int*) (tbl + 0xbc) = res[i];
	{
		result = i;
		goto done;
	}
done:
	return result;
}
