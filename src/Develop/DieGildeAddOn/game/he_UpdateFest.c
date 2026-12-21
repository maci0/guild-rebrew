/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/spiel.h"



#include <string.h>
/* clang-format on */

#pragma pack(push, 2)
/* SIZE 0xe */

#pragma pack(pop)

/* SIZE 0x21c */
typedef struct {
	unsigned short slot;
	unsigned char type;
	char pad3;
	int id;
	char pad8[0x21c - 8];
} Entity;

/* SIZE 0x2e */
typedef struct {
	char pad0[0x1c];
	int ids[4];
	unsigned char a;
	unsigned char b;
} Group;

#pragma pack(push, 1)
/* SIZE 0x61 */
typedef struct {
	char pad0[0x5d];
	int home;
} Player;
#pragma pack(pop)

/* SIZE 0xbe */
typedef struct {
	char pad0[8];
	unsigned short ent;
	char padA[6];
	int owner;
	char pad14[0x3e];
	pos14_7f4c00 stamp;
	char pad60[0x10];
	int state;
	char pad74[4];
	unsigned char flags;
	char pad79[0x33];
	int ids[4];
	unsigned char a;
	unsigned char b;
} Order;

/* SIZE 0x8 */
typedef struct {
	Entity* ent;
	int value;
} Member;

/* SIZE 0x34 */
typedef struct {
	Entity* ent;
	Member members[4];
	int a;
	int b;
	int text;
	unsigned char count;
} Party;

extern pos14_7f4c00 gm_GameTime;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */
extern char str_empty[];

Group* gm_QueryEntities(int, int, int, int);
void cm_SendSetHE(int, Order*);
Entity* gm_LookupEntityRecordById(int);
int gm_ResolveDinnerParty(Party*, int);
void io_FormatTextBuffer(char*, int, ...);
unsigned short gm_RandomMod(int);
void he_PostEntityMessage(int, int, char*, int, int, char*);
void he_FreeAction(Order*);

/* ADDRESS: GOLDDETL 0x00531de0 */
/* ADDRESS: GOLDDE 0x005437c0 */
void he_UpdateFest(Order* o)
{
	char msg[0x800];
	char line[0x100];
	Party party;
	int len;
	Party* fill;
	Player* pl;
	Group* g;
	Entity* e;
	int i;
	int n;
	int k;
	int first;

	pl = 0;
	g = 0;
	if (o->state == -2 || o->state == -1) {
		he_FreeAction(o);
		return;
	}
	if (o->flags & 4) {
		return;
	}
	gm_ResolveEntityById((void**) (&pl), 0, 0, o->owner);
	if (pl != 0) {
		g = gm_QueryEntities(pl->home, 1, 0, 0x17);
		if (g == 0) {
			o->stamp = (*&gm_GameTime);
			cm_SendSetHE(-1, o);
			return;
		}
	}
	switch (o->state) {
	case 0:
		len = 4;
		fill = &party;
		/*
		 * The reference zero-fills with the hand-written block-fill
		 * prelude no msvc6 C spelling emits (docs/codegen-walls.md 6b).
		 */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (fill);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, fill        ; edi = destination
			mov ebx, len         ; ebx = byte count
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
		n = 0;
		party.ent = ((Entity*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[o->ent]);
		if (g != 0) {
			first = g->a;
			party.b = g->b;
			party.a = first;
			for (i = 0; i < 4; i++) {
				if (g->ids[i] != -1) {
					e = gm_LookupEntityRecordById(g->ids[i]);
					if (e != 0) {
						party.members[n++].ent = e;
					}
				}
			}
		}
		else {
			party.a = o->a;
			party.b = o->b;
			for (i = 0; i < 4; i++) {
				if (g->ids[i] != -1) {
					e = gm_LookupEntityRecordById(o->ids[i]);
					if (e != 0) {
						party.members[n++].ent = e;
					}
				}
			}
		}
		party.count = n;
		if (gm_ResolveDinnerParty(&party, 1) == 0 && (party.ent->type == 6 || party.ent->type == 7)) {
			io_FormatTextBuffer(msg, 0x1787, party.text);
			for (i = 0; i < party.count; i++) {
				k = party.members[i].value * 3 + 0x178f + gm_RandomMod(3);
				io_FormatTextBuffer(line, 0x1788, party.members[i].ent->slot, k);
				strcat(msg, line);
			}
			he_PostEntityMessage(party.ent->id, -1, msg, 0x20, 0x5fd, str_empty);
		}
		o->stamp = (*&gm_GameTime);
		cm_SendSetHE(-1, o);
		return;
	case 1:
		o->stamp = (*&gm_GameTime);
		cm_SendSetHE(-1, o);
		return;
	}
}
