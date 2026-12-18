#include "Develop/Units/d2.v1/d2_gui.h"

#include <string.h>
extern int d2_ClipTop;
extern short d2_LastDrawnShapeWidth;
extern short d2_LastDrawnShapeHeight;
extern int d2_ClipBottom;
extern int d2_RenderSurfaceWidth;
extern int d2_RleSpriteDataOffset;
extern int d2_RleSpriteRowSkip;
extern int d2_RleSpriteRows;
extern unsigned short* shp_ColorRemapTable16;
extern unsigned int shp_FillColor32;
extern unsigned short shp_HalfPixelMask16;
extern unsigned int shp_HalfPixelMask32;

/* Draws an RLE shape on a 16-bit surface, clipped to d2_ClipTop and
 * d2_ClipBottom, in the draw mode stored at header byte 0xd: 0 copy,
 * 1 and 4 50% blend, 2 shadow, 3 colour remap, 5 solid fill. The
 * original is one inline assembly block inside a compiler frame
 * (docs/handwritten-asm.md). NOASM builds a C version. */
/* ADDRESS: GOLD 0x0047cef0 */
void d2_BlitRleShape16(int x, int y, int dstBase, void* shape)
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
	if (y + tmp <= d2_ClipTop || y >= *(int*) 0x5fed60) {
		return;
	}
	dst = (unsigned int*) dstBase;
	rowStep = d2_RenderSurfaceWidth - ((short*) shape)[3];
	rowStep <<= 1;
	*(int*) 0xf8a114 = rowStep;
	*(unsigned int*) 0xf8a118 = tmp;
	*(int*) 0x5feee0 = 0x32;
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
		*(int*) 0x5feee0 = *(int*) ((char*) shape + off);
		*(unsigned int*) 0xf8a118 -= clipTop;
		curY = d2_ClipTop;
	}
	over = y;
	over += ((unsigned short*) shape)[5];
	over -= *(int*) 0x5fed60;
	if (over > 0) {
		*(int*) 0xf8a118 -= over;
		if (*(int*) 0xf8a118 <= 0) {
			return;
		}
	}
	uoff = d2_RenderSurfaceWidth;
	uoff <<= 1;
	uoff *= (unsigned int) curY;
	dst = (unsigned int*) ((char*) dst + uoff);
	rows = *(int*) 0xf8a118;
	if (rows == 0) {
		return;
	}
	d2_LastDrawnShapeWidth = ((unsigned short*) shape)[3];
	d2_LastDrawnShapeHeight = sh;
	mode = ((char*) shape)[0xd];
	src = (unsigned short*) ((char*) shape + *(int*) 0x5feee0);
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
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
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
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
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
						*dst = (*dst >> 1) & *(unsigned int*) 0xf8a640;
						dst++;
					}
				}
				cnt = src[-2];
				cnt <<= 1;
				src = (unsigned short*) ((char*) src + cnt);
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			rows--;
		} while (rows != 0);
		return;
	}
	else if (mode == 3) {
		unsigned short* lut;
		lut = *(unsigned short**) 0x6f0460;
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
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			rows--;
		} while (rows != 0);
		return;
	}
	else if (mode == 5) {
		unsigned int fillCol;
		fillCol = *(unsigned int*) 0xf8a638;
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
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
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
