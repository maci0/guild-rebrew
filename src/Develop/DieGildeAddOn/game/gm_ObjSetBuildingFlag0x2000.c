#include "Develop/DieGildeAddOn/game/building_record.h"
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

#include "Develop/Units/vfs/txt_text_ids.h"

char* d2_RunCityScrollMapDialog(int, Req*, char*, int, int);
char* gm_SearchTable67(int);
void cm_RequestChangeBits(int, int, int, int, int);

/* ADDRESS: GOLDDETL 0x005c0aa0 */
/* ADDRESS: GOLDDE 0x005d2e80 */
int gm_ObjSetBuildingFlag0x2000(char* e, char* request)
{
	Req req;
	char* r;

	if (e[2] == 6) {
		memset(&req, 0, sizeof(req));
		req.size = 0x410;
		req.kind = 4;
		req.c = 0xa0400300;
		req.d = 1;
		req.a = 0;
		r = d2_RunCityScrollMapDialog(1, &req, txt_TextEntries[TXT_TARGET_BUILDING_PROMPT], 0, 0);
	}
	else {
		r = gm_SearchTable67(*(int*) (request + 4));
	}
	if (r == 0) {
		return 0;
	}
	cm_RequestChangeBits(((BUILDING_RECORD*) r)->entity_id.s32, 0x5a, 2, 0x2000, 0);
	return 1;
}
