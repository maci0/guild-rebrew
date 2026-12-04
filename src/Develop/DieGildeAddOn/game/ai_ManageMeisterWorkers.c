#include <string.h>
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/client_types.h"

/* One 0x21c-byte record of the 0x7f4ca0 table. Only the fields this body
 * reads are named; the rest stays padding. */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
typedef struct Ent {
	unsigned short id;
	unsigned char kind;
	char pad3[0x165 - 3];
	unsigned char role;
	char pad166[0x16c - 0x166];
	char* home;
	char pad170[0x174 - 0x170];
	int slots;
	char pad178[0x21c - 0x178];
} Ent;
// SIZE 0x21c

extern pos14_7f4c00 gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern char gm_EntityIdField[];
extern unsigned char* lpGebaeudePROT;

int __cdecl gm_RandomMod(int);
int __cdecl gm_CheckEntityType(unsigned char*);
char* __cdecl he_StartHandlungSearch(int, int, int, int, int);
float __cdecl gm_GetHireWage(unsigned char*, int, int, int);
void __cdecl cm_SendCopyEntityData(char*);

/* Offers a building slot to the local player: counts the records and work
 * slots already bound to the entity's owner, and either reports the pending
 * offer or asks for a new builder. */
#if defined(REBREW_GOLD)
#define ADDR_7F4E05 0x770ce5
#define ADDR_85A205 0x7d60e5
#define ADDR_7F4E0C 0x770cec
#define ADDR_85A20C 0x7d60ec
#define ADDR_7F4CA0 0x770b80
#elif defined(REBREW_GOLDDE) /* German twin GOLDDE 0x475fb0: addresses read from its body (D18) */
#define ADDR_7F4E05 0x79cea5
#define ADDR_85A205 0x8022a5
#define ADDR_7F4E0C 0x79ceac
#define ADDR_85A20C 0x8022ac
#define ADDR_7F4CA0 0x79cd40
#else
#define ADDR_7F4E05 0x7f4e05
#define ADDR_85A205 0x85a205
#define ADDR_7F4E0C 0x7f4e0c
#define ADDR_85A20C 0x85a20c
#define ADDR_7F4CA0 0x7f4ca0
#endif
/* ADDRESS: GOLDTL 0x00487000 */
/* ADDRESS: GOLDDE 0x00475fb0 */
void __cdecl ai_ManageMeisterWorkers(ENTITY_SLOT* meister)
{
	char msg[0xf8];
	char* ent;
	int p;
	char* rec;
	char* sp;
	int q;
	char* slot;
	int n;
	int tick;
	int i;

	if ((*(short*) &gm_GameTimeHour) != 7 && (*(short*) &gm_GameTimeHour) != 0xc && (*(short*) &gm_GameTimeHour) != 0x12) {
		meister->f_1b4.u32 &= 0xffffffbf;
		return;
	}
	if (meister->f_1b4.u32 & 0x40) {
		return;
	}
	meister->f_1b4.u32 |= 0x40;
	if ((*(unsigned char*) ((char*) ADDR_7F4CA0
	                        + *(unsigned short*) (meister->home_building.p + 0x27) * 0x21c + 2) == 6
	     || *(unsigned char*) ((char*) ADDR_7F4CA0 + *(unsigned short*) (meister->home_building.p + 0x27) * 0x21c + 2) == 7)
	    && !(meister->f_1b4.u32 & 2)) {
		return;
	}
	ent = (unsigned char*)&((BUILDING_PROTOTYPE*)lpGebaeudePROT)[*(unsigned char*) (meister->home_building.p)];
	for (p = ADDR_7F4E05; p < ADDR_85A205; p += 0x21c) {
		rec = (char*) (p - 0x165);
		if (*(unsigned short*) rec == 0xffff) {
			continue;
		}
		if (*(char**) (rec + 0x16c) != meister->home_building.p) {
			continue;
		}
		if (rec[0x165] == 0) {
			continue;
		}
		if (rec[0x165] != (char)((BUILDING_PROTOTYPE*)ent)->role_230) {
			continue;
		}
		if (*(int*) (rec + 0x174) < 4) {
			continue;
		}
		memset(msg, 0, sizeof(msg));
		msg[4] = 0x32;
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (gm_EntityIdField
		                           + *(unsigned short*) (meister->home_building.p + 0x27) * 0x21c);
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (meister->home_building.p + 1);
		((HE_MESSAGE_HEADER*) msg)->f_28 = gm_GameTime.a;
		((HE_MESSAGE_HEADER*) msg)->f_2c.s32 = gm_GameTimeHour;
		((HE_MESSAGE_HEADER*) msg)->f_30 = gm_GameTimeSliceDword;
		msg[0x36] = 2;
		((HE_MESSAGE_HEADER*) msg)->f_34.s16 = gm_GameTimeTailWord;
		*(int*) (msg + 0x58) = *(int*) (rec + 4);
		cm_SendCopyEntityData(msg);
	}
	n = 0;
	for (q = ADDR_7F4E0C; q < ADDR_85A20C; q += 0x21c) {
		if (*(unsigned short*) (q - 0x16c) == 0xffff) {
			continue;
		}
		if (*(char**) q != meister->home_building.p) {
			continue;
		}
		if (*(unsigned char*) (q - 7) == 0) {
			continue;
		}
		n++;
	}
	slot = he_StartHandlungSearch(2, 0, 6, 3, *(int*) (meister->home_building.p + 1));
	if (slot != 0) {
		sp = slot + 0xb0;
		for (i = 0xc; i != 0; i--) {
			if (*(int*) sp != 0) {
				n++;
			}
			sp += 4;
		}
	}
	if (n >= (((BUILDING_PROTOTYPE*)lpGebaeudePROT)
	                                    [*(unsigned char*) (meister->home_building.p)].capacity_231
	                + ((BUILDING_PROTOTYPE*)lpGebaeudePROT)
	                                     [*(unsigned char*) (meister->home_building.p)].capacity_232)) {
		return;
	}
	tick = gm_GetHireWage((unsigned char*) ((char*) ADDR_7F4CA0
	                                           + *(unsigned short*) (meister->home_building.p + 0x27) * 0x21c),
	                          *(unsigned char*) (meister->home_building.p), -1, 1);
	if (n != 0) {
		if (meister->f_1c8.u32 & 8) {
			return;
		}
		if (meister->f_1b8 < tick) {
			return;
		}
		if ((gm_RandomMod(0x48) & 0xffff) < (0x12 - n) * 2) {
			return;
		}
	}
	if (slot != 0) {
		return;
	}
	memset(msg, 0, sizeof(msg));
	msg[4] = 6;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (gm_EntityIdField
	                           + *(unsigned short*) (meister->home_building.p + 0x27) * 0x21c);
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (meister->home_building.p + 1);
	((HE_MESSAGE_HEADER*) msg)->f_28 = gm_GameTime.a;
	((HE_MESSAGE_HEADER*) msg)->f_2c.s32 = gm_GameTimeHour;
	msg[0x36] = 1;
	((HE_MESSAGE_HEADER*) msg)->f_30 = gm_GameTimeSliceDword;
	((HE_MESSAGE_HEADER*) msg)->f_34.s16 = gm_GameTimeTailWord;
	*(int*) (msg + 0x5c) = 1;
	gm_CheckEntityType((unsigned char*) meister->home_building.p);
	*(int*) (msg + 0x8c) = -1;
	msg[0x59] = 1;
	msg[0x58] = ((BUILDING_PROTOTYPE*)lpGebaeudePROT)
	                             [*(unsigned char*) (meister->home_building.p)].role_230;
	cm_SendCopyEntityData(msg);
	meister->f_1b8 -= tick;
}
