#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/Units/d2.v1/d2_gui.h"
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

#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

void io_FormatTextBuffer(char*, int, ...);
char* d2_OpenTargetPicker(Req*, char*, int, int);
char* gm_LookupEntityRecordById(int);
void cm_SendCopyEntityData(char*);

/* ADDRESS: GOLDDETL 0x005c0c50 */
/* ADDRESS: GOLDDE 0x005d3030 */
int gm_ObjSendTargetMsg0xa3(char* e, char* request)
{
	int out;
	Req req;
	char msg[0xf8];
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
		r = gm_LookupEntityRecordById(*(int*) (request + 4));
	}
	if (r == 0) {
		return 0;
	}
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = ((ENTITY_SLOT*) r)->entity_id.s32;
	msg[4] = 0xa3;
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_GameTime);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTimeTailWord;
	msg[0x36] = 1;
	cm_SendCopyEntityData(msg);
	if (e[2] == 6) {
		p = gm_LookupSpecialObjectRecord(**(unsigned short**) request, &out);
		io_FormatTextBuffer(buf, *(unsigned short*) (p + 0x18) + 1, ((ENTITY_SLOT*) r)->entity_index.u16);
		io_FormatTextBuffer(line, 0xfe8, buf);
		d2_ShowUseObjDialog(line);
	}
	*(int*) (request + 0x10) = 1;
	return 1;
}
