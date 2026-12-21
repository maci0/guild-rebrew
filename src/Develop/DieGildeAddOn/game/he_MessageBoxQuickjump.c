/* clang-format off */
#include <string.h>
/* clang-format on */

/* SIZE 0xf8 */
struct msg {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int id;
	int arg;
	char pad10[0x26];
	unsigned char code;
	char pad37[0x21];
	int value;
	int x;
	int y;
	char pad64[4];
	char name[0x30];
	char pad98[4];
	unsigned char flags;
	char pad9d[0x5b];
};

/* clang-format off */
#include "Develop/Units/Error/error_message.h"
/* clang-format on */
int cm_SendRawEntityPacket(struct msg*, int, char*);

/* ADDRESS: GOLDDETL 0x0052c500 */
/* ADDRESS: GOLDDE 0x0053dee0 */
int he_MessageBoxQuickjump(
	int id,
	int arg,
	char* text1,
	unsigned char flags,
	int value,
	int x,
	int y,
	char* name,
	char* text2
)
{
	struct msg m;
	char text[0x1fa0];
	int len;

	memset(&m, 0, sizeof(m));
	m.kind = 0x11;
	m.id = id;
	m.arg = arg;
	m.code = 9;
	if (name != 0) {
		if (strlen(name) + 1 > 0x30) {
			ReportClientMessage("he_MessageBoxQuickjump(): contactname is too long!");
		}
		else {
			strcpy(m.name, name);
		}
	}
	m.value = value;
	m.x = x;
	m.flags = flags | 2;
	m.y = y;
	strcpy(text, text1);
	len = strlen(text1) + 1;
	if (text2 != 0 && *text2 != 0) {
		memcpy(text + len, text2, strlen(text2) + 1);
		m.flags |= 0x10;
		return cm_SendRawEntityPacket(&m, len + strlen(text2) + 1, text);
	}
	return cm_SendRawEntityPacket(&m, len, text1);
}
