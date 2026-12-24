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

/* SIZE 0xf8 */
typedef struct {
	int h;
	unsigned char type;
	char p5[3];
	int id;
	int target;
	char p10[0x26];
	char x36;
	char p37[0x21];
	char x58;
	char x59;
	char p5a[2];
	float f5c;
	float f60;
	int i64;
	char p68[0x90];
} Msg;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void io_FormatTextBuffer(char*, int, ...);
char* d2_OpenTargetPicker(Req*, char*, int, int);
char* gm_LookupEntityRecordById(int);
void cm_SendCopyEntityData(Msg*);
void he_PostEntityMessage(int, int, char*, int, int, int);

__inline static void send_hit(int id)
{
	Msg s;

	s.type = 0x82;
	s.id = id;
	s.target = -1;
	s.x36 = 2;
	s.x58 = 3;
	s.f5c = -0.35f;
	s.x59 = 5;
	s.i64 = 0x30;
	cm_SendCopyEntityData(&s);
}

/* ADDRESS: GOLDTL 0x005deda0 */
/* ADDRESS: GOLDDETL 0x005c0340 */
/* ADDRESS: GOLDDE 0x005d2720 */
int gm_UseSkillModifier82Stats3And5(char* e, char* request)
{
	int out;
	Req req;
	char text[0x100];
	char msg[0x800];
	char* r;
	char* p;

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
		if (r != 0) {
			send_hit(((ENTITY_SLOT*) r)->entity_id.s32);
			if (r[2] == 6 || r[2] == 7) {
				io_FormatTextBuffer(msg, 0xffb);
				he_PostEntityMessage(((ENTITY_SLOT*) r)->entity_id.s32, -1, msg, 0, 0x5fb, 0);
			}
			p = gm_LookupSpecialObjectRecord(**(unsigned short**) request, &out);
			*(int*) (request + 0x10) = 1;
			io_FormatTextBuffer(msg, 0xfe8, *(unsigned short*) (p + 0x18) + 1, ((ENTITY_SLOT*) r)->entity_index.u16);
			d2_ShowUseObjDialog(msg);
			return 1;
		}
	}
	else {
		r = gm_LookupEntityRecordById(*(int*) (request + 4));
		if (r != 0) {
			send_hit(((ENTITY_SLOT*) r)->entity_id.s32);
			if (r[2] == 6 || r[2] == 7) {
				io_FormatTextBuffer(msg, 0xffb);
				he_PostEntityMessage(((ENTITY_SLOT*) r)->entity_id.s32, -1, msg, 0, 0x5fb, 0);
			}
			return 1;
		}
	}
	return 0;
}
