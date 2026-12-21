#include "Develop/DieGildeAddOn/game/aemter.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
typedef struct Ent {
	unsigned short id;
	unsigned char type;
	char pad3;
	int owner;
	unsigned char alive;
	char pad9[0x166 - 9];
	unsigned char x166;
	char pad167[2];
	unsigned char x169;
	char pad16a[0x1cc - 0x16a];
	int flags;
	char pad1d0[0x21c - 0x1d0];
} Ent;
/* SIZE 0x21c */

typedef struct PRIVILEGE_INCOME_INFO {
	unsigned char a;
	unsigned char b;
	unsigned char c;
	char pad3;
	int va;
	int vb;
	int vc;
} PRIVILEGE_INCOME_INFO;
/* SIZE 0x10 */

#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
extern const float amt_OfficePayLawMultipliers[];
extern int gm_QueuedCommandCount;

int amt_GetRoleTemplate(int idx, OFFICE_ROLE_TEMPLATE* out);
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
char* gm_GetGuildHall(int n);
char* gm_QueryEntities(int, int, int, int, int);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
unsigned short gm_RandomMod(unsigned short);

/* ADDRESS: GOLDTL 0x004fcda0 */
/* ADDRESS: GOLDDETL 0x004e88d0 */
/* ADDRESS: GOLDDE 0x004fa700 */
int amt_ProcessPrivilegeIncome(unsigned short id, int pay, void* out_ptr)
{
	PRIVILEGE_INCOME_INFO* out = out_ptr;
	OFFICE_ROLE_TEMPLATE role_template;
	GM_LAW_ENTRY pay_law;
	float pay_multiplier;
	char* guild_hall;
	int eligible;
	int title_code;
	int amount;

	eligible = 0;
	out->a = (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].class_166);
	out->b = (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].grade);
	if ((*(int*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].flags_1cc) & 0x1000) {
		title_code = 0x26;
	}
	else if ((*(int*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].flags_1cc) & 0x2000) {
		title_code = 0x27;
	}
	else if ((*(int*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].flags_1cc) & 0x800) {
		title_code = 0x25;
	}
	else if ((*(int*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].flags_1cc) & 0x400) {
		title_code = 0x24;
	}
	else {
		title_code = ((*(int*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].flags_1cc) & 0x200) ? 0x23 : 0;
	}
	out->c = title_code;
	out->va = 0;
	out->vb = 0;
	out->vc = 0;
	if ((((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].entity_index) != 0xffff &&
		(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].entity_type) < 0xa &&
		(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].health) > 0 &&
		((((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].class_166) != 0 ||
		 (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].grade) != 0 ||
		 ((*(int*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].flags_1cc) & 0xe00) != 0)) {
		gm_GetLawEntry(0xf, &pay_law);
		pay_multiplier = amt_OfficePayLawMultipliers[pay_law.value];
		amt_GetRoleTemplate((((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].grade), &role_template);
		out->vb = ((role_template.base_pay_units << 5) * pay_multiplier);
		amt_GetRoleTemplate((((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].class_166), &role_template);
		out->va = ((role_template.base_pay_units << 5) * pay_multiplier);
		amt_GetRoleTemplate(out->c, &role_template);
		out->vc = ((role_template.base_pay_units << 5) * pay_multiplier);
		eligible = 1;
		if (pay != 0) {
			guild_hall = gm_GetGuildHall(1);
			if (guild_hall == 0) {
				return 0;
			}
			if (gm_QueryEntities(((BUILDING_RECORD*) guild_hall)->object_list_head.s32, 2, 6, 0, 0x115) == 0) {
				return 0;
			}
			if (out->va != 0) {
				cm_RequestTransferCurrencyNoKill(
					(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].entity_id),
					-1,
					0,
					out->va
				);
				gm_QueuedCommandCount++;
			}
			if (out->vb != 0) {
				cm_RequestTransferCurrencyNoKill(
					(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].entity_id),
					-1,
					0,
					out->vb
				);
				gm_QueuedCommandCount++;
			}
			if (out->vc != 0) {
				cm_RequestTransferCurrencyNoKill(
					(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].entity_id),
					-1,
					0,
					out->vc
				);
				gm_QueuedCommandCount++;
			}
			if ((((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].entity_type) == 3) {
				amount = (gm_RandomMod(((unsigned char) role_template.role_level + 2)) +
						  (unsigned char) role_template.role_level) *
						 6400;
				cm_RequestTransferCurrencyNoKill(
					(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].entity_id),
					-1,
					0,
					amount
				);
				cm_RequestModifyHealth(
					(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].entity_id),
					(unsigned char) role_template.role_level
				);
				gm_QueuedCommandCount += 2;
			}
		}
	}
	return eligible;
}
