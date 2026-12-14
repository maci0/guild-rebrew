#include <stdlib.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/d2_bmp_info_header.h"

#if defined(REBREW_GOLD)
#include <stdio.h>
#define BMP_OPEN fopen
#define BMP_SEEK fseek
#define BMP_READ fread
#define BMP_CLOSE fclose
#define BMP_READ_MODE str_rb
#else
extern void* _wfopen(const char*, const char*);
#define BMP_OPEN _wfopen
#define BMP_SEEK fseek
#define BMP_READ fread
#define BMP_CLOSE fclose
#define BMP_READ_MODE str_rb
#endif

/* ADDRESS: GOLD 0x004789f0 */
/* ADDRESS: GOLDTL 0x004758b0 */
int d2_ReadBmp24Pixels(char* name, unsigned char* pix)
{
	D2_BMP_INFO_HEADER hdr;
	unsigned char* p;
	unsigned char t;
	void* f;
	int i;
	int n;
	int rowbytes;
	int rev;

	f = BMP_OPEN(name, BMP_READ_MODE);
	if (f != 0) {
		BMP_SEEK(f, 0xe, 0);
		BMP_READ(((unsigned char*) &hdr), 1, 0x28, f);
		BMP_SEEK(f, hdr.f_20 * 4 + 0x36, 0);
		if (hdr.f_10 != 0 || hdr.f_c != 1
		    || hdr.f_e != 0x18) {
			BMP_CLOSE(f);
			goto fail_1;
		}
		n = hdr.f_8;
		rev = n >= 0;
		hdr.f_8 = abs(n);
		rowbytes = hdr.f_4 * 3;
		for (i = 0; i < hdr.f_8; i++) {
			if (!rev) {
				BMP_READ(pix + i * hdr.f_4 * 3, 1,
					hdr.f_4 * 3, f);
			} else {
				BMP_READ(pix + (hdr.f_8 - i - 1) * hdr.f_4 * 3, 1,
					hdr.f_4 * 3, f);
			}
			if (rowbytes & 3) {
				BMP_SEEK(f, 4 - (rowbytes & 3), 1);
			}
		}
		BMP_CLOSE(f);
		n = hdr.f_4 * hdr.f_8;
		if (n > 0) {
			p = pix + 2;
			i = n;
			do {
				t = p[-2];
				p[-2] = p[0];
				p[0] = t;
				p += 3;
			} while (--i);
		}
		goto fail_1;
	}
	return 0;
fail_1:
	return 1;
}
