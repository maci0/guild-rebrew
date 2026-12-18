/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

typedef struct {
	int a;
	int size;
	int c;
	int d;
	int kind;
	int pad[14];
	int id;
} Req;
/* SIZE 0x50 */

extern int sv_ClickedObjekt;
extern int g_14aaf18;
extern int g_14aaf38;
extern int g_14ad2c0;
extern int g_14ab04c;
extern __int64 gm_TargetPersonTypeMask;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char s_6aa714[];
extern char s_6aa700[];
extern char s_6aa6e4[];
extern char s_6aa6d0[];

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
void io_FormatTextBuffer(char*, int, ...);
void d2_RunCityScrollMapDialog(int, Req*, char*, void*, int);
int d2_OpenTargetPicker(Req*, char*, int, void*);
void d2_RunTalenteDialog(int, int, int);
void d2_OpenPaymentTargetPicker(int);
void d2_RunSabotageDialog(void);

/* The first request's zero-fill is the original's hand-written block-fill
 * prelude; recorded C memset probes did not emit it (archived docs/codegen-walls.md
 * section 6b). */
/* ADDRESS: GOLDDETL 0x00584540 */
void d2_RunSabotageActionsHud(int entity, int mode)
{
	int a;
	int b;
	int c;
	int d;

	d2_ClearStatusTextSlots();
	if (main_RunFrameLoop((void*) d2_RunSabotageActionsHud, 0x67fff) != 0) {
		do {
			a = RegisterStatusText(s_6aa714, g_14aaf18, 0x17);
			b = RegisterStatusText(s_6aa700, g_14aaf38, 0xd);
			c = RegisterStatusText(s_6aa6e4, g_14ad2c0, 0xc);
			d = RegisterStatusText(s_6aa6d0, g_14ab04c, 0x10);
			if (sv_ClickedObjekt != 0) {
				if (sv_ClickedObjekt == a) {
					Req req;
					char text[0x80];
					int n;
					Req* p;

					n = 0x50;
					p = &req;
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (p);
						int fill_len_ = (int) (n);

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
						mov edi, p           ; edi = destination
						mov ebx, n           ; ebx = byte count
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
					req.a = 1;
					req.size = -1;
					req.kind = 6;
					req.c = 0xe07c43b4;
					req.d = 3;
					req.id = 0x727;
					io_FormatTextBuffer(text, 0x16ff);
					d2_RunCityScrollMapDialog(1, &req, text, (void*) d2_RunSabotageDialog, 0);
				}
				else if (sv_ClickedObjekt == b) {
					Req req;
					char text[0x40];

					memset(&req, 0, sizeof(req));
					req.size = 0x400;
					req.kind = 6;
					req.c = (*(int*) &gm_TargetPersonTypeMask);
					req.d = gm_TargetPersonFilter;
					req.id = 0x727;
					io_FormatTextBuffer(text, 0x1707);
					d2_OpenTargetPicker(&req, text, 0, (void*) d2_RunBeatupDialog);
					d3_EndCameraAndUiMode();
				}
				else if (sv_ClickedObjekt == c) {
					d2_RunTalenteDialog(entity, mode, 2);
				}
				else if (sv_ClickedObjekt == d) {
					d2_OpenPaymentTargetPicker(entity);
				}
			}
		} while (main_RunFrameLoop((void*) d2_RunSabotageActionsHud, 0x67fff) != 0);
	}
}
