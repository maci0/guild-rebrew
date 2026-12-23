#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/client_types.h"

#include <string.h>
int gv_FindEntityGraveyardSlot(void*, void**, void**);
int gm_GetEntitySlotIndex(void*, void*);
void gv_RequestAddCandidateToOfficePool(void*, void*, int, int);
void gv_SendSetGraveOwner(void*, void*, int, int);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
int gm_GetBuildingTypeCategory(int);
void cm_SendSetGebBesitzer(int, int, int);
int gm_CalculateGebaeudeValue(void*, int);
void cm_SendCopyEntityData(void*);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
int gm_SumTreasury(void*);
void cm_RequestMoveCredits(int, int, unsigned char, int);
int gm_CalcPersonWealth(unsigned short);
void cm_BeginPacketFieldDelta(void*, int);
void cm_AppendPacketFieldValue(int, int, int, void*);
void cm_AppendPacketFieldDelta(int, int, int, void*);
void cm_RequestChangeAttribute(void);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, int, int, int, char*);

extern char* gm_CityEntity;
extern pos14_7f4c00 gm_GameTime;
extern char* cm_PacketDeltaBase;
extern int gm_SlotTableKindView[768];
extern unsigned char g_entity_base[];

/* ADDRESS: GOLDTL 0x005099e0 */
/* ADDRESS: GOLD 0x00506890 */
/* ADDRESS: GOLDDETL 0x004f4a60 */
/* ADDRESS: GOLDDE 0x00506890 */
void gm_TransferEntityBuildings(void* fromEntity, void* toEntity)
{
	BUILDING_RECORD* ent;
	int cnt;
	void* found;
	int type;
	int i;
	int flag;
	unsigned char pkt[0xf8];
	char buf[0x800];
	void* list[0x80];
	char out[0x1000];
	void* it;
	int val;
	int j;
	int newState;

	cnt = 0;
	if (gv_FindEntityGraveyardSlot(fromEntity, (void**) &ent, &found)) {
		gv_RequestAddCandidateToOfficePool(fromEntity, ent, *(int*) found, gm_GetEntitySlotIndex(ent->f_65.vp, found));
		if (toEntity != 0 && toEntity != (void*) gm_CityEntity &&
			*(int*) ((char*) found + 4) == *(int*) ((char*) fromEntity + 4)) {
			gv_SendSetGraveOwner(toEntity, ent, *(int*) found, gm_GetEntitySlotIndex(ent->f_65.vp, found));
		}
	}
	ent = gm_StartFilteredEntitySearch(1, 4, *(unsigned short*) fromEntity);
	flag = 0;
	while (ent != 0) {
		type = gm_GetBuildingTypeCategory(ent->type.u8);
		if (type == 2) {
			cm_SendSetGebBesitzer(ent->entity_id.s32, *(int*) (gm_CityEntity + 4), *(int*) (gm_CityEntity + 4));
		}
		else {
			cm_SendSetGebBesitzer(ent->entity_id.s32, *(int*) ((char*) toEntity + 4), *(int*) ((char*) toEntity + 4));
			flag = 1;
		}
		if (toEntity == (void*) gm_CityEntity && type != 2 && (((unsigned char*) ent)[0x5a] & 1) == 0) {
			pkt[4] = 0x1b;
			((HE_MESSAGE_HEADER*) pkt)->f_8.s32 = *(int*) (gm_CityEntity + 4);
			((HE_MESSAGE_HEADER*) pkt)->f_c.s32 = -1;
			pkt[0x36] = 2;
			*(int*) (pkt + 0x58) = ent->entity_id.s32;
			*(int*) (pkt + 0x5c) = gm_CalculateGebaeudeValue(ent, *((signed char*) ent + 0x5c));
			cm_SendCopyEntityData(pkt);
			it = gm_EntityIdField;
			do {
				if (*(int*) ((char*) it + 0x168) == (int) ent) {
					if (*(int*) it != *(int*) ((char*) fromEntity + 4)) {
						memset(pkt, 0, 0xf8);
						pkt[4] = 0x31;
						((HE_MESSAGE_HEADER*) pkt)->f_8.s32 = *(int*) (gm_CityEntity + 4);
						((HE_MESSAGE_HEADER*) pkt)->f_c.s32 = ent->entity_id.s32;
						*(int*) (pkt + 0x28) = *(int*) &gm_GameTime;
						*(int*) (pkt + 0x2c) = *(int*) ((char*) &gm_GameTime + 4);
						*(int*) (pkt + 0x30) = *(int*) ((char*) &gm_GameTime + 8);
						pkt[0x36] = 1;
						*(unsigned short*) (pkt + 0x34) = *(unsigned short*) ((char*) &gm_GameTime + 12);
						*(int*) (pkt + 0x58) = *(int*) it;
						cm_SendCopyEntityData(pkt);
					}
				}
				it = ((char*) it + 0x21c);
			} while ((int) it < (int) g_entity_base + 4);
		}
		list[cnt] = ent;
		cnt++;
		ent = gm_FindNextFilteredEntity();
	}
	if (toEntity != (void*) gm_CityEntity) {
		val = gm_SumTreasury(fromEntity);
		newState = 4 + (*((unsigned char*) fromEntity + 2) == 5);
		cm_RequestMoveCredits(*(int*) ((char*) toEntity + 4), -1, gm_ActiveTownIndex, val);
		type = gm_CalcPersonWealth(*(unsigned short*) fromEntity);
		cm_BeginPacketFieldDelta(toEntity, *(int*) ((char*) toEntity + 4));
		cm_AppendPacketFieldValue(4, 1, (int) toEntity - (int) cm_PacketDeltaBase + 0x1a8, &type);
		if (flag != 0 && (*((unsigned char*) toEntity + 2) == 3 || *((unsigned char*) toEntity + 2) == 8 ||
						  *((unsigned char*) toEntity + 2) == 9)) {
			cm_AppendPacketFieldDelta(1, 1, (int) toEntity - (int) cm_PacketDeltaBase + 2, &newState);
		}
		cm_RequestChangeAttribute();
	}
	if (*((unsigned char*) toEntity + 2) != 6 && *((unsigned char*) toEntity + 2) != 7) {
		if ((*((unsigned char*) fromEntity + 2) == 6 || *((unsigned char*) fromEntity + 2) == 7 ||
			 *((unsigned char*) fromEntity + 2) == 5) &&
			toEntity == (void*) gm_CityEntity) {
			it = gm_EntityIdField;
			do {
				if ((*((unsigned char*) it - 2) == 6 || *((unsigned char*) it - 2) == 7) &&
					*(int*) it != *(int*) ((char*) fromEntity + 4)) {
					io_FormatTextBuffer(buf, 0x1c4d, *(unsigned short*) fromEntity);
					he_PostEntityMessage(*(int*) it, -1, (int) buf, 0, 0x5fe, "_NACHRICHTEN_HS_70");
				}
				it = ((char*) it + 0x21c);
			} while ((int) it < (int) g_entity_base + 4);
			return;
		}
		for (i = 0; i < 0x300; i++) {
			for (j = 0; j < 8; j++) {
				if ((*(unsigned char*) (i * 0x21c + (char*) gm_SlotTableKindView) == 6 ||
					 *(unsigned char*) (i * 0x21c + (char*) gm_SlotTableKindView) == 7) &&
					*(int*) ((char*) gm_EntitySlotTable + i * 0x21c + j * 4 + 0x5c) ==
						*(int*) ((char*) fromEntity + 4)) {
					io_FormatTextBuffer(buf, 0x1c4e, *(unsigned short*) fromEntity);
					he_PostEntityMessage(
						*(int*) ((char*) gm_EntityIdField + i * 0x21c),
						-1,
						(int) buf,
						0,
						0x5f4,
						"_NACHRICHTEN_HS_63"
					);
					i = 0x300;
				}
			}
		}
		return;
	}
	io_FormatTextBuffer(out, 0x1c4a, *(unsigned short*) fromEntity);
	if (cnt != 0) {
		io_FormatTextBuffer(buf, 0x1c4b);
		strcat(out, buf);
		for (i = 0; i < cnt; i++) {
			if (i >= 6) {
				if (i < cnt) {
					io_FormatTextBuffer(buf, 0xb6, cnt - i);
					strcat(out, buf);
				}
				break;
			}
			if (((((unsigned char**) list)[i])[0x5a] & 1) == 0) {
				io_FormatTextBuffer(buf, (int) "%1G$A", list[i]);
			}
			strcat(out, buf);
		}
	}
	val = gm_SumTreasury(fromEntity);
	io_FormatTextBuffer(buf, 0x1c4c, val);
	strcat(out, buf);
	he_PostEntityMessage(*(int*) ((char*) toEntity + 4), -1, (int) out, 1, 0x5ff, "_NACHRICHTEN_HS_63");
}
