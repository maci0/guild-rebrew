#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern char str_NACHRICHTEN_HS_54[];
extern char str_ob_s[];
extern char str_NACHRICHTEN_HS_53[];
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/client_types.h"

#include <stdio.h>
#include <string.h>

extern char* gm_CityEntity;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "game_data.h"
typedef struct StateProto {
	unsigned char kind;
	unsigned char rest[0x24c];
} StateProto;
extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
typedef struct Msg55c270 {
	char pad0[4];
	unsigned char kind;
	char pad05[3];
	int x8;
	int xc;
	char pad10[0x36 - 0x10];
	unsigned char b36;
	char pad37[0x58 - 0x37];
	int x58;
	char pad5c[0xf8 - 0x5c];
} Msg55c270;

typedef struct Req55c270 {
	int id;
	int x4;
	char pad8[0x74];
} Req55c270;

extern char* gm_StartFilteredEntitySearch(int, int, int);
extern int gm_CompareGameTime(char*, char*);
extern unsigned char* gm_QueryEntities(int, int, int, int);
extern int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
extern char* cm_GetCommandResult(int);
extern void cm_SendCopyEntityData(char*);
extern char* gm_FindBuildingOwner(char*);
extern void he_FreeAction(char*);
extern void gm_AddTime(pos14_7f4c00*, int, int, int);
extern void cm_RequestSysMessage(int, Req55c270*);
extern void io_FormatTextBuffer(char*, int, ...);
extern void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, char*, char*);

/* Handles the follow-up action state of an entity: it looks the action record
 * up, reports it to the action handler and advances the entity's queue. */
#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x0055c270 */
/* ADDRESS: GOLDDETL 0x005424c0 */
/* ADDRESS: GOLDDE 0x00553e90 */
void he_RunUpgradeDummy(char* o)
{
	unsigned char* rec;
	BUILDING_RECORD* e;
	unsigned char* src;
	unsigned char* p;
	unsigned char* h;
	int kind;
	void* fill_dst;
	int fill_count;
	char buf[0x400];

	switch (((HE_ACTION_RECORD*) o)->action_state) {
	case 0:
		((HE_ACTION_RECORD*) o)->action_state = 1;
		break;
	case 1:
		if (gm_CompareGameTime(o + 0x52, (char*) ((int) &gm_GameTime)) < 0) {
			e = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) o)->f_10);
			if (e == 0) {
				he_FreeAction(o);
				return;
			}
			h = gm_QueryEntities(e->object_list_head.s32, 1, 1, ((HE_ACTION_RECORD*) o)->f_b0);
			((HE_ACTION_RECORD*) o)->f_b4.s32 = cm_SendSellObjekt(
				((HE_ACTION_RECORD*) o)->f_b0,
				-1,
				((HE_ACTION_RECORD*) o)->f_ac.u16,
				1,
				*(char*) &gm_ActiveTownIndex,
				0
			);
			(((HE_ACTION_RECORD*) o)->action_state)++;
		}
		break;
	case 2:
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) o)->f_b4.s32) == 0) {
			break;
		}
		rec = (unsigned char*) cm_GetCommandResult(((HE_ACTION_RECORD*) o)->f_b4.s32);
		e = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) o)->f_10);
		if (e == 0 || rec == 0) {
			he_FreeAction(o);
			return;
		}
		if (*(unsigned short*) rec == 0x1f9) {
			gv_RequestActivateSection((char*) &((ENTITY_RECORD*) &gm_EntitySlotTable)[e->slot_index.u16], (char*) e, 1);
		}
		else if (*(unsigned short*) rec == 0x1fd) {
			gv_RequestActivateSection((char*) &((ENTITY_RECORD*) &gm_EntitySlotTable)[e->slot_index.u16], (char*) e, 2);
		}
		else if (*(unsigned short*) rec == 0x201) {
			gv_RequestActivateSection((char*) &((ENTITY_RECORD*) &gm_EntitySlotTable)[e->slot_index.u16], (char*) e, 3);
		}
		else if (*(unsigned short*) rec == 0x12d) {
			Msg55c270 msg;
			fill_dst = &msg;
			fill_count = sizeof(msg);
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (fill_dst);
				int fill_len_ = (int) (fill_count);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: zero (or, for the value variant, fill with the low
			 * byte of eax) the ebx bytes at edi: bytewise up to a 4-byte
			 * boundary, then dwords, then the tail. Inputs: edi destination,
			 * ebx byte count. Clobbers eax, ebx, ecx and edi; the compiler
			 * saves the ebx and edi it sees used. Asm because the original
			 * likely used an inline asm fill macro, and no MSVC 6 memset
			 * spelling emits this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
                mov edi, fill_dst     ; edi = destination
                mov ebx, fill_count   ; ebx = byte count
                xor eax, eax          ; fill value 0
                lea ecx, [edi+edi*2]  ; ecx = 3 * destination
                and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
                sub ebx, ecx          ; bytes left after the head
                jle short L_fill_tail ; too short for the aligned path: do it all bytewise
                rep stosb             ; fill one byte at a time
                mov ecx, ebx          ; ecx = bytes after the head
                and ebx, 3            ; ebx = tail bytes
                shr ecx, 2            ; ecx = whole dwords
                rep stosd             ; fill four bytes at a time
            L_fill_tail:
                add ecx, ebx          ; ecx = remaining bytes
                rep stosb             ; fill one byte at a time
			}
			/* clang-format on */
#endif
			msg.kind = 0x2a;
			msg.x8 = *(int*) (gm_CityEntity + 4);
			msg.xc = e->entity_id.s32;
			msg.b36 = 2;
			msg.x58 = e->entity_id.s32;
			cm_SendCopyEntityData((char*) &msg);
		}
		if (*(char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[e->slot_index.u16].entity_type == 6) {
			char tmp[0x80];
			char name[0x80];

			h = gm_QueryEntities(e->object_list_head.s32, 1, 1, ((HE_ACTION_RECORD*) o)->f_b0);
			src = (unsigned char*) (g_item_def_table + ((HE_ACTION_RECORD*) o)->f_ac.u16 * 0x41);
			if (h != 0 && ((OBJECT_INSTANCE*) h)->type.u16 != 0xfd) {
				kind = 0x606;
				if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[e->type.u8].category != 6) {
					p = (unsigned char*) gm_FindBuildingOwner((char*) e);
					if (p != 0 && p[2] == 1 && (p[0x1b4] & 1) != 0 && ((HE_ACTION_RECORD*) o)->f_b8 != 0) {
						kind = 0x60b;
					}
				}
				strcpy(tmp, (char*) src + 1);
				_strupr(tmp);
				sprintf(name, (char*) &str_ob_s, tmp);
				io_FormatTextBuffer(buf, 0x1c2b, e, ((HE_ACTION_RECORD*) o)->f_ac.u16 * 2 + 0x9a8);
				he_MessageBoxQuickjump(
					*&((ENTITY_RECORD*) &gm_EntitySlotTable)[e->slot_index.u16].entity_id,
					((HE_ACTION_RECORD*) o)->f_10,
					buf,
					0,
					kind,
					e->entity_id.s32,
					((HE_ACTION_RECORD*) o)->f_b0,
					name,
					(char*) &str_NACHRICHTEN_HS_53
				);
			}
			else {
				kind = 0x606;
				if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[e->type.u8].category != 6) {
					p = (unsigned char*) gm_FindBuildingOwner((char*) e);
					if (p != 0 && p[2] == 1 && (p[0x1b4] & 1) != 0 && ((HE_ACTION_RECORD*) o)->f_b8 != 0) {
						kind = 0x60b;
					}
				}
				io_FormatTextBuffer(buf, 0x1c2d, e, ((HE_ACTION_RECORD*) o)->f_ac.u16 * 2 + 0x9a8);
				he_MessageBoxQuickjump(
					*&((ENTITY_RECORD*) &gm_EntitySlotTable)[e->slot_index.u16].entity_id,
					((HE_ACTION_RECORD*) o)->f_10,
					buf,
					0,
					kind,
					e->entity_id.s32,
					-1,
					0,
					(char*) &str_NACHRICHTEN_HS_54
				);
			}
			rec[0x13] |= 0xa0;
		}
		{
			Req55c270 m;

			h = gm_QueryEntities(e->object_list_head.s32, 1, 1, ((HE_ACTION_RECORD*) o)->f_b0);
			*(pos14_7f4c00*) &m = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) &m, 0, 0, 1);
			m.id = e->entity_id.s32;
			m.x4 = ((OBJECT_INSTANCE*) h)->entity_id.s32;
			cm_RequestSysMessage(4, &m);
		}
		he_FreeAction(o);
		return;
	}
}
#pragma optimize("", on)
