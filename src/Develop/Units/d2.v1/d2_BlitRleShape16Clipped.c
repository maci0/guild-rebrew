#ifdef REBREW_GOLD
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern short d2_LastDrawnShapeWidth;
extern short d2_LastDrawnShapeHeight;
extern int d2_RleClipCurX;
extern int d2_RleClipStartX;
extern int d2_RleClipY;
extern int d2_RleSpriteDataOffset;
extern int d2_RleSpriteRowSkip;
extern int d2_RleSpriteRows;
extern unsigned short* shp_ColorRemapTable16;
extern unsigned int shp_FillColor32;
extern unsigned int shp_HalfPixelMask32;

/* Draws an RLE shape on a 16-bit surface like d2_BlitRleSprite, also
 * clipped per pixel against d2_ClipLeft and d2_ClipRight with the
 * column counter d2_RleClipCurX. The original is one inline assembly
 * block inside a compiler frame (docs/handwritten-asm.md). NOASM builds
 * a C version. */
/* A 6-byte `jz` to the next instruction. The MSVC 6 inline assembler shrinks
 * `jz LABEL` to 2 bytes but keeps `jz $+6` at full size. clang's inline
 * assembler parser (used only by clang-tidy) has no `$`, so it sees a nop. */
#ifdef __clang__
#define JZ_NEXT_LONG nop
#else
#define JZ_NEXT_LONG jz $ + 6
#endif

/* ADDRESS: GOLD 0x0047d200 */
/* ADDRESS: GOLDDE 0x0047d210 */
void d2_BlitRleShape16Clipped(int x, int y, int dstBase, void* shape)
{
#ifdef NOASM
	int pitch;
	int rowStep;
	unsigned short sh;
	int clipTop;
	int curY;
	int over;
	int rows;
	unsigned int* src;
	unsigned int* dst;
	unsigned int spans;
	unsigned int cnt;
	unsigned short* sh16;
	unsigned char mode;
	unsigned int* mask;

	d2_RleClipCurX = x;
	d2_RleClipY = y;
	d2_RleClipStartX = x;
	sh16 = (unsigned short*) shape;
	sh = sh16[5];
	clipTop = sh16[5];
	if (y + clipTop <= d2_ClipTop || y >= d2_ClipBottom) {
		return;
	}
	pitch = d2_RenderSurfaceWidth;
	rowStep = ((short) (pitch - ((short*) shape)[3])) << 1;
	d2_RleSpriteRowSkip = rowStep;
	d2_RleSpriteRows = sh;
	d2_RleSpriteDataOffset = 0x32;
	clipTop = d2_ClipTop - y;
	curY = y;
	if (clipTop > 0) {
		d2_RleSpriteDataOffset = *(int*) ((char*) shape + clipTop * 4 + *(int*) ((char*) shape + 0x2a));
		d2_RleSpriteRows = (unsigned int) sh - (unsigned int) clipTop;
		curY = d2_ClipTop;
	}
	over = y + sh16[5];
	over -= d2_ClipBottom;
	if (over > 0) {
		d2_RleSpriteRows -= over;
		if (d2_RleSpriteRows <= 0) {
			return;
		}
	}
	over = pitch << 1;
	dst = (unsigned int*) (dstBase + x * 2);
	dst = (unsigned int*) ((char*) dst + over * (unsigned int) curY);
	rows = d2_RleSpriteRows;
	if (rows == 0) {
		return;
	}
	d2_LastDrawnShapeWidth = ((unsigned short*) shape)[3];
	d2_LastDrawnShapeHeight = sh;
	src = (unsigned int*) ((char*) shape + d2_RleSpriteDataOffset);
	mode = ((unsigned char*) shape)[0xd];
	if (mode != 0) {
		if (mode == 1) {
			goto mode1;
		}
		else if (mode == 2) {
			goto mode2;
		}
		else if (mode == 3) {
			goto mode3;
		}
		else if (mode == 4) {
			goto mode4;
		}
		else if (mode == 5) {
			goto mode5;
		}
	}
	{
		do {
			spans = *src++;
			do {
				dst = (unsigned int*) ((char*) dst + src[0]);
				d2_RleClipCurX += (int) (src[0] >> 1);
				cnt = src[1];
				src += 2;
				for (; cnt != 0; cnt--) {
					if (d2_RleClipCurX > d2_ClipLeft && d2_RleClipCurX < d2_ClipRight) {
						*(unsigned short*) dst = *(unsigned short*) src;
					}
					dst = (unsigned int*) ((char*) dst + 2);
					src = (unsigned int*) ((char*) src + 2);
					(d2_RleClipCurX)++;
				}
			} while (--spans != 0);
			dst = (unsigned int*) ((char*) dst + rowStep);
			d2_RleClipCurX = d2_RleClipStartX;
		} while (--rows != 0);
	}
	return;
mode1:
	{
		mask = (unsigned int*) shp_ColorRemapTable16;
		do {
			spans = *src++;
			do {
				dst = (unsigned int*) ((char*) dst + src[0]);
				d2_RleClipCurX += (int) (src[0] >> 1);
				cnt = src[1];
				src += 2;
				for (; cnt != 0; cnt--) {
					if (d2_RleClipCurX > d2_ClipLeft && d2_RleClipCurX < d2_ClipRight) {
						*(unsigned short*) dst = ((unsigned short*) mask)[*(unsigned short*) dst];
					}
					(d2_RleClipCurX)++;
					dst = (unsigned int*) ((char*) dst + 2);
				}
				src = (unsigned int*) ((char*) src + (unsigned int) (*(unsigned short*) ((char*) src - 4)) * 2);
			} while (--spans != 0);
			dst = (unsigned int*) ((char*) dst + d2_RleSpriteRowSkip);
			d2_RleClipCurX = d2_RleClipStartX;
		} while (--rows != 0);
	}
	return;
mode2:
	{
		while (rows != 0) {
			spans = *src++;
			do {
				dst = (unsigned int*) ((char*) dst + src[0]);
				cnt = src[1];
				d2_RleClipCurX += (int) (src[0] >> 1);
				if (cnt != 0) {
					if (cnt & 1) {
						*(unsigned short*) dst = (*(unsigned short*) dst >> 1 & shp_HalfPixelMask16);
						dst = (unsigned int*) ((char*) dst + 2);
					}
					for (cnt >>= 1; cnt != 0; cnt--) {
						if (d2_RleClipCurX > d2_ClipLeft && d2_RleClipCurX < d2_ClipRight) {
							*dst = *dst >> 1 & shp_HalfPixelMask32;
						}
						dst++;
						(d2_RleClipCurX)++;
					}
				}
				src = (unsigned int*) ((char*) src + (unsigned int) (*(unsigned short*) &src[1]) * 2 + 8);
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + d2_RleSpriteRowSkip);
			d2_RleClipCurX = d2_RleClipStartX;
			rows--;
		}
	}
	return;
mode3:
	{
		do {
			spans = *src++;
			do {
				dst = (unsigned int*) ((char*) dst + src[0]);
				cnt = src[1];
				src += 2;
				if (cnt != 0) {
					if (cnt & 1) {
						*(unsigned short*) dst = (*(unsigned short*) dst >> 1 & 0x3def) + *(unsigned short*) src;
						src = (unsigned int*) ((char*) src + 2);
						dst = (unsigned int*) ((char*) dst + 2);
					}
					for (cnt >>= 1; cnt != 0; cnt--) {
						*dst = (*dst >> 1 & 0x3defbdef) + *src;
						dst++;
						src++;
					}
				}
			} while (--spans != 0);
			dst = (unsigned int*) ((char*) dst + rowStep);
		} while (--rows != 0);
	}
	return;
mode4:
	{
		do {
			spans = *src++;
			do {
				dst = (unsigned int*) ((char*) dst + src[0]);
				cnt = src[1];
				src += 2;
				if (cnt != 0) {
					if (cnt & 1) {
						*(unsigned short*) dst = (*(unsigned short*) dst >> 1 & 0x3def) + *(unsigned short*) src;
						src = (unsigned int*) ((char*) src + 2);
						dst = (unsigned int*) ((char*) dst + 2);
					}
					for (cnt >>= 1; cnt != 0; cnt--) {
						*dst = (*dst >> 1 & 0x3defbdef) + *src;
						dst++;
						src++;
					}
				}
			} while (--spans != 0);
			dst = (unsigned int*) ((char*) dst + rowStep);
		} while (--rows != 0);
	}
	return;
mode5:
	{
		sh16 = (unsigned short*) shp_FillColor32;
		do {
			spans = *src++;
			do {
				dst = (unsigned int*) ((char*) dst + src[0]);
				d2_RleClipCurX += (int) (src[0] >> 1);
				cnt = src[1];
				src += 2;
				for (; cnt != 0; cnt--) {
					if (d2_RleClipCurX > d2_ClipLeft && d2_RleClipCurX < d2_ClipRight) {
						*(unsigned short*) dst = *sh16;
					}
					(d2_RleClipCurX)++;
					dst = (unsigned int*) ((char*) dst + 2);
				}
				src = (unsigned int*) ((char*) src + (unsigned int) (*(unsigned short*) &src[1]) * 2);
			} while (--spans != 0);
			dst = (unsigned int*) ((char*) dst + d2_RleSpriteRowSkip);
			d2_RleClipCurX = d2_RleClipStartX;
		} while (--rows != 0);
	}
	return;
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
		mov dword ptr d2_RleClipCurX, eax         ; current pixel column = x
		mov dword ptr d2_RleClipY, edx            ; remember y
		mov dword ptr d2_RleClipStartX, eax       ; row start column = x
		shl eax, 1                                ; x in bytes (2 bytes per pixel)
		xor ecx, ecx
		mov ebx, edx
		mov cx, word ptr [esi+0ah]                ; ecx = shape height
		add ebx, ecx                              ; ebx = y + height
		cmp ebx, dword ptr d2_ClipTop             ; shape ends above the clip window?
		jle L3d6                                  ; fully clipped
		cmp edx, dword ptr d2_ClipBottom          ; shape starts below the clip window?
		jge L3d6                                  ; fully clipped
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
		jle L0a5                                  ; empty span
		mov eax, esi
		add eax, dword ptr [esi+02ah]             ; eax = row offset table
		mov edx, dword ptr [eax + ecx*4]          ; offset of the first visible row
		mov dword ptr d2_RleSpriteDataOffset, edx
		sub dword ptr d2_RleSpriteRows, ecx       ; drop the rows clipped at the top
		mov ebx, dword ptr d2_ClipTop             ; first visible row = clip top
	L0a5:
		mov ecx, dword ptr d2_ClipBottom
		pop edx                                   ; edx = y
		mov eax, edx
		add ax, word ptr [esi+0ah]                ; y + height (16-bit add)
		sub eax, ecx                              ; eax = rows below the clip window
		jle L0c9                                  ; no rows below the window
		sub dword ptr d2_RleSpriteRows, eax       ; drop them
		cmp dword ptr d2_RleSpriteRows, 0         ; nothing left?
		jle L3d6                                  ; all rows clipped
	L0c9:
		mov eax, dword ptr d2_RenderSurfaceWidth  ; surface pitch
		shl eax, 1                                ; x in bytes (2 bytes per pixel)
		mul ebx                                   ; pitch * first visible row
		add edi, eax                              ; destination += x offset
		mov ebx, dword ptr d2_RleSpriteRows       ; ebx = rows left
		cmp ebx, 0
		jz L3d6                                   ; no rows left
		mov ax, word ptr [esi+6]
		mov word ptr d2_LastDrawnShapeWidth, ax   ; record the drawn shape width
		mov ax, word ptr [esi+0ah]
		mov word ptr d2_LastDrawnShapeHeight, ax  ; and height
		mov al, byte ptr [esi+0dh]                ; al = draw mode byte of the header
		add esi, dword ptr d2_RleSpriteDataOffset ; esi = first visible row data
		cmp al, 0                                 ; mode dispatch
		JZ_NEXT_LONG                             ; mode 0: 6-byte jz to the next instruction (removed mode code)
	L108:
		cmp al, 1
		JZ_NEXT_LONG                             ; mode 1: 6-byte jz to the next instruction (removed mode code)
	L110:
		cmp al, 2
		jz L2ce                                   ; mode 2
		cmp al, 3
		JZ_NEXT_LONG                             ; mode 3: 6-byte jz to the next instruction (removed mode code)
	L120:
		cmp al, 4
		JZ_NEXT_LONG                             ; mode 4: 6-byte jz to the next instruction (removed mode code)
	L128:
		cmp al, 5
		JZ_NEXT_LONG                             ; mode 5: 6-byte jz to the next instruction (removed mode code)

		; Modes 0, 1, 3, 4 and 5 all land here: copy with per-pixel
		; clipping against d2_ClipLeft and d2_ClipRight. The native
		; dispatch jumps above are 6-byte jz with a zero displacement;
		; the inline assembler emits 2-byte short jumps for them.
	L130:
		mov edx, dword ptr [esi]                  ; edx = spans in this row
		add esi, 4
	L135:
		add edi, dword ptr [esi]                  ; skip the transparent bytes before the span
		mov eax, dword ptr [esi]
		shr eax, 1                                ; skip bytes to pixels
		add dword ptr d2_RleClipCurX, eax         ; advance the column past the skip
		mov ecx, dword ptr [esi+4]                ; ecx = pixels in the span
		add esi, 8                                ; esi = span pixels
		cmp ecx, 0
		jz L17c                                   ; empty span
	L14c:
		mov eax, dword ptr d2_ClipLeft
		cmp dword ptr d2_RleClipCurX, eax         ; column against the clip edge
		jle L16c                                  ; outside the clip edge
		mov eax, dword ptr d2_ClipRight
		cmp dword ptr d2_RleClipCurX, eax         ; column against the clip edge
		jge L16c                                  ; outside the clip edge
		mov ax, word ptr [esi]                    ; copy one pixel
		mov word ptr [edi], ax
	L16c:
		add edi, 2                                ; next destination pixel
		add esi, 2                                ; next source pixel
		add dword ptr d2_RleClipCurX, 1           ; next column
		dec ecx
		jnz L14c                                  ; more pixels
	L17c:
		dec edx
		jnz L135                                  ; more spans in this row
		add edi, ebp                              ; next surface row
		mov eax, dword ptr d2_RleClipStartX
		mov dword ptr d2_RleClipCurX, eax         ; current pixel column = x
		dec ebx
		jnz L130                                  ; more rows
		jmp L3d6                                  ; done
		xor ebp, ebp
		mov eax, dword ptr shp_ColorRemapTable16  ; eax = 16-bit colour remap table
	L19a:
		mov edx, dword ptr [esi]                  ; edx = spans in this row
		add esi, 4
	L19f:
		add edi, dword ptr [esi]                  ; skip the transparent bytes before the span
		mov ebp, dword ptr [esi]
		shr ebp, 1                                ; halve every channel
		add dword ptr d2_RleClipCurX, ebp         ; advance the column past the skip
		mov ecx, dword ptr [esi+4]                ; ecx = pixels in the span
		add esi, 8                                ; esi = span pixels
		cmp ecx, 0
		jz L1f1                                   ; empty span
	L1b6:
		mov ebp, dword ptr d2_ClipLeft
		cmp dword ptr d2_RleClipCurX, ebp         ; column against the clip edge
		jle L1dc                                  ; outside the clip edge
		mov ebp, dword ptr d2_ClipRight
		cmp dword ptr d2_RleClipCurX, ebp         ; column against the clip edge
		jge L1dc                                  ; outside the clip edge
		mov bp, word ptr [edi]                    ; bp = surface pixel
		mov bp, word ptr [eax + ebp*2]            ; remap the surface pixel
		mov word ptr [edi], bp
	L1dc:
		add dword ptr d2_RleClipCurX, 1           ; next column
		add edi, 2                                ; next destination pixel
		dec ecx
		jnz L1b6                                  ; more pixels
		mov cx, word ptr [esi-4]                  ; span pixel count
		shl ecx, 1                                ; in bytes
		add esi, ecx                              ; skip the unread span pixels
	L1f1:
		dec edx
		jnz L19f                                  ; more spans in this row
		add edi, dword ptr d2_RleSpriteRowSkip    ; next surface row
		mov ebp, dword ptr d2_RleClipStartX
		mov dword ptr d2_RleClipCurX, ebp         ; reset the column at the row start
		dec ebx
		jnz L19a                                  ; more rows
		jmp L3d6                                  ; done
		xor ebp, ebp
	L210:
		mov edx, dword ptr [esi]                  ; edx = spans in this row
		add esi, 4
	L215:
		add edi, dword ptr [esi]                  ; skip the transparent bytes before the span
		mov ecx, dword ptr [esi+4]                ; ecx = pixels in the span
		add esi, 8                                ; esi = span pixels
		cmp ecx, 0
		jz L25d                                   ; empty span
		bt ecx, 0                                 ; odd pixel count?
		jnc L23f                                  ; even count: no single pixel
		mov bp, word ptr [edi]                    ; bp = surface pixel
		shr bp, 1                                 ; halve every channel
		and bp, 3defh                             ; drop the bits shifted across channels
		add bp, word ptr [esi]                    ; plus the pre-halved sprite pixel: 50% blend
		mov word ptr [edi], bp
		add esi, 2                                ; next source pixel
		add edi, 2                                ; next destination pixel
	L23f:
		shr ecx, 1                                ; pixel pairs
		cmp ecx, 0
		jz L25d                                   ; empty span
	L246:
		mov ebp, dword ptr [edi]                  ; two surface pixels
		shr ebp, 1                                ; halve every channel
		and ebp, 3defbdefh                        ; drop the bits shifted across channels
		add ebp, dword ptr [esi]                  ; plus two pre-halved sprite pixels
		mov dword ptr [edi], ebp
		add edi, 4                                ; next destination pair
		add esi, 4
		dec ecx
		jnz L246                                  ; more pixels
	L25d:
		dec edx
		jnz L215                                  ; more spans in this row
		add edi, dword ptr d2_RleSpriteRowSkip    ; next surface row
		dec ebx
		jnz L210                                  ; more rows
		jmp L3d6                                  ; done
		xor ebp, ebp
	L270:
		mov edx, dword ptr [esi]                  ; edx = spans in this row
		add esi, 4
	L275:
		add edi, dword ptr [esi]                  ; skip the transparent bytes before the span
		mov ecx, dword ptr [esi+4]                ; ecx = pixels in the span
		add esi, 8                                ; esi = span pixels
		cmp ecx, 0
		jz L2bd                                   ; empty span
		bt ecx, 0                                 ; odd pixel count?
		jnc L29f                                  ; even count: no single pixel
		mov bp, word ptr [edi]                    ; bp = surface pixel
		shr bp, 1                                 ; halve every channel
		and bp, 3defh                             ; drop the bits shifted across channels
		add bp, word ptr [esi]                    ; plus the pre-halved sprite pixel: 50% blend
		mov word ptr [edi], bp
		add esi, 2                                ; next source pixel
		add edi, 2                                ; next destination pixel
	L29f:
		shr ecx, 1                                ; pixel pairs
		cmp ecx, 0
		jz L2bd                                   ; empty span
	L2a6:
		mov ebp, dword ptr [edi]                  ; two surface pixels
		shr ebp, 1                                ; halve every channel
		and ebp, 3defbdefh                        ; drop the bits shifted across channels
		add ebp, dword ptr [esi]                  ; plus two pre-halved sprite pixels
		mov dword ptr [edi], ebp
		add edi, 4                                ; next destination pair
		add esi, 4
		dec ecx
		jnz L2a6                                  ; more pixels
	L2bd:
		dec edx
		jnz L275                                  ; more spans in this row
		add edi, dword ptr d2_RleSpriteRowSkip    ; next surface row
		dec ebx
		jnz L270                                  ; more rows
		jmp L3d6                                  ; done

		; Mode 2: shadow, halves the surface under each span; sprite pixels are skipped.
	L2ce:
		xor ebp, ebp
	L2d0:
		mov edx, dword ptr [esi]                  ; edx = spans in this row
		add esi, 4
	L2d5:
		add edi, dword ptr [esi]                  ; skip the transparent bytes before the span
		mov ecx, dword ptr [esi+4]                ; ecx = pixels in the span
		mov ebp, dword ptr [esi]
		shr ebp, 1                                ; halve every channel
		add dword ptr d2_RleClipCurX, ebp         ; advance the column past the skip
		add esi, 8                                ; esi = span pixels
		cmp ecx, 0
		jz L341                                   ; empty span
		bt ecx, 0                                 ; odd pixel count?
		jnc L305                                  ; even count: no single pixel
		mov bp, word ptr [edi]                    ; bp = surface pixel
		shr bp, 1                                 ; halve every channel
		and bp, word ptr shp_HalfPixelMask16      ; drop the bits shifted across channels
		mov word ptr [edi], bp
		add edi, 2                                ; next destination pixel
	L305:
		shr ecx, 1                                ; pixel pairs
		cmp ecx, 0
		jz L341                                   ; empty span
	L30c:
		mov ebp, dword ptr d2_ClipLeft
		cmp dword ptr d2_RleClipCurX, ebp         ; column against the clip edge
		jle L334                                  ; outside the clip edge
		mov ebp, dword ptr d2_ClipRight
		cmp dword ptr d2_RleClipCurX, ebp         ; column against the clip edge
		jge L334                                  ; outside the clip edge
		mov ebp, dword ptr [edi]                  ; two surface pixels
		shr ebp, 1                                ; halve every channel
		and ebp, dword ptr shp_HalfPixelMask32    ; drop the bits shifted across channels
		mov dword ptr [edi], ebp
	L334:
		add edi, 4                                ; next destination pair
		add dword ptr d2_RleClipCurX, 1           ; next column
		dec ecx
		jnz L30c                                  ; more pixels
	L341:
		mov cx, word ptr [esi-4]                  ; span pixel count
		shl ecx, 1                                ; in bytes
		add esi, ecx                              ; skip the unread span pixels
		dec edx
		jnz L2d5                                  ; more spans in this row
		add edi, dword ptr d2_RleSpriteRowSkip    ; next surface row
		mov ebp, dword ptr d2_RleClipStartX
		mov dword ptr d2_RleClipCurX, ebp         ; reset the column at the row start
		dec ebx
		jnz L2d0                                  ; more rows
		jmp L3d6                                  ; done
		xor ebp, ebp
		mov eax, dword ptr shp_FillColor32        ; eax = fill colour, two pixels
	L36e:
		mov edx, dword ptr [esi]                  ; edx = spans in this row
		add esi, 4
	L373:
		add edi, dword ptr [esi]                  ; skip the transparent bytes before the span
		mov ebp, dword ptr [esi]
		shr ebp, 1                                ; halve every channel
		add dword ptr d2_RleClipCurX, ebp         ; advance the column past the skip
		mov ecx, dword ptr [esi+4]                ; ecx = pixels in the span
		add esi, 8                                ; esi = span pixels
		cmp ecx, 0
		jz L3be                                   ; empty span
	L38a:
		mov ebp, dword ptr d2_ClipLeft
		cmp dword ptr d2_RleClipCurX, ebp         ; column against the clip edge
		jle L3a9                                  ; outside the clip edge
		mov ebp, dword ptr d2_ClipRight
		cmp dword ptr d2_RleClipCurX, ebp         ; column against the clip edge
		jge L3a9                                  ; outside the clip edge
		mov word ptr [edi], ax
	L3a9:
		add dword ptr d2_RleClipCurX, 1           ; next column
		add edi, 2                                ; next destination pixel
		dec ecx
		jnz L38a                                  ; more pixels
		mov cx, word ptr [esi-4]                  ; span pixel count
		shl ecx, 1                                ; in bytes
		add esi, ecx                              ; skip the unread span pixels
	L3be:
		dec edx
		jnz L373                                  ; more spans in this row
		add edi, dword ptr d2_RleSpriteRowSkip    ; next surface row
		mov ebp, dword ptr d2_RleClipStartX
		mov dword ptr d2_RleClipCurX, ebp         ; reset the column at the row start
		dec ebx
		jnz L36e                                  ; more rows
	L3d6:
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
/* ADDRESS: GOLDTL 0x004774e0 */
void d2_BlitRleShape16Clipped(void)
{
	d2_LastDrawnShapeWidth = 0;
	d2_LastDrawnShapeHeight = 0;
}
#endif
