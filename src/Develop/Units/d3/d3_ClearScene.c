/* clang-format off */
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
extern char d3_SceneRootSentinel[];
extern char* d3_SceneRootSentinelTail;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
void d3_DisposeObject(void*);
void d3_DestroyEffect(void*);
void d3_DestroyFloor(void*);
void d3_DestroySky(void*);
void d3_InitSceneCameras(void);

/* ADDRESS: GOLD 0x004473f0 */
void d3_ClearScene(void)
{
	unsigned int* p;
	char* copyDst;
	int copyCount;
	int offset;

	while (*(void**) 0xfc52f0 != (void*) d3_SceneRootSentinel) {
		d3_DisposeObject(*(void**) 0xfc52f0);
	}
	while (*(void**) 0xfb98f4 != (void*) 0xfb9280) {
		d3_DestroyEffect(*(void**) 0xfb98f4);
	}
	if (d3_CurrentFloor != 0) {
		d3_DestroyFloor((void*) d3_CurrentFloor);
		d3_CurrentFloor = 0;
	}
	if (*(void**) 0x633dd4 != 0) {
		d3_DestroySky(*(void**) 0x633dd4);
		*(void**) 0x633dd4 = 0;
	}
	if (*(void**) (d3_ActiveScene + 0x3c8) != 0) {
		m_FreeTracked(*(void**) (d3_ActiveScene + 0x3c8));
		*(void**) (d3_ActiveScene + 0x3c8) = 0;
	}
	*(void**) 0xfc52f0 = d3_SceneRootSentinel;
	d3_SceneRootSentinelTail = (char*) 0xfc5100;
	*(int*) 0x633b1c = 0;
	*(int*) 0x633b20 = 0;
	*(int*) 0x633b24 = 0;
	*(float*) 0x5fcc74 = 200.0f;
	*(float*) 0x5fcc78 = 200.0f;
	*(float*) 0x5fcc7c = 200.0f;
	*(float*) 0x5fcc80 = 200.0f;
	for (p = (unsigned int*) 0xfba968; (int) p < 0xfba9b0; p += 3) {
		p[-2] = 0;
		p[0] = 0;
		p[-1] = 0;
	}
	copyCount = 0x48;
	for (p = (unsigned int*) 0xfba9c4; (int) p < 0xfbac64; p += 0x18) {
		p[-1] = *(unsigned int*) 0x5fcc78;
		p[0] = *(unsigned int*) 0x5fcc7c;
		p[1] = *(unsigned int*) 0x5fcc80;
		p[2] = *(unsigned int*) 0x633b1c;
		p[3] = *(unsigned int*) 0x633b20;
		p[4] = *(unsigned int*) 0x633b24;
		copyDst = (char*) (p + 5);
		/* clang-format off */
		__asm {
			mov edi, copyDst
			mov esi, 0xfba960
			mov ebx, copyCount
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short ResetCopyTail
			rep movsb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep movsd
		ResetCopyTail:
			add ecx, ebx
			rep movsb
		}
		/* clang-format on */
	}
	*(int*) 0x6338c4 = 0;
	*(int*) 0x6338c0 = 0;
	*(int*) 0x6338bc = 0;
	*(int*) 0x6338b8 = 0;
	d3_InitSceneCameras();
	offset = d3_CurrentContextIndex * 0x3e0;
	*(int*) 0x63349c = 0;
	*(int*) 0x5fb5c0 = 4;
	*(int*) 0x5fb5c4 = 0xf;
	*(int*) (offset + 0xfd7c24) = 0;
	*(int*) (offset + 0xfd7c20) = 0;
	*(char*) (offset + 0xfd7f75) = 0;
	*(char*) (offset + 0xfd7f74) = 0;
	*(char*) (offset + 0xfd7ba0) = 0;
}
