#if !defined(REBREW_GOLD)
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
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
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
	{
		char* p;
		int len;

		len = sizeof(text);
		p = text;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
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
#ifdef NOASM
				{
					char* fill_dst_ = (char*) (p);
					int fill_len_ = (int) (len);

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill: zero (or, for the value variant, fill with the
				 * low byte of eax) the ebx bytes at edi: bytewise up to a
				 * 4-byte boundary, then dwords, then the tail. Inputs: edi
				 * destination, ebx byte count. Clobbers eax, ebx, ecx and edi;
				 * the compiler saves the ebx and edi it sees used. Asm because
				 * the original likely used an inline asm fill macro, and no
				 * MSVC 6 memset spelling emits this sequence
				 * (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, p           ; edi = destination
					mov ebx, len         ; ebx = byte count
					xor eax, eax         ; fill value 0
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L3         ; too short for the aligned path: do it all bytewise
					rep stosb            ; fill one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep stosd            ; fill four bytes at a time
				L3:
					add ecx, ebx         ; ecx = remaining bytes
					rep stosb            ; fill one byte at a time
				}
				/* clang-format on */
#endif
			}
			{
				char* p;
				int len;

				len = sizeof(name);
				p = name;
				/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
				{
					char* fill_dst_ = (char*) (p);
					int fill_len_ = (int) (len);

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill: zero (or, for the value variant, fill with the
				 * low byte of eax) the ebx bytes at edi: bytewise up to a
				 * 4-byte boundary, then dwords, then the tail. Inputs: edi
				 * destination, ebx byte count. Clobbers eax, ebx, ecx and edi;
				 * the compiler saves the ebx and edi it sees used. Asm because
				 * the original likely used an inline asm fill macro, and no
				 * MSVC 6 memset spelling emits this sequence
				 * (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, p           ; edi = destination
					mov ebx, len         ; ebx = byte count
					xor eax, eax         ; fill value 0
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L4         ; too short for the aligned path: do it all bytewise
					rep stosb            ; fill one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep stosd            ; fill four bytes at a time
				L4:
					add ecx, ebx         ; ecx = remaining bytes
					rep stosb            ; fill one byte at a time
				}
				/* clang-format on */
#endif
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
#else
#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include <string.h>

int hst_ReadNextChronicleEntry(int, char*, int);
int d2_CreateScrollPerga(void);
void d2_SetOverlayAnimation(int, int);
int d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_AddWindowScrollButtons(int, int, int, int, int);
void d2_UpdateScrollPerga(void);
int main_RunFrameLoop(int, unsigned int);
void d2_DestroyScrollPerga(void);

/* Corresponding TL routine is d2_ShowHistoryScrollDialog. */
/* ADDRESS: GOLD 0x004b36d0 */
void d2_ShowHistoryScrollDialog(int arg)
{
	int h;
	int w;
	int* q;
	char name[0x100], text[0x1fb8];

	{
		char* p;
		int len;

		len = sizeof(name);
		p = name;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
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
	{
		char* p;
		int len;

		len = sizeof(text);
		p = text;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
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
	if (hst_ReadNextChronicleEntry((int) name, text, arg) == 1) {
		h = d2_CreateScrollPerga();
		d2_SetOverlayAnimation(0, 0);
		d2_SetForm(h, 1);
		w = d2_CurrentWindowId;
		d2_SetForm(h, 2);
		io_AppendText((char*) 0x10b0);
		d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
		q = (int*) (0xf8f384 + w * 0x3c4);
		*q = 0x18;
		d2_SetForm(h, 1);
		io_AppendText((char*) 0x601f5c, text);
		d2_SetForm(h, 3);
		io_AppendText((char*) 0x601f50, name);
		d2_DialogButtonAction = -1;
		do {
			d2_UpdateScrollPerga();
			if (d2_DialogButtonAction == 0) {
				{
					char* p;
					int len;

					len = sizeof(text);
					p = text;
					/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (p);
						int fill_len_ = (int) (len);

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
						mov ebx, len         ; ebx = byte count
						xor eax, eax         ; fill value 0
						lea ecx, [edi+edi*2] ; ecx = 3 * destination
						and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
						sub ebx, ecx         ; bytes left after the head
						jle short L3         ; too short for the aligned path: do it all bytewise
						rep stosb            ; fill one byte at a time
						mov ecx, ebx         ; ecx = bytes after the head
						and ebx, 3           ; ebx = tail bytes
						shr ecx, 2           ; ecx = whole dwords
						rep stosd            ; fill four bytes at a time
					L3:
						add ecx, ebx         ; ecx = remaining bytes
						rep stosb            ; fill one byte at a time
					}
					/* clang-format on */
#endif
				}
				{
					char* p;
					int len;

					len = sizeof(name);
					p = name;
					/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (p);
						int fill_len_ = (int) (len);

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
						mov ebx, len         ; ebx = byte count
						xor eax, eax         ; fill value 0
						lea ecx, [edi+edi*2] ; ecx = 3 * destination
						and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
						sub ebx, ecx         ; bytes left after the head
						jle short L4         ; too short for the aligned path: do it all bytewise
						rep stosb            ; fill one byte at a time
						mov ecx, ebx         ; ecx = bytes after the head
						and ebx, 3           ; ebx = tail bytes
						shr ecx, 2           ; ecx = whole dwords
						rep stosd            ; fill four bytes at a time
					L4:
						add ecx, ebx         ; ecx = remaining bytes
						rep stosb            ; fill one byte at a time
					}
					/* clang-format on */
#endif
				}
				if (hst_ReadNextChronicleEntry((int) name, text, arg) != 1) {
					d2_DialogCloseRequested = 1;
				}
				else {
					d2_SetForm(h, 2);
					io_AppendText((char*) 0x10b0);
					d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
					*q = 0x18;
					d2_SetForm(h, 1);
					io_AppendText((char*) 0x601f5c, text);
					{
						extern char* d2_CurrentWindow;
						*(int*) (d2_CurrentWindow + 0x248) = 0;
						*(unsigned char*) (d2_CurrentWindow + 0x260) = 2;
					}
					d2_SetForm(h, 3);
					io_AppendText((char*) 0x601f50, name);
				}
			}
		} while (main_RunFrameLoop((int) d2_ShowHistoryScrollDialog, 0x66087) != 0);
		d2_DestroyScrollPerga();
	}
}
#endif
#endif
