/* clang-format off */
#include <string.h>
/* clang-format on */

/* SIZE 0xf8 */
/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
struct msg {
	int f0;
	char b4;
	char pad5[3];
	int f8;
	int fc;
	char pad10[0x18];
	pos14_7f4c00 pos;
	char b36;
	char pad37[0x21];
	int f58;
	int f5c;
	char pad60[0x98];
};

/* SIZE 0x50 */
typedef struct {
	int a;
	int size;
	__int64 cd;
	int kind;
	int pad[15];
} Req;

extern pos14_7f4c00 gm_GameTime;

ENTITY_SLOT* gm_LookupEntityRecordById(int);
void cm_SendCopyEntityData(struct msg*);
void io_FormatTextBuffer(char*, int, ...);
int d2_OpenTargetPicker(Req*, char*, int, void*);
int d2_ShowIntimidationDialog(unsigned short* target);

/* The message struct is local to the branch that sends it: with it at function
   scope the header stores before the e+4 load issue ahead of the push. */
/* ADDRESS: GOLDDETL 0x005b7c40 */
/* ADDRESS: GOLD 0x005ca140 */
/* ADDRESS: GOLDDE 0x005c9ff0 */
int gm_RunIntimidationAction(unsigned char* obj, char* request)
{
	Req req;
	char text[0x40];
	ENTITY_SLOT* e;
	int result;

	result = 0;
	if (obj[2] != 6 && obj[2] != 7) {
		e = gm_LookupEntityRecordById(*(int*) (request + 0x214));
		if (e == 0) {
			return 0x60;
		}
		{
			struct msg m;

			cm_RequestModifyHealth(*(int*) (obj + 4), -2);
			memset(&m, 0, sizeof(m));
			m.b4 = 0x4b;
			m.f8 = *(int*) (obj + 4);
			m.fc = *(int*) (obj + 4);
			m.pos = gm_GameTime;
			m.b36 = 2;
			m.f5c = e->entity_id.s32;
			m.f58 = *(int*) (obj + 4);
			cm_SendCopyEntityData(&m);
			return 0x10;
		}
	}
	memset(&req, 0, sizeof(req));
	req.size = 0x400;
	req.kind = 6;
	req.cd = gm_TargetPersonTypeMask;
	io_FormatTextBuffer(text, 0x1d61);
	if (d2_OpenTargetPicker(&req, text, 0, d2_ShowIntimidationDialog)) {
		result = 1;
	}
	return result;
}
