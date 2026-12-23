#include "Develop/DieGildeAddOn/game/entity_slot.h"
unsigned short gm_RandomMod(unsigned short n);
float gm_RandomFloat01(void);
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
int cm_RequestAllocSpieler(char, int, int, short, int, char, char, char);
void cm_RequestMoveCredits(int, int, char, int);
void cm_BeginPacketFieldDelta(char* p, int h);
void cm_AppendPacketFieldDelta(int, int, int, void* p);
int cm_RequestChangeBits(int, int, int, int, int);
int cm_RequestCopyEntityData(int, int, int, int);
void cm_RequestChangeAttribute(void);
void cm_StepCommandQueue(void);
int amt_FindOfficeSlotByKey(unsigned char c, void* out);
int amt_GetRoleTemplate(int i, void* out);
int amt_FindOfficeSlotByType(int i, void* out);
int amt_AssignOfficeHolder(unsigned char a, void* p, int b);
void gm_SetEntityAge(void* p, unsigned short h);
int gm_MapEntityStatRange(int);
int gm_GetRangeStatId(int, int);
int gm_ConvertUnitsToAmount(int, unsigned char);
void amt_SpawnHistoricalOfficeHolders(void);
extern unsigned char gm_ActiveTownIndex;
typedef struct {
	unsigned char id;
	char pad1[3];
	int x4;
	unsigned char type;
	char pad9[3];
	int xc;
	unsigned char x10;
	char pad11[7];
} OfficeSlot;
typedef struct {
	int f0;
	int office_group;
	int role_level;
	int base_pay_units;
	int f10;
	int f14;
} OfficeRole;
/* ADDRESS: GOLDTL 0x00511c60 */
/* ADDRESS: GOLDDETL 0x004fc800 */
/* ADDRESS: GOLDDE 0x0050e690 */
int amt_InitOfficeHolders(void)
{
	int age_rank_credit_defaults[30];
	int rank_seeds[10];
	int rank_credits[10];
	OfficeRole role_template;
	OfficeSlot office_type_37_slot;
	OfficeSlot office_type_35_slot;
	int shuffledIds[30];
	OfficeSlot office_type_36_slot;
	OfficeSlot office_slot_record;
	int office_holder_slots[30];
	int generated_holder_ages[30];
	int spawned;
	int found;
	int i;
	int m;
	int n;
	int k;
	char* p;

	spawned = 0;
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
	found = 0;
	p = gm_EntitySlotTable;
	while ((int) p < (int) (gm_EntitySlotTable + 0x65400)) {
		if (found >= 0x1e) {
			break;
		}
		if (found >= 0xc) {
			break;
		}
		if (gm_IsNpcEntityState(p) != 0) {
			if (((ENTITY_SLOT*) p)->entity_state.u8 != 5) {
				office_holder_slots[found] = (int) p;
				found++;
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
	amt_CalcOfficeHolderAges(0x1e - found, &generated_holder_ages[found], (unsigned char*) &shuffledIds[found]);
	i = found;
	while (i < 0x1e) {
		cm_BeginCommandSync();
		if (spawned < 3 && i > 0xc && gm_RandomMod(4) == 0) {
			k = cm_RequestAllocSpieler(0x10, -1, -1, 0x10, -1, 0, 0, 0);
			spawned++;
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
	rank_seeds[0] = 1;
	rank_seeds[1] = 3;
	rank_seeds[2] = 3;
	rank_seeds[3] = 4;
	rank_seeds[4] = 4;
	rank_seeds[5] = 5;
	rank_seeds[6] = 6;
	rank_seeds[7] = 7;
	rank_seeds[8] = 7;
	rank_seeds[9] = 7;
	rank_credits[0] = 1000;
	rank_credits[1] = 10000;
	rank_credits[2] = 10000;
	rank_credits[3] = 20000;
	rank_credits[4] = 20000;
	rank_credits[5] = 40000;
	rank_credits[6] = 50000;
	rank_credits[7] = 60000;
	rank_credits[8] = 80000;
	rank_credits[9] = 100000;
	for (i = 0; i < 0x1e; i++) {
		int active_flag;
		char last_level_seed;
		int starting_credits;
		int base;
		unsigned short age;

		active_flag = 2;
		amt_FindOfficeSlotByKey(shuffledIds[i], &office_slot_record);
		amt_GetRoleTemplate(office_slot_record.type, &role_template);
		age = age_rank_credit_defaults[i];
		last_level_seed =
			(int) ((float) gm_RandomMod(0x2a) + (float) ((role_template.role_level & 0xff) / 3 + 1) * 21.0f);
		active_flag = gm_RandomMod(2) + rank_seeds[(unsigned char) role_template.role_level];
		base = rank_credits[role_template.role_level & 0xff];

		starting_credits =
			gm_ConvertUnitsToAmount(base - (int) (gm_RandomFloat01() * base * -0.5f), gm_ActiveTownIndex);
		p = (char*) office_holder_slots[i];
		cm_RequestMoveCredits(((ENTITY_SLOT*) p)->entity_id.s32, -1, gm_ActiveTownIndex, starting_credits);
		cm_BeginPacketFieldDelta(p, ((ENTITY_SLOT*) p)->entity_id.s32);
		cm_AppendPacketFieldDelta(1, 1, 0xd, &active_flag);
		if (((ENTITY_SLOT*) p)->entity_state.u8 == 3) {
			cm_AppendPacketFieldDelta(1, 1, 0x84, &last_level_seed);
			if (gm_RandomMod(2) != 0) {
				float credit_scale;
				int percent;
				int credit_value;

				credit_scale = gm_RandomFloat01() + 1.0f;
				percent = gm_RandomMod(8) + 1;
				credit_scale = percent * credit_scale;
				credit_value = credit_scale * (starting_credits * 0.01f);
				cm_AppendPacketFieldDelta(4, 1, 0x1ac, &credit_value);
			}
		}
		cm_RequestChangeAttribute();
		gm_SetEntityAge(p, age);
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
			amt_FindOfficeSlotByType(0x25, &office_type_37_slot);
			amt_AssignOfficeHolder(office_type_37_slot.id, p, 0xff);
		}
		else if (((ENTITY_SLOT*) p)->f_166.u8 == 0x1a) {
			amt_FindOfficeSlotByType(0x24, &office_type_36_slot);
			amt_AssignOfficeHolder(office_type_36_slot.id, p, 0xff);
		}
		else if (((ENTITY_SLOT*) p)->f_166.u8 == 0x19) {
			amt_FindOfficeSlotByType(0x23, &office_type_35_slot);
			amt_AssignOfficeHolder(office_type_35_slot.id, p, 0xff);
		}
	}
	do {
		int child_age;

		n = 0;
		m = 0;
		for (i = 0; i < 0x1e; i++) {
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
		}
		if (m != 0 && n != 0) {
			child_age = *(unsigned short*) (n + 0xa) - 0x12;
			cm_BeginPacketFieldDelta((char*) m, *(int*) (m + 4));
			cm_AppendPacketFieldDelta(4, 1, 0x5c, (char*) (n + 4));
			cm_RequestChangeAttribute();
			cm_BeginPacketFieldDelta((char*) n, *(int*) (n + 4));
			cm_AppendPacketFieldDelta(4, 1, 0x5c, (char*) (m + 4));
			cm_RequestChangeAttribute();
			if (child_age > 5) {
				int child_active;

				if (gm_RandomMod(2) != 0) {
					k = *(unsigned char*) (m + 0x164);
				}
				else {
					k = *(unsigned char*) (n + 0x164);
				}
				k = gm_GetRangeStatId(gm_MapEntityStatRange(k), 1);
				child_active = 2;
				k = cm_RequestAllocSpieler(8, *(int*) (m + 4), *(int*) (n + 4), child_age, -1, k, 0, 2);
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
				cm_AppendPacketFieldDelta(1, 1, 0xd, &child_active);
				cm_RequestChangeAttribute();
			}
			cm_RequestCopyEntityData(*(int*) (m + 4), *(int*) (n + 4), (gm_RandomMod(0x20) & 0xffff) + 0x60, 0);
			k = cm_RequestCopyEntityData(*(int*) (n + 4), *(int*) (m + 4), (gm_RandomMod(0x20) & 0xffff) + 0x60, 0);
			if (k != -1) {
				while (1) {
					if (cm_GetCommandStatus(k) != 0) {
						break;
					}
					cm_StepCommandQueue();
				}
			}
		}
	} while (m != 0 && n != 0);
	i = 8;
	do {
		int active_flag;
		int wealth_percent_or_packet_value;

		active_flag = 2;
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
		cm_AppendPacketFieldDelta(1, 1, 0xd, &active_flag);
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
		cm_AppendPacketFieldDelta(1, 1, 0xd, &active_flag);
		cm_AppendPacketFieldDelta(1, 1, 0x167, &wealth_percent_or_packet_value);
		cm_RequestChangeAttribute();
		i--;
	} while (i != 0);
	amt_SpawnHistoricalOfficeHolders();
	return 1;
}
