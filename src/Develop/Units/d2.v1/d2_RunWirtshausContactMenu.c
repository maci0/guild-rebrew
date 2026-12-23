/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
#pragma pack(push, 2)

typedef struct Msg5a2db0 {
	int pad0;
	unsigned char type;
	char pad5[3];
	int seed;
	int id;
	char pad10[0x28 - 0x10];
	pos14_7f4c00 pos;
	unsigned char flag;
	char pad37[0x58 - 0x37];
	unsigned char mode;
	char pad59[3];
	int target;
	int from;
	char pad64[0xf8 - 0x64];
} Msg5a2db0;
#pragma pack(pop)

/* clang-format off */
#include <string.h>
/* clang-format on */

#include "Develop/Units/vfs/txt_text_ids.h"
extern char* sv_ClickedObjekt;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
/* clang-format on */
extern char io_LastKeyScancode;
extern pos14_7f4c00 gm_GameTime;

int main_RunFrameLoop(void*, int);
char* RegisterStatusText(char* name, char* path, int arg);
void d2_ShowWirtshausDialog(char* e);
void cm_SendCopyEntityData(Msg5a2db0* m);

#pragma optimize("y", off)

/* Runs one contact/office tick per pumped message, resolving the three
 * office markers and dispatching on the active contact. */
/* ADDRESS: GOLDTL 0x005a2db0 */
/* ADDRESS: GOLDDETL 0x00587c30 */
/* ADDRESS: GOLDDE 0x00599af0 */
/* ADDRESS: GOLD 0x00599bd0 */
void d2_RunWirtshausContactMenu(char* target, char* actor)
{
	Msg5a2db0 m;
	char* p1;
	char* p2;
	char* p3;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunWirtshausContactMenu, 0x67fff)) {
		d2_OpenContactEinkaufPanel(target);
		p1 = RegisterStatusText("contact_WUERFELSPIEL", txt_TextEntries[6259], 0x16);
		p2 = RegisterStatusText("contact_STAMMTISCH", txt_TextEntries[6283], 0x16);
		p3 = RegisterStatusText("ob_DUNKLE_ECKE", txt_TextEntries[6315], 0x16);
		if (sv_ClickedObjekt) {
			if (sv_ClickedObjekt == p1) {
				d2_ShowWirtshausDialog(target);
			}
			else if (sv_ClickedObjekt == p2) {
				d2_OpenStammtischDialog(target, actor);
			}
			else if (sv_ClickedObjekt == p3) {
				d2_OpenDunkleEcke(target, actor);
			}
		}
		if (main_DebugHotkeysEnabled) {
			if (io_LastKeyScancode == 0x12) {
				{
					void* fill_dst;
					int fill_len;
					fill_dst = &m;
					fill_len = sizeof(m);
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (fill_dst);
						int fill_len_ = (int) (fill_len);

						while (fill_len_-- > 0) {
							*fill_dst_++ = 0;
						}
					}
#else
					/* Block fill: zero (or, for the value variant, fill with
					 * the low byte of eax) the ebx bytes at edi: bytewise up
					 * to a 4-byte boundary, then dwords, then the tail.
					 * Inputs: edi destination, ebx byte count. Clobbers eax,
					 * ebx, ecx and edi; the compiler saves the ebx and edi it
					 * sees used. Asm because the original likely used an
					 * inline asm fill macro, and no MSVC 6 memset spelling
					 * emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
						mov edi, fill_dst    ; edi = destination
						mov ebx, fill_len    ; ebx = byte count
						xor eax, eax         ; fill value 0
						lea ecx, [edi+edi*2] ; ecx = 3 * destination
						and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
						sub ebx, ecx         ; bytes left after the head
						jle short fill_done  ; too short for the aligned path: do it all bytewise
						rep stosb            ; fill one byte at a time
						mov ecx, ebx         ; ecx = bytes after the head
						and ebx, 3           ; ebx = tail bytes
						shr ecx, 2           ; ecx = whole dwords
						rep stosd            ; fill four bytes at a time
					fill_done:
						add ecx, ebx         ; ecx = remaining bytes
						rep stosb            ; fill one byte at a time
					}
					/* clang-format on */
#endif
				}
				m.type = 0x74;
				m.seed = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
				m.id = -1;
				m.pos = *&gm_GameTime;
				m.flag = 2;
				m.target = *(int*) (target + 1);
				m.from = *(int*) (actor + 2);
				cm_SendCopyEntityData(&m);
			}
			else if (io_LastKeyScancode == 0x17) {
				d2_OpenDunkleEcke(target, actor);
			}
		}
	}
}
