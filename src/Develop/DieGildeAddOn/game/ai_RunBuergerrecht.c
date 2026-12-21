#include "Develop/DieGildeAddOn/game/game_timestamp.h"
/* SIZE 0xe */

/* SIZE 0xf8 */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
typedef struct {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int owner;
	int target;
	char pad10[0x18];
	GAME_TIMESTAMP at;
	unsigned char code;
	char pad37[0x21];
	unsigned char who;
	char pad59[3];
	int other;
	char pad60[0x98];
} CITIZENSHIP_MSG;

/* SIZE 0x21c */
typedef struct {
	unsigned short id;
	unsigned char type;
	char pad3;
	int owner;
	char pad8[0x214];
} CITIZENSHIP_ENTITY;

#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/client_types.h"
extern unsigned char gm_PlayerCount;

BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
OBJECT_INSTANCE* gm_QueryEntities(int, ...);
void cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
void cm_AppendPacketFieldDelta(int, int, int, void*);
void cm_RequestChangeAttribute(void);
void cm_RequestChangeBits(int, int, int, int, int);
unsigned short gm_RandomMod(int);
void gm_AddTime(GAME_TIMESTAMP*, int, int, int);
void cm_SendCopyEntityData(CITIZENSHIP_MSG*);

#pragma optimize("y", off)
/* ADDRESS: GOLD 0x0049a090 */
/* ADDRESS: GOLDDETL 0x00488510 */
/* ADDRESS: GOLDDE 0x0049a0a0 */
int ai_RunBuergerrecht(char* entity)
{
	CITIZENSHIP_MSG m;
	GAME_TIMESTAMP st;
	int ret;
	BUILDING_RECORD* s;
	OBJECT_INSTANCE* r;
	int i;
	int slotIdx;

	s = gm_StartFilteredEntitySearch(1, 5, 0xf);
	ret = 2;
	if (s == 0) {
		return 0;
	}
	r = gm_QueryEntities(s->object_list_head.s32, 2, 6, 0, 0x115);
	if (r == 0) {
		return 0;
	}
	cm_RequestTransferCurrencyNoKill(r->entity_id.s32, *(int*) (entity + 4), 0, 0x3e80);
	cm_BeginPacketFieldDelta(entity, *(int*) (entity + 4));
	cm_AppendPacketFieldDelta(1, 1, 0xd, &ret);
	cm_RequestChangeAttribute();
	cm_RequestChangeBits(*(int*) (entity + 4), 0x1c8, 4, 0, 0x4000);
	st = (*(GAME_TIMESTAMP*) &gm_GameTime);
	gm_AddTime(&st, gm_RandomMod(4) + 1, gm_RandomMod(8) * 7, 0);
	if (entity[2] == 5) {
		i = 0;
		for (slotIdx = 0; slotIdx < 768; slotIdx++) {
			if (i >= gm_PlayerCount) {
				break;
			}
			if ((*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[slotIdx].entity_type) == 6 ||
				(*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[slotIdx].entity_type) == 7) {
				{
					int dst;
					int n;

					n = sizeof(m);
					dst = (int) &m;
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (dst);
						int fill_len_ = (int) (n);

						while (fill_len_-- > 0) {
							*fill_dst_++ = 0;
						}
					}
#else
					/* Block fill: zero (or, for the value variant, fill with
					 * the low byte of eax) the ebx bytes at edi: bytewise up
					 * to a 4-byte boundary, then dwords, then the tail.
					 * Inputs: edi destination, ebx byte count. Clobbers eax,
					 * ebx, ecx and edi; the compiler saves the ebx and edi it
					 * sees used. Asm because the original likely used an
					 * inline asm fill macro, and no MSVC 6 memset spelling
					 * emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
					mov edi, dst         ; edi = destination
					mov ebx, n           ; ebx = byte count
					xor eax, eax         ; fill value 0
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L1         ; too short for the aligned path: do it all bytewise
					rep stosb            ; fill one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep stosd            ; fill four bytes at a time
				L1:
					add ecx, ebx         ; ecx = remaining bytes
					rep stosb            ; fill one byte at a time
					}
					/* clang-format on */
#endif
				}
				m.owner = (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[slotIdx].entity_id);
				m.kind = 0x69;
				m.target = -1;
				m.code = 9;
				m.at = st;
				m.who = 2;
				m.other = *(int*) (entity + 4);
				cm_SendCopyEntityData(&m);
				i++;
			}
		}
	}
	return 0x19;
}
