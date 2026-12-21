#include "Develop/DieGildeAddOn/game/entity_slot.h"
unsigned short gm_RandomMod(unsigned short n);
double gm_RandomFloat01(void);
void gm_RandomizeIntArray(unsigned int n, int* arr);
int gm_IsNpcEntityState(void* p);
void amt_CalcOfficeHolderAges(int n, int* out, unsigned char* src);
void cm_BeginCommandSync(void);
void cm_EndCommandSync(void);
int cm_AreQueuedCommandsDone(void);
#include "Develop/DieGildeAddOn/command/command.h"
extern char gm_EntitySlotTable[];
void cm_PollCommandQueue(void);
void cm_ExecCommand(void);
char* cm_GetCommandResult(int h);
int cm_RequestAllocSpieler(int, int, int, int, int, int, int, int);
void cm_RequestMoveCredits(int, int, int, int);
void cm_BeginPacketFieldDelta(char* p, int h);
void cm_AppendPacketFieldDelta(int, int, int, void* p);
int cm_RequestChangeBits(int, int, int, int, int);
int cm_RequestCopyEntityData(int, int, int, int);
void cm_RequestChangeAttribute(void);
void cm_StepCommandQueue(void);
int amt_FindOfficeSlotByKey(unsigned char c, void* out);
int amt_GetRoleTemplate(int i, void* out);
int amt_FindOfficeSlotByType(int i, void* out);
int amt_AssignOfficeHolder(int a, void* p, int b);
void gm_SetEntityAge(void* p, int h);
int gm_MapEntityStatRange(int);
int gm_GetRangeStatId(int, int);
int gm_ConvertUnitsToAmount(int, int);
void amt_SpawnHistoricalOfficeHolders(void);
extern unsigned char gm_ActiveTownIndex;
/* ADDRESS: GOLDTL 0x00511c60 */
/* ADDRESS: GOLDDETL 0x004fc800 */
/* ADDRESS: GOLDDE 0x0050e690 */
int amt_InitOfficeHolders(void)
{
	int active_flag_or_partner;
	int wealth_percent_or_packet_value;
	char last_level_seed;
	int credit_value_or_active_flag;
	int starting_credits;
	float credit_scale;
	int age_rank_credit_defaults[50];
	int role_template[6];
	int shuffledIds[30];
	int office_slot_record[6];
	int office_holder_slots[30];
	int generated_holder_ages[30];
	int i;
	int n;
	int m;
	int k;
	char* p;

	age_rank_credit_defaults[0] = 0x10;
	age_rank_credit_defaults[1] = 0x12;
	age_rank_credit_defaults[2] = 0x14;
	age_rank_credit_defaults[3] = 0x18;
	age_rank_credit_defaults[4] = 0x10;
	age_rank_credit_defaults[5] = 0x12;
	age_rank_credit_defaults[6] = 0x14;
	age_rank_credit_defaults[7] = 0x18;
	age_rank_credit_defaults[8] = 0x10;
	age_rank_credit_defaults[9] = 0x12;
	age_rank_credit_defaults[10] = 0x14;
	age_rank_credit_defaults[11] = 0x18;
	age_rank_credit_defaults[12] = 0x16;
	age_rank_credit_defaults[13] = 0x18;
	age_rank_credit_defaults[14] = 0x19;
	age_rank_credit_defaults[15] = 0x1b;
	age_rank_credit_defaults[16] = 0x1d;
	age_rank_credit_defaults[17] = 0x1d;
	age_rank_credit_defaults[18] = 0x16;
	age_rank_credit_defaults[19] = 0x18;
	age_rank_credit_defaults[20] = 0x19;
	age_rank_credit_defaults[21] = 0x1b;
	age_rank_credit_defaults[22] = 0x1d;
	age_rank_credit_defaults[23] = 0x1d;
	age_rank_credit_defaults[24] = 0x19;
	age_rank_credit_defaults[25] = 0x1b;
	age_rank_credit_defaults[26] = 0x1d;
	m = 0;
	age_rank_credit_defaults[27] = 0x20;
	age_rank_credit_defaults[28] = 0x22;
	age_rank_credit_defaults[29] = 0x25;
	gm_RandomizeIntArray(4, &age_rank_credit_defaults[0]);
	gm_RandomizeIntArray(4, &age_rank_credit_defaults[4]);
	gm_RandomizeIntArray(4, &age_rank_credit_defaults[8]);
	gm_RandomizeIntArray(6, &age_rank_credit_defaults[12]);
	gm_RandomizeIntArray(6, &age_rank_credit_defaults[18]);
	gm_RandomizeIntArray(6, &age_rank_credit_defaults[24]);
	for (i = 0; i < 0x1e; i++) {
		office_holder_slots[i] = 0;
	}
	for (i = 0; i < 0x78; i += 4) {
		*(int*) ((char*) age_rank_credit_defaults + i) += gm_RandomMod(3);
	}
	n = 0;
	p = gm_EntitySlotTable;
	while ((int) p < (int) (gm_EntitySlotTable + 0x65400)) {
		if (n >= 0x1e) {
			break;
		}
		if (n >= 0xc) {
			break;
		}
		if (gm_IsNpcEntityState(p) != 0) {
			if (((ENTITY_SLOT*) p)->entity_state.u8 != 5) {
				office_holder_slots[n] = (int) p;
				n++;
			}
		}
		p += 0x21c;
	}
	for (i = 0; i < 0x1e; i++) {
		shuffledIds[i] = i;
	}
	gm_RandomizeIntArray(4, &shuffledIds[0]);
	gm_RandomizeIntArray(4, &shuffledIds[4]);
	gm_RandomizeIntArray(4, &shuffledIds[8]);
	gm_RandomizeIntArray(6, &shuffledIds[12]);
	gm_RandomizeIntArray(6, &shuffledIds[18]);
	gm_RandomizeIntArray(6, &shuffledIds[24]);
	amt_CalcOfficeHolderAges(0x1e - n, &generated_holder_ages[n], (unsigned char*) &shuffledIds[n]);
	i = n;
	while (i < 0x1e) {
		cm_BeginCommandSync();
		if (m < 3 && i > 0xc && (gm_RandomMod(4) & 0xffff) == 0) {
			k = cm_RequestAllocSpieler(0x10, -1, -1, 0x10, -1, 0, 0, 0);
			m++;
		}
		else {
			k = cm_RequestAllocSpieler(3, -1, -1, 0x10, -1, (unsigned char) generated_holder_ages[i], 0, 2);
		}
		cm_EndCommandSync();
		while (cm_AreQueuedCommandsDone() == 0) {
			cm_FlushCommandQueue();
			cm_PollCommandQueue();
			cm_ExecCommand();
		}
		office_holder_slots[i] = (int) cm_GetCommandResult(k);
		i++;
	}
	age_rank_credit_defaults[30] = 1;
	age_rank_credit_defaults[31] = 3;
	age_rank_credit_defaults[32] = 3;
	age_rank_credit_defaults[33] = 4;
	age_rank_credit_defaults[34] = 4;
	age_rank_credit_defaults[35] = 5;
	age_rank_credit_defaults[36] = 6;
	age_rank_credit_defaults[37] = 7;
	age_rank_credit_defaults[38] = 7;
	age_rank_credit_defaults[39] = 7;
	age_rank_credit_defaults[40] = 1000;
	age_rank_credit_defaults[41] = 10000;
	age_rank_credit_defaults[42] = 10000;
	age_rank_credit_defaults[43] = 20000;
	age_rank_credit_defaults[44] = 20000;
	age_rank_credit_defaults[45] = 40000;
	age_rank_credit_defaults[46] = 50000;
	age_rank_credit_defaults[47] = 60000;
	age_rank_credit_defaults[48] = 80000;
	age_rank_credit_defaults[49] = 100000;
	for (i = 0; i < 0x1e; i++) {
		active_flag_or_partner = 2;
		amt_FindOfficeSlotByKey(shuffledIds[i], office_slot_record);
		amt_GetRoleTemplate(office_slot_record[2] & 0xff, role_template);
		last_level_seed = (int) ((float) gm_RandomMod(0x2a) + (float) ((role_template[2] & 0xff) / 3 + 1) * 21.0f);
		active_flag_or_partner = (gm_RandomMod(2) & 0xffff) + age_rank_credit_defaults[(role_template[2] & 0xff) + 30];
		credit_value_or_active_flag = age_rank_credit_defaults[(role_template[2] & 0xff) + 40];

		starting_credits = gm_ConvertUnitsToAmount(
			credit_value_or_active_flag - (int) (gm_RandomFloat01() * credit_value_or_active_flag * -0.5f),
			gm_ActiveTownIndex
		);
		p = (char*) office_holder_slots[i];
		cm_RequestMoveCredits(((ENTITY_SLOT*) p)->entity_id.s32, -1, gm_ActiveTownIndex, starting_credits);
		cm_BeginPacketFieldDelta(p, ((ENTITY_SLOT*) p)->entity_id.s32);
		cm_AppendPacketFieldDelta(1, 1, 0xd, &active_flag_or_partner);
		if (((ENTITY_SLOT*) p)->entity_state.u8 == 3) {
			cm_AppendPacketFieldDelta(1, 1, 0x84, &last_level_seed);
			if ((gm_RandomMod(2) & 0xffff) != 0) {
				credit_scale = (float) gm_RandomFloat01() + 1.0f;
				wealth_percent_or_packet_value = (gm_RandomMod(8) & 0xffff) + 1;
				credit_value_or_active_flag =
					(wealth_percent_or_packet_value * credit_scale * starting_credits * 0.01f);
				cm_AppendPacketFieldDelta(4, 1, 0x1ac, &credit_value_or_active_flag);
			}
		}
		cm_RequestChangeAttribute();
		gm_SetEntityAge(p, (unsigned short) age_rank_credit_defaults[i]);
		k = amt_AssignOfficeHolder((unsigned char) shuffledIds[i], p, 0xff);
		if (k != -1) {
			while (1) {
				if (cm_GetCommandStatus(k) != 0) {
					break;
				}
				cm_StepCommandQueue();
			}
		}
		if (((ENTITY_SLOT*) p)->f_166.u8 == 0x18 || ((ENTITY_SLOT*) p)->f_166.u8 == 0x1a ||
			((ENTITY_SLOT*) p)->f_166.u8 == 0x1b) {
			k = cm_RequestChangeBits(((ENTITY_SLOT*) p)->entity_id.s32, 0x1cc, 4, 0x80, 0);
		}
		else if (
			((ENTITY_SLOT*) p)->f_166.u8 == 0x16 || ((ENTITY_SLOT*) p)->f_166.u8 == 0x17 ||
			((ENTITY_SLOT*) p)->f_166.u8 == 0x19
		) {
			k = cm_RequestChangeBits(((ENTITY_SLOT*) p)->entity_id.s32, 0x1cc, 4, 0x40, 0);
		}
		else {
			k = -1;
		}
		if (k != -1) {
			while (1) {
				if (cm_GetCommandStatus(k) != 0) {
					break;
				}
				cm_StepCommandQueue();
			}
		}
		if (((ENTITY_SLOT*) p)->f_166.u8 == 0x1b) {
			int office_type_37_slot[6];
			amt_FindOfficeSlotByType(0x25, office_type_37_slot);
			amt_AssignOfficeHolder(office_type_37_slot[0], p, 0xff);
		}
		else if (((ENTITY_SLOT*) p)->f_166.u8 == 0x1a) {
			int office_type_36_slot[6];
			amt_FindOfficeSlotByType(0x24, office_type_36_slot);
			amt_AssignOfficeHolder(office_type_36_slot[0], p, 0xff);
		}
		else if (((ENTITY_SLOT*) p)->f_166.u8 == 0x19) {
			int office_type_35_slot[6];
			amt_FindOfficeSlotByType(0x23, office_type_35_slot);
			amt_AssignOfficeHolder(office_type_35_slot[0], p, 0xff);
		}
	}
	do {
		m = 0;
		i = 0;
		n = 0;
		do {
			if (m != 0 && n != 0) {
				break;
			}
			p = (char*) office_holder_slots[i];
			if (((ENTITY_SLOT*) p)->profession_type >= 0x17) {
				if (m == 0 && ((ENTITY_SLOT*) p)->gender.u8 == 0 && ((ENTITY_SLOT*) p)->spouse_entity_id == -1) {
					m = (int) p;
				}
				else if (n == 0 && ((ENTITY_SLOT*) p)->gender.u8 == 1 && ((ENTITY_SLOT*) p)->spouse_entity_id == -1) {
					n = (int) p;
				}
			}
			i++;
		} while (i < 0x1e);
		active_flag_or_partner = n;
		if (m == 0 || n == 0) {
			break;
		}
		wealth_percent_or_packet_value = *(unsigned short*) (n + 0xa) - 0x12;
		cm_BeginPacketFieldDelta((char*) m, *(int*) (m + 4));
		cm_AppendPacketFieldDelta(4, 1, 0x5c, (char*) (n + 4));
		cm_RequestChangeAttribute();
		cm_BeginPacketFieldDelta((char*) n, *(int*) (n + 4));
		cm_AppendPacketFieldDelta(4, 1, 0x5c, (char*) (m + 4));
		cm_RequestChangeAttribute();
		if (wealth_percent_or_packet_value > 5) {
			if ((gm_RandomMod(2) & 0xffff) != 0) {
				k = *(unsigned char*) (m + 0x164);
			}
			else {
				k = *(unsigned char*) (n + 0x164);
			}
			k = gm_GetRangeStatId(gm_MapEntityStatRange(k), 1);
			credit_value_or_active_flag = 2;
			k = cm_RequestAllocSpieler(
				8,
				*(int*) (m + 4),
				*(int*) (n + 4),
				wealth_percent_or_packet_value,
				-1,
				k,
				0,
				2
			);
			if (k != -1) {
				while (1) {
					if (cm_GetCommandStatus(k) != 0) {
						break;
					}
					cm_StepCommandQueue();
				}
			}
			p = cm_GetCommandResult(k);
			k = gm_RandomMod(0x400);
			cm_RequestMoveCredits(
				((ENTITY_SLOT*) p)->entity_id.s32,
				-1,
				gm_ActiveTownIndex,
				((k & 0xffff) + 0x200) << 5
			);
			cm_BeginPacketFieldDelta(p, ((ENTITY_SLOT*) p)->entity_id.s32);
			cm_AppendPacketFieldDelta(1, 1, 0xd, &credit_value_or_active_flag);
			cm_RequestChangeAttribute();
		}
		{
			int srcId = *(int*) (m + 4);
			int dstId = *(int*) (n + 4);
			cm_RequestCopyEntityData(srcId, dstId, (gm_RandomMod(0x20) & 0xffff) + 0x60, 0);
		}
		k = cm_RequestCopyEntityData(*(int*) (n + 4), *(int*) (m + 4), (gm_RandomMod(0x20) & 0xffff) + 0x60, 0);
		if (k != -1) {
			while (1) {
				if (cm_GetCommandStatus(k) != 0) {
					break;
				}
				cm_StepCommandQueue();
			}
		}
	} while (active_flag_or_partner != 0);
	i = 8;
	do {
		active_flag_or_partner = 2;
		wealth_percent_or_packet_value = (gm_RandomMod(9) & 0xffff) + 1;
		k = cm_RequestAllocSpieler(
			3,
			-1,
			-1,
			gm_RandomMod(4) + 0xf,
			-1,
			gm_GetRangeStatId((gm_RandomMod(0xc) & 0xffff) + 1, (gm_RandomMod(2) & 0xffff) + 1),
			0,
			0
		);
		if (k != -1) {
			while (1) {
				if (cm_GetCommandStatus(k) != 0) {
					break;
				}
				cm_StepCommandQueue();
			}
		}
		p = cm_GetCommandResult(k);
		k = gm_RandomMod(0x400);
		cm_RequestMoveCredits(((ENTITY_SLOT*) p)->entity_id.s32, -1, gm_ActiveTownIndex, ((k & 0xffff) + 0x200) << 5);
		cm_BeginPacketFieldDelta(p, ((ENTITY_SLOT*) p)->entity_id.s32);
		cm_AppendPacketFieldDelta(1, 1, 0xd, &active_flag_or_partner);
		cm_AppendPacketFieldDelta(1, 1, 0x167, &wealth_percent_or_packet_value);
		cm_RequestChangeAttribute();
		k = cm_RequestAllocSpieler(
			3,
			-1,
			-1,
			gm_RandomMod(4) + 0xe,
			-1,
			gm_GetRangeStatId((gm_RandomMod(0xc) & 0xffff) + 1, (gm_RandomMod(2) & 0xffff) + 1),
			0,
			1
		);
		if (k != -1) {
			while (1) {
				if (cm_GetCommandStatus(k) != 0) {
					break;
				}
				cm_StepCommandQueue();
			}
		}
		p = cm_GetCommandResult(k);
		k = gm_RandomMod(0x400);
		cm_RequestMoveCredits(((ENTITY_SLOT*) p)->entity_id.s32, -1, gm_ActiveTownIndex, ((k & 0xffff) + 0x200) << 5);
		cm_BeginPacketFieldDelta(p, ((ENTITY_SLOT*) p)->entity_id.s32);
		cm_AppendPacketFieldDelta(1, 1, 0xd, &active_flag_or_partner);
		cm_AppendPacketFieldDelta(1, 1, 0x167, &wealth_percent_or_packet_value);
		cm_RequestChangeAttribute();
		i--;
	} while (i != 0);
	amt_SpawnHistoricalOfficeHolders();
	return 1;
}
