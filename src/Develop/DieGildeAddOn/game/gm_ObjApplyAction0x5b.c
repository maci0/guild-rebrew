/* clang-format off */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

/* SIZE 0x50 */
typedef struct {
	int a;
	int size;
	int c;
	int d;
	int kind;
	int pad[14];
	int id;
} Req;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void io_FormatTextBuffer(char*, int, ...);
char* d2_OpenTargetPicker(Req*, char*, int, int);
char* gm_LookupEntityRecordById(int);
int gm_HasActiveSpecialObject(char*, int);
float gm_RandomFloat01(void);

/* ADDRESS: GOLDDETL 0x005c0060 */
/* ADDRESS: GOLDDE 0x005d2440 */
int gm_ObjApplyAction0x5b(char* e, char* action)
{
	Req req;
	char text[0x200];
	char msg[0x400];
	char* r;

	if (e[2] == 6) {
		memset(&req, 0, sizeof(req));
		memset(&req.pad[2], -1, 0x20);
		io_FormatTextBuffer(text, 0x9c);
		req.c = (*(int*) &gm_TargetPersonTypeMask);
		req.a = 0;
		req.size = 0x400;
		req.kind = 6;
		req.d = ((int*) &gm_TargetPersonTypeMask)[1];
		r = d2_OpenTargetPicker(&req, text, 0, 0);
	}
	else {
		r = gm_LookupEntityRecordById(*(int*) (action + 4));
	}
	if (r == 0) {
		return 0;
	}
	if (gm_HasActiveSpecialObject(r, 0x2c4) == 0 || gm_RandomFloat01() > 0.75f) {
		cm_SendBlockCharacter(((ENTITY_SLOT*) r)->entity_id.s32, 1, 0);
	}
	*(int*) (action + 0x10) = 1;
	if (e[2] == 6) {
		io_FormatTextBuffer(text, 0x10a9, ((ENTITY_SLOT*) r)->entity_index.u16);
		io_FormatTextBuffer(msg, 0xfe8, text);
		d2_ShowUseObjDialog(msg);
	}
	return 1;
}
