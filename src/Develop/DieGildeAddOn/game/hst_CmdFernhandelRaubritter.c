/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/he_message_header.h"
/* clang-format on */
extern char* gm_CityEntity;

int atoi(const char* s);
void cm_SendCopyEntityData(char* msg);

/* ADDRESS: GOLD 0x004b17c0 */
/* ADDRESS: GOLDTL 0x004b1900 */
/* ADDRESS: GOLDDETL 0x0049fc20 */
/* ADDRESS: GOLDDE 0x004b17c0 */
int hst_CmdFernhandelRaubritter(int unused1, int unused2, char* s)
{
	char msg[0xf8];
	char c;
	int n;

	if (s[0] != '-') {
		return 0;
	}
	if (strlen(s + 1) < 2) {
		return 0;
	}
	c = s[1];
	if (c != 'N' && c != 'S' && c != 'O' && c != 'W' && c != 'A') {
		return 0;
	}
	n = atoi(s + 1);
	if (n > 0) {
		memset(msg, 0, sizeof(msg));
		msg[4] = 0x51;
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (gm_CityEntity + 4);
		msg[0x58] = n;
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
		msg[0x36] = 0x12;
		msg[0x59] = c;
		cm_SendCopyEntityData(msg);
	}
	return 1;
}
