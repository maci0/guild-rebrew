/* Draws a 16-bit sprite scaled by 8.8 fixed-point steps xStep and yStep onto
 * a 16-bit surface at (x, y). transparent != 0 skips zero pixels. The
 * compiler computes the frame values; the two row loops are inline assembly
 * blocks in the original (docs/handwritten-asm.md): `cmp ax, 0`, the
 * integer part read from ch/bh, `shl eax, 1` and `mul` on a frame slot are
 * not MSVC 6 /O2 output. NOASM builds a C version of the loops. */
/* ADDRESS: GOLDTL 0x00478eb0 */
void d2_DrawScaledSprite16(int x, int y, char* surface, char* sprite, int xStep, int yStep, int transparent)
{
	char* src;
	char* srcBase;
	int byteStride;
	char* dest;
	int srcStep;
	char sprW;
	char sprH;
#ifdef NOASM
	unsigned int row;
	unsigned int col;
	short* out;
	short px;
#endif

	src = sprite + 0x32;
	dest = (char*) (*(int*) (surface + 0x1c) + (x + *(int*) (surface + 0x10) * y) * 2);
	srcBase = src;
	sprW = sprite[6];
	sprH = sprite[0xa];
	byteStride = *(int*) (surface + 0x10) * 2;
	srcStep = *(unsigned short*) (sprite + 6) * 2;
#ifdef NOASM
	row = 0;
	do {
		col = 0;
		out = (short*) dest;
		do {
			px = *(short*) (src + ((col >> 8) & 0xff) * 2);
			if (transparent == 0 || px != 0) {
				*out = px;
			}
			col += xStep;
			out++;
		} while ((char) (col >> 8) < sprW);
		dest += byteStride;
		row += yStep;
		src = srcBase + ((row >> 8) & 0xff) * srcStep;
	} while ((char) (row >> 8) < sprH);
#else
	if (transparent == 0) {
		/* Opaque copy. ebx = row position, ecx = column position (8.8),
		 * edi = output pixel. Writes every source pixel of the row. */
		/* clang-format off */
		__asm {
			xor ebx, ebx              ; row position = 0
		opaque_row:
			xor ecx, ecx              ; column position = 0
			mov edi, dest             ; first output pixel of the row
		opaque_col:
			mov esi, src              ; current source row
			xor eax, eax
			mov al, ch                ; integer column
			shl eax, 1                ; 2 bytes per pixel
			add esi, eax
			mov ax, word ptr [esi]    ; source pixel
			mov word ptr [edi], ax    ; store it
			add ecx, xStep            ; next column position
			add edi, 2                ; next output pixel
			cmp ch, sprW              ; integer column < sprite width
			jl opaque_col
			mov eax, dest
			add eax, byteStride       ; next surface row
			mov dest, eax
			add ebx, yStep            ; next row position
			mov esi, srcBase
			xor eax, eax
			mov al, bh                ; integer row
			mul srcStep               ; byte offset of that sprite row
			add esi, eax
			mov src, esi
			cmp bh, sprH              ; integer row < sprite height
			jl opaque_row
		}
		/* clang-format on */
		return;
	}
	/* Keyed copy: as above, but zero source pixels are not stored. */
	/* clang-format off */
	__asm {
		xor ebx, ebx              ; row position = 0
	keyed_row:
		xor ecx, ecx              ; column position = 0
		mov edi, dest             ; first output pixel of the row
	keyed_col:
		mov esi, src              ; current source row
		xor eax, eax
		mov al, ch                ; integer column
		shl eax, 1                ; 2 bytes per pixel
		add esi, eax
		mov ax, word ptr [esi]    ; source pixel
		cmp ax, 0                 ; zero is transparent
		je keyed_skip
		mov word ptr [edi], ax    ; store it
	keyed_skip:
		add ecx, xStep            ; next column position
		add edi, 2                ; next output pixel
		cmp ch, sprW              ; integer column < sprite width
		jl keyed_col
		mov eax, dest
		add eax, byteStride       ; next surface row
		mov dest, eax
		add ebx, yStep            ; next row position
		mov esi, srcBase
		xor eax, eax
		mov al, bh                ; integer row
		mul srcStep               ; byte offset of that sprite row
		add esi, eax
		mov src, esi
		cmp bh, sprH              ; integer row < sprite height
		jl keyed_row
	}
	/* clang-format on */
#endif
}
