/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern Rec24_99f5a0 gm_DisasterState;

void cm_SendRandomEventState(void* msg);

extern pos14_7f4c00 gm_GameTime;

/* ADDRESS: GOLDTL 0x004fb650 */
/* ADDRESS: GOLDDETL 0x004e7360 */
void gm_InitDisasterState(int enabled, int scaleA, int scaleB, int duration)
{
	int buf[10];

	{
		int len;
		char* p;

		len = 0x24;
		p = (char*) buf;
		/* block-copy prelude, see archived docs/codegen-walls.md section 6b */
		/* clang-format off */
		__asm {
			mov edi, p
			mov esi, offset gm_DisasterState
			mov ebx, len
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L1
			rep movsb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep movsd
		L1:
			add ecx, ebx
			rep movsb
		}
		/* clang-format on */
	}
	buf[9] = 0x696e6974;
	buf[0] = enabled;
	buf[1] = 0;
	buf[2] = (*(int*) &gm_GameTime);
	buf[3] = scaleA;
	buf[4] = scaleB;
	buf[5] = 0;
	buf[6] = duration;
	buf[7] = 0;
	buf[8] = 0;
	cm_SendRandomEventState(buf);
}

/* ADDRESS: GOLDTL 0x004fb6e0 */
void gm_EnableDisasterState(void)
{
	int buf[10];

	{
		int len;
		char* p;

		len = 0x24;
		p = (char*) buf;
		/* block-copy prelude, see archived docs/codegen-walls.md section 6b */
		/* clang-format off */
		__asm {
			mov edi, p
			mov esi, offset gm_DisasterState
			mov ebx, len
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L1
			rep movsb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep movsd
		L1:
			add ecx, ebx
			rep movsb
		}
		/* clang-format on */
	}
	buf[0] = 1;
	buf[9] = 0x656e626c;
	cm_SendRandomEventState(buf);
}

/* ADDRESS: GOLDTL 0x004fb740 */
void gm_DisableDisasterState(void)
{
	int buf[10];

	{
		int len;
		char* p;

		len = 0x24;
		p = (char*) buf;
		/* block-copy prelude, see archived docs/codegen-walls.md section 6b */
		/* clang-format off */
		__asm {
			mov edi, p
			mov esi, offset gm_DisasterState
			mov ebx, len
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L1
			rep movsb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep movsd
		L1:
			add ecx, ebx
			rep movsb
		}
		/* clang-format on */
	}
	buf[0] = 0;
	buf[9] = 0x6473626c;
	cm_SendRandomEventState(buf);
}

/* ADDRESS: GOLDTL 0x004fbc90 */
/* ADDRESS: GOLDDETL 0x004e78e0 */
int gm_DispatchDisasterCommand(unsigned int* msg)
{
	int len;

	switch (msg[9]) {
	case 0x656e626c:
		gm_DisasterState.head = 1;
		break;
	case 0x6473626c:
		gm_DisasterState.head = 0;
		break;
	case 0x696e6974:
	case 0x73657420:
		len = 0x24;
		/* block-copy prelude, see archived docs/codegen-walls.md section 6b */
		/* clang-format off */
		__asm {
			mov edi, offset gm_DisasterState
			mov esi, msg
			mov ebx, len
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L1
			rep movsb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep movsd
		L1:
			add ecx, ebx
			rep movsb
		}
		/* clang-format on */
		break;
	default:
		return 0;
	}
	return 1;
}
