/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
/* clang-format on */
#pragma pack(push, 1)
/* SIZE 0xa9 */
typedef struct {
	unsigned char kind;
	int id;
	char pad5[0xa4];
} Player_551f90;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* clang-format on */
/* SIZE 0x24d */
typedef struct {
	char type;
	char pad1[0x24c];
} Kind_551f90;
#pragma pack(pop)

#pragma pack(push, 2)
/* SIZE 0xe */

#pragma pack(pop)

/* SIZE 0x21c */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */

/* SIZE 0xd4 */
typedef struct {
	char pad0[0x52];
	pos14_7f4c00 stamp;
	char pad60[0x24];
	int event;
	char pad88[0x24];
	int who;
	int rnd;
	int value;
	char padb8[4];
	int ev[4];
	char padcc[4];
	int player;
} Order_551f90;

extern pos14_7f4c00 gm_GameTime;
/* clang-format off */
extern unsigned char* lpGebaeudeINST;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

unsigned short gm_RandomMod(int);
int cm_SendSetHE(int, Order_551f90*);
void cm_SendCopyEntityData(void*);
int cm_SendAllocCharacter(int, int, int, int, int, int, const char*);
void gm_AddTime(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLDTL 0x00551f90 */
/* ADDRESS: GOLDDETL 0x00538340 */
/* ADDRESS: GOLDDE 0x00549ce0 */
void he_RunPlagueSpread(Order_551f90* o)
{
	char m[0xf8];
	char* fill;
	int n;
	Player_551f90* p;
	int i;

	o->stamp = (*&gm_GameTime);
	n = 0x100;
	i = gm_RandomMod(0x100);
	do {
		p = &((Player_551f90*) lpGebaeudeINST)[i];
		if (((char) ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p->kind].category) == 7) {
			o->rnd = gm_RandomMod(0x100);
			o->value = ai_SmallCellSearchSteps[gm_RandomMod(0x10)];
			n = sizeof(m);
			fill = m;
			/* align-up block fill: recorded C probes did not emit it
			 * (archived docs/codegen-walls.md 6b) */
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (fill);
				int fill_len_ = (int) (n);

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
				mov edi, fill        ; edi = destination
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
			*(int*) (m + 0x58) = p->id;
			*(int*) (m + 0x5c) = p->id;
			*(int*) (m + 0x64) = o->rnd;
			*(int*) (m + 0x68) = o->value;
			*(int*) (m + 0x60) = -1;
			*(int*) (m + 0x6c) = o->who;
			((HE_MESSAGE_HEADER*) m)->f_c.s32 = -1;
			m[4] = 0x78;
			m[0x36] = 9;
			*(pos14_7f4c00*) (m + 0x28) = (*&gm_GameTime);
			for (i = 0; i < 0x300; i++) {
				if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type == 6 ||
					((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type == 7) {
					((HE_MESSAGE_HEADER*) m)->f_8.s32 = ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_id;
					cm_SendCopyEntityData(m);
				}
			}
			o->ev[0] = cm_SendAllocCharacter(0xe, p->id, -1, 0x12, 0, 0, "PEST");
			o->ev[1] = cm_SendAllocCharacter(0xe, p->id, -1, 0x12, 0, 0, "PEST");
			o->ev[2] = cm_SendAllocCharacter(0xe, p->id, -1, 0x12, 0, 0, "PEST");
			o->ev[3] = cm_SendAllocCharacter(0xe, p->id, -1, 0x12, 0, 0, "PEST");
			o->player = p->id;
			gm_AddTime(&o->stamp, 0, 1, 0);
			o->event = cm_SendSetHE(0, o);
			he_BroadcastPlagueOutbreak();
			return;
		}
		n--;
		i = (i + 1) % 256;
	} while (n != 0);
	o->event = cm_SendSetHE(-1, o);
}
