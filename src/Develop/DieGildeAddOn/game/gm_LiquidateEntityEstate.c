/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>
extern unsigned char g_entity_base[];
/* clang-format on */

typedef struct {
	char b[14];
} Name14;
/* SIZE 0xe */

typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x18];
	Name14 name;
	unsigned char x36;
	char pad37[0x21];
	int x58;
	int x5c;
	int x60;
	char pad64[0x94];
} Packet;
/* SIZE 0xf8 */

extern char* g_entity_type_table;

unsigned char* gm_StartFilteredEntitySearch(int, int, int);
unsigned char* gm_FindNextFilteredEntity(void);
unsigned char* gm_NextEntityQueryMatch(void);
int gm_CalculateGebaeudeValue(int, int);
int gm_SumTreasury(unsigned short*);
int gm_QueryEntities(int, int, ...);
int gm_ConvertUnitsToAmount(int, unsigned char);
int io_FormatTextBuffer(char*, int, ...);
void cm_BeginPacketFieldDelta(char*, int);
void cm_AppendPacketFieldDelta(unsigned char, unsigned char, int, char*);
void cm_AppendCommandSyncField(int, int, int, char*);
void cm_RequestMoveCredits(int, int, char, int);
void cm_RequestChangeAttribute(void);
int cm_SendSetAttribute(void);
void cm_RequestChangeBits(int, int, int, int, int);
void cm_RequestChangeFloat(int, int, float);
int cm_SendCopyEntityData(Packet*);
void cm_SendRemoveLinkedObject(int, int, int);
void cm_SendSetGebBesitzer(int, int, int);

extern char* cm_PacketDeltaBase;
extern char* gm_CityEntity;
/* ADDRESS: GOLD 0x00506e70 */
/* ADDRESS: GOLDDE 0x00506e70 */
void gm_LiquidateEntityAssets(unsigned short* entity, char* outputText, int resetStats)
{
	char buf[0x800];
	Packet pkt;
	unsigned char* list[128];
	unsigned char* stop;
	unsigned char* p;
	unsigned char* prev;
	unsigned char* cur;
	int count;
	int idx;
	int best;
	int mask;
	int bit;
	int i;
	char* sp;
	char* q;
	unsigned char tb;

	prev = 0;
	stop = *(unsigned char**) (entity + 0xb8);
	cur = 0;
	count = 0;
	best = 0;
	sp = (gm_CityEntity);
	p = gm_StartFilteredEntitySearch(1, 3, *(unsigned short*) entity);
	while (p != 0) {
		cur = 0;
		idx = *p;
		tb = *(unsigned char*) ((char*) g_entity_type_table + idx + idx * 0x24c);
		mask = 0;
		bit = 0;
		if (tb > 0x1f) {
			bit = 1 << (tb - 0x20);
		}
		else {
			mask = 1 << tb;
		}
		if (((*(unsigned int*) (((int) &gm_ResidenceBuildingMaskLo))) & mask) == 0 &&
			((*(unsigned int*) (((int) &gm_ResidenceBuildingMaskHi))) & bit) == 0) {
			goto ElseBlock;
		}
		idx = gm_CalculateGebaeudeValue((int) p, (char) p[0x5c]);
		if (idx <= best) {
			goto Append;
		}
		if (prev != 0) {
			list[count++] = prev;
			cur = prev;
		}
		prev = p;
		best = idx;
		goto Proc;
	ElseBlock:
		if (p == stop) {
			goto Next;
		}
		if (mask != 4) {
			goto Next;
		}
	Append:
		list[count++] = p;
		cur = p;
	Proc:
		if (cur != 0) {
			cm_SendSetGebBesitzer(*(int*) (cur + 1), *(int*) (sp + 4), *(int*) (sp + 4));
			pkt.type = 0x1b;
			pkt.x8 = *(int*) (gm_CityEntity + 4);
			pkt.xc = -1;
			pkt.x36 = 2;
			pkt.x58 = *(int*) (cur + 1);
			pkt.x5c = gm_CalculateGebaeudeValue((int) cur, (char) cur[0x5c]);
			cm_SendCopyEntityData(&pkt);
			q = (char*) (((int) gm_EntitySlotTable + 0x4));
			do {
				if (*(unsigned char**) (q + 0x168) == cur && *(int*) q != *(int*) (entity + 2)) {
					memset(&pkt, 0, sizeof(pkt));
					pkt.type = 0x31;
					pkt.x8 = *(int*) (gm_CityEntity + 4);
					pkt.xc = *(int*) (cur + 1);
					*(int*) pkt.name.b = *(int*) (((int) &gm_CurrentYear));
					*(int*) (pkt.name.b + 8) = *(int*) (((int) &gm_CurrentYear + 0x8));
					*(short*) (pkt.name.b + 12) = *(short*) (((int) &gm_CurrentYear + 0xc));
					*(int*) (pkt.name.b + 4) = *(int*) (((int) &gm_CurrentYear + 0x4));
					pkt.x36 = 1;
					pkt.x58 = *(int*) q;
					cm_SendCopyEntityData(&pkt);
				}
				q += 0x21c;
			} while ((int) q < ((int) g_entity_base + 0x4));
		}
	Next:
		p = gm_FindNextFilteredEntity();
		cur = 0;
	}
	cm_RequestMoveCredits(
		*(int*) (sp + 4),
		-1,
		(*(unsigned char*) (((int) &gm_ActiveTownIndex))),
		gm_SumTreasury(entity)
	);
	{
		int group_id = *(int*) (entity + 0xbc);
		p = (unsigned char*) gm_QueryEntities(group_id, 1, 5);
	}
	while (p != 0) {
		cm_SendRemoveLinkedObject(*(int*) (entity + 2), -1, *(int*) (p + 2));
		p = gm_NextEntityQueryMatch();
	}
	cm_RequestMoveCredits(
		*(int*) (entity + 2),
		-1,
		(*(unsigned char*) (((int) &gm_ActiveTownIndex))),
		gm_ConvertUnitsToAmount(0x5dc, (*(unsigned char*) (((int) &gm_ActiveTownIndex))))
	);
	if (resetStats != 0) {
		unsigned char ui_pos, ui_b0a, ui_b0b, ui_b34;
		int ui_f08, ui_f0c, ui_f14, ui_f30, ui_z1, ui_z2, ui_z3, ui_z4, ui_z5, ui_z6;
		ui_pos = 100;
		ui_f08 = 0x10;
		ui_f14 = 3;
		ui_f30 = 0;
		ui_z1 = 0;
		ui_z2 = 0;
		ui_z3 = 0;
		ui_z4 = 0;
		ui_z5 = 0;
		ui_z6 = 0;
		ui_b0b = 0;
		ui_b0a = 0;
		ui_f0c = -1;
		cm_BeginPacketFieldDelta((char*) entity, *(int*) (entity + 2));
		cm_AppendPacketFieldDelta(1, 1, ((int) entity - (int) cm_PacketDeltaBase) + 8, (char*) &ui_pos);
		cm_AppendPacketFieldDelta(2, 1, ((int) entity - (int) cm_PacketDeltaBase) + 10, (char*) &ui_f08);
		cm_AppendPacketFieldDelta(4, 1, ((int) entity - (int) cm_PacketDeltaBase) + 0x194, (char*) &ui_f14);
		cm_AppendPacketFieldDelta(4, 1, ((int) entity - (int) cm_PacketDeltaBase) + 0x198, (char*) &ui_f30);
		cm_AppendPacketFieldDelta(4, 1, ((int) entity - (int) cm_PacketDeltaBase) + 0x19c, (char*) &ui_z1);
		cm_AppendPacketFieldDelta(4, 1, ((int) entity - (int) cm_PacketDeltaBase) + 0x1a0, (char*) &ui_z2);
		cm_AppendPacketFieldDelta(4, 1, ((int) entity - (int) cm_PacketDeltaBase) + 0x1a4, (char*) &ui_z3);
		cm_AppendPacketFieldDelta(4, 1, ((int) entity - (int) cm_PacketDeltaBase) + 0x1a8, (char*) &ui_z4);
		cm_AppendPacketFieldDelta(1, 1, ((int) entity - (int) cm_PacketDeltaBase) + 0x1b0, (char*) &ui_b0b);
		cm_AppendPacketFieldDelta(1, 1, ((int) entity - (int) cm_PacketDeltaBase) + 0x1b1, (char*) &ui_b0a);
		cm_RequestChangeBits(*(int*) (entity + 2), 0x1c8, 4, 0x800000, 0);
		cm_RequestChangeAttribute();
		cm_BeginPacketFieldDelta((char*) entity, *(int*) (entity + 2));
		for (i = 0; i < 8; i++) {
			cm_AppendPacketFieldDelta(4, 1, ((int) entity - (int) cm_PacketDeltaBase) + i * 4 + 0x5c, (char*) &ui_f0c);
		}
		cm_AppendPacketFieldDelta(4, 1, ((int) entity - (int) cm_PacketDeltaBase) + 0x24, (char*) &ui_z5);
		ui_f0c = 0;
		cm_AppendPacketFieldDelta(4, 1, ((int) entity - (int) cm_PacketDeltaBase) + 0x2c, (char*) &ui_f0c);
		cm_AppendPacketFieldDelta(2, 1, ((int) entity - (int) cm_PacketDeltaBase) + 0x28, (char*) &ui_z6);
		cm_RequestChangeAttribute();
		cm_RequestChangeFloat(*(int*) (entity + 2), 0x7c, -*(float*) (entity + 0x3e));
		cm_RequestChangeFloat(
			*(int*) (entity + 2),
			0x14,
			gm_RandomQuadratic() * 7.0f + 30.0f - *(float*) (entity + 10)
		);
		cm_RequestChangeFloat(*(int*) (entity + 2), 0x1c, 1000.0f - *(float*) (entity + 0xe));
		cm_RequestChangeFloat(*(int*) (entity + 2), 0x18, 1000.0f - *(float*) (entity + 0xc));
		cm_RequestChangeFloat(*(int*) (entity + 2), 0x20, 12.0f - *(float*) (entity + 0x10));
		cm_BeginPacketFieldDelta((char*) entity, *(int*) (entity + 2));
		for (i = 0; i < 5; i++) {
			ui_b34 = 0;
			cm_AppendCommandSyncField(1, 1, (i - (int) cm_PacketDeltaBase) + 0x80 + (int) entity, (char*) &ui_b34);
		}
		cm_SendSetAttribute();
	}
	{
		int amt = gm_ConvertUnitsToAmount(0x5dc, (*(unsigned char*) (((int) &gm_ActiveTownIndex))));
		io_FormatTextBuffer(outputText, 0x1c4f, *entity, amt);
	}
	if (prev != 0) {
		io_FormatTextBuffer(buf, 0x61ac78, prev);
		strcat(outputText, buf);
	}
	if (stop != 0) {
		io_FormatTextBuffer(buf, 0x61ac78, stop);
		strcat(outputText, buf);
	}
	if (count != 0) {
		io_FormatTextBuffer(buf, 0x1c50);
		strcat(outputText, buf);
		i = 0;
		while (i < count) {
			if (i >= 6) {
				break;
			}
			io_FormatTextBuffer(buf, 0x61ac78, list[i]);
			strcat(outputText, buf);
			i++;
		}
		if (i < count) {
			io_FormatTextBuffer(buf, 0xb6, count - i);
			strcat(outputText, buf);
		}
	}
}
