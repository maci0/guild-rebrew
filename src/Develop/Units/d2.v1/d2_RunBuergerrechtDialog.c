/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */

/* SIZE 0xe */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"


#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
/* clang-format on */
typedef struct {
	char b[0x2f4];
} Row5a92;
/* SIZE 0x2f4 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

extern pos14_7f4c00 gm_GameTime;
extern trade_868080 gm_CityDisplayNames[];
extern char str_Locations_Rathaus_Buergerrecht[];
/* clang-format off */
extern unsigned char gm_PlayerCount;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

/* d2_DialogButtonAction of the confirm button. */
#if defined(REBREW_GOLD)
#define DIALOG_BUTTON_OK 0
#else
#define DIALOG_BUTTON_OK 2
#endif

int gm_AccumulateTyped2(ENTITY_RECORD*);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int, int);
void io_FormatTextBuffer(char*, int, ...);
void d2_ShowModalMessageBox(char*, int);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int gm_CheckEntityStock(ENTITY_RECORD*, int, unsigned char);
unsigned short gm_RandomMod(int);
void gm_AddTime(pos14_7f4c00*, int, int, int);
void cm_SendCopyEntityData(char*);
void cm_RequestTransferCurrencyNoKill(int, int, int, int);
void cm_RequestChangeBits(int, int, int, int, int);
void d2_DispatchTutorialInput(int, int, int, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x0058ddd0 */
/* ADDRESS: GOLD 0x0059ff90 */
/* ADDRESS: GOLDDE 0x0059fe40 */
void d2_RunBuergerrechtDialog(char* p)
{
	ENTITY_RECORD* ent;
	OBJECT_INSTANCE* q;
	int h;
	int ok;
	int n;
	int i;
	pos14_7f4c00 st;

	ent = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]);
	n = gm_AccumulateTyped2(ent);
	q = gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x115);
	ok = 0;
	if (n < 0x3e80) {
		char text[0x100];

		io_FormatTextBuffer(text, 0x1a00);
		d2_ShowModalMessageBox(text, ok);
		d3_EndCameraAndUiMode();
		return;
	}
	h = d2_LoadForm(0, 0, str_Locations_Rathaus_Buergerrecht);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x19fe), ent->entity_index, 0x3e80, &((Row5a92*) gm_CityDisplayNames)[gm_ActiveTownIndex]);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_DialogButtonAction == DIALOG_BUTTON_OK &&
				gm_CheckEntityStock(ent, 0x3e80, gm_ActiveTownIndex) != 0) {
				char msg[0xf8];
				char text[0x200];

				n = 0;
				{
					char* fdest;
					int flen;

					flen = sizeof(msg);
					fdest = msg;
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (fdest);
						int fill_len_ = (int) (flen);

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
				}
				((HE_MESSAGE_HEADER*) msg)->f_8.s32 = ent->entity_id;
				msg[4] = 0x69;
				((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
				msg[0x36] = 9;
				*(pos14_7f4c00*) (msg + 0x28) = (*&gm_GameTime);
				if (d2_IsTutorialInactive() == 0) {
					gm_AddTime((pos14_7f4c00*) (msg + 0x28), 0, 5, 0);
				}
				else {
					gm_AddTime((pos14_7f4c00*) (msg + 0x28), gm_RandomMod(3) + 1, 0, 0);
				}
				st = *(pos14_7f4c00*) (msg + 0x28);
				msg[0x58] = 2;
				*(int*) (msg + 0x5c) = ent->entity_id;
				cm_SendCopyEntityData(msg);
				for (i = 0; i < 768 && n < gm_PlayerCount; i++) {
					if ((((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type == 6 ||
						 ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type == 7) &&
						((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]) != ent) {
						{
							char* fdest;
							int flen;

							flen = sizeof(msg);
							fdest = msg;
#ifdef NOASM
							{
								char* fill_dst_ = (char*) (fdest);
								int fill_len_ = (int) (flen);

								while (fill_len_-- > 0) {
									*fill_dst_++ = 0;
								}
							}
#else
							/* Block fill: zero (or, for the value variant,
							 * fill with the low byte of eax) the ebx bytes at
							 * edi: bytewise up to a 4-byte boundary, then
							 * dwords, then the tail. Inputs: edi destination,
							 * ebx byte count. Clobbers eax, ebx, ecx and edi;
							 * the compiler saves the ebx and edi it sees used.
							 * Asm because the original likely used an inline
							 * asm fill macro, and no MSVC 6 memset spelling
							 * emits this sequence (docs/handwritten-asm.md). */
							/* clang-format off */
							__asm {
								mov edi, fdest       ; edi = destination
								mov ebx, flen        ; ebx = byte count
								xor eax, eax         ; fill value 0
								lea ecx, [edi+edi*2] ; ecx = 3 * destination
								and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
								sub ebx, ecx         ; bytes left after the head
								jle short L2         ; too short for the aligned path: do it all bytewise
								rep stosb            ; fill one byte at a time
								mov ecx, ebx         ; ecx = bytes after the head
								and ebx, 3           ; ebx = tail bytes
								shr ecx, 2           ; ecx = whole dwords
								rep stosd            ; fill four bytes at a time
							L2:
								add ecx, ebx         ; ecx = remaining bytes
								rep stosb            ; fill one byte at a time
							}
							/* clang-format on */
#endif
						}
						((HE_MESSAGE_HEADER*) msg)->f_8.s32 = ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_id;
						msg[4] = 0x69;
						((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
						msg[0x36] = 9;
						*(pos14_7f4c00*) (msg + 0x28) = st;
						msg[0x58] = 2;
						*(int*) (msg + 0x5c) = ent->entity_id;
						cm_SendCopyEntityData(msg);
						n++;
					}
				}
				cm_RequestTransferCurrencyNoKill(q->entity_id.s32, ent->entity_id, 0, 0x3e80);
				cm_RequestChangeBits(ent->entity_id, 0x1c8, 4, 0, 0x4000);
				io_FormatTextBuffer(text, 0x19ff);
				d2_DispatchTutorialInput(0x2e, 0, 0, 0);
				ok = 1;
				d2_ShowModalMessageBox(text, 0);
			}
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(d2_RunBuergerrechtDialog, 0x677c7) != 0);
	d2_DestroyForm(h);
	d3_EndCameraAndUiMode();
	if (ok) {
		d2_DispatchTutorialInput(0x2e, 0, 1, 0);
	}
}
