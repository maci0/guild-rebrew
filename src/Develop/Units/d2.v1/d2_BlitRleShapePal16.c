#ifdef REBREW_GOLD
extern int d2_RenderSurfaceWidth;
extern int d2_ClipBottom;
extern int d2_ClipTop;
extern short d2_LastDrawnShapeHeight;
extern short d2_LastDrawnShapeWidth;
extern int d2_RleSpriteDataOffset;
extern int d2_RleSpriteRowSkip;
extern int d2_RleSpriteRows;
extern unsigned short* shp_ColorRemapTable16;
extern unsigned short* shp_PaletteLookup16;

/* Draws an 8-bit RLE shape on a 16-bit surface through the
 * shp_PaletteLookup16 palette, clipped to d2_ClipTop and d2_ClipBottom.
 * The original is one inline assembly block inside a compiler frame
 * (docs/handwritten-asm.md). NOASM builds a C version. */
/* A 6-byte `jz` to the next instruction. The MSVC 6 inline assembler shrinks
 * `jz LABEL` to 2 bytes but keeps `jz $+6` at full size. clang's inline
 * assembler parser (used only by clang-tidy) has no `$`, so it sees a nop. */
#ifdef __clang__
#define JZ_NEXT_LONG nop
#else
#define JZ_NEXT_LONG jz $ + 6
#endif

/* ADDRESS: GOLD 0x0047d700 */
/* ADDRESS: GOLDDE 0x0047d710 */
void d2_BlitRleShapePal16(int x, int y, int dstBase, void* shape)
{
#ifdef NOASM
	int pitch;
	unsigned int sh;
	int clipTop;
	int over;
	unsigned int rows;
	unsigned char* src;
	unsigned int* dst;
	int spans;
	unsigned int cnt;
	unsigned short* pal;

	sh = ((unsigned short*) shape)[5];
	if (y + (int) sh <= d2_ClipTop || y >= d2_ClipBottom) {
		return;
	}
	pitch = d2_RenderSurfaceWidth;
	d2_RleSpriteRowSkip = (pitch - ((short*) shape)[3]) << 1;
	d2_RleSpriteRows = sh;
	d2_RleSpriteDataOffset = 0x32;
	dst = (unsigned int*) (dstBase + (x << 1));
	clipTop = d2_ClipTop - y;
	if (clipTop > 0) {
		d2_RleSpriteDataOffset = *(int*) ((char*) shape + clipTop * 4 + *(int*) ((char*) shape + 0x2a));
		d2_RleSpriteRows -= clipTop;
		y = d2_ClipTop;
	}
	over = y + sh - d2_ClipBottom;
	if (over > 0) {
		d2_RleSpriteRows -= over;
	}
	rows = d2_RleSpriteRows;
	if (rows == 0) {
		return;
	}
	dst = (unsigned int*) ((char*) dst + d2_RenderSurfaceWidth * 2 * y);
	d2_LastDrawnShapeWidth = ((unsigned short*) shape)[3];
	d2_LastDrawnShapeHeight = sh;
	src = (unsigned char*) shape + d2_RleSpriteDataOffset;
	switch (((char*) shape)[0xd]) {
	case 1:
		pal = shp_ColorRemapTable16;
		while (rows != 0) {
			spans = *(int*) src;
			src += 4;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(unsigned int*) (src + 4);
				src += 8;
				if (cnt != 0) {
					for (; cnt != 0; cnt--) {
						*(unsigned short*) dst = pal[*(unsigned short*) dst];
						dst = (unsigned int*) ((char*) dst + 2);
					}
					src += (*(unsigned short*) (src - 4) << 1);
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + d2_RleSpriteRowSkip);
			rows--;
		}
		break;
	case 2:
		while (rows != 0) {
			spans = *(int*) src;
			src += 4;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(unsigned int*) (src + 4);
				src += 8;
				if (cnt != 0) {
					if (cnt & 1) {
						*(unsigned short*) dst = (*(unsigned short*) dst >> 1 & 0x3def);
						dst = (unsigned int*) ((char*) dst + 2);
					}
					cnt >>= 1;
					do {
						*dst = *dst >> 1 & 0x3defbdef;
						dst++;
					} while (--cnt != 0);
					src += (*(unsigned short*) (src - 4) << 1);
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + d2_RleSpriteRowSkip);
			rows--;
		}
		break;
	case 3:
		while (rows != 0) {
			spans = *(int*) src;
			src += 4;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(unsigned int*) (src + 4);
				src += 8;
				if (cnt != 0) {
					if (cnt & 1) {
						*(unsigned short*) dst = (*(unsigned short*) dst >> 1 & 0x3def) + *(unsigned short*) src;
						src += 2;
						dst = (unsigned int*) ((char*) dst + 2);
					}
					cnt >>= 1;
					do {
						*dst = (*dst >> 1 & 0x3defbdef) + *(unsigned int*) src;
						dst++;
						src += 4;
					} while (--cnt != 0);
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + d2_RleSpriteRowSkip);
			rows--;
		}
		break;
	default:
		while (d2_RleSpriteRows != 0) {
			spans = *(int*) src;
			src += 4;
			do {
				dst = (unsigned int*) ((char*) dst + (*(int*) src << 1));
				cnt = *(unsigned int*) (src + 4);
				src += 8;
				for (; cnt != 0; cnt--) {
					*(unsigned short*) dst = (shp_PaletteLookup16)[*src++];
					dst = (unsigned int*) ((char*) dst + 2);
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + d2_RleSpriteRowSkip);
			(d2_RleSpriteRows)--;
		}
		break;
	}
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
		shl eax, 1                                ; x in bytes (2 bytes per pixel)
		xor ecx, ecx
		mov ebx, edx
		mov cx, word ptr [esi+0ah]                ; ecx = shape height
		add ebx, ecx                              ; ebx = y + height
		cmp ebx, dword ptr d2_ClipTop             ; shape ends above the clip window?
		jle L23d                                  ; fully clipped
		cmp edx, dword ptr d2_ClipBottom          ; shape starts below the clip window?
		jge L23d                                  ; fully clipped
		mov ebp, dword ptr d2_RenderSurfaceWidth  ; surface width in pixels
		sub bp, word ptr [esi+6]                  ; minus shape width (16-bit)
		shl ebp, 1                                ; in bytes
		mov dword ptr d2_RleSpriteRowSkip, ebp    ; row skip after each drawn row
		xor ebx, ebx
		mov bx, word ptr [esi+0ah]                ; ebx = shape height
		mov dword ptr d2_RleSpriteRows, ebx       ; rows to draw = height
		mov dword ptr d2_RleSpriteDataOffset, 32h ; first row data follows the 0x32-byte header
		add edi, eax                              ; destination += x offset
		mov ebx, edx
		mov ecx, dword ptr d2_ClipTop
		sub ecx, ebx                              ; ecx = rows clipped at the top
		cmp ecx, 0
		jle L094                                  ; empty span
		mov eax, esi
		add eax, dword ptr [esi+02ah]             ; eax = row offset table
		mov edx, dword ptr [eax + ecx*4]          ; offset of the first visible row
		mov dword ptr d2_RleSpriteDataOffset, edx
		sub dword ptr d2_RleSpriteRows, ecx       ; drop the rows clipped at the top
		mov ebx, dword ptr d2_ClipTop             ; first visible row = clip top
	L094:
		mov ecx, dword ptr d2_ClipBottom
		mov eax, ebx
		add ax, word ptr [esi+0ah]                ; y + height (16-bit add)
		sub eax, ecx                              ; eax = rows below the clip window
		jle L0aa                                  ; no rows below the window
		sub dword ptr d2_RleSpriteRows, eax       ; drop them
	L0aa:
		mov eax, dword ptr d2_RenderSurfaceWidth  ; surface pitch
		shl eax, 1                                ; x in bytes (2 bytes per pixel)
		mul ebx                                   ; pitch * first visible row
		add edi, eax                              ; destination += x offset
		mov ebx, dword ptr d2_RleSpriteRows       ; ebx = rows left
		cmp ebx, 0
		jz L23d                                   ; no rows left
		mov ax, word ptr [esi+6]
		mov word ptr d2_LastDrawnShapeWidth, ax   ; record the drawn shape width
		mov ax, word ptr [esi+0ah]
		mov word ptr d2_LastDrawnShapeHeight, ax  ; and height
		mov al, byte ptr [esi+0dh]                ; al = draw mode byte of the header
		add esi, dword ptr d2_RleSpriteDataOffset ; esi = first visible row data
		cmp al, 0                                 ; mode dispatch
		JZ_NEXT_LONG                             ; mode 0: 6-byte jz to the next instruction (removed mode code)
	L0e9:
		cmp al, 1
		JZ_NEXT_LONG                             ; mode 1: 6-byte jz to the next instruction (removed mode code)
	L0f1:
		cmp al, 2
		jz L1e8                                   ; mode 2
		cmp al, 3
		JZ_NEXT_LONG                             ; mode 3: 6-byte jz to the next instruction (removed mode code)

		; Modes 0, 1 and 3 all land here: look each 8-bit index up in
		; shp_PaletteLookup16 and store the 16-bit colour. The native
		; dispatch jumps above are 6-byte jz with a zero displacement;
		; the inline assembler emits 2-byte short jumps for them.
	L101:
		xor eax, eax
		xor edx, edx
	L105:
		mov ebp, dword ptr [esi]
		add esi, 4
	L10a:
		mov ecx, dword ptr [esi]
		shl ecx, 1                                ; in bytes
		add edi, ecx
		mov ecx, dword ptr [esi+4]                ; ecx = pixels in the span
		add esi, 8                                ; esi = span pixels
		cmp ecx, 0
		jz L131                                   ; empty span
	L11b:
		mov ebx, dword ptr shp_PaletteLookup16    ; ebx = 8-bit to 16-bit palette
		mov dl, byte ptr [esi]                    ; dl = palette index
		mov bx, word ptr [ebx + edx*2]            ; bx = 16-bit colour
		mov word ptr [edi], bx
		add edi, 2                                ; next destination pixel
		inc esi                                   ; next source byte
		dec ecx
		jnz L11b                                  ; more pixels
	L131:
		dec ebp
		jnz L10a                                  ; more pixels
		add edi, dword ptr d2_RleSpriteRowSkip    ; next surface row
		dec dword ptr d2_RleSpriteRows            ; one row done
		cmp dword ptr d2_RleSpriteRows, 0         ; nothing left?
		jnz L105                                  ; all rows clipped
		jmp L23d                                  ; done
		xor ebp, ebp
		mov eax, dword ptr shp_ColorRemapTable16  ; eax = 16-bit colour remap table
	L155:
		mov edx, dword ptr [esi]                  ; edx = spans in this row
		add esi, 4
	L15a:
		add edi, dword ptr [esi]                  ; skip the transparent bytes before the span
		mov ecx, dword ptr [esi+4]                ; ecx = pixels in the span
		add esi, 8                                ; esi = span pixels
		cmp ecx, 0
		jz L17f                                   ; empty span
	L167:
		mov bp, word ptr [edi]                    ; bp = surface pixel
		mov bp, word ptr [eax + ebp*2]            ; remap the surface pixel
		mov word ptr [edi], bp
		add edi, 2                                ; next destination pixel
		dec ecx
		jnz L167                                  ; more pixels
		mov cx, word ptr [esi-4]                  ; span pixel count
		shl ecx, 1                                ; in bytes
		add esi, ecx                              ; skip the unread span pixels
	L17f:
		dec edx
		jnz L15a                                  ; more spans in this row
		add edi, dword ptr d2_RleSpriteRowSkip    ; next surface row
		dec ebx
		jnz L155                                  ; more rows
		jmp L23d                                  ; done
		xor ebp, ebp
	L192:
		mov edx, dword ptr [esi]                  ; edx = spans in this row
		add esi, 4
	L197:
		add edi, dword ptr [esi]                  ; skip the transparent bytes before the span
		mov ecx, dword ptr [esi+4]                ; ecx = pixels in the span
		add esi, 8                                ; esi = span pixels
		cmp ecx, 0
		jz L1da                                   ; empty span
		bt ecx, 0                                 ; odd pixel count?
		jnc L1c1                                  ; even count: no single pixel
		mov bp, word ptr [edi]                    ; bp = surface pixel
		shr bp, 1                                 ; halve every channel
		and bp, 3defh                             ; drop the bits shifted across channels
		add bp, word ptr [esi]                    ; plus the pre-halved sprite pixel: 50% blend
		mov word ptr [edi], bp
		add esi, 2                                ; next source pixel
		add edi, 2                                ; next destination pixel
	L1c1:
		shr ecx, 1                                ; pixel pairs
	L1c3:
		mov ebp, dword ptr [edi]                  ; two surface pixels
		shr ebp, 1                                ; halve every channel
		and ebp, 3defbdefh                        ; drop the bits shifted across channels
		add ebp, dword ptr [esi]                  ; plus two pre-halved sprite pixels
		mov dword ptr [edi], ebp
		add edi, 4                                ; next destination pair
		add esi, 4
		dec ecx
		jnz L1c3                                  ; more pixels
	L1da:
		dec edx
		jnz L197                                  ; more spans in this row
		add edi, dword ptr d2_RleSpriteRowSkip    ; next surface row
		dec ebx
		jnz L192                                  ; more rows
		jmp L23d                                  ; done

		; Mode 2: shadow, halves the surface under each span; the
		; 8-bit indices are skipped.
	L1e8:
		xor ebp, ebp
	L1ea:
		mov edx, dword ptr [esi]                  ; edx = spans in this row
		add esi, 4
	L1ef:
		add edi, dword ptr [esi]                  ; skip the transparent bytes before the span
		mov ecx, dword ptr [esi+4]                ; ecx = pixels in the span
		add esi, 8                                ; esi = span pixels
		cmp ecx, 0
		jz L22f                                   ; empty span
		bt ecx, 0                                 ; odd pixel count?
		jnc L213                                  ; even count: no single pixel
		mov bp, word ptr [edi]                    ; bp = surface pixel
		shr bp, 1                                 ; halve every channel
		and bp, 3defh                             ; drop the bits shifted across channels
		mov word ptr [edi], bp
		add edi, 2                                ; next destination pixel
	L213:
		shr ecx, 1                                ; pixel pairs
	L215:
		mov ebp, dword ptr [edi]                  ; two surface pixels
		shr ebp, 1                                ; halve every channel
		and ebp, 3defbdefh                        ; drop the bits shifted across channels
		mov dword ptr [edi], ebp
		add edi, 4                                ; next destination pair
		dec ecx
		jnz L215                                  ; more pixels
		mov cx, word ptr [esi-4]                  ; span pixel count
		shl ecx, 1                                ; in bytes
		add esi, ecx                              ; skip the unread span pixels
	L22f:
		dec edx
		jnz L1ef                                  ; more spans in this row
		add edi, dword ptr d2_RleSpriteRowSkip    ; next surface row
		dec ebx
		jnz L1ea                                  ; more rows
		jmp L23d                                  ; done
	L23d:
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
/* ADDRESS: GOLDTL 0x004774f0 */
void d2_BlitRleShapePal16(void)
{
	d2_LastDrawnShapeWidth = 0;
	d2_LastDrawnShapeHeight = 0;
}
#endif
