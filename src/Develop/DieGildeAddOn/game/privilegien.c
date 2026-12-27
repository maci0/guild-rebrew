/* clang-format off */
#define gm_PrivilegeHandlers gm_PrivilegeHandlers_in_header
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Units/units_storage.h"
#include "Units/d2.v1/d2_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/game_law_record.h"
#undef gm_PrivilegeHandlers
/* clang-format on */

/* SIZE 0x10 */
typedef struct {
	short x0;
	unsigned char b2;
	char pad3;
	int f4;
	int f8;
	int fc;
} Info;

/* The handlers read both arguments through views of their own. */
typedef int (*GM_PRIVILEGE_FN)();

ENTITY_SLOT* gm_LookupEntityRecordById(int entityId);
HE_ACTION_RECORD* he_StartHandlungSearch(int mode, int ownerId, int actionType);
HE_ACTION_RECORD* he_fn_Handlung(void);
int d2_RunProfessionSelectDialog(void*, void*);
int d2_ShowAbsetzenDialog(char*, int*);
void gm_FormatLawName(void*, int);
void d2_RunGegenspionageDialog(char*, int*);
void gm_HandleBekehren(char*, int*);
void gm_HandleWunder(void* rec, void* ctx);
int amt_HandleOfficeSupport(char*, int*);
int d2_OpenVerhoerDialog(void*, void*);
int gm_HandleVerhoerMode2(void*, void*);
int gm_HandleCourtshipCommand(int, int*);
int gm_HandleRankBelow3Privilege(char*, int*);
int he_HandleMedicusRequest(void*, void*);
int he_HandleBeweiseSichtenRequest(void*, void*);
int he_HandleErpressungRequest(void*, void*);
int gm_CheckPrivRank3Building(unsigned char*, int*);
int gm_HandleChooseProfessionCommand(void*, void*);
int gm_HandleIntimidationPrivilege(void*, void*);
int gm_HandleDuelChallengeCommand(void*, void*);
int gm_HandleResidence3Privilege(unsigned char*, int*);
int gm_HandleSkill3Rank4Privilege(void*, void*);
int gm_CheckPrivRank4Credit(void*, void*);
int gm_HandleRank5DomizilPrivilege(unsigned char*, int*);
int gm_HandleSkill3Rank5Privilege(unsigned char*, int*);
int he_HandleDivorceRequest(unsigned char*, int*);
int gm_HandleLoanCapRank6Privilege(void*, void*);
int gm_CheckPrivRank6Courtship(void*, void*);
int gm_HandleOfficeIncomePrivilege(unsigned char*, int*);
int gm_HandleAbsetzenPrivilege(char*, int*);
int gm_HandlePrimaryLawPrivilege(char*, int*);
int gm_HandleSecondaryLawPrivilege(char*, int*);
int gm_HandleOffice0x0bPrivilege(char*, int*);
int gm_HandleTrialImmunityPrivilege(char*, int*);
int gm_HandlePrivilegeSlot23(char*, int*);
int gm_HandlePrivilege24(char*, int*);
int gm_HandlePrivilege25(char*, int*);
int gm_HandleImperialRankPrivilege(unsigned char*, int*);
int gm_HandleOfficeAppealPrivilege(unsigned char*, int*);
int gm_HandleBecircenPrivilege(char*, int*);
int gm_HandleGegenspionagePrivilege(char*, int*);
int gm_HandleKerkermeisterPrivilege(unsigned char*, int*);
int gm_HandleKerkermeisterSecondaryPrivilege(char*, int*);
int gm_HandlePrivilegeSlot32(char*, int*);
int gm_HandleUnterschlagungPrivilege(char*, int*);
int gm_HandleBaumeisterPrivilege(unsigned char*, int*);
int gm_HandleBuergermeisterPrivilege(unsigned char*, int*);
int gm_HandleSeniorGegenspionagePrivilege(char*, int*);
int gm_HandleIncitingHatredPrivilege(unsigned int*, unsigned char*);
int gm_HandleSpionageDurationPrivilege(unsigned char*, int*);
int gm_HandleDrainTargetApPrivilege(char*, int*);
int gm_ObjExpelWorker(char*, int*);
int gm_DispatchBekehrenAction(char*, int*);
int gm_HandleFriedenStiftenPrivilege(char*, int*);
int gm_HandleAbbittePrivilege(char*, int*);
int gm_DispatchCourtTrialAction(char*, int*);
int gm_HandleWunderPrivilege(char*, int*);
int gm_CheckPriv46Rank7(unsigned char*, int*);
int gm_HandleRank8Privilege(unsigned char*, int*);
int gm_HandleRank9Privilege(unsigned char*, int*);
int gm_HandleOfficeSupportPrivilege(char*, int*);
int gm_DispatchVerhoerAction(int, int);
int gm_HandlePrivilege51(char*, int*);
int gm_HandlePrivilege52(void*, void*);
int gm_HandleVerhoerPrivilege(void*, void*);
int gm_HandleHighRolePrivilege(void*, void*);
int gm_HandleVerhoerMode2Privilege(void*, void*);
int gm_HandlePrivilegeSlot56(void*, void*);
int he_HandleExpelWorkersRequest(unsigned char*, int*);

/* Unreferenced privilege text ID table present in all 4 client originals. */
unsigned short gm_PrivilegeTextIds[58] = {
	0x1ce1, 0x1d33, 0x1d3a, 0x1d44, 0x1d50, 0x1d5e, 0x1d35, 0x1d60, 0x1d65, 0x1d84, 0x1d86, 0x1d88,
	0x1d8a, 0x1d8c, 0x1d8e, 0x1d92, 0x1d94, 0x1d96, 0x1d98, 0x1d9d, 0x1d9e, 0x1d9f, 0x1da1, 0x1da3,
	0x1da5, 0x1da7, 0x1da9, 0x1dab, 0x1dad, 0x1db6, 0x1dbb, 0x1dbd, 0x1dbf, 0x1dc1, 0x1dc4, 0x1dc6,
	0x1dc8, 0x1dce, 0x1dd4, 0x1dd6, 0x1ddb, 0x1de0, 0x1de3, 0x1de9, 0x1dec, 0x1df5, 0x1e01, 0x1e03,
	0x1e05, 0x1e07, 0x1e0d, 0x1e11, 0x1e13, 0x1e15, 0x1e1a, 0x1e1c, 0x1e21, 0x1e23,
};

/* ADDRESS: GOLDTL 0x00690478 */
/* ADDRESS: GOLDDETL 0x0063a9f8 */
/* ADDRESS: GOLD 0x00611748 */
/* ADDRESS: GOLDDE 0x00611768 */
GM_PRIVILEGE_FN gm_PrivilegeHandlers[58] = {
	gm_HandleCourtshipCommand,
	gm_HandleRankBelow3Privilege,
	he_HandleMedicusRequest,
	he_HandleBeweiseSichtenRequest,
	he_HandleErpressungRequest,
	gm_CheckPrivRank3Building,
	gm_HandleChooseProfessionCommand,
	gm_HandleIntimidationPrivilege,
	gm_HandleDuelChallengeCommand,
	gm_HandleResidence3Privilege,
	gm_HandleSkill3Rank4Privilege,
	gm_CheckPrivRank4Credit,
	gm_HandleRank5DomizilPrivilege,
	gm_HandleSkill3Rank5Privilege,
	he_HandleDivorceRequest,
	gm_HandleLoanCapRank6Privilege,
	gm_CheckPrivRank6Courtship,
	gm_HandleOfficeIncomePrivilege,
	gm_HandleAbsetzenPrivilege,
	gm_HandlePrimaryLawPrivilege,
	gm_HandleSecondaryLawPrivilege,
	gm_HandleOffice0x0bPrivilege,
	gm_HandleTrialImmunityPrivilege,
	gm_HandlePrivilegeSlot23,
	gm_HandlePrivilege24,
	gm_HandlePrivilege25,
	gm_HandleImperialRankPrivilege,
	gm_HandleOfficeAppealPrivilege,
	gm_HandleBecircenPrivilege,
	gm_HandleGegenspionagePrivilege,
	gm_HandleKerkermeisterPrivilege,
	gm_HandleKerkermeisterSecondaryPrivilege,
	gm_HandlePrivilegeSlot32,
	gm_HandleUnterschlagungPrivilege,
	gm_HandleBaumeisterPrivilege,
	gm_HandleBuergermeisterPrivilege,
	gm_HandleSeniorGegenspionagePrivilege,
	gm_HandleIncitingHatredPrivilege,
	gm_HandleSpionageDurationPrivilege,
	gm_HandleDrainTargetApPrivilege,
	gm_ObjExpelWorker,
	gm_DispatchBekehrenAction,
	gm_HandleFriedenStiftenPrivilege,
	gm_HandleAbbittePrivilege,
	gm_DispatchCourtTrialAction,
	gm_HandleWunderPrivilege,
	gm_CheckPriv46Rank7,
	gm_HandleRank8Privilege,
	gm_HandleRank9Privilege,
	gm_HandleOfficeSupportPrivilege,
	gm_DispatchVerhoerAction,
	gm_HandlePrivilege51,
	gm_HandlePrivilege52,
	gm_HandleVerhoerPrivilege,
	gm_HandleHighRolePrivilege,
	gm_HandleVerhoerMode2Privilege,
	gm_HandlePrivilegeSlot56,
	he_HandleExpelWorkersRequest,
};

/* ADDRESS: GOLD 0x004f4e20 */
/* ADDRESS: GOLDTL 0x004f7210 */
/* ADDRESS: GOLDDETL 0x004e2ff0 */
/* ADDRESS: GOLDDE 0x004f4e20 */
int gm_HandleCourtshipCommand(int entity, int* command)
{
	HE_ACTION_RECORD* e;
	ENTITY_SLOT* s;
	ENTITY_SLOT* p;
	int r;
	int _sr_c;

	_sr_c = (*command == 3 || *command == 1);
	if (_sr_c) {
		if (*(int*) (entity + 0x5c) != -1) {
			s = gm_LookupEntityRecordById(*(int*) (entity + 0x5c));
			if (s == 0) {
				goto fail;
			}
			if (s->health.c != 0 && s->entity_state.c != 0x0f) {
				goto fail;
			}
			r = 2;
		}
		else {
			r = 2;
		}
		if (*command == 3) {
			r = d2_RunCourtshipDialog(entity, command) | 2;
		}
		else if (*command == 1 && *(char*) (entity + 2) == 6) {
			for (e = he_StartHandlungSearch(1, 0, 0x41); e != 0; e = he_fn_Handlung()) {
				if (e->f_ac.s32 == *(int*) (gm_LocalPlayerSlot * 0x21c +
											(int) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)))) {
					p = gm_LookupEntityRecordById(e->f_b0);
					io_FormatTextBuffer((char*) command + 0x14, 0x1ce2, p->entity_index.u16);
					goto done;
				}
			}
			io_FormatTextBuffer((char*) command + 0x14, (int) str_fmt_s, 0x1ce1);
		}
	done:
		return r;
	}
fail:
	return 1;
}

/* ADDRESS: GOLD 0x004f4f20 */
/* ADDRESS: GOLDTL 0x004f7310 */
/* ADDRESS: GOLDDETL 0x004e30f0 */
/* ADDRESS: GOLDDE 0x004f4f20 */
int gm_HandleRankBelow3Privilege(char* entity, int* command)
{
	char buf[0x100];
	int result;

	if (*command != 3 && *command != 1) {
		return 1;
	}
	if (*(unsigned char*) (entity + 0xd) < 3) {
		result = 2;
	}
	else {
		result = 4;
	}
	if (result == 2) {
		if (*command == 3 && entity[2] == 6) {
			io_FormatTextBuffer(buf, 0x1d34, (entity[9] != 0 ? 0x11e : 0x114) + *(unsigned char*) (entity + 0xd));
			d2_ShowPrivilegMessage(buf, 0, 0x657c7);
		}
		else if (*command == 1 && entity[2] == 6) {
			io_FormatTextBuffer((char*) command + 0x14, (int) str_fmt_s, 0x1d33);
		}
	}
	return result;
}

/* ADDRESS: GOLDDETL 0x004e31c0 */
/* ADDRESS: GOLDDE 0x004f4ff0 */
int gm_HandleChooseProfessionCommand(void* entity, void* context)
{
	int result;

	result = 2;
	if (*(int*) context != 3 && *(int*) context != 1) {
		return 1;
	}
	if (*((char*) entity + 2) != 6 && *((char*) entity + 2) != 5) {
		return 1;
	}
	if (*(int*) context == 3 && *((char*) entity + 2) == 6) {
		result = d2_RunProfessionSelectDialog(entity, context) | 2;
	}
	else if (*(int*) context == 1 && *((char*) entity + 2) == 6) {
		io_FormatTextBuffer((char*) context + 0x14, (int) "%s", 0x1d35);
	}
	return result;
}

/* ADDRESS: GOLDDETL 0x004e3240 */
/* ADDRESS: GOLDDE 0x004f5070 */
int he_HandleMedicusRequest(void* entity, void* request)
{
	int mode;

	mode = *(int*) request;
	if (mode == 3 || mode == 1) {
		if ((*((char*) entity + 0x1c8) & 0x40) == 0) {
			if ((double) *(int*) ((char*) entity + 0x24) < -20.0 ||
				(*(int*) ((char*) entity + 0x2c) & 0xfffffff0) != 0) {
				if (mode == 3) {
					return ((int (*)(char*, int*)) d2_ShowMedicusDialog)(entity, request);
				}
				if (mode == 1 && *((char*) entity + 2) == 6) {
					io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1d3a);
				}
				return 2;
			}
		}
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x004e32c0 */
/* ADDRESS: GOLDDE 0x004f50f0 */
int he_HandleBeweiseSichtenRequest(void* entity, void* request)
{
	HE_ACTION_RECORD* p;

	if (*(int*) request != 3 && *(int*) request != 1) {
		return 1;
	}
	if (*((char*) entity + 0x166) == 0xd) {
		return 1;
	}
	p = he_StartHandlungSearch(1, 0, 0x2c);
	while (p != 0) {
		if (p->f_ac.s32 == *(int*) ((char*) entity + 4)) {
			return 1;
		}
		p = he_fn_Handlung();
	}
	if (*(int*) request == 3) {
		d2_RunBeweiseSichtenDialog(entity, request);
		return 2;
	}
	if (*(int*) request == 1 && *((char*) entity + 2) == 6) {
		io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1d44);
	}
	return 2;
}

/* ADDRESS: GOLDDETL 0x004e3360 */
/* ADDRESS: GOLDDE 0x004f5190 */
int he_HandleErpressungRequest(void* entity, void* request)
{
	int mode;

	mode = *(int*) request;
	if (mode != 3 && mode != 1) {
		return 1;
	}
	if (*(int*) ((char*) entity + 0x1c8) & 0x100) {
		return 1;
	}
	if (mode == 3) {
		d2_RunErpressungDialog(entity, request);
		return 2;
	}
	if (mode == 1 && *((char*) entity + 2) == 6) {
		io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1d54);
	}
	return 2;
}

/* ADDRESS: GOLDDETL 0x004e33d0 */
/* ADDRESS: GOLDDE 0x004f5200 */
int gm_CheckPrivRank3Building(unsigned char* entity, int* request)
{
	char buf[0x100];

	if (*request != 3 && *request != 1) {
		return 1;
	}
	if (entity[0xd] > 3) {
		return 4;
	}
	if (entity[0xd] < 3) {
		return 1;
	}
	if (*request == 3 && entity[2] == 6) {
		io_FormatTextBuffer(buf, 0x1d5f, (entity[9] != 0 ? 0x11e : 0x114) + entity[0xd]);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
		return 2;
	}
	if (*request == 1 && entity[2] == 6) {
		io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1d5e);
	}
	return 2;
}

/* ADDRESS: GOLDDETL 0x004e34b0 */
/* ADDRESS: GOLDDE 0x004f52e0 */
int gm_HandleIntimidationPrivilege(void* entity, void* command)
{
	int kind;

	kind = *(int*) command;
	if (kind != 3 && kind != 1) {
		return 1;
	}
	if (*(unsigned char*) ((char*) entity + 0xd) < 3) {
		return 1;
	}
	if (kind == 3) {
		gm_RunIntimidationAction(entity, command);
		return 2;
	}
	if (kind == 1 && *((char*) entity + 2) == 6) {
		io_FormatTextBuffer((char*) command + 0x14, (int) "%s", 0x1d60);
	}
	return 2;
}

/* ADDRESS: GOLDDETL 0x004e3520 */
/* ADDRESS: GOLDDE 0x004f5350 */
int gm_HandleDuelChallengeCommand(void* entity, void* params)
{
	int mode;

	mode = *(int*) params;
	if (mode == 3 || mode == 1) {
		if (*(unsigned char*) ((char*) entity + 0xd) >= 3 && (*(int*) ((char*) entity + 0x1c8) & 0x400) == 0) {
			if (mode == 3) {
				gm_RunDuelChallengeAction(entity, params);
				return 2;
			}
			if (mode == 1 && *((char*) entity + 2) == 6) {
				io_FormatTextBuffer((char*) params + 0x14, (int) "%s", 0x1d65);
			}
			return 2;
		}
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x004e3590 */
/* ADDRESS: GOLDDE 0x004f53c0 */
int gm_HandleResidence3Privilege(unsigned char* entity, int* command)
{
	char buf[0x100];

	if (*command != 3 && *command != 1) {
		return 1;
	}
	if (entity[0xd] > 4) {
		return 4;
	}
	if (entity[0xd] < 4) {
		return 1;
	}
	if (*command == 3 && entity[2] == 6) {
		io_FormatTextBuffer(buf, 0x1d85, (entity[9] != 0 ? 0x11e : 0x114) + entity[0xd]);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
		return 2;
	}
	if (*command == 1 && entity[2] == 6) {
		io_FormatTextBuffer((char*) command + 0x14, (int) "%s", 0x1d84);
	}
	return 2;
}

/* ADDRESS: GOLDDETL 0x004e3670 */
/* ADDRESS: GOLDDE 0x004f54a0 */
int gm_HandleSkill3Rank4Privilege(void* entity, void* request)
{
	char buf[0x200];
	int n;

	if (*(int*) request != 3 && *(int*) request != 1) {
		return 1;
	}
	if (*(unsigned char*) ((char*) entity + 0xd) > 4) {
		return 4;
	}
	if (*(unsigned char*) ((char*) entity + 0xd) < 4) {
		return 1;
	}
	if (*(int*) request == 3 && *((char*) entity + 2) == 6) {
		n = (*((char*) entity + 9) ? 0x11e : 0x114) + (*(unsigned char*) ((char*) entity + 0xd) & 0xff);
		io_FormatTextBuffer(buf, 0x1d87, n);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
		return 2;
	}
	else if (*(int*) request == 1 && *((char*) entity + 2) == 6) {
		io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1d86);
	}
	return 2;
}

/* ADDRESS: GOLDDETL 0x004e3750 */
/* ADDRESS: GOLDDE 0x004f5580 */
int gm_CheckPrivRank4Credit(void* entity, void* params)
{
	char buf[0x200];
	int n;

	if (*(int*) params != 3 && *(int*) params != 1) {
		return 1;
	}
	if (*(unsigned char*) ((char*) entity + 0xd) >= 6) {
		return 4;
	}
	if (*(unsigned char*) ((char*) entity + 0xd) < 4) {
		return 1;
	}
	if (*(int*) params == 3 && *((char*) entity + 2) == 6) {
		n = (*((char*) entity + 9) ? 0x11e : 0x114) + (*(unsigned char*) ((char*) entity + 0xd) & 0xff);
		io_FormatTextBuffer(buf, 0x1d89, n);
		d2_ShowPrivilegMessage(buf, 1, 0x657c7);
		return 2;
	}
	else if (*(int*) params == 1 && *((char*) entity + 2) == 6) {
		io_FormatTextBuffer((char*) params + 0x14, (int) "%s", 0x1d88);
	}
	return 2;
}

/* ADDRESS: GOLDDETL 0x004e3830 */
/* ADDRESS: GOLDDE 0x004f5660 */
int gm_HandleRank5DomizilPrivilege(unsigned char* entity, int* command)
{
	char buf[0x200];

	if (*command != 3 && *command != 1) {
		return 1;
	}
	if (entity[0xd] < 5) {
		return 1;
	}
	if (*command == 3 && entity[2] == 6) {
		io_FormatTextBuffer(buf, 0x1d8b, (entity[9] != 0 ? 0x11e : 0x114) + entity[0xd]);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
		return 2;
	}
	if (*command == 1 && entity[2] == 6) {
		io_FormatTextBuffer((char*) command + 0x14, (int) "%s", 0x1d8a);
	}
	return 2;
}

/* ADDRESS: GOLDDETL 0x004e3900 */
/* ADDRESS: GOLDDE 0x004f5730 */
int gm_HandleSkill3Rank5Privilege(unsigned char* obj, int* request)
{
	char buf[0x200];

	if (*request != 3 && *request != 1) {
		return 1;
	}
	if (obj[0xd] < 5) {
		return 1;
	}
	if (*request == 3 && obj[2] == 6) {
		io_FormatTextBuffer(buf, 0x1d8d, (obj[9] != 0 ? 0x11e : 0x114) + obj[0xd]);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
		return 2;
	}
	if (*request == 1 && obj[2] == 6) {
		io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1d8c);
	}
	return 2;
}

/* ADDRESS: GOLDDETL 0x004e39d0 */
/* ADDRESS: GOLDDE 0x004f5800 */
int he_HandleDivorceRequest(unsigned char* entity, int* request)
{
	int i;
	int id;
	unsigned char* spouse;

	if (*request != 3 && *request != 1) {
		return 1;
	}
	if (entity[0xd] < 5) {
		return 1;
	}
	for (i = 0; i < 768; i++) {
		if (((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_index != 0xffff &&
			(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].class_166 != 0x12 ||
			 ((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].class_166 <= 0x15)) {
			break;
		}
	}
	id = *(int*) (entity + 0x5c);
	if (id == -1) {
		return 1;
	}
	if (i >= 0x300) {
		return 1;
	}
	spouse = (unsigned char*) gm_LookupEntityRecordById(id);
	if (spouse == 0) {
		return 1;
	}
	if (spouse[8] == 0) {
		return 1;
	}
	if (*request == 3) {
		return ((int (*)(char*, int*)) d2_RunDivorceAction)(entity, request);
	}
	if (*request == 1 && entity[2] == 6) {
		io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1d8e);
	}
	return 2;
}

/* ADDRESS: GOLDDETL 0x004e3ab0 */
/* ADDRESS: GOLDDE 0x004f58e0 */
int gm_HandleLoanCapRank6Privilege(void* entity, void* context)
{
	char buf[0x200];
	int n;

	if (*(int*) context != 3 && *(int*) context != 1) {
		return 1;
	}
	if (*(unsigned char*) ((char*) entity + 0xd) < 6) {
		return 1;
	}
	if (*(int*) context == 3 && *((char*) entity + 2) == 6) {
		n = (*((char*) entity + 9) ? 0x11e : 0x114) + (*(unsigned char*) ((char*) entity + 0xd) & 0xff);
		io_FormatTextBuffer(buf, 0x1d93, n);
		d2_ShowPrivilegMessage(buf, 1, 0x657c7);
		return 2;
	}
	else if (*(int*) context == 1 && *((char*) entity + 2) == 6) {
		io_FormatTextBuffer((char*) context + 0x14, (int) "%s", 0x1d92);
	}
	return 2;
}

/* ADDRESS: GOLDDETL 0x004e3b80 */
/* ADDRESS: GOLDDE 0x004f59b0 */
int gm_CheckPrivRank6Courtship(void* entity, void* request)
{
	char buf[0x200];
	int n;

	if (*(int*) request != 3 && *(int*) request != 1) {
		return 1;
	}
	if (*(unsigned char*) ((char*) entity + 0xd) < 6) {
		return 1;
	}
	if (*(int*) request == 3 && *((char*) entity + 2) == 6) {
		n = (*((char*) entity + 9) ? 0x11e : 0x114) + (*(unsigned char*) ((char*) entity + 0xd) & 0xff);
		io_FormatTextBuffer(buf, 0x1d95, n);
		d2_ShowPrivilegMessage(buf, 1, 0x657c7);
		return 2;
	}
	else if (*(int*) request == 1 && *((char*) entity + 2) == 6) {
		io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1d94);
	}
	return 2;
}

/* ADDRESS: GOLDTL 0x004f7e70 */
/* ADDRESS: GOLDDETL 0x004e3c50 */
/* ADDRESS: GOLDDE 0x004f5a80 */
int gm_HandleOfficeIncomePrivilege(unsigned char* entity, int* context)
{
	Info info;
	char buf[0x400];
	int base;

	if (*context != 3 && *context != 1) {
		return 1;
	}
	if (entity[0x166] == 0 && entity[0x169] == 0 && (*(int*) (entity + 0x1cc) & 0xe00) == 0) {
		return 1;
	}
	if (*context == 3 && entity[2] == 6) {
		amt_ProcessPrivilegeIncome(*(short*) entity, 0, &info);
		memset(buf, 0, sizeof(buf));
		base = (entity[9] != 0 ? 0x28 : 0) + 0x253;
		io_FormatTextBuffer(buf, (int) "$Z%s$N", 0x1d96);
		if (entity[0x166] != 0) {
			io_FormatTextBuffer(buf + strlen(buf), 0x1d97, entity[0x166] + base, info.f4);
		}
		if (entity[0x169] != 0) {
			io_FormatTextBuffer(buf + strlen(buf), 0x1d97, entity[0x169] + base, info.f8);
		}
		if (info.b2 != 0) {
			io_FormatTextBuffer(buf + strlen(buf), 0x1d97, info.b2 + base, info.fc);
		}
		d2_ShowPrivilegMessage(buf, 1, 0x657c7);
	}
	else if (*context == 1 && entity[2] == 6) {
		io_FormatTextBuffer((char*) context + 0x14, (int) "%s", 0x1d96);
	}
	return 2;
}

/* ADDRESS: GOLD 0x004f5c30 */
/* ADDRESS: GOLDTL 0x004f8020 */
/* ADDRESS: GOLDDETL 0x004e3e00 */
/* ADDRESS: GOLDDE 0x004f5c30 */
int gm_HandleAbsetzenPrivilege(char* e, int* s)
{
	int r;
	char* p;

	r = 0;
	((char*) s)[0x14] = 0;
	if (*s == 3 || *s == 1) {
		if (e[0x166] == 0) {
			return 1;
		}
		if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1d98);
		}
		if (*(int*) (e + 0x1c8) & 0x200) {
			return 9;
		}
		if (*(int*) (e + 0x1c8) & 0x200000) {
			return 1;
		}
		if (*s == 3) {
			r = d2_ShowAbsetzenDialog(e, s);
		}
		return r | 2;
	}
	if (*s == 4 || *s == 2) {
		if ((*(int*) (e + 0x1c8) & 0x100) == 0 || (p = *(char**) ((char*) s + 0x21c)) == 0) {
			return 1;
		}
		if (p[0x166] == 0) {
			return 1;
		}
		if (*(int*) (p + 0x1c8) & 0x200000) {
			return 1;
		}
		if (*s == 4) {
			r = d2_ShowAbsetzenDialog(e, s);
		}
		else if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1d98);
		}
		return r | 10;
	}
	return 1;
}

/* ADDRESS: GOLD 0x004f5d50 */
/* ADDRESS: GOLDTL 0x004f8140 */
/* ADDRESS: GOLDDETL 0x004e3f20 */
/* ADDRESS: GOLDDE 0x004f5d50 */
int gm_HandlePrimaryLawPrivilege(char* entity, int* context)
{
	GM_LAW_ENTRY rec;
	int result;
	char* other;

	result = 0;
	if (*context == 3 || *context == 1) {
		if (entity[0x166] == 0) {
			return 1;
		}
		if (gm_FindLawByKindAndSub(entity, 1, &rec) == 0) {
			return 1;
		}
		if (entity[2] == 6) {
			gm_FormatLawName((char*) context + 0x14, rec.id);
		}
		if (*(int*) (entity + 0x1c8) & 0x200) {
			return 9;
		}
		if (*(int*) (entity + 0x1c8) & 0x80000) {
			return 1;
		}
		context[1] = rec.id;
		if (*context == 3) {
			*(int*) ((char*) context + 0x214) = 1;
			result = d2_ShowGesetzDialog(entity, context);
		}
		return result | 2;
	}
	if (*context == 4 || *context == 2) {
		if (((*(int*) (entity + 0x1c8) & 0x100) == 0) || ((other = *(char**) ((char*) context + 0x21c)) == 0)) {
			return 1;
		}
		if (other[0x166] == 0) {
			return 1;
		}
		if (*(int*) (other + 0x1c8) & 0x80000) {
			return 1;
		}
		if (gm_FindLawByKindAndSub(other, 1, &rec) == 0) {
			return 1;
		}
		context[1] = rec.id;
		if (*context == 4) {
			*(int*) ((char*) context + 0x214) = 1;
			result = d2_ShowGesetzDialog(entity, context);
		}
		else if (entity[2] == 6) {
			gm_FormatLawName((char*) context + 0x14, rec.id);
		}
		return result | 10;
	}
	return 1;
}

/* ADDRESS: GOLD 0x004f5f00 */
/* ADDRESS: GOLDTL 0x004f82f0 */
/* ADDRESS: GOLDDETL 0x004e40d0 */
/* ADDRESS: GOLDDE 0x004f5f00 */
int gm_HandleSecondaryLawPrivilege(char* e, int* s)
{
	GM_LAW_ENTRY rec;
	int r;
	char* p;

	r = 0;
	if (*s == 3 || *s == 1) {
		if (e[0x166] == 0) {
			return 1;
		}
		if (gm_FindLawByKindAndSub(e, 2, &rec) == 0) {
			return 1;
		}
		if (e[2] == 6) {
			gm_FormatLawName((char*) s + 0x14, rec.id);
		}
		if (*(int*) (e + 0x1c8) & 0x200) {
			return 9;
		}
		if (*(int*) (e + 0x1c8) & 0x100000) {
			return 1;
		}
		s[1] = rec.id;
		if (*s == 3) {
			s[0x85] = 2;
			r = d2_ShowGesetzDialog(e, s);
		}
		return r | 2;
	}
	if (*s == 4 || *s == 2) {
		if ((*(int*) (e + 0x1c8) & 0x100) == 0 || (p = *(char**) ((char*) s + 0x21c)) == 0) {
			return 1;
		}
		if (p[0x166] == 0) {
			return 1;
		}
		if (*(int*) (p + 0x1c8) & 0x100000) {
			return 1;
		}
		if (gm_FindLawByKindAndSub(p, 2, &rec) == 0) {
			return 1;
		}
		s[1] = rec.id;
		if (*s == 4) {
			s[0x85] = 2;
			r = d2_ShowGesetzDialog(e, s);
		}
		else if (e[2] == 6) {
			gm_FormatLawName((char*) s + 0x14, rec.id);
		}
		return r | 10;
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x004e4280 */
/* ADDRESS: GOLDDE 0x004f60b0 */
int gm_HandleOffice0x0bPrivilege(char* entity, int* command)
{
	char buf[512];

	if (*command != 3 && *command != 1) {
		return 1;
	}
	if (entity[0x166] != 0xb) {
		return 1;
	}
	if (*command == 3 && entity[2] == 6) {
		memset(buf, 0, sizeof(buf));
		io_FormatTextBuffer(buf, 0x1da0, entity[9] != 0 ? 0x286 : 0x25e);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
		return 2;
	}
	if (*command == 1 && entity[2] == 6) {
		io_FormatTextBuffer((char*) (command + 5), (int) "%s", 0x1d9f);
	}
	return 2;
}

/* ADDRESS: GOLDTL 0x004f8570 */
/* ADDRESS: GOLDDETL 0x004e4350 */
/* ADDRESS: GOLDDE 0x004f6180 */
/* ADDRESS: GOLD 0x004f6180 */
int gm_HandleTrialImmunityPrivilege(char* entity, int* request)
{
	char buf[0x200];

	if (*request != 3 && *request != 1) {
		return 1;
	}
	if ((unsigned char) entity[0x166] != 0x1b && (unsigned char) entity[0x166] != 0xf &&
		(unsigned char) entity[0x166] != 0x15 && (unsigned char) entity[0x166] != 0xd) {
		return 1;
	}
	if (*request == 3 && entity[2] == 6) {
		memset(buf, 0, 0x200);
		io_FormatTextBuffer(buf, 0x1da2, (entity[9] ? 0x27b : 0x253) + (unsigned char) entity[0x166]);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
		return 2;
	}
	if (*request == 1 && entity[2] == 6) {
		io_FormatTextBuffer(((char*) request) + 0x14, (int) &str_fmt_s, 0x1da1);
	}
	return 2;
}

/* ADDRESS: GOLD 0x004f6270 */
/* ADDRESS: GOLDTL 0x004f8660 */
/* ADDRESS: GOLDDETL 0x004e4440 */
/* ADDRESS: GOLDDE 0x004f6270 */
int gm_HandlePrivilegeSlot23(char* obj, int* msg)
{
	if (*msg != 3 && *msg != 1) {
		return 1;
	}
	if (obj[0x169] != 0x1c) {
		return 1;
	}
	if (*msg == 3 && obj[2] == 6) {
		char buf[0x200];

		memset(buf, 0, sizeof buf);
		io_FormatTextBuffer(buf, 0x1da4, obj[9] ? 0x297 : 0x26f);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
		return 2;
	}
	if (*msg == 1 && obj[2] == 6) {
		io_FormatTextBuffer((char*) msg + 0x14, (int) &str_fmt_s, 0x1da3);
	}
	return 2;
}

/* ADDRESS: GOLDTL 0x004f8730 */
/* ADDRESS: GOLD 0x004f6340 */
/* ADDRESS: GOLDDETL 0x004e4510 */
/* ADDRESS: GOLDDE 0x004f6340 */
int gm_HandlePrivilege24(char* dx, int* si)
{
	unsigned char buf[0x200];

	if (si[0] != 3 && si[0] != 1) {
		return 1;
	}
	if (dx[0x169] != 0x1d) {
		return 1;
	}
	if (si[0] == 3 && dx[2] == 6) {
		memset(buf, 0, 0x200);
		io_FormatTextBuffer(buf, 0x1da6, dx[9] ? 0x298 : 0x270);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
	}
	else if (si[0] == 1 && dx[2] == 6) {
		io_FormatTextBuffer((char*) (si + 5), (int) str_fmt_s, 0x1da5);
	}
	return 2;
}

/* ADDRESS: GOLDTL 0x004f8800 */
/* ADDRESS: GOLD 0x004f6410 */
/* ADDRESS: GOLDDETL 0x004e45e0 */
/* ADDRESS: GOLDDE 0x004f6410 */
int gm_HandlePrivilege25(char* dx, int* si)
{
	unsigned char buf[0x200];

	if (si[0] != 3 && si[0] != 1) {
		return 1;
	}
	if (dx[0x169] != 0x22) {
		return 1;
	}
	if (si[0] == 3 && dx[2] == 6) {
		memset(buf, 0, 0x200);
		io_FormatTextBuffer(buf, 0x1da8, dx[9] ? 0x29d : 0x275);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
	}
	else if (si[0] == 1 && dx[2] == 6) {
		io_FormatTextBuffer((char*) (si + 5), (int) str_fmt_s, 0x1da7);
	}
	return 2;
}

/* ADDRESS: GOLDTL 0x004f88d0 */
/* ADDRESS: GOLD 0x004f64e0 */
/* ADDRESS: GOLDDETL 0x004e46b0 */
/* ADDRESS: GOLDDE 0x004f64e0 */
int gm_HandleImperialRankPrivilege(unsigned char* entity, int* request)
{
	char buf[0x200];

	if (*request != 3 && *request != 1) {
		return 1;
	}
	if (entity[0x169] < 0x1e || entity[0x169] > 0x21) {
		return 1;
	}
	if (*request == 3 && entity[2] == 6) {
		memset(buf, 0, sizeof(buf));
		io_FormatTextBuffer(buf, 0x1daa, (entity[9] ? 0x27b : 0x253) + entity[0x169]);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
		return 2;
	}
	if (*request == 1 && entity[2] == 6) {
		io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1da9);
	}
	return 2;
}

/* ADDRESS: GOLDTL 0x004f89b0 */
/* ADDRESS: GOLD 0x004f65c0 */
/* ADDRESS: GOLDDETL 0x004e4790 */
/* ADDRESS: GOLDDE 0x004f65c0 */
int gm_HandleOfficeAppealPrivilege(unsigned char* entity, int* context)
{
	char buf[0x400];

	if (*context != 3 && *context != 1) {
		return 1;
	}
	if (entity[0x166] != 0x14 && entity[0x166] != 0x18 && entity[0x166] != 0x19) {
		return 1;
	}
	if (*context == 3 && entity[2] == 6) {
		memset(buf, 0, sizeof(buf));
		io_FormatTextBuffer(buf, 0x1dac, (entity[9] ? 0x27b : 0x253) + entity[0x166]);
		d2_ShowPrivilegMessage(buf, 1, 0x657c7);
		return 2;
	}
	if (*context == 1 && entity[2] == 6) {
		io_FormatTextBuffer((char*) context + 0x14, (int) "%s", 0x1dab);
	}
	return 2;
}

/* ADDRESS: GOLD 0x004f66b0 */
/* ADDRESS: GOLDTL 0x004f8aa0 */
/* ADDRESS: GOLDDETL 0x004e4880 */
/* ADDRESS: GOLDDE 0x004f66b0 */
int gm_HandleBecircenPrivilege(char* e, int* s)
{
	char* p;

	if (*s == 3 || *s == 1) {
		if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1dad);
		}
		if (e[0x166] != 0x16 && e[0x166] != 0x19 && e[0x166] != 0x12) {
			return 1;
		}
		if (*(int*) (e + 0x1c8) & 0x200) {
			return 9;
		}
		if (*s == 3) {
			gm_HandleBecircen((char*) e, (char*) s);
		}
		return 2;
	}
	if (*s == 4 || *s == 2) {
		if ((*(int*) (e + 0x1c8) & 0x100) == 0 || (p = *(char**) ((char*) s + 0x21c)) == 0) {
			return 1;
		}
		if (p[0x166] != 0x16 && p[0x166] != 0x19 && p[0x166] != 0x12) {
			return 1;
		}
		if (*s == 4) {
			gm_HandleBecircen((char*) e, (char*) s);
			return 10;
		}
		if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1dad);
		}
		return 10;
	}
	return 1;
}

/* ADDRESS: GOLD 0x004f67c0 */
/* ADDRESS: GOLDTL 0x004f8bb0 */
/* ADDRESS: GOLDDETL 0x004e4990 */
/* ADDRESS: GOLDDE 0x004f67c0 */
int gm_HandleGegenspionagePrivilege(char* entity, int* request)
{
	char* target;

	if (*request == 3 || *request == 1) {
		if (entity[2] == 6) {
			io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1db6);
		}
		if (entity[0x166] != 0x13 && entity[0x166] != 0x14 && entity[0x166] != 0x18 && entity[0x166] != 0x1a) {
			return 1;
		}
		if (*(int*) (entity + 0x1c8) & 0x200) {
			return 9;
		}
		if (*request == 3) {
			((void (*)(char*, int*)) gm_HandleGegenspionage)(entity, request);
		}
		return 2;
	}
	if (*request == 4 || *request == 2) {
		if ((*(int*) (entity + 0x1c8) & 0x100) == 0 || (target = *(char**) ((char*) request + 0x21c)) == 0) {
			return 1;
		}
		if (target[0x166] != 0x13 && target[0x166] != 0x14 && target[0x166] != 0x18 && target[0x166] != 0x1a) {
			return 1;
		}
		if (*request == 4) {
			((void (*)(char*, int*)) gm_HandleGegenspionage)(entity, request);
			return 10;
		}
		if (entity[2] == 6) {
			io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1db6);
		}
		return 10;
	}
	return 1;
}

/* ADDRESS: GOLD 0x004f68d0 */
/* ADDRESS: GOLDDETL 0x004e4aa0 */
/* ADDRESS: GOLDDE 0x004f68d0 */
int gm_HandleKerkermeisterPrivilege(unsigned char* entity, int* context)
{
	char buf[0x400];

	if (*context != 3 && *context != 1) {
		return 1;
	}
	if (entity[0x166] != 0x11) {
		return 1;
	}
	if (*context == 3 && entity[2] == 6) {
		memset(buf, 0, sizeof(buf));
		io_FormatTextBuffer(buf, 0x1dbc, entity[9] != 0 ? 0x28c : 0x264);
		d2_ShowPrivilegMessage(buf, 1, 0x657c7);
		return 2;
	}
	if (*context == 1 && entity[2] == 6) {
		io_FormatTextBuffer((char*) context + 0x14, (int) "%s", 0x1dbb);
	}
	return 2;
}

/* ADDRESS: GOLDTL 0x004f8d90 */
/* ADDRESS: GOLDDETL 0x004e4b70 */
/* ADDRESS: GOLDDE 0x004f69a0 */
int gm_HandleKerkermeisterSecondaryPrivilege(char* entity, int* command)
{
	char buf[0x400];
	char sep;

	if (*command != 3 && *command != 1) {
		return 1;
	}
	if (*(unsigned char*) (entity + 0x166) != 0x11) {
		return 1;
	}
	sep = 6;
	if (*command == 3) {
		if (*(unsigned char*) (entity + 2) == sep) {
			memset(buf, 0, 0x400);
			io_FormatTextBuffer(buf, 0x1dbe, *(unsigned char*) (entity + 9) ? 0x28c : 0x264);
			d2_ShowPrivilegMessage(buf, 1, 0x657c7);
			return 2;
		}
	}
	if (*command == 1) {
		if (*(unsigned char*) (entity + 2) == sep) {
			io_FormatTextBuffer((char*) command + 0x14, (int) str_fmt_s, 0x1dbd);
		}
	}
	return 2;
}

/* ADDRESS: GOLD 0x004f6a70 */
/* ADDRESS: GOLDTL 0x004f8e60 */
/* ADDRESS: GOLDDETL 0x004e4c40 */
/* ADDRESS: GOLDDE 0x004f6a70 */
int gm_HandlePrivilegeSlot32(char* entity, int* context)
{
	char buf[0x400];

	if (context[0] != 3 && context[0] != 1) {
		return 1;
	}
	if (*(unsigned char*) (entity + 0x166) != 0xe && *(unsigned char*) (entity + 0x166) != 0xa) {
		return 1;
	}
	if (context[0] == 3) {
		if (*(unsigned char*) (entity + 2) == 6) {
			memset(buf, 0, sizeof(buf));
			io_FormatTextBuffer(buf, 0x1dc0, *(unsigned short*) entity);
			d2_ShowPrivilegMessage(buf, 1, 0x657c7);
			return 2;
		}
	}
	if (context[0] == 1) {
		if (*(unsigned char*) (entity + 2) == 6) {
			io_FormatTextBuffer((char*) context + 0x14, (int) &str_fmt_s, 0x1dbf);
			return 2;
		}
	}
	return 2;
}

/* ADDRESS: GOLD 0x004f6b40 */
/* ADDRESS: GOLDTL 0x004f8f30 */
/* ADDRESS: GOLDDETL 0x004e4d10 */
/* ADDRESS: GOLDDE 0x004f6b40 */
int gm_HandleUnterschlagungPrivilege(char* e, int* s)
{
	int r;
	char* p;

	r = 0;
	if (*s == 3 || *s == 1) {
		if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1dc1);
		}
		if (e[0x166] != 0xe) {
			return 1;
		}
		if (*(int*) (e + 0x1c8) & 0x200) {
			return 9;
		}
		if (*(int*) (e + 0x1c8) & 0x400000) {
			return 1;
		}
		if (*s == 3) {
			r = d2_RunUnterschlagungDialog(e, s);
		}
		return r | 2;
	}
	if (*s == 4 || *s == 2) {
		if ((*(int*) (e + 0x1c8) & 0x100) == 0 || (p = *(char**) ((char*) s + 0x21c)) == 0) {
			return 1;
		}
		if (p[0x166] != 0xe) {
			return 1;
		}
		if (*(int*) (p + 0x1c8) & 0x400000) {
			return 1;
		}
		if (*s == 4) {
			r = d2_RunUnterschlagungDialog(e, s);
		}
		else if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1dc1);
		}
		return r | 10;
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x004e4e30 */
/* ADDRESS: GOLDDE 0x004f6c60 */
int gm_HandleBaumeisterPrivilege(unsigned char* entity, int* request)
{
	char buf[0x800];

	if (*request != 3 && *request != 1) {
		return 1;
	}
	if (entity[0x166] != 0xa) {
		return 1;
	}
	if (*request == 3 && entity[2] == 6) {
		memset(buf, 0, sizeof(buf));
		((void (*)(void*, int, short)) io_FormatTextBuffer)(buf, 0x1dc5, *(short*) entity);
		d2_ShowPrivilegMessage(buf, 2, 0x657c7);
		return 2;
	}
	if (*request == 1 && entity[2] == 6) {
		io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1dc4);
	}
	return 2;
}

/* ADDRESS: GOLDDETL 0x004e4f00 */
/* ADDRESS: GOLDDE 0x004f6d30 */
int gm_HandleBuergermeisterPrivilege(unsigned char* entity, int* command)
{
	char buf[0x800];

	if (*command != 3 && *command != 1) {
		return 1;
	}
	if (entity[0x166] != 0xf) {
		return 1;
	}
	if (*command == 3 && entity[2] == 6) {
		memset(buf, 0, sizeof(buf));
		((void (*)(void*, int, short)) io_FormatTextBuffer)(buf, 0x1dc7, *(short*) entity);
		d2_ShowPrivilegMessage(buf, 2, 0x657c7);
		return 2;
	}
	if (*command == 1 && entity[2] == 6) {
		io_FormatTextBuffer((char*) command + 0x14, (int) "%s", 0x1dc6);
	}
	return 2;
}

/* ADDRESS: GOLD 0x004f6e00 */
/* ADDRESS: GOLDTL 0x004f91f0 */
/* ADDRESS: GOLDDETL 0x004e4fd0 */
/* ADDRESS: GOLDDE 0x004f6e00 */
int gm_HandleSeniorGegenspionagePrivilege(char* e, int* s)
{
	char* p;

	if (*s == 3 || *s == 1) {
		if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1dc8);
		}
		if (e[0x166] != 0xf && e[0x166] != 0x15 && e[0x166] != 0x1b) {
			return 1;
		}
		if (*(int*) (e + 0x1c8) & 0x200) {
			return 9;
		}
		if (*s == 3) {
			d2_RunGegenspionageDialog(e, s);
		}
		return 2;
	}
	if (*s == 4 || *s == 2) {
		if ((*(int*) (e + 0x1c8) & 0x100) == 0 || (p = *(char**) ((char*) s + 0x21c)) == 0) {
			return 1;
		}
		if (p[0x166] != 0xf && p[0x166] != 0x15 && p[0x166] != 0x1b) {
			return 1;
		}
		if (*s == 4) {
			d2_RunGegenspionageDialog(e, s);
			return 10;
		}
		if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1dc8);
		}
		return 10;
	}
	return 1;
}

/* player: entity record (kind +2, office +0x166, flags +0x1c8); msg: request
 * (state +0, text +0x14, target entity +0x21c). */
/* ADDRESS: GOLDTL 0x004f9300 */
/* ADDRESS: GOLD 0x004f6f10 */
/* ADDRESS: GOLDDETL 0x004e50e0 */
/* ADDRESS: GOLDDE 0x004f6f10 */
int gm_HandleIncitingHatredPrivilege(unsigned int* player, unsigned char* msg)
{
	int state;
	int ent;

	state = *(int*) msg;
	if (state == 3 || state == 1) {
		if (*((char*) player + 2) == 6) {
			io_FormatTextBuffer((char*) msg + 0x14, (int) str_fmt_s, 0x1dce);
		}
		if (*((char*) player + 0x166) != 0x18) {
			return 1;
		}
		if (*(int*) ((char*) player + 0x1c8) & 0x200) {
			return 9;
		}
		if (*(int*) msg == 3) {
			d2_ShowIncitingHatredDialog((char*) player, (char*) msg);
		}
		return 2;
	}
	if (state == 4 || state == 2) {
		ent = 0;
		if (*(int*) ((char*) player + 0x1c8) & 0x100) {
			ent = *(int*) ((char*) msg + 0x21c);
			if (ent != 0) {
				if (*(unsigned char*) (ent + 0x166) != 0x18) {
					return 1;
				}
				if (state == 4) {
					d2_ShowIncitingHatredDialog((char*) player, (char*) msg);
					return 0xa;
				}
				if (*((char*) player + 2) == 6) {
					io_FormatTextBuffer((char*) msg + 0x14, (int) str_fmt_s, 0x1dce);
				}
				return 0xa;
			}
		}
		return 1;
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x004e51d0 */
/* ADDRESS: GOLDDE 0x004f7000 */
int gm_HandleSpionageDurationPrivilege(unsigned char* entity, int* request)
{
	char buf[0x400];

	if (*request != 3 && *request != 1) {
		return 1;
	}
	if (entity[0x166] != 0x17 && entity[0x166] != 0x13) {
		return 1;
	}
	if (*request == 3 && entity[2] == 6) {
		memset(buf, 0, sizeof(buf));
		io_FormatTextBuffer(buf, 0x1dd5, (entity[9] != 0 ? 0x27b : 0x253) + entity[0x166]);
		d2_ShowPrivilegMessage(buf, 1, 0x657c7);
		return 2;
	}
	if (*request == 1 && entity[2] == 6) {
		io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1dd4);
	}
	return 2;
}

/* ADDRESS: GOLD 0x004f70f0 */
/* ADDRESS: GOLDTL 0x004f94e0 */
/* ADDRESS: GOLDDETL 0x004e52c0 */
/* ADDRESS: GOLDDE 0x004f70f0 */
int gm_HandleDrainTargetApPrivilege(char* e, int* s)
{
	char* p;

	if (*s == 3 || *s == 1) {
		if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1dd6);
		}
		if (e[0x166] != 0x17 && e[0x166] != 0x13 && e[0x166] != 0x14 && e[0x166] != 0xd) {
			return 1;
		}
		if (*(int*) (e + 0x1c8) & 0x200) {
			return 9;
		}
		if (*s == 3) {
			gm_HandleDrainTargetAP((unsigned char*) e, (char*) s);
		}
		return 2;
	}
	if (*s == 4 || *s == 2) {
		if ((*(int*) (e + 0x1c8) & 0x100) == 0 || (p = *(char**) ((char*) s + 0x21c)) == 0) {
			return 1;
		}
		if (p[0x166] != 0x17 && p[0x166] != 0x13 && p[0x166] != 0x14 && p[0x166] != 0xd) {
			return 1;
		}
		if (*s == 4) {
			gm_HandleDrainTargetAP((unsigned char*) e, (char*) s);
			return 10;
		}
		if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1dd6);
		}
		return 10;
	}
	return 1;
}

/* ADDRESS: GOLD 0x004f7200 */
/* ADDRESS: GOLDTL 0x004f95f0 */
/* ADDRESS: GOLDDETL 0x004e53d0 */
/* ADDRESS: GOLDDE 0x004f7200 */
int gm_ObjExpelWorker(char* e, int* s)
{
	char* p;

	if (*s == 3 || *s == 1) {
		if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1ddb);
		}
		if (e[0x166] != 0x16 && e[0x166] != 0x19) {
			return 1;
		}
		if (*(int*) (e + 0x1c8) & 0x200) {
			return 9;
		}
		if (*s == 3) {
			d2_ShowExpelWorkerDialog(e, s);
		}
		return 2;
	}
	if (*s == 4 || *s == 2) {
		if ((*(int*) (e + 0x1c8) & 0x100) == 0 || (p = *(char**) ((char*) s + 0x21c)) == 0) {
			return 1;
		}
		if (p[0x166] != 0x16 && p[0x166] != 0x19) {
			return 1;
		}
		if (*s == 4) {
			d2_ShowExpelWorkerDialog(e, s);
			return 10;
		}
		if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1ddb);
		}
		return 10;
	}
	return 1;
}

/* ADDRESS: GOLD 0x004f7300 */
/* ADDRESS: GOLDTL 0x004f96f0 */
/* ADDRESS: GOLDDETL 0x004e54d0 */
/* ADDRESS: GOLDDE 0x004f7300 */
int gm_DispatchBekehrenAction(char* e, int* s)
{
	char* p;

	if (*s == 3 || *s == 1) {
		if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1de0);
		}
		if (e[0x166] != 0x15 && e[0x166] != 0x1a) {
			return 1;
		}
		if (*(int*) (e + 0x1c8) & 0x200) {
			return 9;
		}
		if (*s == 3) {
			gm_HandleBekehren(e, s);
		}
		return 2;
	}
	if (*s == 4 || *s == 2) {
		if ((*(int*) (e + 0x1c8) & 0x100) == 0 || (p = *(char**) ((char*) s + 0x21c)) == 0) {
			return 1;
		}
		if (p[0x166] != 0x15 && p[0x166] != 0x1a) {
			return 1;
		}
		if (*s == 4) {
			gm_HandleBekehren(e, s);
			return 10;
		}
		if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1de0);
		}
		return 10;
	}
	return 1;
}

/* ADDRESS: GOLD 0x004f7400 */
/* ADDRESS: GOLDTL 0x004f97f0 */
/* ADDRESS: GOLDDETL 0x004e55d0 */
/* ADDRESS: GOLDDE 0x004f7400 */
int gm_HandleFriedenStiftenPrivilege(char* rec, int* ctx)
{
	int action;

	action = *ctx;
	if (action == 3 || action == 1) {
		if (rec[2] == 6) {
			io_FormatTextBuffer((char*) &ctx[5], (int) &str_fmt_s, 0x1de3);
		}
		if (rec[0x166] != 0x1b) {
			return 1;
		}
		if (*(unsigned int*) (rec + 0x1c8) & 0x200) {
			return 9;
		}
		if (*ctx == 3) {
			gm_HandleFriedenStiften((unsigned char*) rec, (char*) ctx);
		}
		return 2;
	}
	if (action == 4 || action == 2) {
		if (!(*(unsigned int*) (rec + 0x1c8) & 0x100) || !ctx[0x87]) {
			return 1;
		}
		if (*(char*) (ctx[0x87] + 0x166) != 0x1b) {
			return 1;
		}
		if (action == 4) {
			gm_HandleFriedenStiften((unsigned char*) rec, (char*) ctx);
			return 10;
		}
		if (rec[2] == 6) {
			io_FormatTextBuffer((char*) &ctx[5], (int) &str_fmt_s, 0x1de3);
		}
		return 10;
	}
	return 1;
}

/* ADDRESS: GOLD 0x004f74f0 */
/* ADDRESS: GOLDTL 0x004f98e0 */
/* ADDRESS: GOLDDETL 0x004e56c0 */
/* ADDRESS: GOLDDE 0x004f74f0 */
int gm_HandleAbbittePrivilege(char* rec, int* ctx)
{
	int action;

	action = *ctx;
	if (action == 3 || action == 1) {
		if (rec[2] == 6) {
			io_FormatTextBuffer((char*) &ctx[5], (int) &str_fmt_s, 0x1de9);
		}
		if (rec[0x166] != 0x18) {
			return 1;
		}
		if (*(unsigned int*) (rec + 0x1c8) & 0x200) {
			return 9;
		}
		if (*ctx == 3) {
			gm_HandleAbbitte((unsigned char*) rec, (char*) ctx);
		}
		return 2;
	}
	if (action == 4 || action == 2) {
		if (!(*(unsigned int*) (rec + 0x1c8) & 0x100) || !ctx[0x87]) {
			return 1;
		}
		if (*(char*) (ctx[0x87] + 0x166) != 0x18) {
			return 1;
		}
		if (action == 4) {
			gm_HandleAbbitte((unsigned char*) rec, (char*) ctx);
			return 10;
		}
		if (rec[2] == 6) {
			io_FormatTextBuffer((char*) &ctx[5], (int) &str_fmt_s, 0x1de9);
		}
		return 10;
	}
	return 1;
}

/* ADDRESS: GOLD 0x004f75e0 */
/* ADDRESS: GOLDTL 0x004f99d0 */
/* ADDRESS: GOLDDETL 0x004e57b0 */
/* ADDRESS: GOLDDE 0x004f75e0 */
int gm_DispatchCourtTrialAction(char* e, int* s)
{
	char* p;

	if (*s == 3 || *s == 1) {
		if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1dec);
		}
		if (e[0x166] != 0x12 && e[0x166] != 0x16) {
			return 1;
		}
		if (*(int*) (e + 0x1c8) & 0x200) {
			return 9;
		}
		if (*s == 3) {
			d2_RunBeweiseSichtenAltDialog((unsigned char*) e, (char*) s);
		}
		return 2;
	}
	if (*s == 4 || *s == 2) {
		if ((*(int*) (e + 0x1c8) & 0x100) == 0 || (p = *(char**) ((char*) s + 0x21c)) == 0) {
			return 1;
		}
		if (p[0x166] != 0x12 && p[0x166] != 0x16) {
			return 1;
		}
		if (*s == 4) {
			d2_RunBeweiseSichtenAltDialog((unsigned char*) e, (char*) s);
			return 10;
		}
		if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1dec);
		}
		return 10;
	}
	return 1;
}

/* ADDRESS: GOLD 0x004f76e0 */
/* ADDRESS: GOLDTL 0x004f9ad0 */
/* ADDRESS: GOLDDETL 0x004e58b0 */
/* ADDRESS: GOLDDE 0x004f76e0 */
int gm_HandleWunderPrivilege(char* rec, int* ctx)
{
	int action;

	action = *ctx;
	if (action == 3 || action == 1) {
		if (rec[2] == 6) {
			io_FormatTextBuffer((char*) &ctx[5], (int) &str_fmt_s, 0x1df5);
		}
		if (rec[0x166] != 0x1a) {
			return 1;
		}
		if (*(unsigned int*) (rec + 0x1c8) & 0x200) {
			return 9;
		}
		if (*ctx == 3) {
			gm_HandleWunder(rec, ctx);
		}
		return 2;
	}
	if (action == 4 || action == 2) {
		if (!(*(unsigned int*) (rec + 0x1c8) & 0x100) || !ctx[0x87]) {
			return 1;
		}
		if (*(char*) (ctx[0x87] + 0x166) != 0x1a) {
			return 1;
		}
		if (action == 4) {
			gm_HandleWunder(rec, ctx);
			return 10;
		}
		if (rec[2] == 6) {
			io_FormatTextBuffer((char*) &ctx[5], (int) &str_fmt_s, 0x1df5);
		}
		return 10;
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x004e59a0 */
/* ADDRESS: GOLDDE 0x004f77d0 */
int gm_CheckPriv46Rank7(unsigned char* obj, int* request)
{
	char buf[0x100];

	if (*request != 3 && *request != 1) {
		return 1;
	}
	if (obj[0xd] > 7) {
		return 4;
	}
	if (obj[0xd] < 7) {
		return 1;
	}
	if (*request == 3 && obj[2] == 6) {
		io_FormatTextBuffer(buf, 0x1e02, (obj[9] != 0 ? 0x11e : 0x114) + obj[0xd]);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
		return 2;
	}
	if (*request == 1 && obj[2] == 6) {
		io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1e01);
	}
	return 2;
}

/* ADDRESS: GOLDDETL 0x004e5a80 */
/* ADDRESS: GOLDDE 0x004f78b0 */
int gm_HandleRank8Privilege(unsigned char* entity, int* context)
{
	char buf[0x100];

	if (*context != 3 && *context != 1) {
		return 1;
	}
	if (entity[0xd] > 8) {
		return 4;
	}
	if (entity[0xd] < 8) {
		return 1;
	}
	if (*context == 3 && entity[2] == 6) {
		io_FormatTextBuffer(buf, 0x1e04, (entity[9] != 0 ? 0x11e : 0x114) + entity[0xd]);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
		return 2;
	}
	if (*context == 1 && entity[2] == 6) {
		io_FormatTextBuffer((char*) context + 0x14, (int) "%s", 0x1e03);
	}
	return 2;
}

/* ADDRESS: GOLDDETL 0x004e5b60 */
/* ADDRESS: GOLDDE 0x004f7990 */
int gm_HandleRank9Privilege(unsigned char* entity, int* command)
{
	char buf[0x100];

	if (*command != 3 && *command != 1) {
		return 1;
	}
	if (entity[0xd] < 9) {
		return 1;
	}
	if (*command == 3 && entity[2] == 6) {
		io_FormatTextBuffer(buf, 0x1e06, (entity[9] != 0 ? 0x11e : 0x114) + entity[0xd]);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
		return 2;
	}
	if (*command == 1 && entity[2] == 6) {
		io_FormatTextBuffer((char*) command + 0x14, (int) "%s", 0x1e05);
	}
	return 2;
}

/* ADDRESS: GOLD 0x004f7a60 */
/* ADDRESS: GOLDTL 0x004f9e50 */
/* ADDRESS: GOLDDETL 0x004e5c30 */
/* ADDRESS: GOLDDE 0x004f7a60 */
int gm_HandleOfficeSupportPrivilege(char* e, int* s)
{
	int r;
	char* p;

	r = 0;
	((char*) s)[0x14] = 0;
	if (*s == 3 || *s == 1) {
		if ((*(int*) (e + 0x1cc) & 0x800) == 0) {
			return 1;
		}
		if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1e07);
		}
		if (*(int*) (e + 0x1c8) & 0x200) {
			return 9;
		}
		if (*(int*) (e + 0x1cc) & 0x80000) {
			return 1;
		}
		if (*s == 3) {
			r = amt_HandleOfficeSupport(e, s);
		}
		return r | 2;
	}
	if (*s == 4 || *s == 2) {
		if ((*(int*) (e + 0x1c8) & 0x100) == 0 || (p = *(char**) ((char*) s + 0x21c)) == 0) {
			return 1;
		}
		if ((*(int*) (p + 0x1cc) & 0x800) == 0) {
			return 1;
		}
		if (*(int*) (p + 0x1cc) & 0x80000) {
			return 1;
		}
		if (*s == 4) {
			r = amt_HandleOfficeSupport(e, s);
		}
		else if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1e07);
		}
		return r | 10;
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x004f9f70 */
/* ADDRESS: GOLDDETL 0x004e5d50 */
/* ADDRESS: GOLDDE 0x004f7b80 */
/* ADDRESS: GOLD 0x004f7b80 */
int gm_DispatchVerhoerAction(int actor, int req)
{
	int res;
	int mode;
	int* target;

	mode = *(int*) req;
	res = 0;
	*(char*) (req + 0x14) = 0;
	if (mode == 3 || mode == 1) {
		if ((*(int*) (actor + 0x1cc) & 0x800) == 0) {
			return 1;
		}
		if (*(char*) (actor + 2) == 6) {
			io_FormatTextBuffer((char*) (req + 0x14), (int) "%s", 0x1e0d);
		}
		if (*(int*) (actor + 0x1c8) & 0x200) {
			return 9;
		}
		if (*(int*) (actor + 0x1cc) & 0x40000) {
			return 1;
		}
		if (*(int*) req == 3) {
			res = gm_HandleVerhoer((char*) actor, (char*) req);
		}
		return res | 2;
	}
	if (mode == 4 || mode == 2) {
		if ((*(int*) (actor + 0x1c8) & 0x100) == 0 || *(int**) (req + 0x21c) == 0) {
			return 1;
		}
		target = *(int**) (req + 0x21c);
		if ((*(int*) ((char*) target + 0x1cc) & 0x800) == 0) {
			return 1;
		}
		if (*(int*) ((char*) target + 0x1cc) & 0x40000) {
			return 1;
		}
		if (mode == 4) {
			res = gm_HandleVerhoer((char*) actor, (char*) req);
		}
		else if (*(char*) (actor + 2) == 6) {
			io_FormatTextBuffer((char*) (req + 0x14), (int) "%s", 0x1e0d);
		}
		return res | 0xa;
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x004fa090 */
/* ADDRESS: GOLDDETL 0x004e5e70 */
/* ADDRESS: GOLDDE 0x004f7ca0 */
/* ADDRESS: GOLD 0x004f7ca0 */
int gm_HandlePrivilege51(char* entity, int* request)
{
	char buf[0x100];
	int* pa;
	int flags;
	char kind;

	pa = request;
	if (*pa != 3 && *pa != 1) {
		return 1;
	}
	flags = *(int*) (entity + 0x1cc);
	if (!(flags & 0x800)) {
		return 1;
	}
	kind = 6;
	if (*pa == 3) {
		if (*(unsigned char*) (entity + 2) == kind) {
			io_FormatTextBuffer(buf, 0x1e12, *(unsigned char*) (entity + 9) ? 0x2a0 : 0x278);
			d2_ShowPrivilegMessage(buf, 0, 0x657c7);
			return 2;
		}
	}
	if (*pa == 1) {
		if (*(unsigned char*) (entity + 2) == kind) {
			io_FormatTextBuffer((char*) pa + 0x14, (int) &str_fmt_s, 0x1e11);
		}
	}
	return 2;
}

/* ADDRESS: GOLD 0x004f7d70 */
/* ADDRESS: GOLDTL 0x004fa160 */
/* ADDRESS: GOLDDETL 0x004e5f40 */
/* ADDRESS: GOLDDE 0x004f7d70 */
int gm_HandlePrivilege52(void* entity, void* request)
{
	char buf[0x100];

	if (*(int*) request != 3 && *(int*) request != 1) {
		return 1;
	}
	if ((*(unsigned int*) ((char*) entity + 0x1cc) & 0x800) == 0) {
		return 1;
	}
	if (*(int*) request == 3 && *((char*) entity + 2) == 6) {
		io_FormatTextBuffer(buf, 0x1e14, 0x278 + (*((char*) entity + 9) != 0 ? 0x28 : 0), 0x16b9);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
		return 2;
	}
	if (*(int*) request == 1 && *((char*) entity + 2) == 6) {
		io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1e13);
	}
	return 2;
}

/* ADDRESS: GOLDDETL 0x004e6010 */
/* ADDRESS: GOLDDE 0x004f7e40 */
int gm_HandleVerhoerPrivilege(void* entity, void* request)
{
	int result;

	result = 0;
	*((char*) request + 0x14) = 0;
	if (*(int*) request != 3 && *(int*) request != 1) {
		return 1;
	}
	if ((*(unsigned int*) ((char*) entity + 0x1c8) & 0x100) != 0) {
		return 1;
	}
	if ((*(unsigned int*) ((char*) entity + 0x1cc) & 0x200) == 0) {
		return 1;
	}
	if (*((char*) entity + 2) == 6) {
		io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1e15);
	}
	if ((*(unsigned int*) ((char*) entity + 0x1c8) & 0x200) != 0) {
		return 9;
	}
	if ((*(unsigned int*) ((char*) entity + 0x1c8) & 0x40000) != 0) {
		return 1;
	}
	if (*(int*) request == 3) {
		result = d2_OpenVerhoerDialog(entity, request);
	}
	return result | 2;
}

/* ADDRESS: GOLD 0x004f7ef0 */
/* ADDRESS: GOLDTL 0x004fa2e0 */
/* ADDRESS: GOLDDETL 0x004e60c0 */
/* ADDRESS: GOLDDE 0x004f7ef0 */
int gm_HandleHighRolePrivilege(void* entity, void* params)
{
	char buf[0x100];

	if (*(int*) params != 3 && *(int*) params != 1) {
		return 1;
	}
	if ((*(unsigned int*) ((char*) entity + 0x1cc) & 0x200) == 0) {
		return 1;
	}
	if (*(int*) params == 3 && *((char*) entity + 2) == 6) {
		io_FormatTextBuffer(buf, 0x1e1b, 0x276 + (*((char*) entity + 9) != 0 ? 0x28 : 0), 0x16ba);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
		return 2;
	}
	if (*(int*) params == 1 && *((char*) entity + 2) == 6) {
		io_FormatTextBuffer((char*) params + 0x14, (int) "%s", 0x1e1a);
	}
	return 2;
}

/* ADDRESS: GOLD 0x004f7fc0 */
/* ADDRESS: GOLDTL 0x004fa3b0 */
/* ADDRESS: GOLDDETL 0x004e6190 */
/* ADDRESS: GOLDDE 0x004f7fc0 */
int gm_HandleVerhoerMode2Privilege(void* obj, void* request)
{
	int r;

	r = 0;
	*((char*) request + 0x14) = 0;
	if (*(int*) request != 3 && *(int*) request != 1) {
		return 1;
	}
	if ((*(unsigned int*) ((char*) obj + 0x1c8) & 0x100) != 0) {
		return 1;
	}
	if ((*(unsigned int*) ((char*) obj + 0x1cc) & 0x400) == 0) {
		return 1;
	}
	if (*((char*) obj + 2) == 6) {
		io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1e1c);
	}
	if ((*(unsigned int*) ((char*) obj + 0x1c8) & 0x200) != 0) {
		return 9;
	}
	if ((*(unsigned int*) ((char*) obj + 0x1c8) & 0x40000) != 0) {
		return 1;
	}
	if (*(int*) request == 3) {
		r = gm_HandleVerhoerMode2(obj, request);
	}
	return r | 2;
}

/* ADDRESS: GOLD 0x004f8070 */
/* ADDRESS: GOLDTL 0x004fa460 */
/* ADDRESS: GOLDDETL 0x004e6240 */
/* ADDRESS: GOLDDE 0x004f8070 */
int gm_HandlePrivilegeSlot56(void* entity, void* context)
{
	char buf[0x100];

	if (*(int*) context != 3 && *(int*) context != 1) {
		return 1;
	}
	if ((*(unsigned int*) ((char*) entity + 0x1cc) & 0x400) == 0) {
		return 1;
	}
	if (*(int*) context == 3 && *((char*) entity + 2) == 6) {
		io_FormatTextBuffer(buf, 0x1e22, 0x277 + (*((char*) entity + 9) != 0 ? 0x28 : 0), 0x16bb);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
		return 2;
	}
	if (*(int*) context == 1 && *((char*) entity + 2) == 6) {
		io_FormatTextBuffer((char*) context + 0x14, (int) "%s", 0x1e21);
	}
	return 2;
}

/* ADDRESS: GOLDDETL 0x004e6310 */
/* ADDRESS: GOLDDE 0x004f8140 */
int he_HandleExpelWorkersRequest(unsigned char* entity, int* context)
{
	int result;

	result = 2;
	if ((*context == 3 || *context == 1) && entity[0x166] != 0 && entity[0x166] <= 0x1b) {
		if (*context == 3 && entity[2] == 6) {
			return ((int (*)(char*, int*)) d2_ShowExpelWorkersDialog)(entity, context);
		}
		if (*context == 1 && entity[2] == 6) {
			io_FormatTextBuffer((char*) context + 0x14, (int) "%s", 0x1e23);
			return 2;
		}
	}
	else {
		result = 1;
	}
	return result;
}

/* ADDRESS: GOLDDETL 0x004e6390 */
/* ADDRESS: GOLDDE 0x004f81c0 */
int gm_CheckPrivilege(int index, char* entity, int context)
{
	if (index >= 0x3a) {
		return 0x40;
	}
	if (entity == 0) {
		return 0x40;
	}
	if (*(unsigned char*) (entity + 2) >= 0xa) {
		return 1;
	}
	return gm_PrivilegeHandlers[index](entity, context);
}

/* ADDRESS: GOLDDETL 0x004e63d0 */
/* ADDRESS: GOLDDE 0x004f8200 */
void d2_ShowPrivilegMessage(char* x, int mode, int y)
{
	int h;

	if (mode == 0) {
		h = (int) d2_LoadForm(0, 0, "privillegien\\prv_small");
	}
	else if (mode == 1) {
		h = (int) d2_LoadForm(0, 0, "privillegien\\prv_big");
	}
	else {
		h = (int) d2_LoadForm(0, 0, "privillegien\\prv_very_big");
	}
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText(x);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	while (main_RunFrameLoop((int) d2_ShowPrivilegMessage, y)) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20))) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(h);
}
