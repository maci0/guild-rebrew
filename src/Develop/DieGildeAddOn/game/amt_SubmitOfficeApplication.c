#include "Develop/game_structs.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/client_data.h"

typedef struct { int v[6]; } OFFICE_APPLICATION_BLOCK;

void __cdecl cm_SendLogAction(char* s);
void __cdecl cm_SendTraceEnd(char* s);
int __cdecl cm_SendAssignOffice(void* info);

typedef struct
{
	int owner; unsigned char sel;
	unsigned char alt;
	unsigned char id;
	char pad3;
	int data[6];
} OFFICE_APPLICATION_INFO;
/* SIZE 0x20 */

extern OFFICE_ROLE_TEMPLATE g_office_role_templates[40];

/* Inferred name; native Gold office application command. */
/* ADDRESS: GOLD 0x004e6180 */
int __cdecl amt_SubmitOfficeApplication(char* entityRecord, int officeKind)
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
	info.id = (unsigned char) officeKind;
	*(OFFICE_APPLICATION_BLOCK*) info.data = *(OFFICE_APPLICATION_BLOCK*) ((char*)g_office_role_templates + amt_OfficeSlots[i].type * 0x18);
	info.sel = 0xff;
	info.alt = 0xff;
	if (info.data[4] != 0) {
		first = 0;
		flag = 0;
		if (amt_OfficeSlots[i].x4 == -1 && amt_OfficeSlots[i].x10 == 3 && amt_OfficeSlots[i].xc < 4) {
			info.owner = *(int*) (entityRecord + 4);
			info.sel = amt_OfficeSlots[i].id;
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
				info.alt = amt_OfficeSlots[i].id;
			} else {
				info.owner = *(int*) (entityRecord + 4);
				info.sel = amt_OfficeSlots[i].id;
				cm_SendLogAction((char*) 0x60028c);
				res = cm_SendAssignOffice(&info);
				cm_SendTraceEnd((char*) 0x60028c);
				return res;
			}
		}
		if (flag) {
			cm_SendLogAction((char*) 0x60028c);
			res = cm_SendAssignOffice(&info);
			cm_SendTraceEnd((char*) 0x60028c);
			return res;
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
	info.sel = amt_OfficeSlots[i].id;
	info.owner = *(int*) (entityRecord + 4);
	cm_SendLogAction((char*) 0x60028c);
	res = cm_SendAssignOffice(&info);
	cm_SendTraceEnd((char*) 0x60028c);
	return res;
}
