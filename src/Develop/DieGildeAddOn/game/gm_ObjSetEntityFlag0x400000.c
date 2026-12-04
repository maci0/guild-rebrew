


#include "Develop/DieGildeAddOn/game/entity_slot.h"
void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)

// SIZE 0x50
typedef struct {
	int a;
	int size;
	int c;
	int d;
	int kind;
	int pad[14];
	int id;
} Req;

extern __int64 gm_TargetPersonTypeMask;
#include "Develop/DieGildeAddOn/game/game_data.h"

void __cdecl io_FormatTextBuffer(char*, int, ...);
char* __cdecl d2_OpenTargetPicker(Req*, char*, int, int);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
void __cdecl cm_RequestChangeBits(int, int, int, int, int);
char* __cdecl gm_LookupSpecialObjectRecord(int, int*);
void __cdecl d2_ShowUseObjDialog(char*);

/* ADDRESS: GOLDDE 0x005c0e90 */
int __cdecl gm_ObjSetEntityFlag0x400000(char* e, char* action)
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
		req.c = (*(int*)&gm_TargetPersonTypeMask);
		req.a = 1;
		req.size = 0x400;
		req.kind = 6;
		req.d = g_66601c;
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
