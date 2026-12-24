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
void gm_GenerateShuffledIndices(int, int*);
void he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLDDETL 0x005bf5b0 */
/* ADDRESS: GOLDDE 0x005d1990 */
int gm_ObjDrainRandomSkill(unsigned char* e, char* request)
{
	int ids[5];
	Req req;
	char text[0x200];
	char msg[0x800];
	char* r;
	int i;
	int* p;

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
		r = gm_LookupEntityRecordById(*(int*) (request + 4));
	}
	if (r == 0) {
		return 0;
	}
	gm_GenerateShuffledIndices(5, ids);
	for (i = 0; i < 5; i++) {
		if (e[ids[i] + 0x80] > 0x15) {
			goto found;
		}
	}
	goto done;
found:
	p = &ids[i];
	cm_RequestModifyEntityLevel(((ENTITY_SLOT*) r)->entity_id.s32, *p, -0x15);
	if (r[2] == 6 || r[2] == 7) {
		io_FormatTextBuffer(msg, 0x100a, *p + 0x16b7);
		he_PostEntityMessage(((ENTITY_SLOT*) r)->entity_id.s32, -1, msg, 0, 0x5fb, 0);
	}
	if (e[2] == 6) {
		io_FormatTextBuffer(text, 0x1099, ((ENTITY_SLOT*) r)->entity_index.u16, *p + 0x16b7);
		io_FormatTextBuffer(msg, 0xfe8, text);
		d2_ShowUseObjDialog(msg);
	}
done:
	*(int*) (request + 0x10) = 1;
	return 1;
}
