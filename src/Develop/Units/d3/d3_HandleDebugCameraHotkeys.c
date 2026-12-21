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
	int redraw;

	if (io_LastKeyScancode != d3_DebugHotkeyLastScancode) {
		count = 8;
		dst = flags;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (dst);
			const char* copy_src_ = (const char*) (&d3_RenderQualityFlags);
			int copy_len_ = (int) (count);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
			mov edi, dst                          ; edi = destination
			mov esi, offset d3_RenderQualityFlags ; esi = source
			mov ebx, count                        ; ebx = byte count
			lea ecx, [edi+edi*2]                  ; ecx = 3 * destination
			and ecx, 3                            ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx                          ; bytes left after the head
			jle short L_copy_tail                 ; too short for the aligned path: do it all bytewise
			rep movsb                             ; copy one byte at a time
			mov ecx, ebx                          ; ecx = bytes after the head
			and ebx, 3                            ; ebx = tail bytes
			shr ecx, 2                            ; ecx = whole dwords
			rep movsd                             ; copy four bytes at a time
		L_copy_tail:
			add ecx, ebx                          ; ecx = remaining bytes
			rep movsb                             ; copy one byte at a time
		}
		/* clang-format on */
#endif
		d3_DebugHotkeyLastScancode = io_LastKeyScancode;
		redraw = 0;
		switch ((unsigned char) io_LastKeyScancode) {
		case 0x30:
			flags[0] ^= ((unsigned char) (~(flags[0] >> 1) << 1) ^ flags[0]) & 2;
			redraw = 1;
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
			redraw = 1;
			break;
		case 0x14:
			d3_NoTextures = !d3_NoTextures;
			break;
		case 0x15:
			d3_SetFogEnabled(!d3_WBufferEnabled);
			break;
		}
		if (redraw) {
			d3_InvalidateSceneRenderCache(0);
			d3_ResetRenderStates(flags);
		}
	}
	return 0;
}
