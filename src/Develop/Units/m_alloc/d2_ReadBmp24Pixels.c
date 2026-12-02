#include <stdlib.h>

#if defined(REBREW_GOLD)
#include <stdio.h>
#define BMP_OPEN fopen
#define BMP_SEEK fseek
#define BMP_READ fread
#define BMP_CLOSE fclose
#define BMP_READ_MODE ((const char*) 0x5f1084)
#else
extern void* __cdecl fcn_0064e2f9(const char*, const char*);
extern int __cdecl fcn_0064e48f(void*, int, int);
extern int __cdecl fcn_0064ebe4(void*, int, int, void*);
extern int __cdecl fcn_0064e1fd(void*);
#define BMP_OPEN fcn_0064e2f9
#define BMP_SEEK fcn_0064e48f
#define BMP_READ fcn_0064ebe4
#define BMP_CLOSE fcn_0064e1fd
#define BMP_READ_MODE ((const char*) 0x6750e8)
#endif

/* ADDRESS: GOLD 0x004789f0 */
/* ADDRESS: GOLDTL 0x004758b0 */
int __cdecl d2_ReadBmp24Pixels(char* name, unsigned char* pix)
{
	unsigned char hdr[0x28];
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
		BMP_READ(hdr, 1, 0x28, f);
		BMP_SEEK(f, *(int*) (hdr + 0x20) * 4 + 0x36, 0);
		if (*(int*) (hdr + 0x10) != 0 || *(unsigned short*) (hdr + 0xc) != 1
		    || *(unsigned short*) (hdr + 0xe) != 0x18) {
			BMP_CLOSE(f);
			goto fail_1;
		}
		n = *(int*) (hdr + 8);
		rev = n >= 0;
		*(int*) (hdr + 8) = abs(n);
		rowbytes = *(int*) (hdr + 4) * 3;
		for (i = 0; i < *(int*) (hdr + 8); i++) {
			if (!rev) {
				BMP_READ(pix + i * *(int*) (hdr + 4) * 3, 1,
					*(int*) (hdr + 4) * 3, f);
			} else {
				BMP_READ(pix + (*(int*) (hdr + 8) - i - 1) * *(int*) (hdr + 4) * 3, 1,
					*(int*) (hdr + 4) * 3, f);
			}
			if (rowbytes & 3) {
				BMP_SEEK(f, 4 - (rowbytes & 3), 1);
			}
		}
		BMP_CLOSE(f);
		n = *(int*) (hdr + 4) * *(int*) (hdr + 8);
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
