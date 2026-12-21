#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"

#include <string.h>
extern char str_SIM_WIRTSHAUS[];
extern char gm_ActiveTownIndex;
extern char* cm_PacketDeltaBase;
extern float flt_0_65;
extern double dbl_1_5;

BUILDING_RECORD* gm_StartFilteredEntitySearch(int, ...);
OBJECT_INSTANCE* gm_QueryEntities(int, ...);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
void he_FreeAction(char*);
int gm_FindMatchingSimEntry(short*, int*, int*);
float gm_GetSeasonPrice(int, unsigned char);
int gm_RandomMod(unsigned short);
int gm_AccumulateTyped2(int);
void cm_SendLogAction(unsigned int);
void cm_SendTraceEnd(unsigned int);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
int cm_AppendPacketFieldValue(unsigned char, unsigned char, short, void*);
void cm_BeginPacketFieldDelta(int, int);
void cm_RequestChangeAttribute(void);
void gm_AddTime(int*, int, int, int);

/* ADDRESS: GOLDTL 0x00555510 */
/* ADDRESS: GOLD 0x0054d4b0 */
/* ADDRESS: GOLDDETL 0x0053b8c0 */
/* ADDRESS: GOLDDE 0x0054d260 */
void gm_SimulateWirtshaus(char* action)
{
	struct {
		unsigned char* p0;
		char* p4;
		char* p8;
	} ent[16];
	int v;
	int x1;
	int y1;
	int count;
	char* dst;
	int idx;
	int mx;
	int w;
	int i;
	int k;
	char* p;
	OBJECT_INSTANCE* q;

	if (((HE_ACTION_RECORD*) action)->action_state == -2) {
		he_FreeAction(action);
		return;
	}
	count = sizeof(ent);
	dst = (char*) ent;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (dst);
		int fill_len_ = (int) (count);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: zero (or, for the value variant, fill with the low byte of
	 * eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
	 * dwords, then the tail. Inputs: edi destination, ebx byte count. Clobbers
	 * eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees used.
	 * Asm because the original likely used an inline asm fill macro, and no
	 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, dst               ; edi = destination
		mov ebx, count             ; ebx = byte count
		xor eax, eax               ; fill value 0
		lea ecx, [edi+edi*2]       ; ecx = 3 * destination
		and ecx, 3                 ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx               ; bytes left after the head
		jle short fill_done_555510 ; too short for the aligned path: do it all bytewise
		rep stosb                  ; fill one byte at a time
		mov ecx, ebx               ; ecx = bytes after the head
		and ebx, 3                 ; ebx = tail bytes
		shr ecx, 2                 ; ecx = whole dwords
		rep stosd                  ; fill four bytes at a time
	fill_done_555510:
		add ecx, ebx               ; ecx = remaining bytes
		rep stosb                  ; fill one byte at a time
	}
	/* clang-format on */
#endif

	i = 0;
	ent[0].p0 = (unsigned char*) gm_StartFilteredEntitySearch(1, 5, 0x16);
	if (ent[0].p0 != 0) {
		p = (char*) ent;
		do {
			if (i >= 0x10) {
				break;
			}
			q = gm_QueryEntities(*(int*) (*(char**) p + 0x5d), 2, 0, 0x2a, 6);
			if (q != 0) {
				*(int*) (p + 4) = (int) gm_QueryEntities(q->children, 1, 0, 0x179);
				*(int*) (p + 8) = (int) gm_QueryEntities(q->children, 1, 0, 0x17a);
			}
			i++;
			p += 0xc;
		} while ((*(int*) p = (int) gm_FindNextFilteredEntity()) != 0);
	}
	if (((HE_ACTION_RECORD*) action)->action_state != 0) {
		return;
	}
	i = ((HE_ACTION_RECORD*) action)->f_ac.s32;
	count = i + 0x180;
	for (; i < count; i++) {
		if (gm_FindMatchingSimEntry((short*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[i]), (int*) ent, &idx) !=
			0) {
			x1 = (gm_GetSeasonPrice(0x179, gm_ActiveTownIndex) * dbl_1_5);
			y1 = (gm_GetSeasonPrice(0x17a, gm_ActiveTownIndex) * dbl_1_5);
			v = gm_RandomMod(4) + 3;
			w = gm_AccumulateTyped2((int) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[i]));
			mx = (x1 > y1) ? x1 : y1;
			k = idx;
			if ((float) w > (float) mx * flt_0_65 && ent[k].p4 != 0 && ent[k].p8 != 0) {
				if ((unsigned short) gm_RandomMod(2) != 0) {
					cm_SendLogAction((unsigned int) str_SIM_WIRTSHAUS);
					cm_SendSellObjekt(-1, *(int*) (ent[k].p4 + 6), 0x179, 1, gm_ActiveTownIndex, 0);
					cm_RequestTransferCurrencyNoKill(
						-1,
						*(unsigned int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[i] + 4),
						gm_ActiveTownIndex,
						((float) x1 * flt_0_65)
					);
					cm_RequestTransferCurrencyNoKill(
						*(unsigned int*) ((char*) &((ENTITY_RECORD*)
														gm_EntitySlotTable)[*(unsigned short*) (ent[k].p0 + 0x27)] +
										  4),
						-1,
						gm_ActiveTownIndex,
						x1
					);
					cm_BeginPacketFieldDelta((int) ent[k].p0, *(int*) (ent[k].p0 + 1));
					cm_AppendPacketFieldValue(4, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x65), &x1);
					cm_AppendPacketFieldValue(2, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x6b), &v);
					cm_RequestChangeAttribute();
					cm_SendTraceEnd((unsigned int) str_SIM_WIRTSHAUS);
					cm_BeginPacketFieldDelta((int) ent[k].p0, *(int*) (ent[k].p0 + 1));
					cm_AppendPacketFieldValue(2, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x69), &v);
					cm_RequestChangeAttribute();
				}
				else {
					cm_SendLogAction((unsigned int) str_SIM_WIRTSHAUS);
					cm_SendSellObjekt(-1, *(int*) (ent[k].p8 + 6), 0x17a, 1, gm_ActiveTownIndex, 0);
					cm_RequestTransferCurrencyNoKill(
						-1,
						*(unsigned int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[i] + 4),
						gm_ActiveTownIndex,
						((float) y1 * flt_0_65)
					);
					cm_RequestTransferCurrencyNoKill(
						*(unsigned int*) ((char*) &((ENTITY_RECORD*)
														gm_EntitySlotTable)[*(unsigned short*) (ent[k].p0 + 0x27)] +
										  4),
						-1,
						gm_ActiveTownIndex,
						y1
					);
					cm_BeginPacketFieldDelta((int) ent[k].p0, *(int*) (ent[k].p0 + 1));
					cm_AppendPacketFieldValue(4, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x65), &y1);
					cm_AppendPacketFieldValue(2, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x6b), &v);
					cm_RequestChangeAttribute();
					cm_SendTraceEnd((unsigned int) str_SIM_WIRTSHAUS);
					cm_BeginPacketFieldDelta((int) ent[k].p0, *(int*) (ent[k].p0 + 1));
					cm_AppendPacketFieldValue(2, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x69), &v);
					cm_RequestChangeAttribute();
				}
			}
			else if (w > x1 && ent[k].p4 != 0) {
				cm_SendLogAction((unsigned int) str_SIM_WIRTSHAUS);
				cm_SendSellObjekt(-1, *(int*) (ent[k].p4 + 6), 0x179, 1, gm_ActiveTownIndex, 0);
				cm_RequestTransferCurrencyNoKill(
					-1,
					*(unsigned int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[i] + 4),
					gm_ActiveTownIndex,
					((float) x1 * flt_0_65)
				);
				cm_RequestTransferCurrencyNoKill(
					*(unsigned int*) ((char*) &((ENTITY_RECORD*)
													gm_EntitySlotTable)[*(unsigned short*) (ent[k].p0 + 0x27)] +
									  4),
					-1,
					gm_ActiveTownIndex,
					x1
				);
				cm_BeginPacketFieldDelta((int) ent[k].p0, *(int*) (ent[k].p0 + 1));
				cm_AppendPacketFieldValue(4, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x65), &x1);
				cm_AppendPacketFieldValue(2, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x6b), &v);
				cm_RequestChangeAttribute();
				cm_SendTraceEnd((unsigned int) str_SIM_WIRTSHAUS);
				cm_BeginPacketFieldDelta((int) ent[k].p0, *(int*) (ent[k].p0 + 1));
				cm_AppendPacketFieldValue(2, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x69), &v);
				cm_RequestChangeAttribute();
			}
			else if (w > y1) {
				if (ent[k].p8 != 0) {
					cm_SendLogAction((unsigned int) str_SIM_WIRTSHAUS);
					cm_SendSellObjekt(-1, *(int*) (ent[k].p8 + 6), 0x17a, 1, gm_ActiveTownIndex, 0);
					cm_RequestTransferCurrencyNoKill(
						-1,
						*(unsigned int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[i] + 4),
						gm_ActiveTownIndex,
						((float) y1 * flt_0_65)
					);
					cm_RequestTransferCurrencyNoKill(
						*(unsigned int*) ((char*) &((ENTITY_RECORD*)
														gm_EntitySlotTable)[*(unsigned short*) (ent[k].p0 + 0x27)] +
										  4),
						-1,
						gm_ActiveTownIndex,
						y1
					);
					cm_BeginPacketFieldDelta((int) ent[k].p0, *(int*) (ent[k].p0 + 1));
					cm_AppendPacketFieldValue(4, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x65), &y1);
					cm_AppendPacketFieldValue(2, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x6b), &v);
					cm_RequestChangeAttribute();
					cm_SendTraceEnd((unsigned int) str_SIM_WIRTSHAUS);
					cm_BeginPacketFieldDelta((int) ent[k].p0, *(int*) (ent[k].p0 + 1));
					cm_AppendPacketFieldValue(2, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x69), &v);
					cm_RequestChangeAttribute();
				}
				else if (w > x1) {
					cm_BeginPacketFieldDelta((int) ent[k].p0, *(int*) (ent[k].p0 + 1));
					cm_AppendPacketFieldValue(2, 1, (((char*) ent[k].p0 - cm_PacketDeltaBase) + 0x69), &v);
					cm_RequestChangeAttribute();
				}
			}
		}
	}
	((HE_ACTION_RECORD*) action)->f_ac.s32 = count;
	if (count >= 0x300) {
		((HE_ACTION_RECORD*) action)->f_ac.s32 = 0;
		((HE_ACTION_RECORD*) action)->f_b0 = 0;
		((HE_ACTION_RECORD*) action)->f_52 = ((HE_ACTION_RECORD*) action)->f_52 + 1;
		((HE_ACTION_RECORD*) action)->f_56.u16 = 0x16;
		((HE_ACTION_RECORD*) action)->f_58 = 0x1e;
		return;
	}
	gm_AddTime((int*) (action + 0x52), 0, 0xf, 0);
}
