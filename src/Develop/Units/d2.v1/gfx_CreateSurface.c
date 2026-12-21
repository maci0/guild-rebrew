/* ADDRESS: GOLD 0x00478cb0 */
/* ADDRESS: GOLDDE 0x00478cc0 */
int gfx_CreateSurface(void)
{
	typedef void*(__cdecl * FnAlloc)(int, char*);
	typedef void(__cdecl * FnLog)(char*, int, char*);
	typedef void(__cdecl * FnRelease)(int, char*, int);
	typedef void(__cdecl * FnFree)(int);
	typedef int(__stdcall * FnGetDesc)(int, int*);
	typedef int(__stdcall * FnCreate)(int, int*, int*, int);
	typedef int(__stdcall * FnQuery)(int, int, int*);
	typedef struct {
		int _v[16];
	} Copy16;
	char buf[260];
	int* surf;
	int flags;
	int flag1;
	int* q;
	int tmp;
	int i;
	int pfsize;
	*(int*) (buf + 12) = 0;
	*(int*) (buf + 16) = 0;
	surf = (int*) (*(FnAlloc) 0xfffa9710)(64, "gfx:gfx_CreateSurface:s");
	if (surf == 0) {
		return 0;
	}
	{
		flags = *(int*) (buf + 268);
		q = *(int**) (buf + 264);
		*(Copy16*) surf = *(Copy16*) q;
		if ((flags & 4) != 0) {
			surf[14] = 1;
		}
		flag1 = flags & 1;
		if (flag1 != 0) {
			*(unsigned char*) (surf + 5) = *(unsigned char*) 0x631210;
		}
		if (surf[8] == 0 && surf[14] == 0 && (flags & 2) == 0) {
			tmp = (*(unsigned char*) (surf + 5) >> 3) * surf[1];
			surf[3] = tmp;
			i = surf[2] * tmp;
			surf[7] = (int) (*(FnAlloc) 0xfffa9710)(i, "gfx:gfx_CreateSurface:s->data");
		}
		else if (surf[14] != 0 && surf[8] != 0) {
			*(int*) (buf + 136) = 124;
			((FnGetDesc) (*(int***) surf[8])[22])(surf[8], (int*) (buf + 136));
			surf[2] = *(int*) (buf + 144);
			surf[1] = *(int*) (buf + 148);
			*(unsigned char*) (surf + 5) = *(unsigned char*) (buf + 220);
			surf[3] = *(int*) (buf + 152);
			surf[7] = 0;
		}
		if ((flags & 2) != 0 && surf[14] == 0) {
			for (i = 0; i < 31; i++) {
				*(int*) (buf + 12 + i * 4) = 0;
			}
			*(int*) (buf + 12) = 124;
			pfsize = 64;
			if (flag1 != 0) {
				tmp = *(int*) 0x631208;
				((FnGetDesc) (*(int***) tmp)[22])(tmp, (int*) (buf + 12));
				tmp = (*(char*) (buf + 268)) & 8;
				*(int*) (buf + 16) = 4103;
				*(int*) (buf + 116) = ((tmp << 8) | 64);
				*(int*) (buf + 20) = surf[2];
				*(int*) (buf + 24) = surf[1];
			}
			else {
				tmp = (*(char*) (buf + 268)) & 8;
				*(int*) (buf + 16) = 4103;
				*(int*) (buf + 116) = ((tmp << 8) | pfsize);
				*(int*) (buf + 20) = surf[2];
				*(int*) (buf + 24) = surf[1];
				*(int*) (buf + 84) = 32;
				tmp = *(unsigned char*) (surf + 5);
				switch (tmp) {
				case 8:
					*(int*) (buf + 88) = 96;
					break;
				case 15:
					*(int*) (buf + 88) = pfsize;
					*(int*) (buf + 100) = 31744;
					*(int*) (buf + 104) = 992;
					*(int*) (buf + 108) = 31;
					*(int*) (buf + 112) = 0;
					break;
				case 16:
					*(int*) (buf + 88) = pfsize;
					*(int*) (buf + 100) = 63488;
					*(int*) (buf + 104) = 2016;
					*(int*) (buf + 108) = 31;
					*(int*) (buf + 112) = 0;
					break;
				}
				*(int*) (buf + 96) = *(unsigned char*) (surf + 5);
			}
			tmp = *(int*) 0x631204;
			tmp = ((FnCreate) (*(int***) tmp)[6])(tmp, (int*) (buf + 12), (int*) buf, 0);
			*(int*) 0x63120c = tmp;
			if (tmp != 0) {
				(*(FnLog) 0xfffa01e0)(
					"D:\\develop\\Units\\d2.v1\\GFX.C",
					1087,
					"dd_DD->lpVtbl->CreateSurface( dd_DD, &ddsd, &dd_DDSOne, NULL )"
				);
			}
			tmp = *(int*) buf;
			(*(FnRelease) 0xfffa5e50)(tmp, "gfx_CreateSurface", 0);
			surf[8] = *(int*) buf;
			tmp = surf[8];
			((FnQuery) (*(int***) tmp)[29])(tmp, 8, (int*) (buf + 4));
			if (*(int*) buf == 0) {
				(*(FnFree) 0xfffa9970)((int) surf);
				return 0;
			}
			*(int*) (buf + 136) = 124;
			tmp = surf[8];
			((FnGetDesc) (*(int***) tmp)[22])(tmp, (int*) (buf + 136));
			surf[2] = *(int*) (buf + 144);
			surf[1] = *(int*) (buf + 148);
			*(unsigned char*) (surf + 5) = *(unsigned char*) (buf + 220);
			surf[3] = *(int*) (buf + 152);
		}
		surf[9] = 0;
		surf[4] = surf[3] / (*(unsigned char*) (surf + 5) >> 3);
		q = *(int**) (buf + 264);
		surf[11] = q[1];
		surf[10] = 0;
		surf[12] = q[2];
		return (int) surf;
	}
	return 0;
}
