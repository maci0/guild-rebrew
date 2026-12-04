#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)
char* __cdecl strcat(char*, const char*);
#include "Develop/DieGildeAddOn/game/building_prototype.h"




/* SIZE 0xe */

typedef struct
{
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x18];
	pos14_7f4c00 name;
	unsigned char x36;
	char pad37[0x21];
	int x58;
	int x5c;
	int x60;
	char pad64[0x94];
} Packet;
/* SIZE 0xf8 */


extern unsigned char* lpGebaeudePROT;
extern char* gm_CityEntity;
extern unsigned char gm_ActiveTownIndex;
extern int g_666028;
extern int g_66602c;
extern int cm_PacketDeltaBase;
extern char gm_EntityIdField[];
extern char s_6999a8[];
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

unsigned char* __cdecl gm_StartFilteredEntitySearch(int, int, int);
unsigned char* __cdecl gm_FindNextFilteredEntity(void);
unsigned char* __cdecl gm_NextEntityQueryMatch(void);
int __cdecl gm_CalculateGebaeudeValue(int, int);
int __cdecl gm_SumTreasury(unsigned short*);
int __cdecl gm_QueryEntities(int, int, ...);
int __cdecl gm_AmountToUnits(int, unsigned char);
int __cdecl gm_ConvertUnitsToAmount(int, unsigned char);
int __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl cm_BeginPacketFieldDelta(char*, int);
void __cdecl cm_AppendPacketFieldDelta(unsigned char, unsigned char, unsigned short, char*);
void __cdecl cm_AppendCommandSyncField(int, int, int, char*);
void __cdecl cm_RequestMoveCredits(int, int, char, int);
void __cdecl cm_RequestChangeAttribute(void);
int __cdecl cm_SendSetAttribute(void);
void __cdecl cm_RequestChangeBits(int, int, int, int, int);
void __cdecl cm_RequestChangeFloat(int, int, float);
int __cdecl cm_SendCopyEntityData(Packet*);
void __cdecl cm_SendRemoveLinkedObject(int, int, int);
void __cdecl cm_SendSetGebBesitzer(int, int, int);
float __cdecl gm_RandomQuadratic(void);

/* ADDRESS: GOLDTL 0x00509fc0 */
/* ADDRESS: GOLDDE 0x004f5040 */
void __cdecl gm_LiquidateEntityAssets(ENTITY_SLOT* subjectRecord, char* reportText, int resetAttributes)
{
	char buf[0x800];
	Packet pkt;
	unsigned char ui_pos, ui_b0a, ui_b0b, ui_b34; int ui_f08, ui_f0c, ui_f14, ui_f30;
	unsigned char* list[128];
	unsigned char* stop;
	unsigned char* p;
	unsigned char* prev;
	unsigned char* cur;
	int n;
	int count;
	int best;
	int score;
	int mask;
	int bit;
	int i;
	int send;
	int r;
	float h;
	char* sp;
	char* q;

	stop = subjectRecord->current_building.up;
	prev = 0;
	n = 0;
	count = 0;
	best = 0;
	sp = gm_CityEntity;
	p = gm_StartFilteredEntitySearch(1, 3, subjectRecord->entity_index.u16);
	while (p != 0) {
		mask = 0;
		bit = 0;

		if (((BUILDING_PROTOTYPE *)lpGebaeudePROT)[*p].category > 0x1f) {
			bit = 1 << (((BUILDING_PROTOTYPE *)lpGebaeudePROT)[*p].category - 0x20);
		}
		else {
			mask = 1 << ((BUILDING_PROTOTYPE *)lpGebaeudePROT)[*p].category;
		}
		send = 0;
		cur = 0;
		if ((g_666028 & mask) != 0 || (g_66602c & bit) != 0) {
			score = gm_CalculateGebaeudeValue((int) p, (int) (char) p[0x5c]);
			if (score > best) {
				if (prev != 0) {
					list[n] = prev;
					n++;
					cur = prev;
					count = n;
				}
				best = score;
				prev = p;
				send = 1;
			}
		}
		else if (p != stop && mask == 4) {
			list[n] = p;
			n++;
			cur = p;
			count = n;
			send = 1;
		}
		if (send && cur != 0) {
			cm_SendSetGebBesitzer(*(int*) (cur + 1), *(int*) (sp + 4), *(int*) (sp + 4));
			pkt.x58 = *(int*) (cur + 1);
			pkt.type = 0x1b;
			pkt.x8 = *(int*) (sp + 4);
			pkt.xc = -1;
			pkt.x36 = 2;
			pkt.x5c = gm_CalculateGebaeudeValue((int) cur, (int) (char) cur[0x5c]);
			cm_SendCopyEntityData(&pkt);
			q = (char*) gm_EntityIdField;
			do {
				if (*(unsigned char**) (q + 0x168) == cur && *(int*) q != subjectRecord->entity_id.s32) {
					memset(&pkt, 0, sizeof(pkt));
					pkt.type = 0x31;
					pkt.x8 = *(int*) (sp + 4);
					pkt.xc = *(int*) (cur + 1);
					pkt.name = *(pos14_7f4c00*) &gm_GameTime;
					pkt.x36 = 1;
					pkt.x58 = *(int*) q;
					cm_SendCopyEntityData(&pkt);
				}
				q += 0x21c;
			} while ((int) q < 0x85a0a4);
			n = count;
		}
		p = gm_FindNextFilteredEntity();
	}
	r = gm_SumTreasury((unsigned short *) subjectRecord);
	cm_RequestMoveCredits(*(int*) (sp + 4), -1, gm_ActiveTownIndex, r);
	p = (unsigned char*) gm_QueryEntities(subjectRecord->linked_list_head, 1, 5);
	while (p != 0) {
		cm_SendRemoveLinkedObject(subjectRecord->entity_id.s32, -1, *(int*) (p + 2));
		p = gm_NextEntityQueryMatch();
	}
	cm_RequestMoveCredits(subjectRecord->entity_id.s32, -1, gm_ActiveTownIndex, gm_ConvertUnitsToAmount(0x5dc, gm_ActiveTownIndex));
	if (resetAttributes != 0) {
		i = 100;
		ui_f08 = 0x10;
		ui_f14 = 3;
		ui_f30 = 0;
		ui_f30 = 0;
		ui_f30 = 0;
		ui_f30 = 0;
		ui_f30 = 0;
		ui_b0b = 0;
		ui_b0a = 0;
		ui_f0c = -1;
		ui_f30 = 0;
		ui_f30 = 0;
		ui_pos = (unsigned char) i;
		cm_BeginPacketFieldDelta((char*) subjectRecord, subjectRecord->entity_id.s32);
		cm_AppendPacketFieldDelta(1, 1, (unsigned short) ((int) subjectRecord + (8 - cm_PacketDeltaBase)), (char*) &ui_pos);
		cm_AppendPacketFieldDelta(2, 1, (unsigned short) ((int) subjectRecord + (10 - cm_PacketDeltaBase)), (char*) &ui_f08);
		cm_AppendPacketFieldDelta(4, 1, (unsigned short) ((int) subjectRecord + (0x194 - cm_PacketDeltaBase)), (char*) &ui_f14);
		cm_AppendPacketFieldDelta(4, 1, (unsigned short) ((int) subjectRecord + (0x198 - cm_PacketDeltaBase)), (char*) &ui_f30);
		cm_AppendPacketFieldDelta(4, 1, (unsigned short) ((int) subjectRecord + (0x19c - cm_PacketDeltaBase)), (char*) &ui_f30);
		cm_AppendPacketFieldDelta(4, 1, (unsigned short) ((int) subjectRecord + (0x1a0 - cm_PacketDeltaBase)), (char*) &ui_f30);
		cm_AppendPacketFieldDelta(4, 1, (unsigned short) ((int) subjectRecord + (0x1a4 - cm_PacketDeltaBase)), (char*) &ui_f30);
		cm_AppendPacketFieldDelta(4, 1, (unsigned short) ((int) subjectRecord + (0x1a8 - cm_PacketDeltaBase)), (char*) &ui_f30);
		cm_AppendPacketFieldDelta(1, 1, (unsigned short) ((int) subjectRecord + (0x1b0 - cm_PacketDeltaBase)), (char*) &ui_b0b);
		cm_AppendPacketFieldDelta(1, 1, (unsigned short) ((int) subjectRecord + (0x1b1 - cm_PacketDeltaBase)), (char*) &ui_b0a);
		cm_RequestChangeBits(subjectRecord->entity_id.s32, 0x1c8, 4, 0x800000, 0);
		cm_RequestChangeAttribute();
		cm_BeginPacketFieldDelta((char*) subjectRecord, subjectRecord->entity_id.s32);
		for (i = 0; i < 8; i++) {
			cm_AppendPacketFieldDelta(4, 1, (unsigned short) ((i * 4 + 0x5c - cm_PacketDeltaBase) + (int) subjectRecord), (char*) &ui_f0c);
		}
		cm_AppendPacketFieldDelta(4, 1, (unsigned short) ((int) subjectRecord + (0x24 - cm_PacketDeltaBase)), (char*) &ui_f30);
		ui_f0c = 0;
		cm_AppendPacketFieldDelta(4, 1, (unsigned short) ((int) subjectRecord + (0x2c - cm_PacketDeltaBase)), (char*) &ui_f0c);
		cm_AppendPacketFieldDelta(2, 1, (unsigned short) ((int) subjectRecord + (0x28 - cm_PacketDeltaBase)), (char*) &ui_f30);
		cm_RequestChangeAttribute();
		cm_RequestChangeFloat(subjectRecord->entity_id.s32, 0x7c, -subjectRecord->f_7c.f32);
		h = gm_RandomQuadratic();
		cm_RequestChangeFloat(subjectRecord->entity_id.s32, 0x14, (float) h * 7.0f + 30.0f - subjectRecord->pos_y);
		cm_RequestChangeFloat(subjectRecord->entity_id.s32, 0x1c, 1000.0f - subjectRecord->scale.f32);
		cm_RequestChangeFloat(subjectRecord->entity_id.s32, 0x18, 1000.0f - subjectRecord->pos_z.f32);
		cm_RequestChangeFloat(subjectRecord->entity_id.s32, 0x20, 12.0f - subjectRecord->rotation.f32);
		cm_BeginPacketFieldDelta((char*) subjectRecord, subjectRecord->entity_id.s32);
		for (i = 0; i < 5; i++) {
			ui_b34 = 0;
			cm_AppendCommandSyncField(1, 1, (i - cm_PacketDeltaBase) + 0x80 + (int) subjectRecord, (char*) &ui_b34);
		}
		r = cm_SendSetAttribute();
	}
	io_FormatTextBuffer(reportText, 0x1c4f, subjectRecord->entity_index.u16, gm_ConvertUnitsToAmount(0x5dc, gm_ActiveTownIndex));
	if (prev != 0) {
		io_FormatTextBuffer(buf, s_6999a8, prev);
		strcat(reportText, buf);
	}
	if (stop != 0) {
		io_FormatTextBuffer(buf, s_6999a8, stop);
		strcat(reportText, buf);
	}
	if (count == 0) {
		return;
	}
	io_FormatTextBuffer(buf, 0x1c50);
	strcat(reportText, buf);
	if (count <= 0) {
		return;
	}
	i = 0;
	do {
		if (i >= 6)
			break;
		io_FormatTextBuffer(buf, s_6999a8, list[i]);
		strcat(reportText, buf);
		i++;
	} while (i < count);
	if (count <= i) {
		return;
	}
	io_FormatTextBuffer(buf, 0xb6, count - i);
	strcat(reportText, buf);
}
