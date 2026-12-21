/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>
/* clang-format on */

/* SIZE 0x10 */
typedef struct {
	short x0;
	unsigned char b2;
	char pad3;
	int f4;
	int f8;
	int fc;
} Info;

extern char str_Z_s_N[];

void io_FormatTextBuffer(void*, int, ...);
int d2_ShowPrivilegMessage(void*, int, int);

/* ADDRESS: GOLDTL 0x004f7e70 */
/* ADDRESS: GOLDDETL 0x004e3c50 */
/* ADDRESS: GOLDDE 0x004f5a80 */
int gm_HandleOfficeIncomePrivilege(unsigned char* entity, int* context)
{
	Info info;
	char buf[0x400];
	int base;

	if (*context != 3 && *context != 1) {
		return 1;
	}
	if (entity[0x166] == 0 && entity[0x169] == 0 && (*(int*) (entity + 0x1cc) & 0xe00) == 0) {
		return 1;
	}
	if (*context == 3 && entity[2] == 6) {
		amt_ProcessPrivilegeIncome(*(short*) entity, 0, &info);
		memset(buf, 0, sizeof(buf));
		base = (entity[9] != 0 ? 0x28 : 0) + 0x253;
		io_FormatTextBuffer(buf, (int) str_Z_s_N, 0x1d96);
		if (entity[0x166] != 0) {
			io_FormatTextBuffer(buf + strlen(buf), 0x1d97, entity[0x166] + base, info.f4);
		}
		if (entity[0x169] != 0) {
			io_FormatTextBuffer(buf + strlen(buf), 0x1d97, entity[0x169] + base, info.f8);
		}
		if (info.b2 != 0) {
			io_FormatTextBuffer(buf + strlen(buf), 0x1d97, info.b2 + base, info.fc);
		}
		d2_ShowPrivilegMessage(buf, 1, 0x657c7);
	}
	else if (*context == 1 && entity[2] == 6) {
		io_FormatTextBuffer((char*) context + 0x14, (int) "%s", 0x1d96);
	}
	return 2;
}
