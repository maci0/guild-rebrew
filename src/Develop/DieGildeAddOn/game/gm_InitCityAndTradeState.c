/* clang-format off */
#include <stdlib.h>
#include <windows.h>
/* clang-format on */

/* SIZE 0x21c */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x48];
	signed char count;
	char pad49[0x2f4 - 0x49];
} Variant;

#pragma pack(push, 1)
/* SIZE 0x6 */
typedef struct {
	char pad0[2];
	int id;
} Unit;

/* SIZE 0x61 */
typedef struct {
	char pad0[0x5d];
	int home;
} Player;
#pragma pack(pop)

/* clang-format off */
extern unsigned char gm_PlayerCount;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/net/nt_connection.h"
#include "Develop/DieGildeAddOn/command/command.h"
/* clang-format on */

void gm_InitCityOfficialsAndCitizens(int);
Player* gm_GetGuildHall(int);
Unit* gm_QueryEntities(int, int, int, int, int);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);

/* ADDRESS: GOLDDETL 0x004ff5f0 */
/* ADDRESS: GOLDDE 0x00511400 */
int gm_InitCityAndTradeState(int variant)
{
	int wares[8];
	int* p;
	int i;
	int j;
	int k;
	Player* pl;
	Unit* u;

	if (nt_ClientSocket == -1) {
		srand(timeGetTime());
	}
	gm_InitCityOfficialsAndCitizens(0);
	if (gm_TradeRouteInitGateFlag != 0) {
		for (i = 0; i < 768; i++) {
			if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_state == 6) {
				gm_InitCivicBuildings(i);
				break;
			}
		}
	}
	k = variant;
	if (((Variant*) gm_TownTable)[k].count - gm_PlayerCount > 0) {
		wares[0] = 0x18;
		wares[1] = 0x27;
		wares[2] = 0x33;
		wares[3] = 0x3f;
		wares[4] = 0x45;
		wares[5] = 0x4b;
		wares[6] = 0x12;
		wares[7] = 6;
		if ((*(signed char*) &gm_ClientModeFlags) & 0x80) {
			p = wares;
			variant = sizeof(wares);
			/*
			 * The reference zero-fills with the hand-written block-fill
			 * prelude no msvc6 C spelling emits (docs/codegen-walls.md 6b).
			 */
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (p);
				int fill_len_ = (int) (variant);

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
				mov edi, p           ; edi = destination
				mov ebx, variant     ; ebx = byte count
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
			wares[0] = 0x12;
		}
		else {
			for (i = 0; i < 768; i++) {
				if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_state == 6 ||
					((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_state == 7) {
					for (j = 0; j < 8; j++) {
						if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].stat_category == wares[j]) {
							wares[j] = 0;
							break;
						}
					}
				}
			}
		}
		cm_DistributeStartingWares(((Variant*) gm_TownTable)[k].count - gm_PlayerCount, 8, wares);
	}
	gm_InitStartingEntitiesAndRelations();
	pl = gm_GetGuildHall(1);
	if (pl != 0) {
		u = gm_QueryEntities(pl->home, 2, 6, 0, 0x115);
		if (u != 0) {
			cm_RequestTransferCurrencyNoKill(u->id, -1, (*(char*) &gm_ActiveTownIndex), 0x75300);
		}
	}
	return 1;
}
