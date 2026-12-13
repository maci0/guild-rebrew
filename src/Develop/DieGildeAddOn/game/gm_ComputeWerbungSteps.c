/* ADDRESS: GOLD 0x005c6770 */
int gm_ComputeWerbungSteps(void)
{
	int buf[0x88];
	float f8;
	float fC;
	float f10;
	int i;
	void* p1;
	void* p2;
	void* p3;
	float t;
	float u;
	int n;

	f8 = 0.0f;
	for (i = 0; i < 0x88; i++) {
		buf[i] = 0;
	}
	f10 = 0.0f;
	buf[0] = 1;
	p1 = ((void*(__cdecl*) (unsigned short) ) 0xfff3f680)((unsigned short) ((int*) ((char*) buf + 0x224))[0]);
	p2 = ((void*(__cdecl*) (unsigned short) ) 0xfff3f680)((unsigned short) ((int*) ((char*) buf + 0x228))[0]);
	if (p1 == 0 || p2 == 0) {
		return 0;
	}
	p3 = ((void*(__cdecl*) (int) ) 0xfff3f680)(*(int*) ((char*) p2 + 0x60));
	if (p3 != 0) {
		f10 = (float) (((int(__cdecl*)(unsigned short)) 0xfff43ed0)(*(unsigned short*) p3) / 2);
	}
	p3 = ((void*(__cdecl*) (int) ) 0xfff3f680)(*(int*) ((char*) p2 + 0x64));
	if (p3 != 0) {
		f8 = (float) (((int(__cdecl*)(unsigned short)) 0xfff43ed0)(*(unsigned short*) p3) / 2);
	}
	fC = 0.0f;
	if ((float) ((int(__cdecl*)(unsigned short)) 0xfff43ed0)(*(unsigned short*) p2) >= fC) {
		fC = (float) ((int(__cdecl*)(unsigned short)) 0xfff43ed0)(*(unsigned short*) p2);
	}
	f10 = (float) ((int(__cdecl*)(unsigned short)) 0xfff43ed0)(*(unsigned short*) p2);
	if (f8 <= f10) {
		if (f8 <= fC) {
			fC = f10;
		};
	}
	else {
		f10 = f8;
		if (f10 <= fC) {
			fC = f10;
		}
	}
	if (fC < f8) {
		fC = f8;
	}
	if (fC < f10) {
		fC = f10;
	}
	fC = f8;
	if (f10 < fC) {
		fC = f10;
	}
	fC = (float) ((int(__cdecl*)(unsigned short)) 0xfff43ed0)(*(unsigned short*) p1);
	if (f8 >= fC) {
		f8 = 1.0f;
	}
	else {
		f8 = 1.0f + (fC - f8) / fC * 5.0f;
	}
	t = 100.0f - ((float(__cdecl*)(unsigned short, unsigned short, int)
				 ) 0xfff45de0)(*(unsigned short*) p2, *(unsigned short*) p1, 1);
	u = 1.0f + 0.05f * t;
	if (((float(__cdecl*)(unsigned short)) 0xfff3f6c0)(*(unsigned short*) p2) < 15.0f) {
		if (!(((float(__cdecl*)(unsigned short)) 0xfff3f6c0)(*(unsigned short*) p2) > 30.0f)) {
			u = 30.0f;
		}
	}
	else if (((float(__cdecl*)(unsigned short)) 0xfff3f6c0)(*(unsigned short*) p2) >= 15.0f) {
		u = 15.0f;
	}
	else {
		u = ((float(__cdecl*)(unsigned short)) 0xfff3f6c0)(*(unsigned short*) p2);
	}
	t = (1.0f - u * *(float*) 0x5ed0ec) * 4.0f;
	t += 1.0f;
	t += f10;
	t += f8;
	n = 0;
	do {
		i = *(unsigned char*) ((char*) p2 + n + 0x80);
		t += (float) i * (1.0f / 252.0f);
		n++;
	} while (n < 5);
	f8 = t;
	if (((int(__cdecl*)(int, void*, int*)) 0xfff31a50)(0x10, p1, buf) & 2) {
		f8 *= 0.5f;
	}
	if (f8 <= 2.0f && f8 < 15.0f) {
		return (int) (*(float*) 0x5ed0ec * 15.0f);
	}
	if (f8 > 2.0f) {
		return (int) (*(float*) 0x5ed0ec * 2.0f);
	}
	if (!(f8 <= 2.0f)) {
		return (int) (*(float*) 0x5ed0ec * 2.0f);
	}
	return (int) (*(float*) 0x5ed0ec * 15.0f);
}
