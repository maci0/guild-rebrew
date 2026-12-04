#include <string.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
int __cdecl gv_FindEntityGraveyardSlot(void *, void **, void **);
int __cdecl gm_GetEntitySlotIndex(void *, void *);
void __cdecl gv_RequestAddCandidateToOfficePool(void *, void *, int, int);
void __cdecl gv_SendSetGraveOwner(void *, void *, int, int);
BUILDING_RECORD*__cdecl gm_StartFilteredEntitySearch(int, int, int);
int __cdecl gm_GetBuildingTypeCategory(int);
void __cdecl cm_SendSetGebBesitzer(int, int, int);
int __cdecl gm_CalculateGebaeudeValue(void *, int);
void __cdecl cm_SendCopyEntityData(void *);
BUILDING_RECORD*__cdecl gm_FindNextFilteredEntity(void);
int __cdecl gm_SumTreasury(void *);
void __cdecl cm_RequestMoveCredits(int, int, unsigned char, int);
int __cdecl gm_CalcPersonWealth(unsigned short);
void __cdecl cm_BeginPacketFieldDelta(void *, int);
void __cdecl cm_AppendPacketFieldValue(int, int, int, void *);
void __cdecl cm_AppendPacketFieldDelta(int, int, int, void *);
void __cdecl cm_RequestChangeAttribute(void);
void __cdecl io_FormatTextBuffer(char *, int, ...);
void __cdecl he_PostEntityMessage(int, int, int, int, int, char *);

extern char *gm_CityEntity;
extern pos14_7f4c00 gm_GameTime;
extern unsigned char gm_ActiveTownIndex;
extern int cm_PacketDeltaBase;
extern char gm_EntitySlotTable[];
extern char gm_EntityIdField[];
extern int gm_SlotTableKindView[768];

/* ADDRESS: GOLDTL 0x005099e0 */
/* ADDRESS: GOLDDE 0x004f4a60 */
void __cdecl gm_TransferEntityBuildings(void *fromEntity, void *toEntity)
{
	BUILDING_RECORD* ent;
	int cnt;
	void *found;
	int type;
	int i;
	int flag;
	unsigned char pkt[0xf8];
	char buf[0x800];
	void *list[0x80];
	char out[0x1000];
	void *it;
	int val;
	int j;
	int newState;

	cnt = 0;
	flag = 0;
	if (gv_FindEntityGraveyardSlot(fromEntity, (void**) &ent, &found)) {
		gv_RequestAddCandidateToOfficePool(fromEntity, ent, *(int *) found,
					 gm_GetEntitySlotIndex(ent->f_65.vp, found));
		if (toEntity != 0 && toEntity != (void *) gm_CityEntity
			&& *(int *) ((char *) found + 4) == *(int *) ((char *) fromEntity + 4)) {
			gv_SendSetGraveOwner(toEntity, ent, *(int *) found,
						 gm_GetEntitySlotIndex(ent->f_65.vp, found));
		}
	}
	ent = gm_StartFilteredEntitySearch(1, 4, *(unsigned short *) fromEntity);
	while (ent != 0) {
		type = gm_GetBuildingTypeCategory(ent->type.u8);
		if (type == 2) {
			cm_SendSetGebBesitzer(ent->entity_id.s32, *(int *) (gm_CityEntity + 4),
						 *(int *) (gm_CityEntity + 4));
		} else {
			cm_SendSetGebBesitzer(ent->entity_id.s32, *(int *) ((char *) toEntity + 4),
						 *(int *) ((char *) toEntity + 4));
			flag = 1;
		}
		if (toEntity == (void *) gm_CityEntity && type != 2 && (((unsigned char *) ent)[0x5a] & 1) == 0) {
			pkt[4] = 0x1b;
			((HE_MESSAGE_HEADER*) pkt)->f_8.s32 = *(int *) (gm_CityEntity + 4);
			((HE_MESSAGE_HEADER*) pkt)->f_c = -1;
			pkt[0x36] = 2;
			*(int *) (pkt + 0x58) = ent->entity_id.s32;
			*(int *) (pkt + 0x5c) = gm_CalculateGebaeudeValue(ent, *((signed char *) ent + 0x5c));
			cm_SendCopyEntityData(pkt);
			it = gm_EntityIdField;
			do {
				if (*(int *) ((char *) it + 0x168) == (int) ent) {
					int recipient = *(int *) it;
					if (recipient != *(int *) ((char *) fromEntity + 4)) {
						memset(pkt, 0, 0xf8);
						pkt[4] = 0x31;
						((HE_MESSAGE_HEADER*) pkt)->f_8.s32 = *(int *) (gm_CityEntity + 4);
						((HE_MESSAGE_HEADER*) pkt)->f_c = ent->entity_id.s32;
						*(pos14_7f4c00 *) (pkt + 0x28) = gm_GameTime;
						pkt[0x36] = 1;
						*(int *) (pkt + 0x58) = recipient;
						cm_SendCopyEntityData(pkt);
					}
				}
				it = ((char *) it + 0x21c);
			} while ((int) it < (int) gm_EntityIdField + 0x65400);
		}
		list[cnt] = ent;
		cnt++;
		ent = gm_FindNextFilteredEntity();
	}
	if (toEntity != (void *) gm_CityEntity) {
		val = gm_SumTreasury(fromEntity);
		newState = 4 + (*((unsigned char *) fromEntity + 2) == 5);
		cm_RequestMoveCredits(*(int *) ((char *) toEntity + 4), -1, gm_ActiveTownIndex, val);
		type = gm_CalcPersonWealth(*(unsigned short *) fromEntity);
		cm_BeginPacketFieldDelta(toEntity, *(int *) ((char *) toEntity + 4));
		cm_AppendPacketFieldValue(4, 1, (int) toEntity - cm_PacketDeltaBase + 0x1a8, &type);
		if (flag != 0
			&& (*((unsigned char *) toEntity + 2) == 3 || *((unsigned char *) toEntity + 2) == 8
				|| *((unsigned char *) toEntity + 2) == 9)) {
			cm_AppendPacketFieldDelta(1, 1, (int) toEntity - cm_PacketDeltaBase + 2, &newState);
		}
		cm_RequestChangeAttribute();
	}
	if (*((unsigned char *) toEntity + 2) != 6 && *((unsigned char *) toEntity + 2) != 7) {
		if ((*((unsigned char *) fromEntity + 2) == 6 || *((unsigned char *) fromEntity + 2) == 7
			 || *((unsigned char *) fromEntity + 2) == 5)
			&& toEntity == (void *) gm_CityEntity) {
			it = gm_EntityIdField;
			do {
				if ((*((unsigned char *) it - 2) == 6 || *((unsigned char *) it - 2) == 7)
					&& *(int *) it != *(int *) ((char *) fromEntity + 4)) {
					io_FormatTextBuffer(buf, 0x1c4d, *(unsigned short *) fromEntity);
					he_PostEntityMessage(*(int *) it, -1, (int) buf, 0, 0x5fe, "_NACHRICHTEN_HS_70");
				}
				it = ((char *) it + 0x21c);
			} while ((int) it < (int) gm_EntityIdField + 0x65400);
			return;
		}
		i = 0;
		do {
			j = 0;
			do {
				if ((*(unsigned char *) (i * 0x21c + (char*) gm_SlotTableKindView) == 6
					 || *(unsigned char *) (i * 0x21c + (char*) gm_SlotTableKindView) == 7)
					&& ((ENTITY_RECORD*) gm_EntitySlotTable)[i].unk_05c[j] == *(int *) ((char *) fromEntity + 4)) {
					io_FormatTextBuffer(buf, 0x1c4e, *(unsigned short *) fromEntity);
					he_PostEntityMessage(*(int *) (i * 0x21c + gm_EntityIdField), -1, (int) buf, 0, 0x5f4,
								 "_NACHRICHTEN_HS_63");
					i = 0x300;
				}
				j++;
			} while (j < 8);
			i++;
		} while (i < 0x300);
		return;
	}
	io_FormatTextBuffer(out, 0x1c4a, *(unsigned short *) fromEntity);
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
			if (((((unsigned char **) list)[i])[0x5a] & 1) == 0) {
				io_FormatTextBuffer(buf, (int) "%1G$A", list[i]);
			}
			strcat(out, buf);
		}
	}
	val = gm_SumTreasury(fromEntity);
	io_FormatTextBuffer(buf, 0x1c4c, val);
	strcat(out, buf);
	he_PostEntityMessage(*(int *) ((char *) toEntity + 4), -1, (int) out, 1, 0x5ff, "_NACHRICHTEN_HS_63");
}
