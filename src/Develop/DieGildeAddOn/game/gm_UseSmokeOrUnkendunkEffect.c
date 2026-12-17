#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"

#include <string.h>
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern unsigned char gm_SlotTableKindView[];
extern unsigned int gm_EntityIdField[];

int gm_StartFilteredEntitySearch(int, int, int);
int d2_RunCityScrollMapDialog(int, int*, char*, int, int);
int cm_SendCopyEntityData(char*);
int io_FormatTextBuffer(char*, int, ...);
int cm_AppendPacketFieldDelta(unsigned char, unsigned char, unsigned short, char*);
void cm_RequestChangeAttribute(void);
void cm_RequestChangeBits(int, int, int, int, int);
void he_PostEntityMessage(int, int, char*, int, int, int);

__inline static void fill0_5dc5e0(char* dst, int size)
{
	char* d;
	int n;

	n = size;
	d = dst;
	__asm {
		mov edi, d
		mov ebx, n
		xor eax, eax
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short L1
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	L1:
		add ecx, ebx
		rep stosb
	}
}

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x005dc5e0 */
/* ADDRESS: GOLDDETL 0x005bdb80 */
int gm_UseSmokeOrUnkendunkEffect(char* entity, int* target)
{
	char buf[0xf8];
	char* pkt;
	unsigned int ent;
	char kind;
	int res;

	res = 0;
	if (entity[2] == 6) {
		int set[0x14];
		char name[0x100];

		memset(set, 0, sizeof(set));
		memset(&set[7], 0xff, 0x20);
		io_FormatTextBuffer(name, 0x9b);
		set[0] = 1;
		set[1] = -1;
		set[4] = 6;
		set[2] = 0xa0744300;
		set[3] = 1;
		pkt = (char*) d2_RunCityScrollMapDialog(1, set, name, 0, 0);
		if (pkt == 0) {
			goto done;
		}
		fill0_5dc5e0(buf, 0xf8);
		((HE_MESSAGE_HEADER*) buf)->game_time = gm_GameTime;
		((HE_MESSAGE_HEADER*) buf)->f_8.s32 = *(int*) (entity + 4);
		((HE_MESSAGE_HEADER*) buf)->game_time_slice = gm_GameTimeSliceDword;
		((HE_MESSAGE_HEADER*) buf)->game_time_hour.s32 = gm_GameTimeHour;
		*(int*) (buf + 0x58) = ((BUILDING_RECORD*) pkt)->entity_id.s32;
		((HE_MESSAGE_HEADER*) buf)->f_c.s32 = -1;
		((HE_MESSAGE_HEADER*) buf)->game_time_tail.u16 = gm_GameTimeTailWord;
		buf[0x36] = 0x0a;
		buf[4] = 0x76;
		*(unsigned short*) (buf + 0x6e) = 0x178;
		cm_SendCopyEntityData(buf);
		fill0_5dc5e0(buf, 0xf8);
	}
	else {
		pkt = (char*) gm_StartFilteredEntitySearch(1, 1, target[1]);
		if (pkt == 0) {
			goto done;
		}
		fill0_5dc5e0(buf, 0xf8);
		((HE_MESSAGE_HEADER*) buf)->game_time = gm_GameTime;
		((HE_MESSAGE_HEADER*) buf)->f_8.s32 = *(int*) (entity + 4);
		((HE_MESSAGE_HEADER*) buf)->game_time_slice = gm_GameTimeSliceDword;
		((HE_MESSAGE_HEADER*) buf)->game_time_hour.s32 = gm_GameTimeHour;
		buf[4] = 0x76;
		((HE_MESSAGE_HEADER*) buf)->f_c.s32 = -1;
		((HE_MESSAGE_HEADER*) buf)->game_time_tail.u16 = gm_GameTimeTailWord;
		buf[0x36] = 0x0a;
		*(int*) (buf + 0x58) = ((BUILDING_RECORD*) pkt)->entity_id.s32;
		*(unsigned short*) (buf + 0x6e) = 0x178;
		cm_SendCopyEntityData(buf);
		fill0_5dc5e0(buf, 0xf8);
	}

	((HE_MESSAGE_HEADER*) buf)->game_time = gm_GameTime;
	((HE_MESSAGE_HEADER*) buf)->f_8.s32 = *(int*) (entity + 4);
	((HE_MESSAGE_HEADER*) buf)->game_time_slice = gm_GameTimeSliceDword;
	((HE_MESSAGE_HEADER*) buf)->game_time_hour.s32 = gm_GameTimeHour;
	buf[4] = 0x77;
	((HE_MESSAGE_HEADER*) buf)->f_c.s32 = -1;
	((HE_MESSAGE_HEADER*) buf)->game_time_tail.u16 = gm_GameTimeTailWord;
	buf[0x36] = 1;
	*(int*) (buf + 0x58) = ((BUILDING_RECORD*) pkt)->entity_id.s32;
	cm_SendCopyEntityData(buf);

	cm_BeginPacketFieldDelta((char*) *target, *(int*) (*target + 2));
	cm_AppendPacketFieldDelta(4, 1, (char*) *target + 0x25 - cm_PacketDeltaBase, pkt + 1);
	cm_RequestChangeAttribute();
	cm_RequestChangeBits(((BUILDING_RECORD*) pkt)->entity_id.s32, 0x5a, 2, 0x20, 0);

	if (((BUILDING_RECORD*) pkt)->slot_index.u16 != 0xffff) {
		ent = ((BUILDING_RECORD*) pkt)->slot_index.u16;
		kind = gm_SlotTableKindView[ent * 0x21c];
		if (kind == 6 || kind == 7) {
			char text[0x800];

			io_FormatTextBuffer(text, 0xff2, pkt);
			ent = ((BUILDING_RECORD*) pkt)->slot_index.u16;
			he_PostEntityMessage(*(int*) (&gm_EntityIdField[ent * 0x87]), -1, text, 0, 0x5fb, 0);
		}
	}
	res = 1;
done:
	return res;
}
