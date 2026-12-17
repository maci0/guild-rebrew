/* clang-format off */
#include <string.h>
/* clang-format on */

typedef struct Val {
	int x0;
	int x4;
	int x8;
	int xc;
} Val;
/* SIZE 0x10 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int hst_DueEventEndOffset;
/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;
extern char* gm_CityEntity;

int hst_ParseDate(int key, int flags, int* out, char* text);
void cm_SendCopyEntityData(char* msg);

/* ADDRESS: GOLD 0x004b1a20 */
/* ADDRESS: GOLDTL 0x004b1b60 */
/* ADDRESS: GOLDDETL 0x0049fe80 */
int hst_TriggerDueEvent(void)
{
	char msg[0xf8];
	char key[0x10];
	Val v;
	char buf[0x10];
	int pos;

	pos = hst_DueEventReadOffset;
	if (hst_DueEventStartOffset <= -1 &&
		(hst_DueEventReadOffset < hst_DueEventStartOffset || hst_DueEventReadOffset >= hst_DueEventEndOffset)) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(key);
		p = key;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
		/* clang-format off */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L1
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L1:
			add ecx, ebx
			rep stosb
		}
		/* clang-format on */
	}
	{
		int len;
		char* p;

		len = strlen(hst_EventHistoryFlags);
		p = key;
		/* block-copy prelude, see archived docs/codegen-walls.md section 6b */
		/* clang-format off */
		__asm {
			mov edi, p
			mov esi, offset hst_EventHistoryFlags
			mov ebx, len
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L2
			rep movsb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep movsd
		L2:
			add ecx, ebx
			rep movsb
		}
		/* clang-format on */
	}
	{
		char* p;
		int len;

		len = sizeof(buf);
		p = buf;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
		/* clang-format off */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L3
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L3:
			add ecx, ebx
			rep stosb
		}
		/* clang-format on */
	}
	if (((int (*)(int pos, int k, Val* v, char* buf)) hst_ParseDate)(pos, 4, &v, buf) == 0) {
		return 0;
	}
	do {
		if (memcmp(key, buf, strlen(buf)) == 0) {
			hst_DueEventReadOffset = pos + 6;
			memset(msg, 0, sizeof(msg));
			msg[4] = 0x52;
			*(int*) (msg + 8) = *(int*) (gm_CityEntity + 4);
			*(int*) (msg + 0xc) = -1;
			*(int*) (msg + 0x58) = pos - hst_DueEventStartOffset;
			msg[0x36] = 0x12;
			cm_SendCopyEntityData(msg);
			return 1;
		}
		if (v.x0 > (*(int*) &gm_GameTime)) {
			return 0;
		}
		pos += 6;
		if (((int (*)(int pos, int k, Val* v, char* buf)) hst_ParseDate)(pos, 4, &v, buf) == 0) {
			return 0;
		}
	} while (hst_DueEventReadOffset < hst_DueEventEndOffset);
	return 0;
}
