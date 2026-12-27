/* clang-format off */

#if defined(REBREW_GOLD)
#define d2_BlitRleShapePal16 d2_BlitRleShapePal16_in_header
#endif
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Units/d2.v1/d2_storage.h"

#if defined(REBREW_GOLD)
#undef d2_BlitRleShapePal16
#endif
/* clang-format on */

#if defined(REBREW_GOLDDETL)
#define shp_SuppressDraw shp_Storage.shp_SuppressDraw
#define SHP_HALF_PIXEL_MASK16 shp_Storage.shp_HalfPixelMask16
#elif defined(REBREW_GOLD)
#define shp_SuppressDraw shp_Storage.shp_SuppressDraw
#define d2_DarkenRectWidth shp_Storage.d2_DarkenRectWidth
#define shp_FillColor32 shp_Storage.shp_FillColor32
#define shp_BlitHeight shp_Storage.shp_BlitHeight
#define shp_HalfPixelMask32 shp_Storage.shp_HalfPixelMask32
#define shp_PaletteLookup16 shp_Storage.shp_PaletteLookup16
#define shp_BlitMode shp_Storage.shp_BlitMode
#define d2_RleClipStartX shp_blit_Data.d2_RleClipStartX
#define SHP_HALF_PIXEL_MASK16 shp_blit_Data.shp_HalfPixelMask16
#else
#define SHP_HALF_PIXEL_MASK16 shp_blit_Data.shp_HalfPixelMask16
#endif

#if defined(REBREW_GOLD)
/* A 6-byte `jz` to the next instruction. The MSVC 6 inline assembler shrinks
 * `jz LABEL` to 2 bytes but keeps `jz $+6` at full size. clang's inline
 * assembler parser (used only by clang-tidy) has no `$`, so it sees a nop. */
#ifdef __clang__
#define JZ_NEXT_LONG nop
#else
#define JZ_NEXT_LONG jz $ + 6
#endif
extern unsigned short* shp_ColorRemapTable16;
void d2_DarkenRect16(unsigned int*, unsigned int, int);
int d2_RleClipCurX;
int d2_RleClipY;
#endif

extern short d2_LastDrawnShapeWidth;
extern short d2_LastDrawnShapeHeight;
SHP_BLIT_DATA shp_blit_Data;

#if defined(REBREW_GOLD)
int d2_RleSpriteDataOffset = 50;
#else
#endif

#if defined(REBREW_GOLD)
unsigned short shp_ColorMask16;
#endif
unsigned char shp_ActivePalette[1024];

#if defined(REBREW_GOLD)
unsigned int shp_ColorMask32;

/* ADDRESS: GOLD 0x0047ce50 */
/* ADDRESS: GOLDDE 0x0047ce60 */
void d2_BlitClippedRegion(int x, int y, int width, int height, char* surface)
{
	int saved_surface_width;

	if (y < d2_ClipTop) {
		height += y - d2_ClipTop;
		y = 0;
	}
	if (y + height > d2_ClipBottom) {
		height = d2_ClipBottom - y - 1;
	}
	saved_surface_width = d2_RenderSurfaceWidth;
	d2_RenderSurfaceWidth = *(int*) (surface + 0x10);
	d2_DarkenRect16(
		(unsigned int*) (*(int*) (surface + 0x1c) + 2 * (*(int*) (surface + 0x10) * y + x)),
		(unsigned int) width,
		height
	);
	d2_RenderSurfaceWidth = saved_surface_width;
}

/* ADDRESS: GOLD 0x0047cec0 */
/* ADDRESS: GOLDDE 0x0047ced0 */
void d2_SetBlitParams(void* dst, void* src, void* buffer, short width, short height, short mode)
{
	shp_BlitHeight = (unsigned short) height;
	*(unsigned int*) &d2_DarkenRectWidth = (unsigned short) width;
	shp_BlitMode = (unsigned char) mode;
}

#endif
/* Draws an RLE shape on a 16-bit surface, clipped to d2_ClipTop and
 * d2_ClipBottom, in the draw mode stored at header byte 0xd: 0 copy,
 * 1 and 4 50% blend, 2 shadow, 3 colour remap, 5 solid fill. The
 * original is one inline assembly block inside a compiler frame
 * (docs/handwritten-asm.md). NOASM builds a C version. */
/* ADDRESS: GOLD 0x0047cef0 */
/* ADDRESS: GOLDDE 0x0047cf00 */
/* ADDRESS: GOLDTL 0x0047a320 */
void d2_BlitRleSprite(int x, int y, int dst_bits, int sprite)
{
#ifdef REBREW_GOLD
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
	tmp = ((unsigned short*) sprite)[5];
	sh = (unsigned short) tmp;
	if (y + tmp <= d2_ClipTop || y >= d2_ClipBottom) {
		return;
	}
	dst = (unsigned int*) dst_bits;
	rowStep = d2_RenderSurfaceWidth - ((short*) sprite)[3];
	rowStep <<= 1;
	shp_blit_Data.d2_RleSpriteRowSkip = rowStep;
	shp_blit_Data.d2_RleSpriteRows = tmp;
	d2_RleSpriteDataOffset = 0x32;
	tmp = x;
	tmp <<= 1;
	dst = (unsigned int*) ((char*) dst + tmp);
	clipTop = d2_ClipTop;
	clipTop -= y;
	curY = y;
	if (clipTop > 0) {
		off = *(int*) ((char*) sprite + 0x2a);
		tmp = clipTop;
		tmp <<= 2;
		off += tmp;
		d2_RleSpriteDataOffset = *(int*) ((char*) sprite + off);
		shp_blit_Data.d2_RleSpriteRows -= clipTop;
		curY = d2_ClipTop;
	}
	over = y;
	over += ((unsigned short*) sprite)[5];
	over -= d2_ClipBottom;
	if (over > 0) {
		shp_blit_Data.d2_RleSpriteRows -= over;
		if (shp_blit_Data.d2_RleSpriteRows <= 0) {
			return;
		}
	}
	uoff = d2_RenderSurfaceWidth;
	uoff <<= 1;
	uoff *= (unsigned int) curY;
	dst = (unsigned int*) ((char*) dst + uoff);
	rows = shp_blit_Data.d2_RleSpriteRows;
	if (rows == 0) {
		return;
	}
	d2_LastDrawnShapeWidth = ((unsigned short*) sprite)[3];
	d2_LastDrawnShapeHeight = sh;
	mode = ((char*) sprite)[0xd];
	src = (unsigned short*) ((char*) sprite + d2_RleSpriteDataOffset);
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
			dst = (unsigned int*) ((char*) dst + shp_blit_Data.d2_RleSpriteRowSkip);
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
			dst = (unsigned int*) ((char*) dst + shp_blit_Data.d2_RleSpriteRowSkip);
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
						tmpS &= SHP_HALF_PIXEL_MASK16;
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
			dst = (unsigned int*) ((char*) dst + shp_blit_Data.d2_RleSpriteRowSkip);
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
			dst = (unsigned int*) ((char*) dst + shp_blit_Data.d2_RleSpriteRowSkip);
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
			dst = (unsigned int*) ((char*) dst + shp_blit_Data.d2_RleSpriteRowSkip);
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
	/* Whole-body blitter. The arguments are read from the frame before ebp is reused as a scratch
	 * register; every general register is saved and restored by hand on top of the compiler saves
	 * of ebx, esi and edi. Asm because the original was: these hand saves, ebp as a register,
	 * 16-bit adds of 32-bit values and bt have no C spelling that MSVC 6 compiles to these bytes. */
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
		mov ebx, dst_bits                         ; ebx = surface base
		mov ecx, sprite                           ; ecx = shape header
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
		mov dword ptr [shp_blit_Data], ebp    ; row skip after each drawn row
		xor ebx, ebx
		mov bx, word ptr [esi+0ah]                ; ebx = shape height
		mov dword ptr [shp_blit_Data + 0x8], ebx       ; rows to draw = height
		mov dword ptr [shp_blit_Data + 0x4], 32h ; first row data follows the 0x32-byte header
		add edi, eax                              ; destination += x offset
		mov ebx, edx
		mov ecx, dword ptr d2_ClipTop
		sub ecx, ebx                              ; ecx = rows clipped at the top
		cmp ecx, 0
		jle L095                                  ; empty span
		mov eax, esi
		add eax, dword ptr [esi+02ah]             ; eax = row offset table
		mov edx, dword ptr [eax + ecx*4]          ; offset of the first visible row
		mov dword ptr [shp_blit_Data + 0x4], edx
		sub dword ptr [shp_blit_Data + 0x8], ecx       ; drop the rows clipped at the top
		mov ebx, dword ptr d2_ClipTop             ; first visible row = clip top
	L095:
		mov ecx, dword ptr d2_ClipBottom
		pop edx                                   ; edx = y
		mov eax, edx
		add ax, word ptr [esi+0ah]                ; y + height (16-bit add)
		sub eax, ecx                              ; eax = rows below the clip window
		jle L0b9                                  ; no rows below the window
		sub dword ptr [shp_blit_Data + 0x8], eax       ; drop them
		cmp dword ptr [shp_blit_Data + 0x8], 0         ; nothing left?
		jle L2f8                                  ; all rows clipped
	L0b9:
		mov eax, dword ptr d2_RenderSurfaceWidth  ; surface pitch
		shl eax, 1                                ; x in bytes (2 bytes per pixel)
		mul ebx                                   ; pitch * first visible row
		add edi, eax                              ; destination += x offset
		mov ebx, dword ptr [shp_blit_Data + 0x8]       ; ebx = rows left
		cmp ebx, 0
		jz L2f8                                   ; no rows left
		mov ax, word ptr [esi+6]
		mov word ptr d2_LastDrawnShapeWidth, ax   ; record the drawn shape width
		mov ax, word ptr [esi+0ah]
		mov word ptr d2_LastDrawnShapeHeight, ax  ; and height
		xor eax, eax
		mov al, byte ptr [esi+0dh]                ; al = draw mode byte of the header
		add esi, dword ptr [shp_blit_Data + 0x4] ; esi = first visible row data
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
		add edi, dword ptr [shp_blit_Data]    ; next surface row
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
		add edi, dword ptr [shp_blit_Data]    ; next surface row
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
		add edi, dword ptr [shp_blit_Data]    ; next surface row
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
		and bp, word ptr [shp_blit_Data + 0xc]      ; drop the bits shifted across channels
		mov word ptr [edi], bp
		add edi, 2                                ; next destination pixel
	L27e:
		shr ecx, 1                                ; pixel pairs
		cmp ecx, 0
		jz L297                                   ; empty span
	L285:
		mov ebp, dword ptr [edi]                  ; two surface pixels
		shr ebp, 1                                ; halve every channel
		and ebp, dword ptr [shp_Storage + 0x10]    ; drop the bits shifted across channels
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
		add edi, dword ptr [shp_blit_Data]    ; next surface row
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
		add edi, dword ptr [shp_blit_Data]    ; next surface row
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
#else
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
	shp_blit_Data.d2_RleSpriteRows = height;
	d2_RleSpriteDataOffset = 0x32;
	dst = (char*) dst_bits + x * 2;
	shp_blit_Data.d2_RleSpriteRowSkip = (d2_RenderSurfaceWidth - *(short*) (shape + 6)) * 2;
	if (d2_ClipTop - y > 0) {
		d2_RleSpriteDataOffset = *(int*) (shape + *(int*) (shape + 0x2a) + (d2_ClipTop - y) * 4);
		shp_blit_Data.d2_RleSpriteRows -= d2_ClipTop - y;
		top = d2_ClipTop;
	}
	over = y + height - d2_ClipBottom;
	if (over > 0) {
		shp_blit_Data.d2_RleSpriteRows -= over;
		if (shp_blit_Data.d2_RleSpriteRows <= 0) {
			return;
		}
	}
	rows = shp_blit_Data.d2_RleSpriteRows;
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
		dst += shp_blit_Data.d2_RleSpriteRowSkip;
	} while (--rows != 0);
#else
	/* Whole-body blitter. Inputs: x, y, dst_bits (surface base), sprite (shape header). Outputs:
	 * pixels in the surface, the row skip and row count scratch words d2_RleSpriteRowSkip and
	 * d2_RleSpriteRows, d2_RleSpriteDataOffset, and d2_LastDrawnShapeWidth/Height. All general
	 * registers including ebp are saved and restored by hand; the arguments are read before ebp is
	 * reused as the row skip. Asm because the original was: the hand register saves, the 16-bit
	 * compares and the dead blend loops have no C spelling. */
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
		mov dword ptr [shp_blit_Data], ebp ; row skip
		xor ebx, ebx
		mov bx, word ptr [esi+0ah]
		mov dword ptr [shp_blit_Data + 0x8], ebx ; rows = height
		mov dword ptr [shp_blit_Data + 0x4], 32h   ; first row starts after the header
		add edi, eax                      ; destination += x * 2
		mov ebx, edx                      ; ebx = first visible row = y
		mov ecx, d2_ClipTop
		sub ecx, ebx                      ; rows clipped at the top
		cmp ecx, 0
		jle no_top_clip
		mov eax, esi
		add eax, dword ptr [esi+2ah]      ; row offset table
		mov edx, dword ptr [eax+ecx*4]    ; offset of the first visible row
		mov dword ptr [shp_blit_Data + 0x4], edx
		sub dword ptr [shp_blit_Data + 0x8], ecx ; drop the clipped rows
		mov ebx, d2_ClipTop               ; first visible row = clip top
	no_top_clip:
		mov ecx, d2_ClipBottom
		pop edx                           ; edx = y
		mov eax, edx
		add ax, word ptr [esi+0ah]        ; y + height (16-bit add)
		sub eax, ecx                      ; rows below the clip window
		jle no_bottom_clip
		sub dword ptr [shp_blit_Data + 0x8], eax
		cmp dword ptr [shp_blit_Data + 0x8], 0   ; nothing left to draw
		jle done
	no_bottom_clip:
		mov eax, d2_RenderSurfaceWidth
		shl eax, 1                        ; surface pitch in bytes
		mul ebx                           ; pitch * first visible row
		add edi, eax                      ; destination row start
		mov ebx, dword ptr [shp_blit_Data + 0x8] ; ebx = rows to draw
		cmp ebx, 0
		je done
		mov ax, word ptr [esi+6]
		mov d2_LastDrawnShapeWidth, ax
		mov ax, word ptr [esi+0ah]
		mov d2_LastDrawnShapeHeight, ax
		mov al, byte ptr [esi+0dh]        ; blend mode byte, unused by the copy loop
		add esi, dword ptr [shp_blit_Data + 0x4]   ; esi = first row data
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
		add edi, dword ptr [shp_blit_Data]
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
		add edi, dword ptr [shp_blit_Data]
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
		and bp, word ptr [shp_blit_Data + 0xc]
		mov word ptr [edi], bp
		add edi, 2
	shadow_pairs:
		shr ecx, 1
		cmp ecx, 0
		je shadow_span_done
	shadow_pair:
		mov ebp, dword ptr [edi]          ; darken two pixels
		shr ebp, 1
		and ebp, dword ptr [shp_Storage + 0x10] ; two-pixel half mask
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
		add edi, dword ptr [shp_blit_Data]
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
#endif
}

#if defined(REBREW_GOLD)
/* Draws an RLE shape on a 16-bit surface like d2_BlitRleSprite, also
 * clipped per pixel against d2_ClipLeft and d2_ClipRight with the
 * column counter d2_RleClipCurX. The original is one inline assembly
 * block inside a compiler frame (docs/handwritten-asm.md). NOASM builds
 * a C version. */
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
	shp_blit_Data.d2_RleSpriteRowSkip = rowStep;
	shp_blit_Data.d2_RleSpriteRows = sh;
	d2_RleSpriteDataOffset = 0x32;
	clipTop = d2_ClipTop - y;
	curY = y;
	if (clipTop > 0) {
		d2_RleSpriteDataOffset = *(int*) ((char*) shape + clipTop * 4 + *(int*) ((char*) shape + 0x2a));
		shp_blit_Data.d2_RleSpriteRows = (unsigned int) sh - (unsigned int) clipTop;
		curY = d2_ClipTop;
	}
	over = y + sh16[5];
	over -= d2_ClipBottom;
	if (over > 0) {
		shp_blit_Data.d2_RleSpriteRows -= over;
		if (shp_blit_Data.d2_RleSpriteRows <= 0) {
			return;
		}
	}
	over = pitch << 1;
	dst = (unsigned int*) (dstBase + x * 2);
	dst = (unsigned int*) ((char*) dst + over * (unsigned int) curY);
	rows = shp_blit_Data.d2_RleSpriteRows;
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
			dst = (unsigned int*) ((char*) dst + shp_blit_Data.d2_RleSpriteRowSkip);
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
			dst = (unsigned int*) ((char*) dst + shp_blit_Data.d2_RleSpriteRowSkip);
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
			dst = (unsigned int*) ((char*) dst + shp_blit_Data.d2_RleSpriteRowSkip);
			d2_RleClipCurX = d2_RleClipStartX;
		} while (--rows != 0);
	}
	return;
#else
	/* Whole-body blitter. The arguments are read from the frame before ebp is reused as a scratch
	 * register; every general register is saved and restored by hand on top of the compiler saves
	 * of ebx, esi and edi. Asm because the original was: these hand saves, ebp as a register,
	 * 16-bit adds of 32-bit values and bt have no C spelling that MSVC 6 compiles to these bytes. */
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
		mov dword ptr [shp_blit_Data], eax       ; row start column = x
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
		mov dword ptr [shp_blit_Data + 0x4], ebp    ; row skip after each drawn row
		xor ebx, ebx
		mov bx, word ptr [esi+0ah]                ; ebx = shape height
		mov dword ptr [shp_blit_Data + 0x8], ebx       ; rows to draw = height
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
		sub dword ptr [shp_blit_Data + 0x8], ecx       ; drop the rows clipped at the top
		mov ebx, dword ptr d2_ClipTop             ; first visible row = clip top
	L0a5:
		mov ecx, dword ptr d2_ClipBottom
		pop edx                                   ; edx = y
		mov eax, edx
		add ax, word ptr [esi+0ah]                ; y + height (16-bit add)
		sub eax, ecx                              ; eax = rows below the clip window
		jle L0c9                                  ; no rows below the window
		sub dword ptr [shp_blit_Data + 0x8], eax       ; drop them
		cmp dword ptr [shp_blit_Data + 0x8], 0         ; nothing left?
		jle L3d6                                  ; all rows clipped
	L0c9:
		mov eax, dword ptr d2_RenderSurfaceWidth  ; surface pitch
		shl eax, 1                                ; x in bytes (2 bytes per pixel)
		mul ebx                                   ; pitch * first visible row
		add edi, eax                              ; destination += x offset
		mov ebx, dword ptr [shp_blit_Data + 0x8]       ; ebx = rows left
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
		mov eax, dword ptr [shp_blit_Data]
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
		add edi, dword ptr [shp_blit_Data + 0x4]    ; next surface row
		mov ebp, dword ptr [shp_blit_Data]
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
		add edi, dword ptr [shp_blit_Data + 0x4]    ; next surface row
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
		add edi, dword ptr [shp_blit_Data + 0x4]    ; next surface row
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
		and bp, word ptr [shp_blit_Data + 0xc]      ; drop the bits shifted across channels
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
		and ebp, dword ptr [shp_Storage + 0x10]    ; drop the bits shifted across channels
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
		add edi, dword ptr [shp_blit_Data + 0x4]    ; next surface row
		mov ebp, dword ptr [shp_blit_Data]
		mov dword ptr d2_RleClipCurX, ebp         ; reset the column at the row start
		dec ebx
		jnz L2d0                                  ; more rows
		jmp L3d6                                  ; done
		xor ebp, ebp
		mov eax, dword ptr [shp_Storage + 0x8]        ; eax = fill colour, two pixels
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
		add edi, dword ptr [shp_blit_Data + 0x4]    ; next surface row
		mov ebp, dword ptr [shp_blit_Data]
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
	shp_blit_Data.d2_RleSpriteRows = ((unsigned short*) src)[5];
	clipTop = d2_ClipTop - curY;
	dst = (char*) dstBase + x;
	d2_RleSpriteDataOffset = 0x32;
	if (clipTop > 0) {
		d2_RleSpriteDataOffset = *(int*) (src + ((unsigned short*) src)[0x15] + clipTop * 4);
		shp_blit_Data.d2_RleSpriteRows -= (unsigned int) clipTop;
		curY = d2_ClipTop;
	}
	bottom = curY + ((unsigned short*) src)[5];
	over = bottom - d2_ClipBottom;
	if (over > 0) {
		shp_blit_Data.d2_RleSpriteRows -= (unsigned int) over;
	}
	dst += (unsigned int) d2_RenderSurfaceWidth * (unsigned int) curY;
	rows = shp_blit_Data.d2_RleSpriteRows;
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
	/* Whole-body blitter. The arguments are read from the frame before ebp is reused as a scratch
	 * register; every general register is saved and restored by hand on top of the compiler saves
	 * of ebx, esi and edi. Asm because the original was: these hand saves, ebp as a register,
	 * 16-bit adds of 32-bit values and bt have no C spelling that MSVC 6 compiles to these bytes. */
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
		mov dword ptr [shp_blit_Data + 0x8], ebx       ; rows to draw = height
		mov dword ptr [shp_blit_Data + 0x4], 32h ; first row data follows the 0x32-byte header
		add edi, eax                              ; destination += x offset
		mov ebx, edx
		mov ecx, dword ptr d2_ClipTop
		sub ecx, ebx                              ; ecx = rows clipped at the top
		cmp ecx, 0
		jle L087                                  ; empty span
		mov eax, esi
		add ax, word ptr [esi+02ah]               ; eax = row offset table (16-bit add)
		mov edx, dword ptr [eax + ecx*4]          ; offset of the first visible row
		mov dword ptr [shp_blit_Data + 0x4], edx
		sub dword ptr [shp_blit_Data + 0x8], ecx       ; drop the rows clipped at the top
		mov ebx, dword ptr d2_ClipTop             ; first visible row = clip top
	L087:
		mov ecx, dword ptr d2_ClipBottom
		mov eax, ebx
		add ax, word ptr [esi+0ah]                ; y + height (16-bit add)
		sub eax, ecx                              ; eax = rows below the clip window
		jle L09d                                  ; no rows below the window
		sub dword ptr [shp_blit_Data + 0x8], eax       ; drop them
	L09d:
		mov eax, dword ptr d2_RenderSurfaceWidth  ; surface pitch
		mul ebx                                   ; pitch * first visible row
		add edi, eax                              ; destination += x offset
		mov ebx, dword ptr [shp_blit_Data + 0x8]       ; ebx = rows left
		cmp ebx, 0
		jz L0f6                                   ; no rows left
		mov ax, word ptr [esi+6]
		mov word ptr d2_LastDrawnShapeWidth, ax   ; record the drawn shape width
		mov ax, word ptr [esi+0ah]
		mov word ptr d2_LastDrawnShapeHeight, ax  ; and height
		add esi, dword ptr [shp_blit_Data + 0x4] ; esi = first visible row data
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

/* Draws an 8-bit RLE shape on a 16-bit surface through the
 * shp_PaletteLookup16 palette, clipped to d2_ClipTop and d2_ClipBottom.
 * The original is one inline assembly block inside a compiler frame
 * (docs/handwritten-asm.md). NOASM builds a C version. */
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
	shp_blit_Data.d2_RleSpriteRowSkip = (pitch - ((short*) shape)[3]) << 1;
	shp_blit_Data.d2_RleSpriteRows = sh;
	d2_RleSpriteDataOffset = 0x32;
	dst = (unsigned int*) (dstBase + (x << 1));
	clipTop = d2_ClipTop - y;
	if (clipTop > 0) {
		d2_RleSpriteDataOffset = *(int*) ((char*) shape + clipTop * 4 + *(int*) ((char*) shape + 0x2a));
		shp_blit_Data.d2_RleSpriteRows -= clipTop;
		y = d2_ClipTop;
	}
	over = y + sh - d2_ClipBottom;
	if (over > 0) {
		shp_blit_Data.d2_RleSpriteRows -= over;
	}
	rows = shp_blit_Data.d2_RleSpriteRows;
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
			dst = (unsigned int*) ((char*) dst + shp_blit_Data.d2_RleSpriteRowSkip);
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
			dst = (unsigned int*) ((char*) dst + shp_blit_Data.d2_RleSpriteRowSkip);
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
			dst = (unsigned int*) ((char*) dst + shp_blit_Data.d2_RleSpriteRowSkip);
			rows--;
		}
		break;
	default:
		while (shp_blit_Data.d2_RleSpriteRows != 0) {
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
			dst = (unsigned int*) ((char*) dst + shp_blit_Data.d2_RleSpriteRowSkip);
			(shp_blit_Data.d2_RleSpriteRows)--;
		}
		break;
	}
#else
	/* Whole-body blitter. The arguments are read from the frame before ebp is reused as a scratch
	 * register; every general register is saved and restored by hand on top of the compiler saves
	 * of ebx, esi and edi. Asm because the original was: these hand saves, ebp as a register,
	 * 16-bit adds of 32-bit values and bt have no C spelling that MSVC 6 compiles to these bytes. */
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
		mov dword ptr [shp_blit_Data + 0x4], ebp    ; row skip after each drawn row
		xor ebx, ebx
		mov bx, word ptr [esi+0ah]                ; ebx = shape height
		mov dword ptr [shp_blit_Data + 0x8], ebx       ; rows to draw = height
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
		sub dword ptr [shp_blit_Data + 0x8], ecx       ; drop the rows clipped at the top
		mov ebx, dword ptr d2_ClipTop             ; first visible row = clip top
	L094:
		mov ecx, dword ptr d2_ClipBottom
		mov eax, ebx
		add ax, word ptr [esi+0ah]                ; y + height (16-bit add)
		sub eax, ecx                              ; eax = rows below the clip window
		jle L0aa                                  ; no rows below the window
		sub dword ptr [shp_blit_Data + 0x8], eax       ; drop them
	L0aa:
		mov eax, dword ptr d2_RenderSurfaceWidth  ; surface pitch
		shl eax, 1                                ; x in bytes (2 bytes per pixel)
		mul ebx                                   ; pitch * first visible row
		add edi, eax                              ; destination += x offset
		mov ebx, dword ptr [shp_blit_Data + 0x8]       ; ebx = rows left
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
		mov ebx, dword ptr [shp_Storage + 0x14]    ; ebx = 8-bit to 16-bit palette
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
		add edi, dword ptr [shp_blit_Data + 0x4]    ; next surface row
		dec dword ptr [shp_blit_Data + 0x8]            ; one row done
		cmp dword ptr [shp_blit_Data + 0x8], 0         ; nothing left?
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
		add edi, dword ptr [shp_blit_Data + 0x4]    ; next surface row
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
		add edi, dword ptr [shp_blit_Data + 0x4]    ; next surface row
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
		add edi, dword ptr [shp_blit_Data + 0x4]    ; next surface row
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
	/* Whole-body darken loop. The arguments are read from the frame before ebp is reused as a
	 * scratch register; every general register is saved and restored by hand on top of the compiler
	 * saves of ebx, esi and edi. Asm because the original was: these hand saves, ebp as a register,
	 * 16-bit adds of 32-bit values and bt have no C spelling that MSVC 6 compiles to these bytes. */
	/* clang-format off */
	__asm {
		push edi                                 ; hand save of every register used
		push esi
		push eax
		push ebx
		push edx
		push ecx
		push ebp
		mov dword ptr [shp_Storage + 0x4], edx    ; width comes in edx, not from the stack
		mov eax, dst                             ; eax = destination
		mov ecx, width                           ; ecx = width (overwritten below)
		mov ebx, height                          ; ebx = rows left
		mov edi, eax                             ; edi = destination pointer
		xor ecx, ecx
		xor edx, edx
	L022:
		mov ecx, dword ptr [shp_Storage + 0x4]    ; ecx = pixels per row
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
		mov ecx, dword ptr [shp_Storage + 0x4]    ; ecx = pixels per row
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

#endif
