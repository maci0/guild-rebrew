#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/vfs/vfs.h"

extern char str_bmp_GetColor_data[];

/* Averages the palette colour of an 8-bit image, weighted by pixel count. */
/* ADDRESS: GOLDTL 0x00402090 */
char vfs_CalcBmpAverageColor(const char* name, unsigned char* out)
{
	char r;
	int n;
	unsigned char* pix;
	unsigned int hist[0x100];
	unsigned char pal[0x300];
	float sum[3];
	float inv;
	int i;
	int k;

	/* w/h and len/d are block-scoped so their frame slots are reused by pix
	 * and the conversion temporaries, as in the reference frame. */
	r = 0;
	if (out != 0 && name != 0) {
		int w;
		int h;

		if (!vfs_ReadBmpInfo(name, &w, &h, 0)) {
			return 0;
		}
		n = w * h;
	}
	else {
		return 0;
	}
	pix = m_alloc(n, str_bmp_GetColor_data);
	if (vfs_LoadBmpBuffer(name, pix, pal, 7)) {
		{
			int len;
			unsigned int* d;

			len = 0x400;
			d = hist;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (d);
				int fill_len_ = (int) (len);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: zero (or, for the value variant, fill with the low
			 * byte of eax) the ebx bytes at edi: bytewise up to a 4-byte
			 * boundary, then dwords, then the tail. Inputs: edi destination,
			 * ebx byte count. Clobbers eax, ebx, ecx and edi; the compiler
			 * saves the ebx and edi it sees used. Asm because the original
			 * likely used an inline asm fill macro, and no MSVC 6 memset
			 * spelling emits this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, d           ; edi = destination
				mov ebx, len         ; ebx = byte count
				xor eax, eax         ; fill value 0
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L1         ; too short for the aligned path: do it all bytewise
				rep stosb            ; fill one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep stosd            ; fill four bytes at a time
			L1:
				add ecx, ebx         ; ecx = remaining bytes
				rep stosb            ; fill one byte at a time
			}
			/* clang-format on */
#endif
		}
		for (i = 0; i < n; i++) {
			hist[pix[i]]++;
		}
		inv = 1.0f / (float) n;
		sum[2] = 0;
		sum[1] = 0;
		sum[0] = 0;
		for (i = 0; i < 0x100; i++) {
			for (k = 0; k < 3; k++) {
				sum[k] += (float) pal[i * 3 + k] * (float) hist[i] * inv;
			}
		}
		out[2] = sum[0];
		out[1] = sum[1];
		out[0] = sum[2];
		r = 1;
	}
	m_FreeTracked(pix);
	return r;
}
