/* MMX floor-row blitter. Asm because MSVC 6 emits no MMX instructions from C
 * and the body uses ebp as a pointer (docs/handwritten-asm.md). */
extern float d3_FloorLight[4];
extern int d3_FloorOutputPitch;
extern int d3_FloorSourcePitch;
extern int d3_FloorTexelBytes;
extern int d3_FloorWeightPitch;
extern unsigned int d3_FloorBlueTable[256];
extern unsigned int d3_FloorGreenTable[256];
extern unsigned int d3_FloorRedTable[256];
/* ADDRESS: GOLD 0x0043ed70 */
/* ADDRESS: GOLDDE 0x0043ed70 */
void d3_BlitWeightedFloorRows16(char* output, unsigned char* weights, unsigned char** sources, unsigned int rows)
{
#ifdef NOASM
	unsigned int columns, row, offset, pixel, red, green, blue, result;
	unsigned int pa, pb, pc, pd, w0, w1, w2, w3;
	unsigned char *source, *w, *a, *b, *c, *d;
	unsigned short* out;
	if (sources[0] == sources[1] && sources[2] == sources[0] && sources[3] == sources[0]) {
		source = sources[0];
		do {
			a = source;
			out = (unsigned short*) output;
			columns = *(unsigned int*) ((char*) d3_FloorLight + 0x10);
			do {
				blue = *(unsigned int*) a;
				blue &= 255;
				result = ((unsigned int*) d3_FloorBlueTable)[blue];
				pixel = *(unsigned int*) a;
				pixel >>= 8;
				green = pixel;
				green &= 255;
				result += ((unsigned int*) d3_FloorGreenTable)[green];
				pixel >>= 8;
				a += d3_FloorTexelBytes;
				result += ((unsigned int*) d3_FloorRedTable)[pixel];
				*out++ = (unsigned short) result;
			} while (--columns);
			source += d3_FloorSourcePitch;
			output += d3_FloorOutputPitch;
		} while (--rows);
		return;
	}
	row = 0;
	do {
		offset = row;
		w = weights;
		out = (unsigned short*) output;
		columns = *(unsigned int*) ((char*) d3_FloorLight + 0x10);
		do {
			a = sources[0] + offset;
			b = sources[1] + offset;
			w2 = w[2];
			w1 = w[1];
			w0 = w[0];
			d = sources[3] + offset;
			pa = *(unsigned int*) a;
			c = sources[2] + offset;
			pb = *(unsigned int*) b;
			w3 = w[3];
			pc = *(unsigned int*) c;
			pd = *(unsigned int*) d;
			offset += d3_FloorTexelBytes;
			w += d3_FloorTexelBytes;
			blue = (pa & 255) * w0;
			blue += (pb & 255) * w1;
			blue += (pc & 255) * w2;
			blue += (pd & 255) * w3;
			blue >>= 8;
			green = ((pa >> 8) & 255) * w0;
			green += ((pb >> 8) & 255) * w1;
			green += ((pc >> 8) & 255) * w2;
			green += ((pd >> 8) & 255) * w3;
			green >>= 8;
			red = ((int) pa >> 16) * w0;
			red += ((int) pb >> 16) * w1;
			red += ((int) pc >> 16) * w2;
			red += ((int) pd >> 16) * w3;
			red >>= 8;
			result = ((unsigned int*) d3_FloorBlueTable)[blue];
			result += ((unsigned int*) d3_FloorGreenTable)[green];
			result += ((unsigned int*) d3_FloorRedTable)[red];
			*out++ = (unsigned short) result;
		} while (--columns);
		weights += d3_FloorWeightPitch;
		row += d3_FloorSourcePitch;
		output += d3_FloorOutputPitch;
	} while (--rows);
#else
	/* Inputs: the four arguments. Clobbers eax, ebx, ecx, edx, esi, edi and
	 * mm0 to mm7; saves ebp, which holds the weight pointer. */
	/* clang-format off */
	__asm {
		mov eax, output
		mov edx, weights
		mov ebx, sources
		mov ecx, rows
		push ebp
		push esi
		push edi
		mov edi, eax         ; edi = output row
		mov ebp, edx         ; ebp = corner weights
		mov esi, ebx         ; esi = four source pointers
		mov edx, [esi]
		cmp [esi+4], edx
		jne Blend
		cmp [esi+8], edx
		jne Blend
		cmp [esi+12], edx
		jne Blend
		mov esi, edx         ; one source: copy without weights
		mov edx, ecx         ; edx = rows left
		xor ebx, ebx
	CopyRow:
		push edi
		push esi
		mov ebp, dword ptr d3_FloorLight[16] ; ebp = columns left
		align 16
	CopyPixel:
		mov eax, [esi]
		mov ebx, eax
		and ebx, 0ffh        ; blue
		mov ecx, d3_FloorBlueTable[ebx*4]
		shr eax, 8
		mov ebx, eax
		and ebx, 0ffh        ; green
		add ecx, d3_FloorGreenTable[ebx*4]
		shr eax, 8           ; red
		add esi, d3_FloorTexelBytes
		add ecx, d3_FloorRedTable[eax*4]
		mov [edi], cx
		add edi, 2
		dec ebp
		jnz CopyPixel
		pop esi
		add esi, d3_FloorSourcePitch
		pop edi
		add edi, d3_FloorOutputPitch
		dec edx
		jnz CopyRow
		pop edi
		pop esi
		pop ebp
		jmp Done
	Blend:
		xor edx, edx         ; edx = offset into every source
		pcmpeqb mm7, mm7
		psrlw mm7, 8         ; mm7 = 00ff in each word
	BlendRow:
		push ecx
		push edi
		push edx
		push ebp
		mov ecx, dword ptr d3_FloorLight[16] ; ecx = columns left
		align 16
	BlendPixel:
		mov eax, [esi]
		movd mm0, [eax+edx]
		mov eax, [esi+4]
		movd mm1, [eax+edx]
		mov eax, [esi+8]
		movd mm2, [eax+edx]
		mov eax, [esi+12]
		movd mm3, [eax+edx]
		punpcklwd mm0, mm1
		punpcklwd mm2, mm3
		movq mm1, mm0
		movq mm3, mm2
		punpckldq mm0, mm2   ; mm0 = blue and green of the four texels
		punpckhdq mm1, mm3   ; mm1 = red of the four texels
		movq mm2, mm0
		pand mm2, mm7        ; mm2 = blue
		psrlw mm0, 8         ; mm0 = green
		punpcklbw mm6, [ebp]
		add edx, d3_FloorTexelBytes
		add ebp, d3_FloorTexelBytes
		psrlw mm6, 8         ; mm6 = four weights
		pmaddwd mm2, mm6
		movq mm3, mm2
		psrlq mm2, 32
		paddd mm3, mm2
		psrld mm3, 8
		movd ebx, mm3
		mov eax, d3_FloorBlueTable[ebx*4]
		pmaddwd mm0, mm6
		movq mm4, mm0
		psrlq mm0, 32
		paddd mm4, mm0
		psrld mm4, 8
		movd ebx, mm4
		add eax, d3_FloorGreenTable[ebx*4]
		pmaddwd mm1, mm6
		movq mm5, mm1
		psrlq mm1, 32
		paddd mm5, mm1
		psrld mm5, 8
		movd ebx, mm5
		add eax, d3_FloorRedTable[ebx*4]
		mov [edi], ax
		add edi, 2
		dec ecx
		jnz BlendPixel
		pop ebp
		add ebp, d3_FloorWeightPitch
		pop edx
		add edx, d3_FloorSourcePitch
		pop edi
		add edi, d3_FloorOutputPitch
		pop ecx
		dec ecx
		jnz BlendRow
		pop edi
		pop esi
		pop ebp
	Done:
	}
	/* clang-format on */
#endif
}
