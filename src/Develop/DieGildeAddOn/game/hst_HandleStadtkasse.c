/* Owned (both targets) by src/Develop/DieGildeAddOn/game/hst_person_token_handlers.c. */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/object_prototype.h"
/* clang-format on */

extern char* lpObjektePROT;

/* Owned (both targets) by src/Develop/DieGildeAddOn/game/he_NotifyFeudEnded.c. */
extern unsigned char gm_ActiveTownIndex;

/* Callees of this translation unit; see src/Develop/DieGildeAddOn/game/hst_person_token_handlers.c, the
 * sibling in the same address family. */
void* gm_GetGuildHall(int);
void* gm_QueryEntities(int, int, ...);
void* gm_NextEntityQueryMatch(void);
void hst_SplitFormatPrefix(char*, char*, int*, char**);
int atoi(char*);
int gm_AmountToUnits(int, unsigned char);
void io_FormatTextBuffer(void*, int, ...);

/* The reference builds a frame (push ebp; mov ebp,esp; sub esp,0x20c) and
 * addresses the 0x200 scratch buffer off ebp; section 13 of
 * archived docs/msvc6-c-shapes.md.
 *
 * The out-length of gm_IsSlotNpcPerson lives in the dead a4 argument home
 * ([ebp+0x14]) while the frame keeps only three slots.  msvc6 only packs it
 * there when the local is declared in its own block after the block-fill
 * (declaring it with the other locals spends a fourth slot and compiles the
 * frame to 0x210); the same block shape is what keeps the caller's copy of
 * a4 in esi, so the tail adds the length in edx instead of reusing esi. */
#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049d720 */
int hst_HandleStadtkasse(int unused1, int unused2, int unused3, char* token_text, int text_out)
{
	char buf[0x200];
	char* p;
	int v = 0;
	int len;
	void* e;
	unsigned short k;

	e = gm_GetGuildHall(1);
	if (e == 0) {
		return 0;
	}
	e = gm_QueryEntities(*(int*) ((char*) e + 0x5d), 2, 6, 0, 0x115);
	if (e == 0) {
		return 0;
	}
	e = gm_QueryEntities(*(int*) ((char*) e + 0x14), 1, 5);
	while (e != 0) {
		k = *(unsigned short*) e;
		if (((OBJECT_PROTOTYPE*) (*(int*) &lpObjektePROT))[k].kind == 9) {
			v = *(int*) ((char*) e + 0xe);
			break;
		}
		e = gm_NextEntityQueryMatch();
	}
	len = 0x200;
	p = buf;
	/* The original's zero-fill is the 24-byte hand-written block-fill prelude
	 * (archived docs/msvc6-c-shapes.md section 11, archived docs/codegen-walls.md section 6b);
	 * recorded C probes did not emit it.  Reproduced as a block-fill with ordinary
	 * named operands. */
	/* clang-format off */
	__asm {
		mov edi, p
		mov ebx, len
		xor eax, eax
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short L1
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	L1:
		add ecx, ebx
		rep stosb
	}
	/* clang-format on */
	{
		int n;

		hst_SplitFormatPrefix(token_text, buf, &n, &p);
		n = atoi(token_text + n);
		io_FormatTextBuffer(
			(void*) text_out,
			(int) buf,
			gm_AmountToUnits((((float) n * 0.01f) * (float) v), gm_ActiveTownIndex),
			gm_ActiveTownIndex
		);
	}
	return 1;
}
