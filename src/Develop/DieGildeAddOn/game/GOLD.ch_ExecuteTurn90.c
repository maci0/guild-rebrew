/* ADDRESS: GOLD 0x00406e60 */
int __cdecl ch_ExecuteTurn90(void)
{
	extern float flt_pi;
	extern float d3_TwoPi;
	extern float d3_NegPi;
	extern double dbl_0_2;
	extern int d3_UnitAxisVectors;
	struct Cmd {
		int v[3];
	} cmd;
	int buf[51];
	int* e;
	int* self;
	int* t;
	int z;
	int* b;
	float tmp;
	self = *(int**) &buf[51];
	e = (int*) self[5];
	if ((e[28] != 0 || e[31] != 0) && *(unsigned char*) ((char*) self + 0xf0) == 0) {
		self[3] = -1;
		return;
	}
	if (self[3] == 0) {
		*(float*) &buf[0] = (float) self[12] * *(float*) 0x5eb7e0;
		if (self[13] != 0) {
			((int(__cdecl*)(int, int, int*)) 0x519a0)(e[13], (int) &d3_UnitAxisVectors, &buf[4]);
			*(float*) &buf[0] =
				-((float(__cdecl*)(int, int*)) 0x4cb80)((int) &d3_UnitAxisVectors, &buf[7]) - *(float*) &buf[5];
			if (*(float*) &buf[0] > flt_pi) {
				*(float*) &buf[0] -= d3_TwoPi;
			}
			else if (*(float*) &buf[0] < d3_NegPi) {
				*(float*) &buf[0] = *(float*) &buf[0] + d3_TwoPi;
			}
		}
		else {
			self[6] = 0;
			*(float*) &self[7] = *(float*) &buf[0];
			self[8] = 0;
			self[6] = *(int*) ((char*) *(int*) ((char*) e + 0x34) + 0x84);
			*(float*) &self[7] = *(float*) &buf[0] + *(float*) ((char*) *(int*) ((char*) e + 0x34) + 0x88);
			self[8] = *(int*) ((char*) *(int*) ((char*) e + 0x34) + 0x8c);
		}
		if (*(float*) &buf[0] < dbl_0_2) {
			if (*(float*) &buf[0] < *(double*) 0x5eb7c8) {
				e[28] = ((int(__cdecl*)(int, char*, int)) 0xffffd640)(self[5], (char*) 0x5f1a30, 1);
			}
		}
		else {
			e[28] = ((int(__cdecl*)(int, char*, int)) 0xffffd640)(self[5], (char*) 0x5f1a18, 1);
		}
		*(unsigned char*) ((char*) self + 0xf0) = 1;
		if (e[28] != 0) {
			t = *(int**) ((char*) e[28] + 0x68);
			b = (int*) (((t[82] * 3) << 6) + *(int*) ((char*) t + 0x15c));
			buf[6] = *(int*) ((char*) b - 0x8c);
			buf[5] = *(int*) ((char*) b - 0x90);
			buf[1] = 0;
			buf[8] = *(int*) ((char*) b - 0xc0) - 30;
			buf[3] = 0;
			z = buf[3];
			buf[13] = z;
			buf[14] = z;
			buf[15] = z;
			buf[9] = z;
			buf[10] = z;
			buf[11] = z;
			buf[31] = z;
			buf[32] = z;
			buf[33] = z;
			((unsigned char*) &buf[1])[1] |= 0x14;
			((unsigned char*) &buf[1])[1] |= 8;
			((unsigned char*) &buf[3])[0] |= 2;
			cmd.v[0] = buf[1];
			cmd.v[1] = 0;
			cmd.v[2] = buf[3];
			buf[37] = -*(float*) &buf[6];
			buf[35] = *(float*) &buf[0] - *(float*) &buf[5];
			buf[36] = -*(float*) ((char*) b - 0x94);
			e[30] = ((int(__cdecl*)(int, struct Cmd, int, int*)
			) 0x2cf10)(*(int*) ((char*) self[5] + 0x34), cmd, 2, &buf[8]);
			return e[30];
		}
		buf[8] = 8;
		buf[1] = 0;
		buf[3] = buf[1];
		((unsigned char*) &buf[1])[1] |= 0x14;
		((unsigned char*) &buf[1])[1] |= 8;
		((unsigned char*) &buf[3])[0] |= 2;
		cmd.v[0] = buf[1];
		cmd.v[1] = 0;
		cmd.v[2] = buf[3];
		z = buf[1];
		buf[13] = z;
		buf[14] = z;
		buf[15] = z;
		buf[9] = z;
		buf[10] = z;
		buf[11] = z;
		buf[31] = z;
		buf[32] = z;
		buf[33] = z;
		buf[35] = z;
		buf[37] = z;
		e[30] =
			((int(__cdecl*)(int, struct Cmd, int, int*)) 0x2cf10)(*(int*) ((char*) self[5] + 0x34), cmd, 2, &buf[8]);
		return e[30];
	}
L_2ea:
	if (e[30] != 0 && (*(unsigned char*) ((char*) e[30] + 0x2d) & 0x20) != 0) {
		((int(__cdecl*)(int)) 0x2ccb0)(e[13]);
		e[30] = 0;
		if (e[28] == 0) {
			((int(__cdecl*)(int)) 0xffffd940)((int) self);
			self = 0;
		}
	}
	if (e[28] != 0 && (*(unsigned char*) ((char*) e[28] + 0x6d) & 0x20) != 0) {
		((int(__cdecl*)(int, int)
		) 0x2e8e0)(*(int*) ((char*) *(int*) ((char*) self[5] + 0x34) + 0x1ec) + 0xf4, *(int*) ((char*) e[28] + 0x68));
		((int(__cdecl*)(int, int*)) 0x34a00)(*(int*) ((char*) self[5] + 0x34), (int*) ((char*) self + 0x18));
		((int(__cdecl*)(int)) 0x2ccb0)(*(int*) ((char*) self[5] + 0x34));
		e[30] = 0;
		((int(__cdecl*)(int)) 0xffffd940)((int) self);
		return;
	}
	if (e[28] == 0 && e[30] == 0 && self != 0) {
		((int(__cdecl*)(int)) 0xffffd940)((int) self);
	}
	return;
}
