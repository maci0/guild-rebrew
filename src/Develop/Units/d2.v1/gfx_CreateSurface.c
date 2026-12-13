/* ADDRESS: GOLD 0x00478cb0 */
int gfx_CreateSurface(void)
{
	extern unsigned char DialogArgument1;
	extern int d3d_LastResult;
	struct gfx_CreateSurfaceCopy {
		int a[16];
	};
	int local[0x41];
	int* p;
	int* src;
	int flags;
	int i;
	int sz;
	void* g;
	void* dd;
	local[1] = 0;
	local[2] = 0;
	p = (int*) ((void*(__cdecl*) (int, char*) ) 0xfffa9710)(0x40, (char*) 0x5fec90);
	if (p == 0) {
		return 0;
	}
	flags = ((int*) local)[67];
	src = ((int**) local)[66];
	*(struct gfx_CreateSurfaceCopy*) p = *(struct gfx_CreateSurfaceCopy*) src;
	if ((flags & 4) != 0) {
		p[14] = 1;
	}
	src = (int*) (flags & 1);
	if (src != 0) {
		((unsigned char*) p)[0x14] = DialogArgument1;
	}
	if (p[8] == 0 && p[14] == 0 && (flags & 2) == 0) {
		sz = (((unsigned char*) p)[0x14] >> 3) * p[1];
		i = p[2] * sz;
		p[3] = sz;
		p[7] = (int) ((void*(__cdecl*) (int, char*) ) 0xfffa9710)(i, (char*) 0x5fec70);
	}
	if (p[14] != 0 && p[8] != 0) {
		local[34] = 0x7c;
		((int(__stdcall*)(void*, int*))(*(int**) p[8])[22])(p[8], &local[34]);
		p[2] = local[36];
		p[1] = local[37];
		((unsigned char*) p)[0x14] = ((unsigned char*) &local[34])[0x54];
		p[3] = local[38];
		p[7] = 0;
	}
	if ((flags & 2) != 0 && p[14] == 0) {
		for (i = 0; i < 31; i++) {
			local[3 + i] = 0;
		}
		local[3] = 0x7c;
		if (src != 0) {
			g = *(void**) 0x631208;
			((int(__stdcall*)(void*, int*))(*(int**) g)[22])(g, &local[3]);
			i = (char) flags;
			i &= 8;
			local[4] = 0x1007;
			i <<= 8;
			i |= 0x40;
			local[29] = i;
			local[5] = p[2];
			local[6] = p[1];
		}
		else {
			i = (char) flags;
			i &= 8;
			i <<= 8;
			i |= 0x40;
			local[4] = 0x1007;
			local[29] = i;
			local[5] = p[2];
			local[6] = p[1];
			local[21] = 0x20;
			switch (((unsigned char*) p)[0x14]) {
			case 8:
				local[22] = 0x60;
				break;
			case 15:
				local[22] = 0x40;
				local[25] = 0x7c00;
				local[26] = 0x3e0;
				local[27] = 31;
				local[28] = 0;
				break;
			case 16:
				local[22] = 0x40;
				local[25] = 0xf800;
				local[26] = 0x7e0;
				local[27] = 31;
				local[28] = 0;
				break;
			}
			local[24] = ((unsigned char*) p)[0x14];
		}
		dd = *(void**) 0x631204;
		d3d_LastResult = ((int(__stdcall*)(void*, int*, int**, int))(*(int**) dd)[6])(dd, &local[3], &local[0], 0);
		if (d3d_LastResult != 0) {
			((void(__cdecl*)(char*, int, char*)) 0xfffa01e0)((char*) 0x5fec10, 0x43f, (char*) 0x5fec30);
		}
		((int(__cdecl*)(void*, char*, int)) 0xfffa5e50)((void*) local[0], (char*) 0x5febfc, 0);
		p[8] = local[0];
		((int(__stdcall*)(void*, int, int**))(*(int**) local[0])[29])(local[0], 8, &local[1]);
		if (local[0] == 0) {
			((void(__cdecl*)(void*)) 0xfffa9970)(p);
			return 0;
		}
		local[34] = 0x7c;
		((int(__stdcall*)(void*, int*))(*(int**) p[8])[22])(p[8], &local[34]);
		p[2] = local[36];
		p[1] = local[37];
		((unsigned char*) p)[0x14] = ((unsigned char*) &local[34])[0x54];
		p[3] = local[38];
	}
	p[9] = 0;
	p[4] = p[3] / (((unsigned char*) p)[0x14] >> 3);
	src = ((int**) local)[66];
	p[11] = src[1];
	p[10] = 0;
	p[12] = src[2];
	return (int) p;
}
