/* ADDRESS: GOLD 0x004713b0 */
int d2_RenderFormRecord(void)
{
	unsigned char* esi;
	int edi;
	short* s;
	int flags;
	int left;
	int top;
	int ebp;
	int diffY;
	int diffX;
	int fileId;
	int fileObj;
	int clipDX;
	int clipDY;
	int tileW;
	int tileH;
	unsigned char* entry;
	int rem;
	int q;
	float fx;
	float fy;
	int row;
	int col;
	int x;
	int y;
	int rows;
	int cols;
	int* glob;
	int dimX;
	int dimY;
	int x0;
	int y0;
	int tex;
	unsigned __int64 denom;
	float ratioX;
	float ratioY;
	int centerX;
	int centerY;
	int tmp;
	esi = (unsigned char*) ((int*) &esi)[10];
	edi = ((int*) &esi)[12];
	s = (short*) esi;

	flags = *(int*) (esi + 0xc);
	if ((flags & 0x400) != 0) {
		((int(__cdecl*)()) 0x408410)(s[2], s[3], s[4], s[5], edi);
	}
	flags = *(int*) (esi + 0xc);
	if ((flags & 0x400) == 0 && (flags & 1) == 0 && *(unsigned char*) 0x5fe71c != 1 && *(int*) (esi + 0x270) < 2 &&
		(flags & 0x1000) != 0) {
		tmp = *(int*) (esi + 0x20);
		((int(__cdecl*)()) 0x4080c0)(0, 0, s[4], s[5], tmp, s[2], s[3], edi);
	}
	if (*(int*) (esi + 0x270) == 2 && (*(int*) (esi + 0xc) & 0x1000) != 0 && *(unsigned char*) 0x5fe71c != 1) {
		tmp = *(int*) (esi + 0x20);
		((int(__cdecl*)()) 0x4080c0)(s[2], s[3], s[4], s[5], edi, 0, 0, tmp);
	}
	ebp = edi;
	left = *(int*) (esi + 0x398) + s[2];
	top = *(int*) (esi + 0x39c) + s[3];
	diffY = s[4] - *(int*) (esi + 0x3a0) - *(int*) (esi + 0x398);
	diffX = s[5] - *(int*) (esi + 0x3a4) - *(int*) (esi + 0x39c);
	if ((*(unsigned char*) (esi + 0xc) & 1) != 0) {
		if (*(int*) (esi + 0x270) == 2 && *(unsigned char*) 0x5fe71c != 1) {
			if (*(int*) 0x5fe5d8 != 0 && edi == *(int*) 0x5fe5dc) {
				((int(__cdecl*)()) 0x407d20)(*(int*) 0x5fe5dc);
				denom = (unsigned __int64) (unsigned int) *(int*) ((char*) *(int*) 0x5fe5d8 + 0x74);
				ratioX = (float) diffX / (float) (__int64) denom;
				centerX = top + diffX / 2;
				ratioY = (float) diffY / (float) (__int64) denom;
				centerY = left + diffY / 2;
				((int(__cdecl*)(int, int, int, int, float, float, int)
				) 0x4d6ec0)(*(int*) 0x5fe5d8, centerY, centerX, 0, ratioX, ratioY, *(int*) (esi + 0x394));
				((int(__cdecl*)()) 0x407c60)(*(int*) 0x5fe5dc);
			}
			else {
				((int(__cdecl*)()) 0x40baa0)(s[2], s[3], s[4], s[5], edi);
			}
		}
		if ((*(int*) (esi + 0xc) & 0x1000) != 0) {
			((int(__cdecl*)()) 0x4080c0)(s[2], s[3], s[4], s[5], edi, 0, 0, *(int*) (esi + 0x24));
		}
	}
	if ((*(unsigned char*) (esi + 0xc) & 1) != 0 && *(unsigned char*) 0x5fe71c == 1) {
		ebp = edi;
		if (*(int*) 0x5fe5d8 != 0 && ebp == *(int*) 0x5fe5dc) {
			((int(__cdecl*)()) 0x407d20)(*(int*) 0x5fe5dc);
			denom = (unsigned __int64) (unsigned int) *(int*) ((char*) *(int*) 0x5fe5d8 + 0x74);
			ratioX = (float) diffX / (float) (__int64) denom;
			centerX = top + diffX / 2;
			ratioY = (float) diffY / (float) (__int64) denom;
			centerY = left + diffY / 2;
			((int(__cdecl*)(int, int, int, int, float, float, int)
			) 0x4d6ec0)(*(int*) 0x5fe5d8, centerY, centerX, 0, ratioX, ratioY, *(int*) (esi + 0x394));
			((int(__cdecl*)()) 0x407c60)(*(int*) 0x5fe5dc);
		}
		else {
			((int(__cdecl*)()) 0x40baa0)(s[2], s[3], s[4], s[5], ebp);
		}
	}
	else {
		ebp = edi;
	}
	if (*(int*) (esi + 0x390) != 0 && ebp == *(int*) 0x5fe5dc) {
		((int(__cdecl*)()) 0x407d20)(*(int*) 0x5fe5dc);
		tex = *(int*) (esi + 0x390);
		denom = (unsigned __int64) (unsigned int) *(int*) ((char*) tex + 0x74);
		ratioX = (float) diffX / (float) (__int64) denom;
		centerX = top + diffX / 2;
		ratioY = (float) diffY / (float) (__int64) denom;
		centerY = left + diffY / 2;
		((int(__cdecl*)(int, int, int, int, float, float, int)
		) 0x4d6ec0)(tex, centerY, centerX, 0, ratioX, ratioY, *(int*) (esi + 0x394));
		((int(__cdecl*)()) 0x407c60)(*(int*) 0x5fe5dc);
	}
	if ((*(unsigned char*) (esi + 0xc) & 2) != 0) {
		((int(__cdecl*)()) 0x408830)(s[2], s[3], s[4] - 1, s[5] - 1, 0xff, 0xff, 0xff, ebp);
	}
	fileId = *(int*) (esi + 0x388);
	if (fileId != -1) {
		fileObj = ((int(__cdecl*)()) 0x4f7cf0)(fileId);
		if (fileObj != 0) {
			tex = *(int*) 0x5fed64;
			dimY = *(int*) 0x5fed6c;
			dimX = *(int*) 0x5fed68;
			x0 = *(int*) 0x5fed60;
			clipDY = 0;
			clipDX = 0;
			if ((*(unsigned char*) (esi + 0xc) & 4) != 0) {
				tmp = ((int(__cdecl*)()) 0x4f7cf0)(*(int*) (esi + 0x278));
				tmp = ((int(__cdecl*)()) 0x40b7b0)(tmp, 4);
				clipDY = *(unsigned short*) ((char*) tmp + 0xa);
				tmp = ((int(__cdecl*)()) 0x4f7cf0)(*(int*) (esi + 0x278));
				tmp = ((int(__cdecl*)()) 0x40b7b0)(tmp, 6);
				clipDX = *(unsigned short*) ((char*) tmp + 6);
			}
			((int(__cdecl*)()) 0x40b780)(s[2] + clipDX, s[3] + clipDY, s[4] - clipDX + s[2], s[5] - clipDY + s[3]);
			entry = (unsigned char*) *(int*) 0x5fe7a0 + *(int*) (esi + 0x388) * 84;
			if (*(int*) (esi + 0x248) >= 0) {
				tmp = s[3] - *(int*) (esi + 0x248) % *(short*) (entry + 0x52);
			}
			else {
				tmp = s[3] - *(int*) (esi + 0x248) % *(short*) (entry + 0x52) - *(short*) (entry + 0x52);
			}
			row = 0;
			while ((float) row < (float) (s[5] / *(short*) (entry + 0x52)) + 1.5f) {
				col = 0;
				while ((float) col < (float) (s[4] / *(short*) (entry + 0x50)) + 1.5f) {
					((int(__cdecl*)()) 0x40b330)(
						s[2] + clipDX + col * *(short*) (entry + 0x50),
						tmp + row * *(short*) (entry + 0x52) + clipDY,
						edi,
						fileObj,
						0
					);
					col++;
				}
				row++;
			}
			((int(__cdecl*)()) 0x40b780)(tex, dimY, dimX, x0);
		}
	}
	if (*(int*) (esi + 0x38c) != 0) {
		dimY = *(int*) ((char*) *(int**) 0x6ed930 + 8);
		dimX = *(int*) ((char*) *(int**) 0x6ed930 + 4);
		((int(__cdecl*)()) 0x408910)(s[2], s[3], s[4], s[5], edi);
		if (*(int*) (esi + 0x248) >= 0) {
			y0 = s[3] - *(int*) (esi + 0x248) % dimY;
		}
		else {
			y0 = s[3] - *(int*) (esi + 0x248) % dimY - dimY;
		}
		if (*(int*) (esi + 0x258) >= 0) {
			x0 = s[2] - *(int*) (esi + 0x258) % dimX;
		}
		else {
			x0 = s[2] - *(int*) (esi + 0x258) % dimX - dimX;
		}
		rows = s[5] / dimY + 2;
		cols = s[4] / dimX + 2;
		while (rows > 0) {
			if (cols > 0) {
				col = cols;
				x = x0;
				while (col > 0) {
					((int(__cdecl*)()) 0x4080c0)(
						0,
						0,
						*(int*) ((char*) *(int**) 0x6ed930 + 4),
						*(int*) ((char*) *(int**) 0x6ed930 + 8),
						*(int*) 0x6ed930,
						x,
						y0,
						dimY
					);
					x += dimX;
					col--;
				}
			}
			y0 += dimY;
			rows--;
		}
		((int(__cdecl*)()) 0x408910)(0, 0, *(short*) 0x5fe5e0, *(short*) 0x5fe5e4, edi);
	}
	tex = *(int*) (esi + 0x28);
	if (tex != 0) {
		tex = ((int(__cdecl*)()
		) 0x407d90)(0, 0, *(int*) ((char*) tex + 4), *(int*) ((char*) tex + 8), tex, s[2], s[3], edi, 1);
	}
	return tex;
}
