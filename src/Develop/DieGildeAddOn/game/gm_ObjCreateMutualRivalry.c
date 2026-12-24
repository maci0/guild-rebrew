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
void cm_RequestCopyEntityData(int, int, int, int);
void he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLDDETL 0x005bf2a0 */
/* ADDRESS: GOLDDE 0x005d1680 */
int gm_ObjCreateMutualRivalry(char* e, char* request)
{
	Req req;
	char text[0x100];
	char msg[0x400];
	char* a;
	char* b;
	int result;

	result = 0;
	if (e[2] == 6) {
		memset(&req, 0, sizeof(req));
		memset(&req.pad[2], -1, 0x20);
		io_FormatTextBuffer(text, 0x9c);
		req.c = (*(int*) &gm_TargetPersonTypeMask);
		req.a = 0;
		req.size = 0x400;
		req.kind = 6;
		req.d = ((int*) &gm_TargetPersonTypeMask)[1];
		a = d2_OpenTargetPicker(&req, text, 0, 0);
		if (a == 0) {
			goto done;
		}
		req.pad[0] = 3;
		*(short*) &req.pad[2] = ((ENTITY_SLOT*) a)->entity_index.s16;
		io_FormatTextBuffer(text, 0x9e);
		b = d2_OpenTargetPicker(&req, text, 0, 0);
	}
	else {
		a = gm_LookupEntityRecordById(*(int*) (request + 4));
		b = gm_LookupEntityRecordById(*(int*) (request + 8));
		if (a == 0) {
			goto done;
		}
	}
	if (b != 0) {
		result = 1;
		cm_RequestCopyEntityData(((ENTITY_SLOT*) a)->entity_id.s32, ((ENTITY_SLOT*) b)->entity_id.s32, -0x19, result);
		cm_RequestCopyEntityData(((ENTITY_SLOT*) b)->entity_id.s32, ((ENTITY_SLOT*) a)->entity_id.s32, -0x19, result);
		if (a[2] == 6 || a[2] == 7) {
			io_FormatTextBuffer(msg, 0xfee, ((ENTITY_SLOT*) b)->entity_index.u16);
			he_PostEntityMessage(((ENTITY_SLOT*) a)->entity_id.s32, -1, msg, 0, 0x5fb, 0);
		}
		if (b[2] == 6 || b[2] == 7) {
			io_FormatTextBuffer(msg, 0xfee, ((ENTITY_SLOT*) a)->entity_index.u16);
			he_PostEntityMessage(((ENTITY_SLOT*) b)->entity_id.s32, -1, msg, 0, 0x5fb, 0);
		}
	}
done:
	return result;
}
