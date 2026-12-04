


#include "Develop/DieGildeAddOn/game/he_message_header.h"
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
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;

void __cdecl io_FormatTextBuffer(char*, int, ...);
char* __cdecl d2_OpenTargetPicker(Req*, char*, int, int);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
void __cdecl cm_SendCopyEntityData(char*);
char* __cdecl gm_LookupSpecialObjectRecord(int, int*);
void __cdecl d2_ShowUseObjDialog(char*);

/* ADDRESS: GOLDDE 0x005c0c50 */
int __cdecl gm_ObjSendTargetMsg0xa3(char* e, char* request)
{
	int out;
	Req req;
	char msg[0xf8];
	HE_MESSAGE_HEADER* msg_record = (HE_MESSAGE_HEADER*) msg;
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
		r = gm_LookupEntityRecordById(*(int*) (request + 4));
	}
	if (r == 0) {
		return 0;
	}
	msg_record->f_8.s32 = ((ENTITY_SLOT*) r)->entity_id.s32;
	msg[4] = 0xa3;
	msg_record->f_c = -1;
	msg_record->f_28 = (*(int*)&gm_GameTime);
	msg_record->f_2c.s32 = (*(int*)&gm_GameTimeHour);
	msg_record->f_30 = gm_GameTimeSliceDword;
	msg_record->f_34.s16 = gm_GameTimeTailWord;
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
