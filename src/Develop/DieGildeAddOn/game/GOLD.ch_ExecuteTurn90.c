/* ADDRESS: GOLD 0x00406e60 */
int __cdecl ch_ExecuteTurn90(void)
{
	char* esi;
	char* edi;
	float tmp;
	float angle;
	int eax;
	int ecx;
	int edx;
	float f1;
	float f2;
	int i1;
	int i2;
	int i3;
	int big[47];
	int vec[3];
	edi = *(char**) (esi + 0x14);
	if (*(int*) (edi + 0x70) != 0) {
		goto L_1f;
	}
	if (*(int*) (edi + 0x7c) == 0) {
		goto L_38;
	}
L_1f:
	if (*(unsigned char*) (esi + 0xf0) == 0) {
		*(int*) (esi + 0xc) = -1;
		return;
	}
L_38:
	if (*(int*) (esi + 0xc) == 0) {
		goto L_be;
	}
	goto L_2ea;
L_be:
	tmp = (float) *(int*) (esi + 0x30) * *(float*) 0x5eb7e0;
	if (*(int*) (esi + 0x34) != 0) {
		(*(void(__cdecl**)(int, int, int*)) 0x519a0)(*(int*) (edi + 0x34), 0x5ea9c0, vec);
		tmp = -(*(float(__cdecl**)(int, int*)) 0x4cb80)(0x5ea9c0, big) - *(float*) &vec[0];
		if (tmp > *(float*) 0x5eb7c0) {
			tmp = tmp - *(float*) 0x5eb7a8;
		}
		else if (tmp < *(float*) 0x5eb7b0) {
			tmp = tmp + *(float*) 0x5eb7a8;
		}
		angle = tmp;
	}
	else {
		*(int*) (esi + 0x18) = 0;
		*(float*) (esi + 0x1c) = tmp;
		*(int*) (esi + 0x20) = 0;
		ecx = *(int*) (edi + 0x34);
		*(int*) (esi + 0x18) = *(int*) (ecx + 0x84);
		*(float*) (esi + 0x1c) = tmp + *(float*) (*(int*) (edi + 0x34) + 0x88);
		*(int*) (esi + 0x20) = *(int*) (*(int*) (edi + 0x34) + 0x8c);
		angle = tmp;
	}
	if (angle <= *(double*) 0x66d2e0) {
		if (angle < *(double*) 0x5eb7c8) {
			*(int*) (edi + 0x70) =
				(*(int(__cdecl**)(int, char*, int)) 0xffffd640)(*(int*) (esi + 0x14), (char*) 0x5f1a30, 1);
		}
	}
	else {
		*(int*) (edi + 0x70) =
			(*(int(__cdecl**)(int, char*, int)) 0xffffd640)(*(int*) (esi + 0x14), (char*) 0x5f1a18, 1);
	}
L_13a:
	*(unsigned char*) (esi + 0xf0) = 1;
	if (*(int*) (edi + 0x70) != 0) {
		eax = *(int*) (edi + 0x70);
		eax = *(int*) (eax + 0x68);
		ecx = *(int*) (eax + 0x148);
		eax = *(int*) (eax + 0x15c);
		edx = ecx + ecx * 2;
		edx <<= 6;
		eax += edx;
		i1 = *(int*) (eax - 0x8c);
		i2 = *(int*) (eax - 0x90);
		f1 = *(float*) (eax - 0x94);
		i3 = *(int*) (eax - 0xc0);
		vec[2] = i1;
		edx = 0;
		vec[1] = i2;
		vec[0] = edx;
		i3 = i3 - 30;
		f1 = -f1;
		f2 = tmp - *(float*) &i2;
		ecx = edx;
		big[0] = i3;
		vec[2] = edx;
		big[1] = ecx;
		big[2] = ecx;
		big[3] = vec[2];
		*(float*) &big[4] = f2;
		big[5] = i1;
		big[6] = vec[1];
		big[7] = ecx;
		*(float*) &big[8] = f1;
		big[9] = ecx;
		big[10] = ecx;
		*(int*) (edi + 0x78) =
			(*(int(__cdecl**)(int, int*, int, int*)) 0x2cf10)(*(int*) (*(int*) (esi + 0x14) + 0x34), big, 2, big);
		return;
	}
	ecx = 0;
	big[0] = 8;
	vec[0] = ecx;
	eax = ecx;
	vec[1] = ecx;
	big[1] = eax;
	big[2] = eax;
	big[3] = eax;
	vec[0] = *(int*) (edi + 0x34);
	vec[1] = eax;
	vec[2] = eax;
	big[4] = eax;
	big[5] = eax;
	big[6] = eax;
	big[7] = eax;
	big[8] = eax;
	big[9] = eax;
	big[10] = eax;
	*(int*) (edi + 0x78) = (*(int(__cdecl**)(int, int*, int, int*)) 0x2cf10)(vec[0], big, 2, big);
	return;
L_2ea:
	eax = *(int*) (edi + 0x78);
	if (eax != 0 && (*(unsigned char*) (eax + 0x2d) & 0x20) != 0) {
		(*(void(__cdecl**)(int)) 0x2ccb0)(*(int*) (edi + 0x34));
		eax = *(int*) (edi + 0x70);
		*(int*) (edi + 0x78) = 0;
		if (eax == 0) {
			(*(void(__cdecl**)(char*)) 0xffffd940)(esi);
			esi = 0;
		}
	}
	eax = *(int*) (edi + 0x70);
	if (eax != 0 && (*(unsigned char*) (eax + 0x6d) & 0x20) != 0) {
		edx = *(int*) (esi + 0x14);
		(*(void(__cdecl**)(int, int)) 0x2e8e0)(*(int*) (*(int*) (edx + 0x34) + 0x1ec) + 0xf4, *(int*) (eax + 0x68));
		(*(void(__cdecl**)(int, char*)) 0x34a00)(*(int*) (*(int*) (esi + 0x14) + 0x34), esi + 0x18);
		(*(void(__cdecl**)(int)) 0x2ccb0)(*(int*) (*(int*) (esi + 0x14) + 0x34));
		*(int*) (edi + 0x78) = 0;
		(*(void(__cdecl**)(char*)) 0xffffd940)(esi);
		return;
	}
	if (*(int*) (edi + 0x70) == 0 && *(int*) (edi + 0x78) == 0 && esi != 0) {
		(*(void(__cdecl**)(char*)) 0xffffd940)(esi);
	}
	return;
}
