#include "Develop/DieGildeAddOn/command/cm_assign_office_body.h"
#include "Develop/DieGildeAddOn/game/aemter.h"
#include "Develop/DieGildeAddOn/game/client_data.h"

#include <string.h>
extern char str_Amtsbewerbung[14];

typedef struct {
	int v[6];
} OFFICE_APPLICATION_BLOCK;

void cm_SendLogAction(char* s);
void cm_SendTraceEnd(char* s);
int cm_SendAssignOffice(CM_ASSIGN_OFFICE_BODY* info);

#pragma pack(push, 1)
typedef struct {
	CM_ASSIGN_OFFICE_BODY body;
	char pad7;
	int office_role_template_data[6];
} OFFICE_APPLICATION_INFO;
#pragma pack(pop)
/* SIZE 0x20 */

/* Inferred name; native Gold office application command. */
/* ADDRESS: GOLD 0x004e6180 */
/* ADDRESS: GOLDDE 0x004e6180 */
int amt_SubmitOfficeApplication(char* entityRecord, int officeKind)
{
	OFFICE_APPLICATION_INFO info;
	int i;
	int first;
	int flag;
	int res;

	if (*(unsigned char*) (entityRecord + 0x168) != 0) {
		return -1;
	}
	for (i = 0; i < 0x1e; i++) {
		if (amt_OfficeSlots[i].type == officeKind) {
			break;
		}
	}
	if (i >= 0x1e) {
		return -1;
	}
	info.body.office_kind = officeKind;
	*(OFFICE_APPLICATION_BLOCK*) info.office_role_template_data =
		*(OFFICE_APPLICATION_BLOCK*) ((char*) amt_OfficeRoleTemplates + amt_OfficeSlots[i].type * 0x18);
	info.body.office_slot_id = 0xff;
	info.body.alternate_office_slot_id = 0xff;
	if (info.office_role_template_data[4] != 0) {
		first = 0;
		flag = 0;
		if (amt_OfficeSlots[i].x4 == -1 && amt_OfficeSlots[i].x10 == 3 && amt_OfficeSlots[i].xc < 4) {
			info.body.owner_id = *(int*) (entityRecord + 4);
			info.body.office_slot_id = amt_OfficeSlots[i].id;
			first = 1;
			flag = 1;
		}
		for (i++; i < 0x1e; i++) {
			if (amt_OfficeSlots[i].type == officeKind) {
				break;
			}
		}
		if (i < 0x1e && amt_OfficeSlots[i].x4 == -1 && amt_OfficeSlots[i].x10 == 3 && amt_OfficeSlots[i].xc < 4) {
			if (first) {
				info.body.alternate_office_slot_id = amt_OfficeSlots[i].id;
			}
			else {
				info.body.owner_id = *(int*) (entityRecord + 4);
				info.body.office_slot_id = amt_OfficeSlots[i].id;
			send_assign:
				cm_SendLogAction(str_Amtsbewerbung);
				res = cm_SendAssignOffice(&info.body);
				cm_SendTraceEnd(str_Amtsbewerbung);
				return res;
			}
		}
		if (flag) {
			goto send_assign;
		}
	}
	if (amt_OfficeSlots[i].x4 != -1) {
		return -1;
	}
	if (amt_OfficeSlots[i].x10 != 3) {
		return -1;
	}
	if (amt_OfficeSlots[i].xc >= 4) {
		return -1;
	}
	info.body.owner_id = *(int*) (entityRecord + 4);
	info.body.office_slot_id = amt_OfficeSlots[i].id;
	cm_SendLogAction(str_Amtsbewerbung);
	res = cm_SendAssignOffice(&info.body);
	cm_SendTraceEnd(str_Amtsbewerbung);
	return res;
}
