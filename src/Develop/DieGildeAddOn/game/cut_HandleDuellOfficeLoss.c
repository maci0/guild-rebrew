#include "Develop/DieGildeAddOn/game/entity_slot.h"
#if defined(REBREW_GOLD)
#define DUEL_ENTITY_TABLE ((int) gm_EntitySlotTable)
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"

char* gm_LookupEntityRecordById(int id);
int srv_GetEntityOfficeSlot(unsigned char* entity, void* role_out, void* slot_out);
int amt_SendOfficeCommand(
	unsigned char id,
	unsigned char* owner_entity,
	unsigned char* setter_entity,
	int office_status,
	int validation_mode
);
void io_FormatTextBuffer(char* output, int format_selector, ...);
int he_PostEntityMessage(int id, int arg, char* text1, unsigned char flags, int value, char* text2);

extern char str_empty[];
/* ADDRESS: GOLD 0x004debe0 */
/* ADDRESS: GOLDDE 0x004debe0 */
void cut_HandleDuellOfficeLoss(char* duel)
{
	int office_slot[6];
	int office_role[6];
	char announcement[0x400];
	char* first_entity;
	char* second_entity;
	char* losing_entity;
	char* recipient_kind;
	int gender_text_id;

	first_entity = gm_LookupEntityRecordById(*(int*) (duel + 0x34));
	second_entity = gm_LookupEntityRecordById(*(int*) (duel + 0x38));
	if (first_entity != 0 && second_entity != 0) {
		losing_entity = second_entity;
		if (!(gm_GetEntitySkill(first_entity, 3) > gm_GetEntitySkill(second_entity, 3))) {
			losing_entity = first_entity;
		}
		if (((ENTITY_SLOT*) losing_entity)->f_166.u8 != 0) {
			if (srv_GetEntityOfficeSlot((unsigned char*) losing_entity, office_role, office_slot) != 0) {
				if (*(int*) (duel + 0xc) ==
					*(int*) (DUEL_ENTITY_TABLE + 4 + gm_LocalPlayerSlot * (int) sizeof(ENTITY_SLOT))) {
					amt_SendOfficeCommand((unsigned char) office_slot[0], 0, 0, 4, 0xff);
					recipient_kind = (char*) (DUEL_ENTITY_TABLE + 2);
					do {
						if (*recipient_kind == 6 || *recipient_kind == 7) {
							if (((ENTITY_SLOT*) losing_entity)->gender.u8 != 0) {
								gender_text_id = 0x10c9;
							}
							else {
								gender_text_id = 0x10c8;
							}
							io_FormatTextBuffer(
								announcement,
								0x10c7,
								((ENTITY_SLOT*) losing_entity)->entity_index.u16,
								gender_text_id
							);
							he_PostEntityMessage(
								((ENTITY_SLOT*) (recipient_kind - 2))->entity_id.s32,
								-1,
								announcement,
								0,
								0x5fe,
								str_empty
							);
						}
						recipient_kind += sizeof(ENTITY_SLOT);
					} while ((int) recipient_kind < DUEL_ENTITY_TABLE + 768 * (int) sizeof(ENTITY_SLOT) + 2);
				}
			}
		}
	}
}
#undef DUEL_ENTITY_TABLE
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
char* gm_LookupEntityRecordById(int id);
int srv_GetEntityOfficeSlot(unsigned char* entity, void* role_out, void* slot_out);
int amt_SendOfficeCommand(
	unsigned char id,
	unsigned char* owner_entity,
	unsigned char* setter_entity,
	int office_status,
	int validation_mode
);
void io_FormatTextBuffer(void* out, int id, ...);
int he_PostEntityMessage(int id, int arg, char* text1, unsigned char flags, int value, char* text2);

extern char str_empty[];

/* ADDRESS: GOLDDETL 0x004ccf10 */
void cut_HandleDuellOfficeLoss(char* duel)
{
	int office_slot[6];
	int office_role[6];
	char announcement[0x400];
	char* first_entity;
	char* second_entity;
	char* losing_entity;
	char* recipient_kind;
	int gender_text_id;

	first_entity = gm_LookupEntityRecordById(*(int*) (duel + 0x34));
	second_entity = gm_LookupEntityRecordById(*(int*) (duel + 0x38));
	if (first_entity != 0 && second_entity != 0) {
		losing_entity = second_entity;
		if (!(gm_GetEntitySkill(first_entity, 3) > gm_GetEntitySkill(second_entity, 3))) {
			losing_entity = first_entity;
		}
		if (((ENTITY_SLOT*) losing_entity)->f_166.u8 != 0) {
			if (srv_GetEntityOfficeSlot((unsigned char*) losing_entity, office_role, office_slot) != 0) {
				if (*(int*) (duel + 0xc) == ((ENTITY_SLOT*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id.s32) {
					amt_SendOfficeCommand((unsigned char) office_slot[0], 0, 0, 4, 0xff);
					recipient_kind = gm_EntitySlotTable + 2;
					do {
						if (*recipient_kind == 6 || *recipient_kind == 7) {
							if (((ENTITY_SLOT*) losing_entity)->gender.u8 != 0) {
								gender_text_id = 0x10c9;
							}
							else {
								gender_text_id = 0x10c8;
							}
							io_FormatTextBuffer(
								announcement,
								0x10c7,
								((ENTITY_SLOT*) losing_entity)->entity_index.u16,
								gender_text_id
							);
							he_PostEntityMessage(
								((ENTITY_SLOT*) (recipient_kind - 2))->entity_id.s32,
								-1,
								announcement,
								0,
								0x5fe,
								str_empty
							);
						}
						recipient_kind += sizeof(ENTITY_SLOT);
					} while ((int) recipient_kind < (int) gm_EntitySlotTable + 768 * (int) sizeof(ENTITY_SLOT) + 2);
				}
			}
		}
	}
}
#endif
