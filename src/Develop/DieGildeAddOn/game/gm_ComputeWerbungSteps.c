/* ADDRESS: GOLD 0x005c6770 */
int gm_ComputeWerbungSteps(void)
{
	int buf[0x88] = {0};
	float A;
	float B;
	float C;

	register void* obj1;
	register void* obj2;
	register void* tmp;
	register int i;
	A = 0.0f;
	B = 0.0f;
	buf[1] = 1;
	obj1 = (*(void*(__cdecl*) (int) ) 0xfff3f680)(((int*) buf)[137]);
	obj2 = (*(void*(__cdecl*) (int) ) 0xfff3f680)(((int*) buf)[138]);
	if (!obj1 || !obj2) {
		return 0;
	}
	tmp = *(void**) ((char*) obj2 + 0x60);
	tmp = (*(void*(__cdecl*) (int) ) 0xfff3f680)((int) tmp);
	if (tmp) {
		B = (float) ((*(int(__cdecl*)(unsigned short)) 0xfff43ed0)(*(unsigned short*) tmp) / 2);
	}
	tmp = *(void**) ((char*) obj2 + 0x64);
	tmp = (*(void*(__cdecl*) (int) ) 0xfff3f680)((int) tmp);
	if (tmp) {
		A = (float) ((*(int(__cdecl*)(unsigned short)) 0xfff43ed0)(*(unsigned short*) tmp) / 2);
	}
	C = (float) (*(int(__cdecl*)(unsigned short)) 0xfff43ed0)(*(unsigned short*) obj2);
	C = C > 0.0f ? (float) (*(int(__cdecl*)(unsigned short)) 0xfff43ed0)(*(unsigned short*) obj2) : 0.0f;
	C = C > (B > A ? B : A) ? (B > A ? B : A) : C;
	A = (float) (*(int(__cdecl*)(unsigned short)) 0xfff43ed0)(*(unsigned short*) obj1);
	A = A > C ? 1.0f : 1.0f + ((C - A) / C) * 5.0f;
	((float*) buf)[2] = (100.0f - (*(float(__cdecl*)(int, int, int)
								  ) 0xfff45de0)((int) *(unsigned short*) obj1, (int) *(unsigned short*) obj2, 1)) *
							0.05f +
						1.0f;
	A = (1.0f - (30.0f < (15.0f < (*(float(__cdecl*)(unsigned short)) 0xfff3f6c0)(*(unsigned short*) obj2)
							  ? (*(float(__cdecl*)(unsigned short)) 0xfff3f6c0)(*(unsigned short*) obj2)
							  : 15.0f)
					 ? 30.0f
					 : (15.0f < (*(float(__cdecl*)(unsigned short)) 0xfff3f6c0)(*(unsigned short*) obj2)
							? (*(float(__cdecl*)(unsigned short)) 0xfff3f6c0)(*(unsigned short*) obj2)
							: 15.0f)) *
					*(float*) 0x5ed0ec) *
			4.0f +
		1.0f + B + A;
	for (i = 0; i < 5; i++) {
		A += (float) ((unsigned char*) obj2)[128 + i] * (1.0f / 252.0f);
	}
	if ((*(int(__cdecl*)(void*, int, void*)) 0xfff31a50)(obj1, 0x10, buf) & 2) {
		A *= 0.5f;
	}
	A = (A > 2.0f ? A : 2.0f) < 15.0f ? (A > 2.0f ? A : 2.0f) : 15.0f;
	return (int) (*(float(__cdecl*)(float)) 0xfff17ef8)(A);
}
