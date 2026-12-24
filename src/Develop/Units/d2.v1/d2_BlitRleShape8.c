#ifdef REBREW_GOLD
#include <string.h>
extern int d2_RenderSurfaceWidth;
extern int d2_ClipTop;
extern short d2_LastDrawnShapeWidth;
extern short d2_LastDrawnShapeHeight;
extern int d2_ClipBottom;
extern int d2_RleSpriteDataOffset;
extern int d2_RleSpriteRows;

/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
 * destination boundary, then dwords, then the tail. Inputs: edi destination,
 * esi source, ebx byte count. Clobbers ebx, ecx, esi and edi; the compiler
 * saves the ebx, esi and edi it sees used. Asm because the original likely
 * used an inline asm copy macro, and no MSVC 6 memcpy spelling emits this
 * sequence (docs/handwritten-asm.md). */
/* ADDRESS: GOLD 0x0047d5f0 */
/* ADDRESS: GOLDDE 0x0047d600 */
void d2_BlitRleShape8(int x, int y, int dstBase, void* shape)
{
#ifdef NOASM
	int pitch;
	int clipTop;
	int over;
	unsigned int rows;
	char* src;
	char* dst;
	unsigned short* sdst;
	unsigned short* ssrc;
	int spans;
	unsigned int cnt;
	unsigned int words;
	int adj;
	int curY;
	int bottom;

	src = (char*) shape;
	curY = y;
	bottom = curY + ((unsigned short*) src)[5];
	if (bottom <= d2_ClipTop || curY >= d2_ClipBottom) {
		return;
	}
	pitch = d2_RenderSurfaceWidth;
	adj = pitch - ((unsigned short*) src)[3];
	d2_RleSpriteRows = ((unsigned short*) src)[5];
	clipTop = d2_ClipTop - curY;
	dst = (char*) dstBase + x;
	d2_RleSpriteDataOffset = 0x32;
	if (clipTop > 0) {
		d2_RleSpriteDataOffset = *(int*) (src + ((unsigned short*) src)[0x15] + clipTop * 4);
		d2_RleSpriteRows -= (unsigned int) clipTop;
		curY = d2_ClipTop;
	}
	bottom = curY + ((unsigned short*) src)[5];
	over = bottom - d2_ClipBottom;
	if (over > 0) {
		d2_RleSpriteRows -= (unsigned int) over;
	}
	dst += (unsigned int) d2_RenderSurfaceWidth * (unsigned int) curY;
	rows = d2_RleSpriteRows;
	if (rows == 0) {
		return;
	}
	d2_LastDrawnShapeWidth = ((unsigned short*) src)[3];
	d2_LastDrawnShapeHeight = ((unsigned short*) src)[5];
	src += d2_RleSpriteDataOffset;
	do {
		spans = *(int*) src;
		src += 4;
		do {
			dst += *(int*) src;
			cnt = *(unsigned int*) (src + 4);
			src += 8;
			if (cnt != 0) {
				if ((cnt & 1U) != 0) {
					*dst++ = *src;
					src++;
				}
				words = cnt >> 1;
				sdst = (unsigned short*) dst;
				ssrc = (unsigned short*) src;
				if (words != 0) {
					do {
						*sdst++ = *ssrc++;
					} while (--words != 0);
				}
				dst = (char*) sdst;
				src = (char*) ssrc;
			}
		} while (--spans != 0);
		dst += adj;
	} while (--rows != 0);
#else
	/* Whole-body blitter. The arguments are read from the frame before
	 * ebp is reused as a scratch register; every general register is
	 * saved and restored by hand on top of the compiler saves of ebx, esi
	 * and edi. Asm because the original was written this way: the hand
	 * register saves, ebp as a register, 16-bit adds of 32-bit values and
	 * bt have no C spelling that MSVC 6 compiles to these bytes. */
	/* clang-format off */
	__asm {
		push edi                                  ; hand save of every register used
		push esi
		push eax
		push ebx
		push edx
		push ecx
		push ebp
		mov eax, x                                ; eax = x
		mov edx, y                                ; edx = y
		mov ebx, dstBase                          ; ebx = surface base
		mov ecx, shape                            ; ecx = shape header
		mov edi, ebx                              ; edi = destination pointer
		mov esi, ecx                              ; esi = shape header
		mov ebx, edx
		add bx, word ptr [esi+0ah]                ; ebx = y + height (16-bit add)
		cmp ebx, dword ptr d2_ClipTop             ; shape ends above the clip window?
		jle L0f6                                  ; fully clipped
		cmp edx, dword ptr d2_ClipBottom          ; shape starts below the clip window?
		jge L0f6                                  ; fully clipped
		mov ebp, dword ptr d2_RenderSurfaceWidth  ; surface width in pixels
		sub bp, word ptr [ecx+6]                  ; minus shape width (16-bit)
		xor ebx, ebx
		mov bx, word ptr [esi+0ah]                ; ebx = shape height
		mov dword ptr d2_RleSpriteRows, ebx       ; rows to draw = height
		mov dword ptr d2_RleSpriteDataOffset, 32h ; first row data follows the 0x32-byte header
		add edi, eax                              ; destination += x offset
		mov ebx, edx
		mov ecx, dword ptr d2_ClipTop
		sub ecx, ebx                              ; ecx = rows clipped at the top
		cmp ecx, 0
		jle L087                                  ; empty span
		mov eax, esi
		add ax, word ptr [esi+02ah]               ; eax = row offset table (16-bit add)
		mov edx, dword ptr [eax + ecx*4]          ; offset of the first visible row
		mov dword ptr d2_RleSpriteDataOffset, edx
		sub dword ptr d2_RleSpriteRows, ecx       ; drop the rows clipped at the top
		mov ebx, dword ptr d2_ClipTop             ; first visible row = clip top
	L087:
		mov ecx, dword ptr d2_ClipBottom
		mov eax, ebx
		add ax, word ptr [esi+0ah]                ; y + height (16-bit add)
		sub eax, ecx                              ; eax = rows below the clip window
		jle L09d                                  ; no rows below the window
		sub dword ptr d2_RleSpriteRows, eax       ; drop them
	L09d:
		mov eax, dword ptr d2_RenderSurfaceWidth  ; surface pitch
		mul ebx                                   ; pitch * first visible row
		add edi, eax                              ; destination += x offset
		mov ebx, dword ptr d2_RleSpriteRows       ; ebx = rows left
		cmp ebx, 0
		jz L0f6                                   ; no rows left
		mov ax, word ptr [esi+6]
		mov word ptr d2_LastDrawnShapeWidth, ax   ; record the drawn shape width
		mov ax, word ptr [esi+0ah]
		mov word ptr d2_LastDrawnShapeHeight, ax  ; and height
		add esi, dword ptr d2_RleSpriteDataOffset ; esi = first visible row data
	L0cb:
		mov edx, dword ptr [esi]                  ; edx = spans in this row
		add esi, 4
	L0d0:
		add edi, dword ptr [esi]                  ; skip the transparent bytes before the span
		mov ecx, dword ptr [esi+4]                ; ecx = pixels in the span
		add esi, 8                                ; esi = span pixels
		cmp ecx, 0
		jz L0ee                                   ; empty span
		bt ecx, 0                                 ; odd pixel count?
		jnc L0e9                                  ; even count: no single pixel
		mov al, byte ptr [esi]                    ; copy one 8-bit pixel
		mov byte ptr [edi], al
		inc edi                                   ; next destination byte
		inc esi                                   ; next source byte
	L0e9:
		shr ecx, 1                                ; pixel pairs
		rep movsw                                 ; copy two pixels per word
	L0ee:
		dec edx
		jnz L0d0                                  ; more spans in this row
		add edi, ebp                              ; next surface row
		dec ebx
		jnz L0cb                                  ; more rows
	L0f6:
		pop ebp                                   ; restore the hand-saved registers
		pop ecx
		pop edx
		pop ebx
		pop eax
		pop esi
		pop edi
	}
	/* clang-format on */
#endif
}
#else
extern short d2_LastDrawnShapeHeight;
extern short d2_LastDrawnShapeWidth;
/* ADDRESS: GOLDTL 0x00477500 */
void d2_BlitRleShape8(void)
{
	d2_LastDrawnShapeWidth = 0;
	d2_LastDrawnShapeHeight = 0;
}
#endif
