/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
#pragma pack(push, 1)
/* SIZE 0xe */

/* SIZE 0xf8 */
typedef struct {
	int hdr;
	unsigned char type;
	char pad0[3];
	int from;
	int to;
	char pad1[0x18];
	pos14_7f4c00 stamp;
	unsigned char mode;
	char pad2[0x25];
	int to2;
	int with;
	char pad3[0x94];
} MsgF8;
#pragma pack(pop)

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
extern pos14_7f4c00 gm_GameTime;

void cm_SendCopyEntityData(MsgF8* m);
void gm_ModifyHealth(int id, int v);

#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x00499410 */
/* ADDRESS: GOLDDE 0x004aafb0 */
int ai_DispatchDunkleEcke(char* actor, char* target, char* secondary)
{
	MsgF8 m;
	int flen;
	MsgF8* fdest;

	flen = sizeof(m);
	fdest = &m;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (fdest);
		int fill_len_ = (int) (flen);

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
		mov edi, fdest       ; edi = destination
		mov ebx, flen        ; ebx = byte count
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
	m.type = 0x74;
	m.mode = 2;
	m.from = *(int*) (actor + 4);
	m.to = *(int*) (target + 4);
	m.stamp.a = (*(int*) &gm_GameTime);
	m.stamp.b = (*(int*) &gm_GameTimeHour);
	m.stamp.c = gm_GameTimeSliceDword;
	m.stamp.d = gm_GameTimeTailWord;
	m.to2 = *(int*) (target + 4);
	m.with = *(int*) (secondary + 4);
	cm_SendCopyEntityData(&m);
	gm_ModifyHealth(*(int*) (actor + 4), -1);
	return 1;
}
#pragma optimize("", on)
