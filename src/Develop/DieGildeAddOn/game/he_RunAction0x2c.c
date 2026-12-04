#include <string.h>
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"

#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern char gm_EntityIdField[];

int __cdecl cm_GetCommandStatus(int id);
int __cdecl cm_SendSetHE(int a, char* unit);
void __cdecl cm_EnqueueStagedPacket(void* msg);
void __cdecl gm_AddTime(pos14_7f4c00* when, int h, int m, int s);
void __cdecl he_FreeAction(char* unit);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int id);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x531150: addresses read from its body (D18) */
#define ADDR_6A59E8 0x64fc58
#define ADDR_6A59D4 0x64fc44
#define ADDR_6A59C0 0x64fc30
#define ADDR_6A59AC 0x64fc1c
#else
#define ADDR_6A59E8 0x6a59e8
#define ADDR_6A59D4 0x6a59d4
#define ADDR_6A59C0 0x6a59c0
#define ADDR_6A59AC 0x6a59ac
#endif
/* ADDRESS: GOLDTL 0x0054ac70 */
/* ADDRESS: GOLDDE 0x00531150 */
void __cdecl he_RunAction0x2c(char* action)
{
	unsigned int pkt[0x45];
	char text[0x200];
	ENTITY_SLOT* a;
	ENTITY_SLOT* b;
	ENTITY_SLOT* c;
	ENTITY_SLOT* d;
	ENTITY_SLOT* f;
	ENTITY_SLOT* g;
	unsigned char kind;
	unsigned char* msg;
	int i;
	int waitId;

	if (*(int*) (action + 0x70) == -1 || *(int*) (action + 0x70) == -2) {
		he_FreeAction(action);
		return;
	}
	if (*(unsigned char*) (action + 0x78) & 4)
		return;
	waitId = *(int*) (action + 0x84);
	if (waitId != -1 && !cm_GetCommandStatus(waitId))
		return;
	*(int*) (action + 0x84) = -1;
	switch (*(int*) (action + 0x70)) {
	case 0:
		kind = (unsigned char) cm_GetCommandStatus(*(int*) (action + 0xd4));
		if (!kind)
			return;
		a = gm_LookupEntityRecordById(*(int*) (action + 0xb0));
		b = gm_LookupEntityRecordById(*(int*) (action + 0xac));
		c = gm_LookupEntityRecordById(*(int*) (action + 0xb4));
		d = gm_LookupEntityRecordById(*(int*) (action + 0xb8));
		f = gm_LookupEntityRecordById(*(int*) (action + 0xbc));
		g = gm_LookupEntityRecordById(*(int*) (action + 0xc0));
		if (kind == 1) {
			*(pos14_7f4c00*) (action + 0x52) = *(pos14_7f4c00*) (action + 0xc5);
			if (a->entity_state.u8 == 6 || a->entity_state.u8 == 7) {
				io_FormatTextBuffer(text, 0x1bc0, b->entity_index.u16, action + 0x52,
							 *(unsigned short*) (action + 0x56), c->entity_index.u16,
							 d->entity_index.u16, f->entity_index.u16);
				he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, text, 0, 0x5f5,
							 (char*) ADDR_6A59E8);
			}
			if (b->entity_state.u8 == 6 || a->entity_state.u8 == 7) {
				io_FormatTextBuffer(text, 0x1bbf, a->entity_index.u16, action + 0x52,
							 *(unsigned short*) (action + 0x56), c->entity_index.u16,
							 d->entity_index.u16, f->entity_index.u16);
				he_PostEntityMessage(b->entity_id.s32, b->entity_id.s32, text, 1, 0x5f5,
							 (char*) ADDR_6A59D4);
			}
			io_FormatTextBuffer(text, 0x1bc1, b->entity_index.u16, a->entity_index.u16,
						 action + 0x52, *(unsigned short*) (action + 0x56));
			if (d->entity_state.u8 == 6 || d->entity_state.u8 == 7)
				he_PostEntityMessage(d->entity_id.s32, d->entity_id.s32, text, 0, 0x5f5,
							 (char*) ADDR_6A59C0);
			if (f->entity_state.u8 == 6 || f->entity_state.u8 == 7)
				he_PostEntityMessage(f->entity_id.s32, f->entity_id.s32, text, 0, 0x5f5,
							 (char*) ADDR_6A59C0);
			io_FormatTextBuffer(text, 0x1bc2, b->entity_index.u16, a->entity_index.u16,
						 action + 0x52, *(unsigned short*) (action + 0x56));
			if (c->entity_state.u8 == 6 || c->entity_state.u8 == 7)
				he_PostEntityMessage(c->entity_id.s32, c->entity_id.s32, text, 0, 0x5f5,
							 (char*) ADDR_6A59AC);
			if (g != 0 && (g->entity_state.u8 == 6 || g->entity_state.u8 == 7))
				he_PostEntityMessage(g->entity_id.s32, g->entity_id.s32, text, 0, 0x5f5,
							 (char*) ADDR_6A59AC);
			cm_SendSetHE(1, action);
			return;
		}
		if (kind != 2)
			return;
		if (b->entity_state.u8 == 6 || a->entity_state.u8 == 7) {
			io_FormatTextBuffer(text, 0x1bbe, a->entity_index.u16);
			he_PostEntityMessage(b->entity_id.s32, b->entity_id.s32, text, 0, 0x5f5, 0);
		}
		*(pos14_7f4c00*) (action + 0x52) = *(pos14_7f4c00*) &gm_GameTime;
		*(int*) (action + 0x58) = *(int*) (action + 0x58) + 2;
		cm_SendSetHE(-1, action);
		return;
	case 1:
		waitId = *(int*) (action + 0xac);
		msg = (unsigned char*) pkt;
		memset(pkt, 0, sizeof pkt);
		*(unsigned char*) (msg + 0x74) = *(unsigned char*) (action + 0xc4);
		*(int*) (msg + 0x7c) = *(int*) (action + 4);
		*(int*) (msg + 0x38) = *(int*) (action + 0xb0);
		*(int*) (msg + 0x44) = *(int*) (action + 0xbc);
		*(int*) (msg + 0x48) = *(int*) (action + 0xc0);
		*(int*) (msg + 0x3c) = *(int*) (action + 0xb4);
		*(unsigned char*) (msg + 0x30) =
			(unsigned char) ((*(int*) (action + 0xc0) != -1) + 5);
		*(int*) (msg + 0x40) = *(int*) (action + 0xb8);
		*(int*) (msg + 0x18) = gm_GameTime;
		*(unsigned char*) (msg + 8) = 2;
		*(unsigned char*) (msg + 0x26) = 0xa2;
		*(int*) (msg + 0x14) = -1;
		*(int*) (msg + 0x0c) =
		    *(int*) (gm_EntityIdField + (unsigned short) gm_LocalPlayerSlot * 0x21c);
		*(int*) (msg + 0x1c) = gm_GameTimeHour;
		*(int*) (msg + 0x20) = gm_GameTimeSliceDword;
		*(unsigned short*) (msg + 0x24) = gm_GameTimeTailWord;
		*(int*) (msg + 0x34) = waitId;
		gm_AddTime((pos14_7f4c00*) (msg + 0x18), 0, 0x2d, 0);
		cm_EnqueueStagedPacket(pkt);
		gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 2, 0);
		*(int*) (action + 0x84) = cm_SendSetHE(-1, action);
		return;
	}
}
