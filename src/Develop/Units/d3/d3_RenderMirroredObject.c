/* ADDRESS: GOLD 0x004550d0 */
int d3_RenderMirroredObject(void)
{
	void* local14;
	char local10;
	unsigned int local8;
	unsigned char* local4;
	unsigned char* local0;
	void* lpMemCpyDest;
	void* lpMemCpySrc;
	unsigned long cbMemCpy;
	unsigned long cbMemCpy2;
	void** v0;
	void* v1;
	void* v2;
	unsigned int v3;
	unsigned int v4;
	unsigned int v5;
	float fval;
	unsigned char fstat;
	void* p1;
	void* p2;
	void* p3;
	unsigned int i;
	int* pInt;
	char* pChar;

	local4 = ((unsigned char**) local0)[0x1cc / 4];
	local14 = local4;
	if (local4 == 0) {
		return 1;
	}
	if (local0 == ((void**) 0x633448)[0]) {
		return 1;
	}
	local10 = (char) ((char(__cdecl*)(void*, unsigned int)) 0x454f60)(local0, *((unsigned int*) local8 + 3));
	*((unsigned char*) local0 + 0x211) =
		(unsigned char) ((((local10 << 6) ^ *((unsigned char*) local0 + 0x211)) & 0x40) ^
						 *((unsigned char*) local0 + 0x211));
	if (((local10 << 6) & 0x40) == 0) {
		return 1;
	}
	fstat = 0;
	if ((*(unsigned char*) ((unsigned char*) local8 + 0x28) & 2) != 0) {
		fstat = 1;
	}
	else if ((*(unsigned char*) ((unsigned char*) local0 + 0x210) & 8) != 0) {
		fstat = 1;
	}
	p1 = *((void**) local0 + 0x1ec / 4);
	if (*((void**) p1 + 0x968 / 4) != local4) {
		fstat = 1;
		if (*((void**) p1 + 0x968 / 4) != 0) {
			((void(__cdecl*)(void*)) 0x452120)(*((void**) *((void**) local0 + 0x1ec / 4) + 0x960 / 4));
			*((void**) *((void**) local0 + 0x1ec / 4) + 0x960 / 4) = 0;
			((void(__cdecl*)(void*)) 0x452120)(*((void**) *((void**) local0 + 0x1ec / 4) + 0x964 / 4));
			*((void**) *((void**) local0 + 0x1ec / 4) + 0x964 / 4) = 0;
		}
		*((void**) *((void**) local0 + 0x1ec / 4) + 0x968 / 4) = local4;
		*((void**) *((void**) local0 + 0x1ec / 4) + 0x960 / 4) =
			(void*) ((void*(__cdecl*) (unsigned int,
									   void*) ) 0x4521f0)(*((unsigned int*) local4 + 2) * 80, (void*) 0x5fcd6c);
		*((void**) *((void**) local0 + 0x1ec / 4) + 0x964 / 4) =
			(void*) ((void*(__cdecl*) (unsigned int,
									   void*) ) 0x4521f0)(*((unsigned int*) local4 + 3) * 40, (void*) 0x5fcd54);
		cbMemCpy = *((unsigned int*) local4 + 3) * 40;
		p2 = *(void**) local4;
		p3 = *((void**) p1 + 0x964 / 4);
		((void(__cdecl*)(void*, void*, unsigned long)) 0x454e60)(p3, p2, cbMemCpy);
		i = 0;
		p3 = *((void**) p1 + 0x964 / 4);
		v3 = *((unsigned int*) local4 + 3);
		if ((int) v3 > 0) {
			do {
				v4 = *((unsigned int*) p3 + 4);
				*((unsigned int*) p3 + 0) = *((unsigned int*) ((unsigned char*) v4 + 0x18)) * 80 +
											(unsigned int) *((void**) *((void**) local0 + 0x1ec / 4) + 0x960 / 4);
				*((unsigned int*) p3 + 1) = *((unsigned int*) ((unsigned char*) v4 + 0x1c)) * 80 +
											(unsigned int) *((void**) *((void**) local0 + 0x1ec / 4) + 0x960 / 4);
				*((unsigned int*) p3 + 2) = *((unsigned int*) ((unsigned char*) v4 + 0x20)) * 80 +
											(unsigned int) *((void**) *((void**) local0 + 0x1ec / 4) + 0x960 / 4);
				i++;
				p3 = (unsigned char*) p3 + 0x28;
			} while ((int) i < (int) v3);
		}
	}
	if (((*((unsigned char*) local0 + 0x210) & 0x10) == 0) && (((*((unsigned char*) p1 + 0x96d) & 0x40) == 0))) {
		if (fstat == 0) {
			goto L_done;
		}
		i = *((unsigned int*) local4 + 2);
		if ((int) i > 0) {
			p2 = (unsigned char*) *((void**) p1 + 0x960 / 4) + 8;
			p3 = (unsigned char*) *(void**) local4 + 0x40;
			do {
				*(float*) ((unsigned char*) p2 + 0x38) = *(float*) p3;
				if (*(float*) p2 < *(float*) 0x4f5338) {
					*(float*) 0x4f5338 = *(float*) p2;
				}
				i--;
				p2 = (unsigned char*) p2 + 0x50;
				p3 = (unsigned char*) p3 + 0x50;
			} while ((int) i != 0);
		}
	}
	else {
		((void(__cdecl*)(void*, void*, void*))((char*) *((void**) local4 + 4) + 0x1f0))(
			local0,
			local4,
			(unsigned char*) p1 + 0x48
		);
		*((unsigned char*) local0 + 0x210) &= 0xef;
		cbMemCpy = *((unsigned int*) local4 + 2) * 80;
		p2 = *(void**) local4;
		p3 = *((void**) p1 + 0x960 / 4);
		((void(__cdecl*)(void*, void*, unsigned long)) 0x454e60)(p3, p2, cbMemCpy);
		((void(__cdecl*)(void*, unsigned int, unsigned int, unsigned int))((char*) local8 + 0x14))(
			local8,
			(unsigned int) *((void**) p1 + 0x960 / 4),
			*((unsigned int*) local4 + 2),
			0
		);
		goto L_cont;
	}
L_done:
L_cont:
	v3 = *((unsigned int*) 0xfe73f8) - *((unsigned int*) 0xfc2dcc);
	if ((int) v3 >= (int) *((unsigned int*) local4 + 3)) {
		v3 = *((unsigned int*) local4 + 3);
	}
	if ((int) v3 > 0) {
		p2 = *((void**) p1 + 0x964 / 4);
		v4 = *((unsigned int*) local8 + 3);
		do {
			p3 = *((void**) p2 + 0x14 / 4);
			if (p3 != (void*) v4) {
				if (*(float*) ((unsigned char*) *((void**) p2 + 0) + 0x1c) > *(float*) 0x4f53cc ||
					*(float*) ((unsigned char*) *((void**) p2 + 1) + 0x1c) > *(float*) 0x4f53cc ||
					*(float*) ((unsigned char*) *((void**) p2 + 2) + 0x1c) > *(float*) 0x4f53cc) {
					if (((*((unsigned char*) p2 + 0x26) & 4) != 0)) {
						fval = 0;
					}
					else {
						fval = (*(float*) ((unsigned char*) *((void**) p2 + 0) + 0x10) -
								*(float*) ((unsigned char*) *((void**) p2 + 1) + 0x10)) *
								   (*(float*) ((unsigned char*) *((void**) p2 + 0) + 0x14) -
									*(float*) ((unsigned char*) *((void**) p2 + 2) + 0x14)) -
							   (*(float*) ((unsigned char*) *((void**) p2 + 0) + 0x14) -
								*(float*) ((unsigned char*) *((void**) p2 + 1) + 0x14)) *
								   (*(float*) ((unsigned char*) *((void**) p2 + 0) + 0x10) -
									*(float*) ((unsigned char*) *((void**) p2 + 2) + 0x10));
					}
					if (fval == 0) {
						*(void**) ((unsigned char*) *(void**) 0xfc2dc8 + 4) = p2;
						if (p3 != 0) {
							*(*(unsigned int**) 0xfc2dc8) =
								(unsigned int) (((int) p3 - (int) *(unsigned char**) 0x5fcd60) >> 7) + 1;
							*((unsigned int*) p3 + 0x54 / 4) = *(unsigned int*) 0x5fcd68;
						}
						else {
							*(*(unsigned int**) 0xfc2dc8) = 0;
						}
						*((void**) p2 + 3) = *(void**) ((unsigned char*) local8 + 8);
						*(void***) 0xfc2dc8 = (void***) ((unsigned char*) *(void***) 0xfc2dc8 + 8);
						(*(unsigned int*) 0xfc2dcc)++;
					}
				}
			}
			p2 = (unsigned char*) p2 + 0x28;
			v3--;
		} while ((int) v3 != 0);
	}
	return 1;
}
