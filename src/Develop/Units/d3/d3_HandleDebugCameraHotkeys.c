/* clang-format off */
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
void d3_ClearAuxSlotState(void);
void d3_SetFogEnabled(char on);
char* d3_NextVisibleSceneNode(char* node);
void d3_TraverseSceneObjects(int list, char* p, int mask, void (*fn)(void));
void d3_InvalidateSceneRenderCache(unsigned char a);
extern unsigned char d3_RenderQualityFlags[8];
extern unsigned char d3_NoTextures;
extern char d3_DebugHotkeyLastScancode;

/* ADDRESS: GOLDTL 0x00448b10 */
char d3_HandleDebugCameraHotkeys(void)
{
	unsigned char flags[8];
	char* node;
	void* dst;
	int count;

	if (io_LastKeyScancode != d3_DebugHotkeyLastScancode) {
		count = 8;
		dst = flags;
		/* clang-format off */
		__asm {
			mov edi, dst
			mov esi, offset d3_RenderQualityFlags
			mov ebx, count
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L_copy_tail
			rep movsb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep movsd
		L_copy_tail:
			add ecx, ebx
			rep movsb
		}
		/* clang-format on */
		d3_DebugHotkeyLastScancode = io_LastKeyScancode;
		switch ((unsigned char) io_LastKeyScancode) {
		case 0x30:
			flags[0] ^= ((unsigned char) (~(flags[0] >> 1) << 1) ^ flags[0]) & 2;
			break;
		case 0x2e:
			node = d3_ActiveCamera;
			if (d3_DebugSelectedNode == (int) node) {
				for (node = d3_ObjectListHead; *(int*) (node + 0x218) != 4; node = d3_NextVisibleSceneNode(node)) {
					if (node == d3_SceneObjectSentinel) {
						return 0;
					}
				}
				if (node == d3_SceneObjectSentinel) {
					return 0;
				}
			}
			d3_DebugSelectedNode = (int) node;
			return 0;
		case 0x1f:
			if (flags[0] & 0x1c) {
				if (d3_ShadowRenderEnabled) {
					flags[0] &= 0xe3;
				}
				else {
					d3_ShadowRenderEnabled = 1;
				}
			}
			else {
				d3_ShadowRenderEnabled = 0;
				flags[0] = (flags[0] & 0xe7) | 4;
			}
			d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x1ff, d3_ClearAuxSlotState);
			break;
		case 0x14:
			d3_NoTextures = !d3_NoTextures;
			return 0;
		case 0x15:
			d3_SetFogEnabled(!d3_WBufferEnabled);
			return 0;
		default:
			return 0;
		}
		d3_InvalidateSceneRenderCache(0);
		d3_ResetRenderStates(flags);
	}
	return 0;
}
