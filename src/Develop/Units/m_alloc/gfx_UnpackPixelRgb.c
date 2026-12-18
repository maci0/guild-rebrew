extern int d3_RenderPixelFormat;

/* Splits a pixel in the render surface format into 8-bit channels:
 * 0x17 RGB565, 0x18 X1R5G5B5, 0x15/0x16 32-bit with the channels in the top
 * three bytes. Other formats leave the outputs unchanged. The 16-bit unpack is
 * an inline assembly block in the original (pushaw/popaw and 16-bit register
 * math have no C form; MSVC 6 inline pusha/popa assemble to the
 * 16-bit pushaw/popaw). NOASM builds a pure C version
 * with the same results. */
/* ADDRESS: GOLDTL 0x0041bb70 */
/* ADDRESS: GOLDDETL 0x00419810 */
void gfx_UnpackPixelRgb(int pixel, char* out1, char* out2, char* out3)
{
#ifdef NOASM
	int format = d3_RenderPixelFormat;
	unsigned short bits;

	if (format == 0x17) {
		bits = (unsigned short) pixel;
		*out2 = (char) (((bits & 0x7e0) >> 5) << 2);
		*out3 = (char) ((bits & 0x1f) << 3);
		*out1 = (char) (((bits & 0xf800) >> 11) << 3);
	}
	else if (format == 0x18) {
		bits = (unsigned short) pixel;
		*out1 = (char) (((bits & 0x7c00) >> 10) << 3);
		*out2 = (char) (((bits & 0x3e0) >> 5) << 3);
		*out3 = (char) ((bits & 0x1f) << 3);
	}
	else if (format == 0x15 || format == 0x16) {
		*out3 = (char) ((unsigned int) pixel >> 24);
		*out2 = (char) ((unsigned int) pixel >> 16);
		*out1 = (char) ((unsigned int) pixel >> 8);
	}
#else
	int format = d3_RenderPixelFormat;

	if (format == 0x17) {
		int bits;
		unsigned char red;
		unsigned char green;
		unsigned char blue;

		bits = pixel;
		red = 0;
		green = 0;
		blue = 0;
		/* Splits the RGB565 pixel in bits into 5-bit red, 6-bit green and
		 * 5-bit blue. Input: bits. Outputs: red, green, blue (unscaled).
		 * pusha/popa (assembled as 16-bit pushaw/popaw) save and restore
		 * ax, bx and the other word registers around the eax/ebx scratch
		 * use. Asm because the original was written this way: the 16-bit
		 * register math and pushaw/popaw have no C spelling. */
		/* clang-format off */
		__asm {
			pusha                  ; save the word registers (pushaw)
			xor ebx, ebx           ; clear the pixel register
			xor eax, eax           ; clear the channel register
			mov bx, word ptr bits  ; bx = 16-bit RGB565 pixel
			mov ax, bx
			and ax, 0f800h         ; isolate the 5 red bits (15..11)
			shr ax, 11             ; move red down to bit 0
			mov red, al
			mov ax, bx
			and ax, 07e0h          ; isolate the 6 green bits (10..5)
			shr ax, 5              ; move green down to bit 0
			mov green, al
			mov ax, bx
			and ax, 001fh          ; isolate the 5 blue bits (4..0)
			mov blue, al
			popa                   ; restore the word registers (popaw)
		}
		/* clang-format on */
		*out1 = red << 3;
		*out2 = green << 2;
		*out3 = blue << 3;
	}
	else if (format == 0x18) {
		int bits;
		unsigned char red;
		unsigned char green;
		unsigned char blue;

		bits = pixel;
		red = 0;
		green = 0;
		blue = 0;
		/* Splits the X1R5G5B5 pixel in bits into three 5-bit channels.
		 * Input: bits. Outputs: red, green, blue (unscaled). Registers
		 * and the reason for asm as in the RGB565 block above. */
		/* clang-format off */
		__asm {
			pusha                  ; save the word registers (pushaw)
			xor ebx, ebx           ; clear the pixel register
			xor eax, eax           ; clear the channel register
			mov bx, word ptr bits  ; bx = 16-bit X1R5G5B5 pixel
			mov ax, bx
			and ax, 7c00h          ; isolate the 5 red bits (14..10)
			shr ax, 10             ; move red down to bit 0
			mov red, al
			mov ax, bx
			and ax, 03e0h          ; isolate the 5 green bits (9..5)
			shr ax, 5              ; move green down to bit 0
			mov green, al
			mov ax, bx
			and ax, 001fh          ; isolate the 5 blue bits (4..0)
			mov blue, al
			popa                   ; restore the word registers (popaw)
		}
		/* clang-format on */
		*out1 = red << 3;
		*out2 = green << 3;
		*out3 = blue << 3;
	}
	else if (format == 0x15 || format == 0x16) {
		*out3 = (char) ((unsigned int) pixel >> 24);
		*out2 = (char) ((unsigned int) pixel >> 16);
		*out1 = (char) ((unsigned int) pixel >> 8);
	}
#endif
}
