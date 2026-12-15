#ifndef AEMTER_H
#define AEMTER_H

#include "../../game_structs.h"

/* --- Office slot table entry (0x18 bytes) --- */
/* SIZE 0x18 */
typedef struct OFFICE_SLOT {
	unsigned char id; /* +0x00 */
	unsigned char pad1[3];
	int mplayerid;      /* +0x04 */
	unsigned char mamt; /* +0x08 */
	unsigned char pad2[3];
	int pcount;           /* +0x0c */
	unsigned char status; /* +0x10 */
	unsigned char pad3[3];
	int msetter; /* +0x14 */
} OFFICE_SLOT;

/* --- Office role template row (0x18 bytes, six dwords) ---
 *
 * The 24-byte copy payload fetched from the amt_OfficeRoleTemplates table
 * by aemter.c (whole-struct copy). The server command.c:1618 assignment
 * uses copy_12_dwords, a separate 0x30-byte copy at building+0x65;
 * this 0x18-byte office-role type names the two fields read here. */
/* SIZE 0x18 */
typedef struct {
	int f0;             /* +0x00  compared against arg1_value & 0xff */
	int office_group;   /* +0x04  */
	int role_level;     /* +0x08  */
	int base_pay_units; /* +0x0c */
	int f10;            /* +0x10  zero test */
	int f14;            /* +0x14  */
} OFFICE_ROLE_TEMPLATE;

extern OFFICE_ROLE_TEMPLATE amt_OfficeRoleTemplates[40];

extern char* amt_OfficeNames[];

int srv_GetEntityOfficeSlot(unsigned char* entity, void* role_out, void* slot_out);
int srv_GetEntityCouncilSlot(unsigned char* entity, void* role_out, void* slot_out);
int amt_GetOfficeAffinity(unsigned char* entity, int role, float* out);

/* Reconstructed byte-access contracts; original declarations are unproved. */
int amt_SendOfficeCommand(unsigned char id, unsigned char* ea, unsigned char* eb, int x1, int x2);
int amt_AssignEntityOfficeDefault(unsigned char* a1, unsigned char* a2);
int amt_FindOfficeSlotsByKind(int kind, int max, OFFICE_SLOT* out);

#ifndef REBREW_SERVER
struct ENTITY_RECORD;
struct ENTITY_RECORD* ai_PickOfficeRival(struct ENTITY_RECORD* subject);
#endif

#ifndef REBREW_SERVER
int ai_StartTheater(int a1, unsigned short* entity, int a3, char* action);
#endif

#endif
