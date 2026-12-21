#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/client_types.h"

#include <string.h>
extern pos14_7f4c00 gm_GameTime;
extern float g_662a94;
extern float flt_0_0;
extern float flt_neg_3_0;
extern float flt_0_0125;
extern char gm_SlotTableKindView[];
extern char gm_EntityIdField[];
extern int gm_QueuedCommandCount;
extern char* cm_PacketDeltaBase;
extern char str_empty[];
extern char str_NACHRICHTEN_DOMIZIL_05[];

int gm_CanDeleteEntity(char*);
int gm_DecayServantHealth(char*);
void cm_BeginPacketFieldDelta(char*, int);
void cm_AppendCommandSyncField(int, int, char*, void*);
void cm_SendCopyEntityData(char*);
void cm_AppendPacketFieldDelta(int, int, int, void*);
void cm_RequestChangeAttribute(void);
void cm_RequestChangeBits(int, int, int, int, int);
int io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, char*);
int gm_RandomMod(unsigned short);
int gm_GetBuildingTechEffect(int, int, int);
void gm_UpdateEntityPregnancy(char*);

/* ADDRESS: GOLDTL 0x004fe5f0 */
/* ADDRESS: GOLDDETL 0x004ea070 */
/* ADDRESS: GOLDDE 0x004fbe90 */
double gm_AgeAndUpdateEntity(char* entity)
{
	char msg[0xf8];
	char nb[0x200];
	char c;
	char kind;
	float updated_health;
	float age_or_effective_health;
	double effective_health;
	int e;
	int check_or_tech_effect;
	unsigned int packed_afflictions;
	int affliction_counter;
	unsigned short w = 0;

	if (*(unsigned short*) entity == 0xffff) {
		return g_662a94;
	}
	if (entity[2] == 0x0f) {
		check_or_tech_effect = gm_CanDeleteEntity(entity);
		if (check_or_tech_effect != 0) {
			cm_RequestKillSpieler(*(int*) (entity + 4), 1);
			gm_QueuedCommandCount += 1;
		}
		return g_662a94;
	}
	if (entity[2] == 0x14) {
		check_or_tech_effect = gm_DecayServantHealth(entity);
		if (check_or_tech_effect == 1) {
			c = 0;
			cm_BeginPacketFieldDelta(entity, *(int*) (entity + 4));
			cm_AppendCommandSyncField(1, 1, (char*) ((int) entity + (8 - (int) cm_PacketDeltaBase)), &c);
			cm_SendSetAttribute();
			memset(msg, 0, sizeof(msg));
			msg[4] = 0x72;
			((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (entity + 4);
			((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;

			msg[0x36] = 2;
			*(pos14_7f4c00*) (msg + 0x28) = gm_GameTime;

			*(int*) (msg + 0x58) = *(int*) (entity + 4);
			cm_SendCopyEntityData(msg);
			e = *(int*) (entity + 0x16c);
			if (e != 0 && *(unsigned short*) (e + 0x27) != 0xffff) {
				kind = *(gm_SlotTableKindView + *(unsigned short*) (e + 0x27) * 0x21c);
				if (kind == 6 || kind == 7) {
					io_FormatTextBuffer(nb, 0x414a, *(unsigned short*) entity, e);
					he_PostEntityMessage(
						*(int*) (gm_EntityIdField + *(unsigned short*) (*(int*) (entity + 0x16c) + 0x27) * 0x21c),
						-1,
						nb,
						0,
						0x60a,
						str_empty
					);
				}
			}
		}
		return flt_0_0;
	}
	packed_afflictions = *(int*) (entity + 0x2c);
	if (packed_afflictions != 0) {
		if ((packed_afflictions & 0xf) != 0) {
			if ((packed_afflictions & 0xf) == 1) {
				packed_afflictions &= 0xfffffff0;
			}
			else {
				packed_afflictions = (packed_afflictions & 0xfffffff0) | ((packed_afflictions >> 1) & 7);
			}
		}
		affliction_counter = (packed_afflictions >> 4) & 0xf;
		if (affliction_counter != 0) {
			if (affliction_counter == 1) {
				packed_afflictions &= 0xffffff0f;
			}
			else {
				packed_afflictions = (packed_afflictions & 0xffffff0f) | ((packed_afflictions >> 1) & 0x70);
			}
		}
		affliction_counter = (packed_afflictions >> 8) & 0xf;
		if (affliction_counter != 0) {
			if (affliction_counter == 1) {
				packed_afflictions &= 0xfffff0ff;
			}
			else {
				packed_afflictions = (packed_afflictions & 0xfffff0ff) | ((packed_afflictions >> 1) & 0x700);
			}
		}
		affliction_counter = (packed_afflictions >> 0xc) & 3;
		if (affliction_counter != 0) {
			if (affliction_counter == 1) {
				packed_afflictions &= 0xffffcfff;
			}
			else {
				packed_afflictions = (packed_afflictions & 0xffffcfff) | ((packed_afflictions >> 1) & 0x1000);
			}
		}
		affliction_counter = (packed_afflictions >> 0xe) & 7;
		if (affliction_counter != 0) {
			if (affliction_counter == 1) {
				packed_afflictions &= 0xfffe3fff;
			}
			else {
				packed_afflictions = (packed_afflictions & 0xfffe3fff) | ((packed_afflictions >> 1) & 0xc000);
			}
		}
		affliction_counter = (packed_afflictions >> 0x11) & 7;
		if (affliction_counter != 0) {
			if (affliction_counter == 1) {
				packed_afflictions &= 0xfff1ffff;
			}
			else {
				packed_afflictions = (packed_afflictions & 0xfff1ffff) | ((packed_afflictions >> 1) & 0x60000);
			}
		}
		affliction_counter = (packed_afflictions >> 0x14) & 7;
		if (affliction_counter != 0) {
			if (affliction_counter == 1) {
				packed_afflictions &= 0xff8fffff;
			}
			else {
				packed_afflictions = (packed_afflictions & 0xff8fffff) | ((packed_afflictions >> 1) & 0x300000);
			}
		}
		affliction_counter = (packed_afflictions >> 0x17) & 3;
		if (affliction_counter != 0) {
			if (affliction_counter == 1) {
				packed_afflictions &= 0xfe7fffff;
			}
			else {
				packed_afflictions = (packed_afflictions & 0xfe7fffff) | ((packed_afflictions >> 1) & 0x800000);
			}
		}
		affliction_counter = (packed_afflictions >> 0x19) & 0xf;
		if (affliction_counter != 0) {
			if (affliction_counter == 1) {
				packed_afflictions &= 0xe1ffffff;
			}
			else {
				packed_afflictions = (packed_afflictions & 0xe1ffffff) | ((packed_afflictions >> 1) & 0xe000000);
			}
		}
		cm_RequestChangeBits(*(int*) (entity + 4), 0x2c, 4, packed_afflictions, -1);
		gm_QueuedCommandCount += 1;
	}
	if ((*(unsigned char*) (entity + 0x1cc) & 2) != 0) {
		updated_health = *(float*) (entity + 0x1c) - (float) ((gm_RandomMod(0x10) & 0xffff) + 0x11);
		cm_BeginPacketFieldDelta(entity, *(int*) (entity + 4));
		cm_AppendPacketFieldDelta(4, 1, 0x1c, &updated_health);
		cm_RequestChangeAttribute();
		gm_QueuedCommandCount += 1;
		if (updated_health <= 0.0f) {
			c = 0;
			cm_BeginPacketFieldDelta(entity, *(int*) (entity + 4));
			cm_AppendCommandSyncField(1, 1, (char*) ((int) entity + (8 - (int) cm_PacketDeltaBase)), &c);
			cm_SendSetAttribute();
			gm_QueuedCommandCount += 1;
			memset(msg, 0, sizeof(msg));
			msg[4] = 0x72;
			((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (entity + 4);
			((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;

			msg[0x36] = 2;
			*(pos14_7f4c00*) (msg + 0x28) = gm_GameTime;

			*(int*) (msg + 0x58) = *(int*) (entity + 4);
			cm_SendCopyEntityData(msg);
			gm_QueuedCommandCount += 1;
			e = *(int*) (entity + 0x16c);
			if (e != 0 && *(unsigned short*) (e + 0x27) != 0xffff) {
				kind = *(gm_SlotTableKindView + *(unsigned short*) (e + 0x27) * 0x21c);
				if (kind == 6 || kind == 7) {
					io_FormatTextBuffer(nb, 0x1c51, e, *(unsigned short*) entity);
					he_PostEntityMessage(
						*(int*) (gm_EntityIdField + *(unsigned short*) (*(int*) (entity + 0x16c) + 0x27) * 0x21c),
						-1,
						nb,
						0,
						0x60a,
						str_empty
					);
					gm_QueuedCommandCount += 1;
				}
			}
		}
		return updated_health;
	}
	age_or_effective_health = *(unsigned short*) (entity + 0xa);
	if (age_or_effective_health <= *(float*) (entity + 0x20)) {
		updated_health = ((*(float*) (entity + 0x1c) - *(float*) (entity + 0x10)) / *(float*) (entity + 0x20)) *
							 age_or_effective_health +
						 *(float*) (entity + 0x10);
	}
	else {
		float adjusted;
		adjusted = *(float*) (entity + 0x14);
		if (*(int*) (entity + 0x170) != 0) {
			check_or_tech_effect = gm_GetBuildingTechEffect(*(int*) (entity + 0x170), 8, 1);
			adjusted = check_or_tech_effect * flt_neg_3_0 * flt_0_0125 + adjusted;
		}
		updated_health = adjusted / *(float*) (entity + 0x1c);
		updated_health += *(float*) (entity + 0x1c) - adjusted;
		cm_BeginPacketFieldDelta(entity, *(int*) (entity + 4));
		cm_AppendPacketFieldDelta(4, 1, 0x1c, &updated_health);
		cm_RequestChangeAttribute();
		gm_QueuedCommandCount += 1;
	}
	effective_health = (double) *(int*) (entity + 0x24) + updated_health;
	age_or_effective_health = effective_health;
	if (effective_health <= 0.0) {
		c = 0;
		if ((*(unsigned char*) (entity + 0x1cc) & 1) != 0 && entity[2] != 6 && entity[2] != 7) {
			float cleared_health_adjustment = 0.0f;
			updated_health = 100.0f;
			cm_BeginPacketFieldDelta(entity, *(int*) (entity + 4));
			cm_AppendPacketFieldDelta(4, 1, 0x1c, &updated_health);
			cm_AppendPacketFieldDelta(4, 1, 0x24, &cleared_health_adjustment);
			cm_RequestChangeAttribute();
			gm_QueuedCommandCount += 1;
			cm_RequestChangeBits(*(int*) (entity + 4), 0x1cc, 4, 2, 0);
			gm_QueuedCommandCount = gm_QueuedCommandCount + 1;
			return updated_health;
		}
		cm_BeginPacketFieldDelta(entity, *(int*) (entity + 4));
		cm_AppendCommandSyncField(1, 1, (char*) ((int) entity + (8 - (int) cm_PacketDeltaBase)), &c);
		cm_SendSetAttribute();
		gm_QueuedCommandCount += 1;
		memset(msg, 0, sizeof(msg));
		msg[4] = 0x72;
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (entity + 4);
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;

		msg[0x36] = 2;
		*(pos14_7f4c00*) (msg + 0x28) = gm_GameTime;

		*(int*) (msg + 0x58) = *(int*) (entity + 4);
		cm_SendCopyEntityData(msg);
		gm_QueuedCommandCount += 1;
		e = *(int*) (entity + 0x16c);
		if (e != 0 && *(unsigned short*) (e + 0x27) != 0xffff) {
			kind = *(gm_SlotTableKindView + *(unsigned short*) (e + 0x27) * 0x21c);
			if (kind == 6 || kind == 7) {
				if ((*(unsigned char*) (entity + 0x1cc) & 4) != 0) {
					io_FormatTextBuffer(nb, 0x4080, entity + 0x30, entity + 0x40, *(unsigned short*) (entity + 0xa));
					he_PostEntityMessage(
						*(int*) (gm_EntityIdField + *(unsigned short*) (*(int*) (entity + 0x16c) + 0x27) * 0x21c),
						-1,
						nb,
						0,
						0x60a,
						str_NACHRICHTEN_DOMIZIL_05
					);
				}
				else {
					io_FormatTextBuffer(nb, 0x1c51, e, *(unsigned short*) entity);
					he_PostEntityMessage(
						*(int*) (gm_EntityIdField + *(unsigned short*) (*(int*) (entity + 0x16c) + 0x27) * 0x21c),
						-1,
						nb,
						0,
						0x60a,
						str_empty
					);
				}
				gm_QueuedCommandCount += 1;
			}
		}
		return flt_0_0;
	}
	gm_UpdateEntityPregnancy(entity);
	if (age_or_effective_health > 0.0) {
		effective_health = age_or_effective_health;
	}
	else {
		effective_health = 0.0;
	}
	w = *(unsigned short*) (entity + 0xa) + 1;
	cm_BeginPacketFieldDelta(entity, *(int*) (entity + 4));
	cm_AppendPacketFieldDelta(2, 1, 10, &w);
	cm_RequestChangeAttribute();
	gm_QueuedCommandCount = gm_QueuedCommandCount + 1;
	return effective_health;
}
