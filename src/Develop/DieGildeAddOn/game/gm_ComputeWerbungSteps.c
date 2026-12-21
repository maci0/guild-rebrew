/* ADDRESS: GOLD 0x005c6770 */
/* ADDRESS: GOLDDE 0x005c6620 */
int gm_ComputeWerbungSteps(void)
{
	float f60;
	float f64;
	float w;
	int buf[136];
	int* obj1;
	int* obj2;
	int* p;
	int tmp;
	int i;
	float sel;
	int flag;
	f64 = 0.0f;
	for (i = 0; i < 136; i++) {
		buf[i] = 0;
	}
	buf[0] = 1;
	f60 = 0.0f;
	obj1 = ((int*(__cdecl*) (int) ) 0xfff3f680)(buf[137]);
	obj2 = ((int*(__cdecl*) (int) ) 0xfff3f680)(buf[139]);
	if (obj1 == 0 || obj2 == 0) {
		return 0;
	}
	p = ((int*(__cdecl*) (int) ) 0xfff3f680)(*(int*) ((char*) obj2 + 0x60));
	if (p != 0) {
		tmp = ((int(__cdecl*)(unsigned short)) 0xfff43ed0)(*(unsigned short*) p);
		f60 = (float) (tmp / 2);
	}
	p = ((int*(__cdecl*) (int) ) 0xfff3f680)(*(int*) ((char*) obj2 + 0x64));
	if (p != 0) {
		tmp = ((int(__cdecl*)(unsigned short)) 0xfff43ed0)(*(unsigned short*) p);
		f64 = (float) (tmp / 2);
	}
	w = (float) ((int(__cdecl*)(unsigned short)) 0xfff43ed0)(*(unsigned short*) obj2) > 0.0f
			? (float) ((int(__cdecl*)(unsigned short)) 0xfff43ed0)(*(unsigned short*) obj2)
			: 0.0f;
	w = w > (f60 > f64 ? f60 : f64) ? w : (f60 > f64 ? f60 : f64);
	tmp = ((int(__cdecl*)(unsigned short)) 0xfff43ed0)(*(unsigned short*) obj1);
	f64 = (float) tmp > w ? 1.0f : ((w - (float) tmp) / w) * 5.0f + 1.0f;
	f60 =
		(100.0f - ((float(__cdecl*)(int, int, int)) 0xfff45de0)(*(unsigned short*) obj1, *(unsigned short*) obj2, 1)) *
			0.05f +
		1.0f;
	sel =
		(30.0f < (((float(__cdecl*)(unsigned short)) 0xfff3f6c0)(*(unsigned short*) obj2) > 15.0f
					  ? ((float(__cdecl*)(unsigned short)) 0xfff3f6c0)(*(unsigned short*) obj2)
					  : 15.0f)
			 ? 30.0f
			 : (((float(__cdecl*)(unsigned short)) 0xfff3f6c0)(*(unsigned short*) obj2) > 15.0f
					? ((float(__cdecl*)(unsigned short)) 0xfff3f6c0)(*(unsigned short*) obj2)
					: 15.0f));
	w = (1.0f - sel * *(float*) 0x5ed0ec) * 4.0f + 1.0f;
	f64 = w + f60 + f64;
	for (i = 0; i < 5; i++) {
		tmp = *(unsigned char*) (((char*) obj2 + 0x80)[i]);
		f64 += (float) tmp * (1.0f / 252.0f);
	}
	flag = ((int(__cdecl*)(int, int*, int*)) 0xfff31a50)(16, obj1, buf);
	if ((flag & 2) != 0) {
		f64 *= 0.5f;
	}
	f64 = ((f64 > 2.0f ? f64 : 2.0f) < 15.0f ? (f64 > 2.0f ? f64 : 2.0f) : 15.0f);
	return (int) f64;
}
