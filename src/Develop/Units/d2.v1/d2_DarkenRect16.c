extern int d2_RenderSurfaceWidth;
extern int d2_DarkenRectWidth;

/* Halves every pixel of a rectangle on a 16-bit surface. The original
 * is one inline assembly block inside a compiler frame: it takes the
 * row width from edx rather than from its width argument and reads its
 * first odd pixel through an esi it never loads
 * (docs/handwritten-asm.md). NOASM builds a C version that uses the
 * width argument. */
/* ADDRESS: GOLD 0x0047d950 */
/* ADDRESS: GOLDDE 0x0047d960 */
void d2_DarkenRect16(unsigned int* dst, unsigned int width, int height)
{
#ifdef NOASM
	unsigned int* esi;
	unsigned int* edi;
	unsigned int cnt;
	unsigned int pitch;
	unsigned int diff;
	unsigned short tmp16;
	unsigned int tmp32;

	esi = dst;
	edi = dst;
	*(unsigned int*) &d2_DarkenRectWidth = width;
	do {
		cnt = *(unsigned int*) &d2_DarkenRectWidth;
		if ((cnt & 1) == 1) {
			tmp16 = *(unsigned short*) esi;
			tmp16 >>= 1;
			tmp16 &= 0x3def;
			*(unsigned short*) edi = tmp16;
			edi = (unsigned int*) ((char*) edi + 2);
			esi = (unsigned int*) ((char*) esi + 2);
		}
		cnt >>= 1;
		do {
			tmp32 = *edi;
			tmp32 >>= 1;
			tmp32 &= 0x3defbdef;
			*edi = tmp32;
			edi++;
			cnt--;
		} while (cnt != 0);
		pitch = *(unsigned int*) &d2_RenderSurfaceWidth;
		diff = (pitch << 1) - (*(unsigned int*) &d2_DarkenRectWidth << 1);
		edi = (unsigned int*) ((char*) edi + diff);
		height--;
	} while (height != 0);
#else
	/* Whole-body darken loop. The arguments are read from the frame before
	 * ebp is reused as a scratch register; every general register is
	 * saved and restored by hand on top of the compiler saves of ebx, esi
	 * and edi. Asm because the original was written this way: the hand
	 * register saves, ebp as a register, 16-bit adds of 32-bit values and
	 * bt have no C spelling that MSVC 6 compiles to these bytes. */
	/* clang-format off */
	__asm {
		push edi                                 ; hand save of every register used
		push esi
		push eax
		push ebx
		push edx
		push ecx
		push ebp
		mov dword ptr d2_DarkenRectWidth, edx    ; width comes in edx, not from the stack
		mov eax, dst                             ; eax = destination
		mov ecx, width                           ; ecx = width (overwritten below)
		mov ebx, height                          ; ebx = rows left
		mov edi, eax                             ; edi = destination pointer
		xor ecx, ecx
		xor edx, edx
	L022:
		mov ecx, dword ptr d2_DarkenRectWidth    ; ecx = pixels per row
		bt ecx, 0                                ; odd pixel count?
		jnc L042                                 ; even count: no single pixel
		mov dx, word ptr [esi]                   ; one pixel (esi is never loaded)
		shr dx, 1                                ; halve every channel
		and dx, 3defh                            ; drop the bits shifted across channels
		mov word ptr [edi], dx
		add edi, 2                               ; next destination pixel
		add esi, 2                               ; next source pixel
	L042:
		shr ecx, 1                               ; pixel pairs
	L044:
		mov edx, dword ptr [edi]                 ; two surface pixels
		shr edx, 1
		and edx, 3defbdefh                       ; drop the bits shifted across channels
		mov dword ptr [edi], edx
		add edi, 4                               ; next destination pair
		dec ecx
		jnz L044                                 ; more pixels
		mov ecx, dword ptr d2_DarkenRectWidth    ; ecx = pixels per row
		shl ecx, 1                               ; in bytes
		mov edx, dword ptr d2_RenderSurfaceWidth
		shl edx, 1                               ; surface pitch in bytes
		sub edx, ecx                             ; minus the row width
		add edi, edx
		dec ebx
		jnz L022                                 ; more rows
		pop ebp                                  ; restore the hand-saved registers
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
