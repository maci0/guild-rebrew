/* clang-format off */
#include "Develop/Units/d2.v1/d2_win.h"
/* clang-format on */

/* SIZE 0x3cc */

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern Win_1015f40 d2_Windows[0x60];
extern char* d2_CurrentWindow;
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

int hst_ReadNextChronicleEntry(char* name, char* text, int arg);
void d2_SetOverlayAnimation(int, int);
int d2_SetForm(int k, int i);
int io_AppendText(char*, ...);
int main_RunFrameLoop(void*, int);

/* ADDRESS: GOLDTL 0x004b3810 */
/* ADDRESS: GOLDDETL 0x004a1b30 */
void d2_ShowHistoryScrollDialog(int arg)
{
	char text[0x1fb8];
	char name[0x100];
	int h;
	int w;

	{
		char* p;
		int len;

		len = sizeof(name);
		p = name;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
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
	}
	{
		char* p;
		int len;

		len = sizeof(text);
		p = text;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
		/* clang-format off */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L2
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L2:
			add ecx, ebx
			rep stosb
		}
		/* clang-format on */
	}
	if (hst_ReadNextChronicleEntry(name, text, arg) != 1) {
		return;
	}
	h = d2_CreateScrollPerga();
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(h, 1);
	w = d2_CurrentWindowId;
	d2_SetForm(h, 2);
	io_AppendText((char*) (0x10b0));
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
	*(int*) &((D2_WIN*) d2_Windows)[w].pad3c[0x238] = 0x18;
	d2_SetForm(h, 1);
	io_AppendText((char*) ((int) "$C%s"), text);
	d2_SetForm(h, 3);
	io_AppendText((char*) ((int) "$C$Z$[%s$]"), name);
	d2_DialogButtonAction = -1;
	do {
		d2_UpdateScrollPerga();
		if (d2_DialogButtonAction == 2) {
			{
				char* p;
				int len;

				len = sizeof(text);
				p = text;
				/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
				/* clang-format off */
				__asm {
					mov edi, p
					mov ebx, len
					xor eax, eax
					lea ecx, [edi+edi*2]
					and ecx, 3
					sub ebx, ecx
					jle short L3
					rep stosb
					mov ecx, ebx
					and ebx, 3
					shr ecx, 2
					rep stosd
				L3:
					add ecx, ebx
					rep stosb
				}
				/* clang-format on */
			}
			{
				char* p;
				int len;

				len = sizeof(name);
				p = name;
				/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
				/* clang-format off */
				__asm {
					mov edi, p
					mov ebx, len
					xor eax, eax
					lea ecx, [edi+edi*2]
					and ecx, 3
					sub ebx, ecx
					jle short L4
					rep stosb
					mov ecx, ebx
					and ebx, 3
					shr ecx, 2
					rep stosd
				L4:
					add ecx, ebx
					rep stosb
				}
				/* clang-format on */
			}
			if (hst_ReadNextChronicleEntry(name, text, arg) != 1) {
				d2_DialogCloseRequested = 1;
			}
			else {
				d2_SetForm(h, 2);
				io_AppendText((char*) (0x10b0));
				d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
				*(int*) &((D2_WIN*) d2_Windows)[w].pad3c[0x238] = 0x18;
				d2_SetForm(h, 1);
				io_AppendText((char*) ((int) "$C%s"), text);
				*(int*) &((D2_WIN*) d2_CurrentWindow)->pad3c[0x21c] = 0;
				((D2_WIN*) d2_CurrentWindow)->pad3c[0x234] = 2;
				d2_SetForm(h, 3);
				io_AppendText((char*) ((int) "$C$Z$[%s$]"), name);
			}
		}
	} while (main_RunFrameLoop(d2_ShowHistoryScrollDialog, 0x66087) != 0);
	d2_DestroyScrollPerga();
}
