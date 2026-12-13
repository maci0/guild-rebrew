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
	void** pp;
	void** v0;
	void* v1;
	void* v2;
	unsigned int v3;
	unsigned int v4;
	unsigned int v5;
	float fval;
	unsigned short fstat;
	void* p1;
	void* p2;
	void* p3;
	unsigned int i;
	int* pInt;
	char* pChar;

	pp = (void**) &local14;
	p1 = pp[3];
	p2 = pp[4];
	local14 = *(void**) ((char*) p1 + 0x1cc);
	if (local14) {
		if (p1 != *(void**) 0x633448) {
			v3 = (*(unsigned int(__cdecl*)(void*, unsigned int)) 0x454f60)(p1, (unsigned int) p2);
			((char*) p1)[0x211] =
				(char) ((((v3 << 6) ^ (unsigned char) ((char*) p1)[0x211]) & 64) ^ (unsigned char) ((char*) p1)[0x211]);
			local10 = ((char*) p1)[0x211];
			((char*) p1)[0x211] = local10;
			if ((local10 & 64) != 0) {
				if ((((char*) p2)[0x28] & 2) != 0 || (((char*) p1)[0x210] & 8) != 0) {
					local10 = 1;
				}
				else {
					local10 = 0;
				}
				p3 = *(void**) ((char*) p1 + 0x1ec);
				if (local14 != *(void**) ((char*) p3 + 0x968)) {
					if (*(void**) ((char*) p3 + 0x968) != 0) {
						(*(void(__cdecl*)(void*)) 0x4526cd)(*(void**) ((char*) *(void**) ((char*) p1 + 0x1ec) + 0x960));
						*(void**) ((char*) *(void**) ((char*) p1 + 0x1ec) + 0x960) = 0;
						(*(void(__cdecl*)(void*)) 0x4526cd)(*(void**) ((char*) *(void**) ((char*) p1 + 0x1ec) + 0x964));
						*(void**) ((char*) *(void**) ((char*) p1 + 0x1ec) + 0x964) = 0;
					}
					*(void**) ((char*) *(void**) ((char*) p1 + 0x1ec) + 0x968) = local14;
					v4 = *(unsigned int*) ((char*) local14 + 8);
					cbMemCpy = (v4 + v4 * 4) << 4;
					*(void**) ((char*) *(void**) ((char*) p1 + 0x1ec) + 0x960) =
						(*(void*(__cdecl*) (unsigned long, unsigned int) ) 0x4524b0)(cbMemCpy, 0x5fcd6c);
					v5 = *(unsigned int*) ((char*) local14 + 0xc);
					cbMemCpy2 = (v5 + v5 * 4) << 3;
					*(void**) ((char*) *(void**) ((char*) p1 + 0x1ec) + 0x964) =
						(*(void*(__cdecl*) (unsigned long, unsigned int) ) 0x4524b0)(cbMemCpy2, 0x5fcd54);
					local4 = *(unsigned char**) ((char*) *(void**) ((char*) p1 + 0x1ec) + 0x964);
					local0 = *(unsigned char**) ((char*) local14 + 4);
					pInt = (int*) local4;
					while (cbMemCpy2-- != 0) {
						*local4++ = *local0++;
					}
					if ((int) *(unsigned int*) ((char*) local14 + 0xc) > 0) {
						v3 = 0;
						pInt = (int*) lpMemCpyDest;
						do {
							pChar = *(char**) ((char*) pInt + 0x10);
							pChar += 0x18;
							v4 = 3;
							do {
								pInt[3 - v4] =
									(int) ((unsigned int) *(int*) pChar * 80 +
										   (unsigned int) *(void**) ((char*) *(void**) ((char*) p1 + 0x1ec) + 0x960));
								pChar += 4;
							} while (--v4 != 0);
							v3++;
							pInt = (int*) ((char*) pInt + 0x28);
						} while ((int) v3 < (int) *(unsigned int*) ((char*) local14 + 0xc));
					}
					local10 = 1;
				}
				if ((((char*) p1)[0x210] & 16) != 0 ||
					(((char*) *(void**) ((char*) p1 + 0x1ec) + 0x96d)[0] & 64) != 0) {
					((void(__cdecl*)(void*, void*, void*))(*(void***) local14
					)[124])(p1, local14, (char*) *(void**) ((char*) p1 + 0x1ec) + 0x48);
					((char*) p1)[0x210] = (char) (((char*) p1)[0x210] & 0xef);
					local10 = 1;
				}
				if (local10 != 0) {
					local0 = (unsigned char*) local14;
					cbMemCpy =
						((*(unsigned int*) ((char*) local14 + 8) + *(unsigned int*) ((char*) local14 + 8) * 4) << 4);
					local4 = *(unsigned char**) ((char*) *(void**) ((char*) p1 + 0x1ec) + 0x960);
					while (cbMemCpy-- != 0) {
						*local4++ = *local0++;
					}
					((void(__cdecl*)(void*, unsigned int, int))(*(void***) p2
					)[5])((char*) *(void**) ((char*) p1 + 0x1ec), *(unsigned int*) ((char*) local14 + 8), 0);
				}
				else if ((int) *(unsigned int*) ((char*) local14 + 8) > 0) {
					pInt = (int*) ((char*) *(void**) ((char*) *(void**) ((char*) p1 + 0x1ec) + 0x960) + 8);
					pChar = (char*) local14 + 0x40;
					v3 = *(unsigned int*) ((char*) local14 + 8);
					do {
						*(int*) ((char*) pInt + 0x38) = *(int*) pChar;
						if (!(*(float*) pInt < *(float*) 0xfc5338)) {
							*(float*) 0xfc5338 = *(float*) pInt;
						}
						pChar = pChar + 0x50;
						pInt = (int*) ((char*) pInt + 0x50);
					} while (--v3 != 0);
				}
				v3 = *(unsigned int*) 0xfe73f8 - *(unsigned int*) 0xfc2dcc;
				v4 = *(unsigned int*) ((char*) local14 + 0xc);
				if ((int) v4 < (int) v3) {
					v3 = v4;
				}
				if ((int) v3 > 0) {
					i = v3;
					pInt = *(int**) ((char*) *(void**) ((char*) p1 + 0x1ec) + 0x964);
					v5 = *(unsigned int*) ((char*) p2 + 0xc);
					do {
						v0 = (void**) *(void**) ((char*) pInt + 0x14);
						v1 = *(void**) ((char*) pInt);
						v2 = *(void**) ((char*) pInt + 4);
						local0 = *(unsigned char**) ((char*) pInt + 8);
						if ((void*) v0 != (void*) v5 &&
							(*(float*) ((char*) v1 + 0x1c) < 1e-7f || *(float*) ((char*) v2 + 0x1c) < 1e-7f ||
							 *(float*) ((char*) local0 + 0x1c) < 1e-7f) &&
							((((char*) pInt)[0x26] & 4) != 0 ||
							 (*(float*) ((char*) v1 + 0x10) - *(float*) ((char*) v2 + 0x10)) *
									 (*(float*) ((char*) v1 + 0x14) - *(float*) ((char*) local0 + 0x14)) ==
								 (*(float*) ((char*) v1 + 0x14) - *(float*) ((char*) v2 + 0x14)) *
									 (*(float*) ((char*) v1 + 0x10) - *(float*) ((char*) local0 + 0x10)))) {
							pChar = *(char**) 0xfc2dc8;
							*(void**) (pChar + 4) = pInt;
							if (v0 != 0) {
								*(unsigned int*) pChar =
									(unsigned int) ((((int) v0 - (int) *(void**) 0x632dc0) >> 7) + 1);
								*(unsigned int*) ((char*) v0 + 0x54) = *(unsigned int*) 0x632dc4;
							}
							else {
								*(unsigned int*) pChar = 0;
							}
							*(void**) ((char*) pInt + 0xc) = *(void**) ((char*) p2 + 8);
							*(char**) 0xfc2dc8 = *(char**) 0xfc2dc8 + 8;
							*(unsigned int*) 0xfc2dcc = *(unsigned int*) 0xfc2dcc + 1;
						}
						pInt = (int*) ((char*) pInt + 0x28);
					} while (--i != 0);
				}
			}
		}
	}
	return 1;
}
