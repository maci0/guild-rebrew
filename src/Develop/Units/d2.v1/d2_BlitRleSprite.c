#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_gui.h"

#include <string.h>
extern short d2_LastDrawnShapeWidth;
extern short d2_LastDrawnShapeHeight;
extern int d2_RleSpriteDataOffset;
extern int d2_RleSpriteRowSkip;
extern int d2_RleSpriteRows;
extern unsigned short* shp_ColorRemapTable16;
extern unsigned int shp_FillColor32;
extern unsigned int shp_HalfPixelMask32;

/* Draws an RLE shape on a 16-bit surface, clipped to d2_ClipTop and
 * d2_ClipBottom, in the draw mode stored at header byte 0xd: 0 copy,
 * 1 and 4 50% blend, 2 shadow, 3 colour remap, 5 solid fill. The
 * original is one inline assembly block inside a compiler frame
 * (docs/handwritten-asm.md). NOASM builds a C version. */
/* ADDRESS: GOLD 0x0047cef0 */
/* ADDRESS: GOLDDE 0x0047cf00 */
void d2_BlitRleSprite(int x, int y, int dstBase, int shape)
{
#ifdef NOASM
	unsigned int* dst;
	unsigned short* src;
	int rows;
	int rowStep;
	int spans;
	unsigned int cnt;
	char mode;
	unsigned short sh;
	int clipTop;
	int curY;
	int over;
	int tmp;
	int off;
	unsigned int uoff;
	unsigned short tmpS;
	tmp = ((unsigned short*) shape)[5];
	sh = (unsigned short) tmp;
	if (y + tmp <= d2_ClipTop || y >= d2_ClipBottom) {
		return;
	}
	dst = (unsigned int*) dstBase;
	rowStep = d2_RenderSurfaceWidth - ((short*) shape)[3];
	rowStep <<= 1;
	d2_RleSpriteRowSkip = rowStep;
	d2_RleSpriteRows = tmp;
	d2_RleSpriteDataOffset = 0x32;
	tmp = x;
	tmp <<= 1;
	dst = (unsigned int*) ((char*) dst + tmp);
	clipTop = d2_ClipTop;
	clipTop -= y;
	curY = y;
	if (clipTop > 0) {
		off = *(int*) ((char*) shape + 0x2a);
		tmp = clipTop;
		tmp <<= 2;
		off += tmp;
		d2_RleSpriteDataOffset = *(int*) ((char*) shape + off);
		d2_RleSpriteRows -= clipTop;
		curY = d2_ClipTop;
	}
	over = y;
	over += ((unsigned short*) shape)[5];
	over -= d2_ClipBottom;
	if (over > 0) {
		d2_RleSpriteRows -= over;
		if (d2_RleSpriteRows <= 0) {
			return;
		}
	}
	uoff = d2_RenderSurfaceWidth;
	uoff <<= 1;
	uoff *= (unsigned int) curY;
	dst = (unsigned int*) ((char*) dst + uoff);
	rows = d2_RleSpriteRows;
	if (rows == 0) {
		return;
	}
	d2_LastDrawnShapeWidth = ((unsigned short*) shape)[3];
	d2_LastDrawnShapeHeight = sh;
	mode = ((char*) shape)[0xd];
	src = (unsigned short*) ((char*) shape + d2_RleSpriteDataOffset);
	if (mode == 1) {
		do {
			spans = *(int*) src;
			src += 2;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(int*) (src + 2);
				src += 4;
				if (cnt != 0) {
					if (cnt & 1) {
						tmpS = *(unsigned short*) dst;
						tmpS >>= 1;
						tmpS &= 0x3def;
						tmpS += *src;
						*(unsigned short*) dst = tmpS;
						src++;
						dst = (unsigned int*) ((char*) dst + 2);
					}
					for (cnt >>= 1; cnt != 0; cnt--) {
						*dst = (*dst >> 1) & 0x3defbdef;
						*dst += *(unsigned int*) src;
						dst++;
						src += 2;
					}
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + d2_RleSpriteRowSkip);
			rows--;
		} while (rows != 0);
		return;
	}
	else if (mode == 4) {
		do {
			spans = *(int*) src;
			src += 2;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(int*) (src + 2);
				src += 4;
				if (cnt != 0) {
					if (cnt & 1) {
						tmpS = *(unsigned short*) dst;
						tmpS >>= 1;
						tmpS &= 0x3def;
						tmpS += *src;
						*(unsigned short*) dst = tmpS;
						src++;
						dst = (unsigned int*) ((char*) dst + 2);
					}
					for (cnt >>= 1; cnt != 0; cnt--) {
						*dst = (*dst >> 1) & 0x3defbdef;
						*dst += *(unsigned int*) src;
						dst++;
						src += 2;
					}
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + d2_RleSpriteRowSkip);
			rows--;
		} while (rows != 0);
		return;
	}
	else if (mode == 2) {
		do {
			spans = *(int*) src;
			src += 2;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(int*) (src + 2);
				src += 4;
				if (cnt != 0) {
					if (cnt & 1) {
						tmpS = *(unsigned short*) dst;
						tmpS >>= 1;
						tmpS &= shp_HalfPixelMask16;
						*(unsigned short*) dst = tmpS;
						dst = (unsigned int*) ((char*) dst + 2);
					}
					for (cnt >>= 1; cnt != 0; cnt--) {
						*dst = (*dst >> 1) & shp_HalfPixelMask32;
						dst++;
					}
				}
				cnt = src[-2];
				cnt <<= 1;
				src = (unsigned short*) ((char*) src + cnt);
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + d2_RleSpriteRowSkip);
			rows--;
		} while (rows != 0);
		return;
	}
	else if (mode == 3) {
		unsigned short* lut;
		lut = shp_ColorRemapTable16;
		do {
			spans = *(int*) src;
			src += 2;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(int*) (src + 2);
				src += 4;
				if (cnt != 0) {
					do {
						tmpS = *(unsigned short*) dst;
						tmpS = lut[tmpS];
						*(unsigned short*) dst = tmpS;
						dst = (unsigned int*) ((char*) dst + 2);
					} while (--cnt != 0);
					cnt = src[-2];
					cnt <<= 1;
					src = (unsigned short*) ((char*) src + cnt);
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + d2_RleSpriteRowSkip);
			rows--;
		} while (rows != 0);
		return;
	}
	else if (mode == 5) {
		unsigned int fillCol;
		fillCol = shp_FillColor32;
		do {
			spans = *(int*) src;
			src += 2;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(int*) (src + 2);
				src += 4;
				if (cnt != 0) {
					if (cnt & 1) {
						*(unsigned short*) dst = fillCol;
						dst = (unsigned int*) ((char*) dst + 2);
					}
					for (cnt >>= 1; cnt != 0; cnt--) {
						*dst = fillCol;
						dst++;
					}
				}
				cnt = src[-2];
				cnt <<= 1;
				src = (unsigned short*) ((char*) src + cnt);
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + d2_RleSpriteRowSkip);
			rows--;
		} while (rows != 0);
		return;
	}
	else {
		do {
			spans = *(int*) src;
			src += 2;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(int*) (src + 2);
				src += 4;
				if (cnt != 0) {
					if (cnt & 1) {
						*(unsigned short*) dst = *src;
						dst = (unsigned int*) ((char*) dst + 2);
						src++;
					}
					for (cnt >>= 1; cnt != 0; cnt--) {
						*dst++ = *(unsigned int*) src;
						src += 2;
					}
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + rowStep);
			rows--;
		} while (rows != 0);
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
		jle L2f8                                  ; fully clipped
		cmp edx, dword ptr d2_ClipBottom          ; shape starts below the clip window?
		jge L2f8                                  ; fully clipped
		push edx                                  ; keep y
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
		jle L095                                  ; empty span
		mov eax, esi
		add eax, dword ptr [esi+02ah]             ; eax = row offset table
		mov edx, dword ptr [eax + ecx*4]          ; offset of the first visible row
		mov dword ptr d2_RleSpriteDataOffset, edx
		sub dword ptr d2_RleSpriteRows, ecx       ; drop the rows clipped at the top
		mov ebx, dword ptr d2_ClipTop             ; first visible row = clip top
	L095:
		mov ecx, dword ptr d2_ClipBottom
		pop edx                                   ; edx = y
		mov eax, edx
		add ax, word ptr [esi+0ah]                ; y + height (16-bit add)
		sub eax, ecx                              ; eax = rows below the clip window
		jle L0b9                                  ; no rows below the window
		sub dword ptr d2_RleSpriteRows, eax       ; drop them
		cmp dword ptr d2_RleSpriteRows, 0         ; nothing left?
		jle L2f8                                  ; all rows clipped
	L0b9:
		mov eax, dword ptr d2_RenderSurfaceWidth  ; surface pitch
		shl eax, 1                                ; x in bytes (2 bytes per pixel)
		mul ebx                                   ; pitch * first visible row
		add edi, eax                              ; destination += x offset
		mov ebx, dword ptr d2_RleSpriteRows       ; ebx = rows left
		cmp ebx, 0
		jz L2f8                                   ; no rows left
		mov ax, word ptr [esi+6]
		mov word ptr d2_LastDrawnShapeWidth, ax   ; record the drawn shape width
		mov ax, word ptr [esi+0ah]
		mov word ptr d2_LastDrawnShapeHeight, ax  ; and height
		xor eax, eax
		mov al, byte ptr [esi+0dh]                ; al = draw mode byte of the header
		add esi, dword ptr d2_RleSpriteDataOffset ; esi = first visible row data
		cmp al, 0                                 ; mode dispatch
		jz L11a                                   ; mode 0
		cmp al, 1
		jz L191                                   ; mode 1
		cmp al, 2
		jz L251                                   ; mode 2
		cmp al, 3
		jz L14f                                   ; mode 3
		cmp al, 4
		jz L1f1                                   ; mode 4
		cmp al, 5
		jz L2ad                                   ; mode 5

		; Mode 0: plain copy.
	L11a:
		mov edx, dword ptr [esi]                  ; edx = spans in this row
		add esi, 4
	L11f:
		add edi, dword ptr [esi]                  ; skip the transparent bytes before the span
		mov ecx, dword ptr [esi+4]                ; ecx = pixels in the span
		add esi, 8                                ; esi = span pixels
		cmp ecx, 0
		jz L142                                   ; empty span
		bt ecx, 0                                 ; odd pixel count?
		jnc L13e                                  ; even count: no single pixel
		mov ax, word ptr [esi]                    ; copy one pixel
		mov word ptr [edi], ax
		add edi, 2                                ; next destination pixel
		add esi, 2                                ; next source pixel
	L13e:
		shr ecx, 1                                ; pixel pairs
		rep movsd                                 ; copy two pixels per dword
	L142:
		dec edx
		jnz L11f                                  ; more spans in this row
		add edi, ebp                              ; next surface row
		dec ebx
		jnz L11a                                  ; more rows
		jmp L2f8                                  ; done

		; Mode 3: remap each surface pixel through shp_ColorRemapTable16.
	L14f:
		xor ebp, ebp
		mov eax, dword ptr shp_ColorRemapTable16  ; eax = 16-bit colour remap table
	L156:
		mov edx, dword ptr [esi]                  ; edx = spans in this row
		add esi, 4
	L15b:
		add edi, dword ptr [esi]                  ; skip the transparent bytes before the span
		mov ecx, dword ptr [esi+4]                ; ecx = pixels in the span
		add esi, 8                                ; esi = span pixels
		cmp ecx, 0
		jz L180                                   ; empty span
	L168:
		mov bp, word ptr [edi]                    ; bp = surface pixel
		mov bp, word ptr [eax + ebp*2]            ; remap the surface pixel
		mov word ptr [edi], bp
		add edi, 2                                ; next destination pixel
		dec ecx
		jnz L168                                  ; more pixels
		mov cx, word ptr [esi-4]                  ; span pixel count
		shl ecx, 1                                ; in bytes
		add esi, ecx                              ; skip the unread span pixels
	L180:
		dec edx
		jnz L15b                                  ; more spans in this row
		add edi, dword ptr d2_RleSpriteRowSkip    ; next surface row
		dec ebx
		jnz L156                                  ; more rows
		jmp L2f8                                  ; done

		; Mode 1: 50% blend of the pre-halved sprite over the surface.
	L191:
		xor ebp, ebp
	L193:
		mov edx, dword ptr [esi]                  ; edx = spans in this row
		add esi, 4
	L198:
		add edi, dword ptr [esi]                  ; skip the transparent bytes before the span
		mov ecx, dword ptr [esi+4]                ; ecx = pixels in the span
		add esi, 8                                ; esi = span pixels
		cmp ecx, 0
		jz L1e0                                   ; empty span
		bt ecx, 0                                 ; odd pixel count?
		jnc L1c2                                  ; even count: no single pixel
		mov bp, word ptr [edi]                    ; bp = surface pixel
		shr bp, 1                                 ; halve every channel
		and bp, 3defh                             ; drop the bits shifted across channels
		add bp, word ptr [esi]                    ; plus the pre-halved sprite pixel: 50% blend
		mov word ptr [edi], bp
		add esi, 2                                ; next source pixel
		add edi, 2                                ; next destination pixel
	L1c2:
		shr ecx, 1                                ; pixel pairs
		cmp ecx, 0
		jz L1e0                                   ; empty span
	L1c9:
		mov ebp, dword ptr [edi]                  ; two surface pixels
		shr ebp, 1                                ; halve every channel
		and ebp, 3defbdefh                        ; drop the bits shifted across channels
		add ebp, dword ptr [esi]                  ; plus two pre-halved sprite pixels
		mov dword ptr [edi], ebp
		add edi, 4                                ; next destination pair
		add esi, 4
		dec ecx
		jnz L1c9                                  ; more pixels
	L1e0:
		dec edx
		jnz L198                                  ; more spans in this row
		add edi, dword ptr d2_RleSpriteRowSkip    ; next surface row
		dec ebx
		jnz L193                                  ; more rows
		jmp L2f8                                  ; done

		; Mode 4: same 50% blend as mode 1.
	L1f1:
		xor ebp, ebp
	L1f3:
		mov edx, dword ptr [esi]                  ; edx = spans in this row
		add esi, 4
	L1f8:
		add edi, dword ptr [esi]                  ; skip the transparent bytes before the span
		mov ecx, dword ptr [esi+4]                ; ecx = pixels in the span
		add esi, 8                                ; esi = span pixels
		cmp ecx, 0
		jz L240                                   ; empty span
		bt ecx, 0                                 ; odd pixel count?
		jnc L222                                  ; even count: no single pixel
		mov bp, word ptr [edi]                    ; bp = surface pixel
		shr bp, 1                                 ; halve every channel
		and bp, 3defh                             ; drop the bits shifted across channels
		add bp, word ptr [esi]                    ; plus the pre-halved sprite pixel: 50% blend
		mov word ptr [edi], bp
		add esi, 2                                ; next source pixel
		add edi, 2                                ; next destination pixel
	L222:
		shr ecx, 1                                ; pixel pairs
		cmp ecx, 0
		jz L240                                   ; empty span
	L229:
		mov ebp, dword ptr [edi]                  ; two surface pixels
		shr ebp, 1                                ; halve every channel
		and ebp, 3defbdefh                        ; drop the bits shifted across channels
		add ebp, dword ptr [esi]                  ; plus two pre-halved sprite pixels
		mov dword ptr [edi], ebp
		add edi, 4                                ; next destination pair
		add esi, 4
		dec ecx
		jnz L229                                  ; more pixels
	L240:
		dec edx
		jnz L1f8                                  ; more spans in this row
		add edi, dword ptr d2_RleSpriteRowSkip    ; next surface row
		dec ebx
		jnz L1f3                                  ; more rows
		jmp L2f8                                  ; done

		; Mode 2: shadow, halves the surface under each span; sprite pixels are skipped.
	L251:
		xor ebp, ebp
	L253:
		mov edx, dword ptr [esi]                  ; edx = spans in this row
		add esi, 4
	L258:
		add edi, dword ptr [esi]                  ; skip the transparent bytes before the span
		mov ecx, dword ptr [esi+4]                ; ecx = pixels in the span
		add esi, 8                                ; esi = span pixels
		cmp ecx, 0
		jz L297                                   ; empty span
		bt ecx, 0                                 ; odd pixel count?
		jnc L27e                                  ; even count: no single pixel
		mov bp, word ptr [edi]                    ; bp = surface pixel
		shr bp, 1                                 ; halve every channel
		and bp, word ptr shp_HalfPixelMask16      ; drop the bits shifted across channels
		mov word ptr [edi], bp
		add edi, 2                                ; next destination pixel
	L27e:
		shr ecx, 1                                ; pixel pairs
		cmp ecx, 0
		jz L297                                   ; empty span
	L285:
		mov ebp, dword ptr [edi]                  ; two surface pixels
		shr ebp, 1                                ; halve every channel
		and ebp, dword ptr shp_HalfPixelMask32    ; drop the bits shifted across channels
		mov dword ptr [edi], ebp
		add edi, 4                                ; next destination pair
		dec ecx
		jnz L285                                  ; more pixels
	L297:
		mov cx, word ptr [esi-4]                  ; span pixel count
		shl ecx, 1                                ; in bytes
		add esi, ecx                              ; skip the unread span pixels
		dec edx
		jnz L258                                  ; more spans in this row
		add edi, dword ptr d2_RleSpriteRowSkip    ; next surface row
		dec ebx
		jnz L253                                  ; more rows
		jmp L2f8                                  ; done

		; Mode 5: fill each span with shp_FillColor32.
	L2ad:
		xor ebp, ebp
		mov ebp, dword ptr shp_FillColor32        ; ebp = fill colour, two pixels
	L2b5:
		mov edx, dword ptr [esi]                  ; edx = spans in this row
		add esi, 4
	L2ba:
		add edi, dword ptr [esi]                  ; skip the transparent bytes before the span
		mov ecx, dword ptr [esi+4]                ; ecx = pixels in the span
		add esi, 8                                ; esi = span pixels
		cmp ecx, 0
		jz L2e2                                   ; empty span
		bt ecx, 0                                 ; odd pixel count?
		jnc L2d3                                  ; even count: no single pixel
		mov word ptr [edi], bp
		add edi, 2                                ; next destination pixel
	L2d3:
		shr ecx, 1                                ; pixel pairs
		cmp ecx, 0
		jz L2e2                                   ; empty span
	L2da:
		mov dword ptr [edi], ebp
		add edi, 4                                ; next destination pair
		dec ecx
		jnz L2da                                  ; more pixels
	L2e2:
		mov cx, word ptr [esi-4]                  ; span pixel count
		shl ecx, 1                                ; in bytes
		add esi, ecx                              ; skip the unread span pixels
		dec edx
		jnz L2ba                                  ; more spans in this row
		add edi, dword ptr d2_RleSpriteRowSkip    ; next surface row
		dec ebx
		jnz L2b5                                  ; more rows
		jmp L2f8                                  ; done
	L2f8:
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

/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
 * destination boundary, then dwords, then the tail. Inputs: edi destination,
 * esi source, ebx byte count. Clobbers ebx, ecx, esi and edi; the compiler
 * saves the ebx, esi and edi it sees used. Asm because the original likely
 * used an inline asm copy macro, and no MSVC 6 memcpy spelling emits this
 * sequence (docs/handwritten-asm.md). */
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
#endif
