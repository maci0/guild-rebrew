/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
extern char str_NACHRICHTEN_HS_82[];
extern char str_empty[];

BUILDING_RECORD* gm_StartFilteredEntitySearch(int, ...);
char* gm_AddObjekt(void);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
void io_FormatTextBuffer(char*, int, ...);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);

void cm_AppendPacketFieldDelta(int, int, int, void*);
void cm_RequestChangeAttribute(void);

/* ADDRESS: GOLDDETL 0x0052f460 */
/* ADDRESS: GOLDDE 0x00540e40 */
void gm_RolloverBuilding0x16Stats(void)
{
	short zero2;
	int zero4;
	BUILDING_RECORD* e;
	unsigned char t;
	unsigned short house;

	e = gm_StartFilteredEntitySearch(1, 5, 0x16);
	while (e != 0) {
		house = e->slot_index.u16;
		if (house != 0xffff && (e->state_flags.c[0] & 1) == 0) {
			zero4 = 0;
			zero2 = 0;
			t = (&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[house])->entity_type;
			if ((t == 6 || t == 7) && e->f_69.s16 > 0) {
				if ((double) *(short*) (((char*) e) + 0x6b) / e->f_69.s16 < 0.5) {
					char text[0x200];

					io_FormatTextBuffer(text, 0x18a1, e, e->f_69.s16, e->f_65.s32);
					he_MessageBoxQuickjump(
						(&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[e->slot_index.u16])->entity_id,
						-1,
						text,
						0,
						0x5fc,
						e->entity_id.s32,
						-1,
						0,
						str_NACHRICHTEN_HS_82
					);
				}
				else {
					char text2[0x200];

					io_FormatTextBuffer(text2, 0x18a2, e, e->f_69.s16, e->f_65.s32);
					he_MessageBoxQuickjump(
						(&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[e->slot_index.u16])->entity_id,
						-1,
						text2,
						0,
						0x5fc,
						e->entity_id.s32,
						-1,
						0,
						str_empty
					);
				}
			}
			cm_BeginPacketFieldDelta((char*) e, e->entity_id.s32);
			cm_AppendPacketFieldDelta(4, 1, ((char*) e) - cm_PacketDeltaBase + 0x6d, ((char*) e) + 0x65);
			cm_AppendPacketFieldDelta(4, 1, ((char*) e) - cm_PacketDeltaBase + 0x65, &zero4);
			cm_AppendPacketFieldDelta(2, 1, ((char*) e) - cm_PacketDeltaBase + 0x6b, &zero2);
			cm_AppendPacketFieldDelta(2, 1, ((char*) e) - cm_PacketDeltaBase + 0x69, &zero2);
			cm_RequestChangeAttribute();
		}
		e = gm_FindNextFilteredEntity();
	}
}
