/* clang-format off */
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
void cm_RequestChangeBits(int, int, int, int, int);

/* ADDRESS: GOLDDETL 0x005bf4e0 */
/* ADDRESS: GOLDDE 0x005d18c0 */
int gm_ObjSetEntityFlag0x100000(char* e, char* action)
{
	Req req;
	char text[0x100];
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
	cm_RequestChangeBits(((ENTITY_SLOT*) r)->entity_id.s32, 0x1cc, 4, 0x100000, 0);
	return 1;
}
