extern int d2_ClipTop;
extern int d2_ClipBottom;
extern int d2_RenderSurfaceWidth;
extern int d2_RleSpriteDataOffset;
extern short d2_LastDrawnShapeWidth;
extern short d2_LastDrawnShapeHeight;
extern unsigned short shp_HalfPixelMask16;

extern int d2_RleSpriteRowSkip;
extern int d2_RleSpriteRows;
extern unsigned int shp_HalfPixelMask32;

/* Copies an RLE sprite to a 16-bit surface, clipped to d2_ClipTop and
 * d2_ClipBottom. Each row is a span count followed by (skip bytes, pixel
 * count, pixels) spans. The original is one inline assembly block inside a
 * compiler frame: it saves edi, esi, eax, ebx, edx, ecx and ebp by hand on
 * top of the compiler's ebx/esi/edi saves, uses ebp as a register, and
 * carries three blend loops that no jump reaches. NOASM builds the plain C
 * copy loop with the same results. */
/* ADDRESS: GOLDTL 0x0047a320 */
void d2_BlitRleSprite(int x, int y, int dst_bits, int sprite)
{
#ifdef NOASM
	char* shape = (char*) sprite;
	char* dst;
	char* src;
	int height = *(unsigned short*) (shape + 0xa);
	int top;
	int over;
	int rows;
	int spans;
	unsigned int count;

	if (y + height <= d2_ClipTop || y >= d2_ClipBottom) {
		return;
	}
	top = y;
	d2_RleSpriteRows = height;
	d2_RleSpriteDataOffset = 0x32;
	dst = (char*) dst_bits + x * 2;
	d2_RleSpriteRowSkip = (d2_RenderSurfaceWidth - *(short*) (shape + 6)) * 2;
	if (d2_ClipTop - y > 0) {
		d2_RleSpriteDataOffset = *(int*) (shape + *(int*) (shape + 0x2a) + (d2_ClipTop - y) * 4);
		d2_RleSpriteRows -= d2_ClipTop - y;
		top = d2_ClipTop;
	}
	over = y + height - d2_ClipBottom;
	if (over > 0) {
		d2_RleSpriteRows -= over;
		if (d2_RleSpriteRows <= 0) {
			return;
		}
	}
	rows = d2_RleSpriteRows;
	dst += (unsigned int) (d2_RenderSurfaceWidth * 2) * (unsigned int) top;
	if (rows == 0) {
		return;
	}
	d2_LastDrawnShapeWidth = *(short*) (shape + 6);
	d2_LastDrawnShapeHeight = *(short*) (shape + 0xa);
	src = shape + d2_RleSpriteDataOffset;
	do {
		spans = *(int*) src;
		src += 4;
		do {
			dst += *(int*) src;
			count = *(unsigned int*) (src + 4);
			src += 8;
			if (count != 0) {
				if (count & 1) {
					*(short*) dst = *(short*) src;
					dst += 2;
					src += 2;
				}
				for (count >>= 1; count != 0; count--) {
					*(int*) dst = *(int*) src;
					dst += 4;
					src += 4;
				}
			}
		} while (--spans != 0);
		dst += d2_RleSpriteRowSkip;
	} while (--rows != 0);
#else
	/* Whole-body blitter. Inputs: x, y, dst_bits (surface base), sprite
	 * (shape header). Outputs: pixels in the surface, the row skip and row
	 * count scratch words d2_RleSpriteRowSkip and d2_RleSpriteRows, d2_RleSpriteDataOffset,
	 * and d2_LastDrawnShapeWidth/Height. All general registers including
	 * ebp are saved and restored by hand; the arguments are read before ebp
	 * is reused as the row skip. Asm because the original was written this
	 * way: the hand register saves, the 16-bit compares and the dead blend
	 * loops have no C spelling. */
	/* clang-format off */
	__asm {
		push edi                          ; hand save of every register used
		push esi
		push eax
		push ebx
		push edx
		push ecx
		push ebp
		mov eax, x                        ; eax = x
		mov edx, y                        ; edx = y
		mov ebx, dst_bits                 ; ebx = surface base
		mov ecx, sprite                   ; ecx = shape header
		mov edi, ebx                      ; edi = destination pointer
		mov esi, ecx                      ; esi = shape header
		shl eax, 1                        ; x in bytes (2 bytes per pixel)
		xor ecx, ecx
		mov ebx, edx
		mov cx, word ptr [esi+0ah]        ; ecx = shape height
		add ebx, ecx                      ; ebx = y + height
		cmp ebx, d2_ClipTop               ; fully above the clip window
		jle done
		cmp edx, d2_ClipBottom            ; fully below the clip window
		jge done
		push edx                          ; keep y
		mov ebp, d2_RenderSurfaceWidth
		sub bp, word ptr [esi+6]          ; surface width - shape width
		shl ebp, 1                        ; in bytes: row skip
		mov d2_RleSpriteRowSkip, ebp ; row skip
		xor ebx, ebx
		mov bx, word ptr [esi+0ah]
		mov d2_RleSpriteRows, ebx ; rows = height
		mov d2_RleSpriteDataOffset, 32h   ; first row starts after the header
		add edi, eax                      ; destination += x * 2
		mov ebx, edx                      ; ebx = first visible row = y
		mov ecx, d2_ClipTop
		sub ecx, ebx                      ; rows clipped at the top
		cmp ecx, 0
		jle no_top_clip
		mov eax, esi
		add eax, dword ptr [esi+2ah]      ; row offset table
		mov edx, dword ptr [eax+ecx*4]    ; offset of the first visible row
		mov d2_RleSpriteDataOffset, edx
		sub d2_RleSpriteRows, ecx ; drop the clipped rows
		mov ebx, d2_ClipTop               ; first visible row = clip top
	no_top_clip:
		mov ecx, d2_ClipBottom
		pop edx                           ; edx = y
		mov eax, edx
		add ax, word ptr [esi+0ah]        ; y + height (16-bit add)
		sub eax, ecx                      ; rows below the clip window
		jle no_bottom_clip
		sub d2_RleSpriteRows, eax
		cmp d2_RleSpriteRows, 0   ; nothing left to draw
		jle done
	no_bottom_clip:
		mov eax, d2_RenderSurfaceWidth
		shl eax, 1                        ; surface pitch in bytes
		mul ebx                           ; pitch * first visible row
		add edi, eax                      ; destination row start
		mov ebx, d2_RleSpriteRows ; ebx = rows to draw
		cmp ebx, 0
		je done
		mov ax, word ptr [esi+6]
		mov d2_LastDrawnShapeWidth, ax
		mov ax, word ptr [esi+0ah]
		mov d2_LastDrawnShapeHeight, ax
		mov al, byte ptr [esi+0dh]        ; blend mode byte, unused by the copy loop
		add esi, d2_RleSpriteDataOffset   ; esi = first row data
	copy_row:
		mov edx, dword ptr [esi]          ; edx = spans in this row
		add esi, 4
	copy_span:
		add edi, dword ptr [esi]          ; skip transparent bytes
		mov ecx, dword ptr [esi+4]        ; ecx = pixels in the span
		add esi, 8
		cmp ecx, 0
		je copy_span_done
		bt ecx, 0                         ; odd pixel count
		jnc copy_pairs
		mov ax, word ptr [esi]            ; copy one 16-bit pixel
		mov word ptr [edi], ax
		add edi, 2
		add esi, 2
	copy_pairs:
		shr ecx, 1                        ; pixel pairs
		rep movsd                         ; copy two pixels per dword
	copy_span_done:
		dec edx
		jnz copy_span
		add edi, ebp                      ; next surface row
		dec ebx
		jnz copy_row
		jmp done

		; Unreachable: 50% blend of the sprite over the surface.
		xor ebp, ebp
	blend_row:
		mov edx, dword ptr [esi]
		add esi, 4
	blend_span:
		add edi, dword ptr [esi]
		mov ecx, dword ptr [esi+4]
		add esi, 8
		cmp ecx, 0
		je blend_span_done
		bt ecx, 0
		jnc blend_pairs
		mov bp, word ptr [edi]            ; half the surface pixel
		shr bp, 1
		and bp, 3defh                     ; drop the bits shifted across channels
		add bp, word ptr [esi]            ; plus the pre-halved sprite pixel
		mov word ptr [edi], bp
		add esi, 2
		add edi, 2
	blend_pairs:
		shr ecx, 1
		cmp ecx, 0
		je blend_span_done
	blend_pair:
		mov ebp, dword ptr [edi]          ; same for two pixels at once
		shr ebp, 1
		and ebp, 3defbdefh
		add ebp, dword ptr [esi]
		mov dword ptr [edi], ebp
		add edi, 4
		add esi, 4
		dec ecx
		jnz blend_pair
	blend_span_done:
		dec edx
		jnz blend_span
		add edi, d2_RleSpriteRowSkip
		dec ebx
		jnz blend_row
		jmp done

		; Unreachable: second copy of the 50% blend loop.
		xor ebp, ebp
	blend2_row:
		mov edx, dword ptr [esi]
		add esi, 4
	blend2_span:
		add edi, dword ptr [esi]
		mov ecx, dword ptr [esi+4]
		add esi, 8
		cmp ecx, 0
		je blend2_span_done
		bt ecx, 0
		jnc blend2_pairs
		mov bp, word ptr [edi]
		shr bp, 1
		and bp, 3defh
		add bp, word ptr [esi]
		mov word ptr [edi], bp
		add esi, 2
		add edi, 2
	blend2_pairs:
		shr ecx, 1
		cmp ecx, 0
		je blend2_span_done
	blend2_pair:
		mov ebp, dword ptr [edi]
		shr ebp, 1
		and ebp, 3defbdefh
		add ebp, dword ptr [esi]
		mov dword ptr [edi], ebp
		add edi, 4
		add esi, 4
		dec ecx
		jnz blend2_pair
	blend2_span_done:
		dec edx
		jnz blend2_span
		add edi, d2_RleSpriteRowSkip
		dec ebx
		jnz blend2_row
		jmp done

		; Unreachable: shadow, halves the surface under each span and
		; skips the sprite pixels without reading them.
		xor ebp, ebp
	shadow_row:
		mov edx, dword ptr [esi]
		add esi, 4
	shadow_span:
		add edi, dword ptr [esi]
		mov ecx, dword ptr [esi+4]
		add esi, 8
		cmp ecx, 0
		je shadow_span_done
		bt ecx, 0
		jnc shadow_pairs
		mov bp, word ptr [edi]            ; darken one pixel
		shr bp, 1
		and bp, shp_HalfPixelMask16
		mov word ptr [edi], bp
		add edi, 2
	shadow_pairs:
		shr ecx, 1
		cmp ecx, 0
		je shadow_span_done
	shadow_pair:
		mov ebp, dword ptr [edi]          ; darken two pixels
		shr ebp, 1
		and ebp, shp_HalfPixelMask32 ; two-pixel half mask
		mov dword ptr [edi], ebp
		add edi, 4
		dec ecx
		jnz shadow_pair
	shadow_span_done:
		mov cx, word ptr [esi-4]          ; span pixel count
		shl ecx, 1
		add esi, ecx                      ; skip the unread sprite pixels
		dec edx
		jnz shadow_span
		add edi, d2_RleSpriteRowSkip
		dec ebx
		jnz shadow_row
		jmp done
	done:
		pop ebp                           ; restore the hand-saved registers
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
