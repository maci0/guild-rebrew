/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)
char* strcat(char*, const char*);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* clang-format on */

/* SIZE 0xe */

typedef struct {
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

extern char* gm_CityEntity;
extern int gm_ResidenceBuildingMaskLo;
extern int gm_ResidenceBuildingMaskHi;
extern char* cm_PacketDeltaBase;
extern char s_6999a8[];
/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

unsigned char* gm_StartFilteredEntitySearch(int, int, int);
unsigned char* gm_FindNextFilteredEntity(void);
unsigned char* gm_NextEntityQueryMatch(void);
int gm_CalculateGebaeudeValue(int, int);
int gm_SumTreasury(unsigned short*);
OBJECT_INSTANCE* gm_QueryEntities(int, int, ...);
int gm_AmountToUnits(int, unsigned char);
int gm_ConvertUnitsToAmount(int, unsigned char);
int io_FormatTextBuffer(char*, int, ...);
void cm_BeginPacketFieldDelta(char*, int);
void cm_AppendPacketFieldDelta(unsigned char, unsigned char, unsigned short, char*);
void cm_AppendCommandSyncField(int, int, int, char*);
void cm_RequestMoveCredits(int, int, char, int);
void cm_RequestChangeAttribute(void);
int cm_SendSetAttribute(void);
void cm_RequestChangeBits(int, int, int, int, int);
void cm_RequestChangeFloat(int, int, float);
int cm_SendCopyEntityData(Packet*);
void cm_SendRemoveLinkedObject(int, int, int);
void cm_SendSetGebBesitzer(int, int, int);

#if defined(REBREW_GOLDDETL)
#define ENTITY_SCAN_END 0x802144
#else
#define ENTITY_SCAN_END 0x85a0a4
#endif

/* ADDRESS: GOLDTL 0x00509fc0 */
/* ADDRESS: GOLDDETL 0x004f5040 */
void gm_LiquidateEntityAssets(ENTITY_SLOT* subjectRecord, char* reportText, int resetAttributes)
{
	char buf[0x800];
	Packet pkt;
	unsigned char ui_pos, ui_b0a, ui_b0b, ui_b34;
	int ui_f08, ui_f0c, ui_f14, ui_f30, ui_z1, ui_z2, ui_z3, ui_z4;
	unsigned char* list[128];
	unsigned char* stop;
	unsigned char* p;
	unsigned char* prev;
	unsigned char* cur;
	int n;
	int best;
	int score;
	int bit;
	int mask;
	BUILDING_PROTOTYPE* proto;
	unsigned char cat;
	int i;
	int r;
	float h;
	char* sp;
	char* q;

	prev = 0;
	stop = subjectRecord->current_building.up;
	n = 0;
	cur = 0;
	sp = gm_CityEntity;
	best = 0;
	p = gm_StartFilteredEntitySearch(1, 3, subjectRecord->entity_index.u16);
	if (p != cur) {
		do {
			proto = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*p];
			cat = proto->category;
			mask = 0;
			bit = 0;

			if (cat > 0x1f) {
				mask = 1 << (cat - 0x20);
			}
			else {
				bit = 1 << cat;
			}
			if ((gm_ResidenceBuildingMaskLo & bit) != 0) {
				goto L_score;
			}
			if ((gm_ResidenceBuildingMaskHi & mask) != 0) {
				goto L_score;
			}
			goto L_else;
		L_score:
			score = gm_CalculateGebaeudeValue((int) p, (char) p[0x5c]);
			if (score > best) {
				if (prev != 0) {
					list[n] = prev;
					n++;
					cur = prev;
				}
				prev = p;
				best = score;
			}
			else {
				list[n] = p;
				n++;
				cur = p;
			}
			goto L_send;
		L_else:
			if (p == stop) {
				goto L_next;
			}
			if (bit != 4) {
				goto L_next;
			}
			list[n] = p;
			n++;
			cur = p;
		L_send:
			if (cur != 0) {
				cm_SendSetGebBesitzer(*(int*) (cur + 1), *(int*) (sp + 4), *(int*) (sp + 4));
				pkt.type = 0x1b;
				pkt.xc = -1;
				pkt.x8 = *(int*) (gm_CityEntity + 4);
				pkt.x36 = 2;
				pkt.x58 = *(int*) (cur + 1);
				score = gm_CalculateGebaeudeValue((int) cur, (char) cur[0x5c]);
				pkt.x5c = score;
				cm_SendCopyEntityData(&pkt);
				q = gm_EntityIdField;
				do {
					if (*(unsigned char**) (q + 0x168) == cur && *(int*) q != subjectRecord->entity_id.s32) {
						memset(&pkt, 0, sizeof(pkt));
						pkt.type = 0x31;
						pkt.x8 = *(int*) (gm_CityEntity + 4);
						pkt.xc = *(int*) (cur + 1);
						((int*) &pkt.name)[0] = ((int*) &gm_GameTime)[0];
						((int*) &pkt.name)[2] = ((int*) &gm_GameTime)[2];
						((int*) &pkt.name)[1] = ((int*) &gm_GameTime)[1];
						((short*) &pkt.name)[6] = ((short*) &gm_GameTime)[6];
						pkt.x36 = 1;
						pkt.x58 = *(int*) q;
						cm_SendCopyEntityData(&pkt);
					}
					q += 0x21c;
				} while ((int) q < ENTITY_SCAN_END);
			}
		L_next:
			p = gm_FindNextFilteredEntity();
			cur = 0;
		} while (p != cur);
	}
	r = gm_SumTreasury((unsigned short*) subjectRecord);
	cm_RequestMoveCredits(*(int*) (sp + 4), -1, gm_ActiveTownIndex, r);
	p = (unsigned char*) gm_QueryEntities(subjectRecord->linked_list_head, 1, 5);
	if (p != cur) {
		do {
			cm_SendRemoveLinkedObject(subjectRecord->entity_id.s32, -1, *(int*) (p + 2));
			p = gm_NextEntityQueryMatch();
		} while (p != cur);
	}
	cm_RequestMoveCredits(
		subjectRecord->entity_id.s32,
		-1,
		gm_ActiveTownIndex,
		gm_ConvertUnitsToAmount(0x5dc, gm_ActiveTownIndex)
	);
	if (resetAttributes != 0) {
		ui_pos = 100;
		ui_f08 = 0x10;
		ui_f14 = 3;
		ui_f30 = 0;
		ui_z1 = 0;
		ui_z2 = 0;
		ui_z3 = 0;
		ui_z4 = 0;
		ui_b0b = 0;
		ui_b0a = 0;
		ui_f0c = -1;
		cm_BeginPacketFieldDelta((char*) subjectRecord, subjectRecord->entity_id.s32);
		cm_AppendPacketFieldDelta(1, 1, ((int) subjectRecord + (8 - (int) cm_PacketDeltaBase)), (char*) &ui_pos);
		cm_AppendPacketFieldDelta(2, 1, ((int) subjectRecord + (10 - (int) cm_PacketDeltaBase)), (char*) &ui_f08);
		cm_AppendPacketFieldDelta(4, 1, ((int) subjectRecord + (0x194 - (int) cm_PacketDeltaBase)), (char*) &ui_f14);
		cm_AppendPacketFieldDelta(4, 1, ((int) subjectRecord + (0x198 - (int) cm_PacketDeltaBase)), (char*) &ui_f30);
		cm_AppendPacketFieldDelta(4, 1, ((int) subjectRecord + (0x19c - (int) cm_PacketDeltaBase)), (char*) &ui_z1);
		cm_AppendPacketFieldDelta(4, 1, ((int) subjectRecord + (0x1a0 - (int) cm_PacketDeltaBase)), (char*) &ui_z2);
		cm_AppendPacketFieldDelta(4, 1, ((int) subjectRecord + (0x1a4 - (int) cm_PacketDeltaBase)), (char*) &ui_z3);
		cm_AppendPacketFieldDelta(4, 1, ((int) subjectRecord + (0x1a8 - (int) cm_PacketDeltaBase)), (char*) &ui_z4);
		cm_AppendPacketFieldDelta(1, 1, ((int) subjectRecord + (0x1b0 - (int) cm_PacketDeltaBase)), (char*) &ui_b0b);
		cm_AppendPacketFieldDelta(1, 1, ((int) subjectRecord + (0x1b1 - (int) cm_PacketDeltaBase)), (char*) &ui_b0a);
		cm_RequestChangeBits(subjectRecord->entity_id.s32, 0x1c8, 4, 0x800000, 0);
		cm_RequestChangeAttribute();
		cm_BeginPacketFieldDelta((char*) subjectRecord, subjectRecord->entity_id.s32);
		for (i = 0; i < 8; i++) {
			cm_AppendPacketFieldDelta(
				4,
				1,
				((i * 4 + 0x5c - (int) cm_PacketDeltaBase) + (int) subjectRecord),
				(char*) &ui_f0c
			);
		}
		cm_AppendPacketFieldDelta(4, 1, ((int) subjectRecord + (0x24 - (int) cm_PacketDeltaBase)), (char*) &ui_z1);
		ui_f0c = 0;
		cm_AppendPacketFieldDelta(4, 1, ((int) subjectRecord + (0x2c - (int) cm_PacketDeltaBase)), (char*) &ui_f0c);
		cm_AppendPacketFieldDelta(2, 1, ((int) subjectRecord + (0x28 - (int) cm_PacketDeltaBase)), (char*) &ui_z2);
		cm_RequestChangeAttribute();
		cm_RequestChangeFloat(subjectRecord->entity_id.s32, 0x7c, -subjectRecord->f_7c.f32);
		h = gm_RandomQuadratic();
		cm_RequestChangeFloat(subjectRecord->entity_id.s32, 0x14, h * 7.0f + 30.0f - subjectRecord->pos_y);
		cm_RequestChangeFloat(subjectRecord->entity_id.s32, 0x1c, 1000.0f - subjectRecord->scale.f32);
		cm_RequestChangeFloat(subjectRecord->entity_id.s32, 0x18, 1000.0f - subjectRecord->pos_z.f32);
		cm_RequestChangeFloat(subjectRecord->entity_id.s32, 0x20, 12.0f - subjectRecord->rotation.f32);
		cm_BeginPacketFieldDelta((char*) subjectRecord, subjectRecord->entity_id.s32);
		for (i = 0; i < 5; i++) {
			ui_b34 = 0;
			cm_AppendCommandSyncField(
				1,
				1,
				(i - (int) cm_PacketDeltaBase) + 0x80 + (int) subjectRecord,
				(char*) &ui_b34
			);
		}
		r = cm_SendSetAttribute();
	}
	io_FormatTextBuffer(
		reportText,
		0x1c4f,
		subjectRecord->entity_index.u16,
		gm_ConvertUnitsToAmount(0x5dc, gm_ActiveTownIndex)
	);
	if (prev != 0) {
		io_FormatTextBuffer(buf, s_6999a8, prev);
		strcat(reportText, buf);
	}
	if (stop != 0) {
		io_FormatTextBuffer(buf, s_6999a8, stop);
		strcat(reportText, buf);
	}
	if (n == 0) {
		return;
	}
	io_FormatTextBuffer(buf, 0x1c50);
	strcat(reportText, buf);
	i = 0;
	if (n <= 0) {
		return;
	}
L_listcun:
	if (i >= 6) {
		if (i >= n) {
			return;
		}
		io_FormatTextBuffer(buf, 0xb6, n - i);
		strcat(reportText, buf);
		return;
	}
	io_FormatTextBuffer(buf, s_6999a8, list[i]);
	strcat(reportText, buf);
	i++;
	if (i < n) {
		goto L_listcun;
	}
}
