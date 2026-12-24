/* clang-format off */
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
void cm_RequestChangeBits(int, int, int, int, int);

/* ADDRESS: GOLDDETL 0x005c0e90 */
/* ADDRESS: GOLDDE 0x005d3270 */
int gm_ObjSetEntityFlag0x400000(char* e, char* action)
{
	int out;
	Req req;
	char text[0x100];
	char buf[0x200];
	char line[0x400];
	char* r;
	char* p;

	if (e[2] == 6) {
		memset(&req, 0, sizeof(req));
		memset(&req.pad[2], -1, 0x20);
		io_FormatTextBuffer(text, 0x9c);
		req.c = (*(int*) &gm_TargetPersonTypeMask);
		req.a = 1;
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
	cm_RequestChangeBits(((ENTITY_SLOT*) r)->entity_id.s32, 0x1cc, 4, 0x400000, 0);
	if (e[2] == 6) {
		p = gm_LookupSpecialObjectRecord(**(unsigned short**) action, &out);
		io_FormatTextBuffer(buf, *(unsigned short*) (p + 0x18) + 1, ((ENTITY_SLOT*) r)->entity_index.u16);
		io_FormatTextBuffer(line, 0xfe8, buf);
		d2_ShowUseObjDialog(line);
	}
	*(int*) (action + 0x10) = 1;
	return 1;
}
