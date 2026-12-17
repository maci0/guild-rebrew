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
int ai_DispatchDunkleEcke(char* actor, char* target, char* secondary)
{
	MsgF8 m;
	int flen;
	MsgF8* fdest;

	flen = sizeof(m);
	fdest = &m;
	/* clang-format off */
	__asm {
		mov edi, fdest
		mov ebx, flen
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
