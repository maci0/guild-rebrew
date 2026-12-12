/* ADDRESS: GOLD 0x004439e0 */
int d3_RenderFloor(void)
{
	int* argp;
	int* edi;
	int* eax;
	int ecx;
	int edx;
	int i;
	float f1;
	float f2;
	float f3;
	argp = &i;
	edi = (int*) argp[3];
	if (*(unsigned char*) 0x633450 == 0) {
		return 0;
	}
	eax = *(int**) 0x63344c;
	if (eax == 0) {
		return 0;
	}
	*(int*) ((char*) argp - 0xb0) = edi[1];
	*(int*) ((char*) argp - 0xa0) = edi[7];
	*(int*) ((char*) argp - 0x88) = edi[0];
	*(int*) ((char*) argp - 0x20) = edi[5];
	*(unsigned char*) ((char*) argp - 0xf9) = *(unsigned char*) ((char*) edi + 0x1c70);
	*(int*) ((char*) argp - 0xac) = edi[4];
	*(int*) ((char*) argp - 0xa8) = edi[2];
	i = *(unsigned char*) ((char*) argp - 0xf9);
	if ((i & 2) != 0) {
		*(int*) 0xfbbd20 = 0;
		*(int*) 0xfbbd24 = 0;
		*(int*) 0xfbbd28 = 0;
		*(int*) 0xfbb880 = 0;
		*(int*) 0xfbb884 = 0;
		*(int*) 0xfbb888 = 0;
		*(float*) 0xfbb860 = 1.0f;
		*(float*) 0xfbb864 = 1.0f;
		*(float*) 0xfbb868 = 1.0f;
	}
	else {
		ecx = *(int*) 0x633b04;
		edx = *(int*) 0x633b08;
		*(int*) 0xfbbd20 = ecx;
		ecx = *(int*) 0x633b0c;
		*(int*) 0xfbbd24 = edx;
		edx = *(int*) 0x633b1c;
		*(int*) 0xfbbd28 = ecx;
		ecx = *(int*) 0x633b20;
		*(int*) 0xfbb880 = edx;
		edx = *(int*) 0x633b24;
		*(int*) 0xfbb884 = ecx;
		*(int*) 0xfbb888 = edx;
		*(int*) 0xfbb860 = ((int*) ((char*) edi + 0xd0))[0];
		*(int*) 0xfbb864 = ((int*) ((char*) edi + 0xd0))[1];
		*(int*) 0xfbb868 = ((int*) ((char*) edi + 0xd0))[2];
	}
	f1 = *(float*) ((char*) edi + 0x90) - *(float*) ((char*) eax + 0x4c);
	f2 = *(float*) ((char*) edi + 0x94) - *(float*) ((char*) eax + 0x50);
	f3 = *(float*) ((char*) edi + 0x98) - *(float*) ((char*) eax + 0x54);
	*(float*) 0xfbbd30 = f3 * *(float*) ((char*) eax + 0x1ac) + f2 * *(float*) ((char*) eax + 0x19c) +
						 f1 * *(float*) ((char*) eax + 0x18c);
	*(float*) 0xfbbd34 = f3 * *(float*) ((char*) eax + 0x190) + f1 * *(float*) ((char*) eax + 0x1b0) +
						 f2 * *(float*) ((char*) eax + 0x1a0);
	*(float*) 0xfbbd38 = f1 * *(float*) ((char*) eax + 0x1b4) + f3 * *(float*) ((char*) eax + 0x1a4) +
						 f2 * *(float*) ((char*) eax + 0x194);
	*(float*) 0xfc0d50 = *(float*) ((char*) edi + 0xa0) * *(float*) ((char*) eax + 0x18c) +
						 *(float*) ((char*) eax + 0x1ac) * *(float*) ((char*) edi + 0xa8) +
						 *(float*) ((char*) eax + 0x19c) * *(float*) ((char*) edi + 0xa4);
	*(float*) 0xfc0d54 = *(float*) ((char*) eax + 0x1b0) * *(float*) ((char*) edi + 0xa8) +
						 *(float*) ((char*) eax + 0x1a0) * *(float*) ((char*) edi + 0xa4) +
						 *(float*) ((char*) eax + 0x190) * *(float*) ((char*) edi + 0xa0);
	*(float*) 0xfc0d58 = *(float*) ((char*) edi + 0xa0) * *(float*) ((char*) eax + 0x194) +
						 *(float*) ((char*) eax + 0x1b4) * *(float*) ((char*) edi + 0xa8) +
						 *(float*) ((char*) eax + 0x1a4) * *(float*) ((char*) edi + 0xa4);
	*(float*) 0xfbb8e0 = *(float*) ((char*) edi + 0xb0) * *(float*) ((char*) eax + 0x18c) +
						 *(float*) ((char*) eax + 0x1ac) * *(float*) ((char*) edi + 0xb8) +
						 *(float*) ((char*) eax + 0x19c) * *(float*) ((char*) edi + 0xb4);
	*(float*) 0xfbb8e4 = *(float*) ((char*) eax + 0x1b0) * *(float*) ((char*) edi + 0xb8) +
						 *(float*) ((char*) eax + 0x1a0) * *(float*) ((char*) edi + 0xb4) +
						 *(float*) ((char*) eax + 0x190) * *(float*) ((char*) edi + 0xb0);
	*(float*) 0xfbb8e8 = *(float*) ((char*) edi + 0xb0) * *(float*) ((char*) eax + 0x194) +
						 *(float*) ((char*) eax + 0x1b4) * *(float*) ((char*) edi + 0xb8) +
						 *(float*) ((char*) eax + 0x1a4) * *(float*) ((char*) edi + 0xb4);
	*(float*) 0xfbbd00 = *(float*) ((char*) edi + 0xc0) * *(float*) ((char*) eax + 0x18c) +
						 *(float*) ((char*) eax + 0x1ac) * *(float*) ((char*) edi + 0xc8) +
						 *(float*) ((char*) eax + 0x19c) * *(float*) ((char*) edi + 0xc4);
	*(float*) 0xfbbd04 = *(float*) ((char*) eax + 0x1b0) * *(float*) ((char*) edi + 0xc8) +
						 *(float*) ((char*) eax + 0x1a0) * *(float*) ((char*) edi + 0xc4) +
						 *(float*) ((char*) eax + 0x190) * *(float*) ((char*) edi + 0xc0);
	*(float*) 0xfbbd08 = *(float*) ((char*) edi + 0xc0) * *(float*) ((char*) eax + 0x194) +
						 *(float*) ((char*) eax + 0x1b4) * *(float*) ((char*) edi + 0xc8) +
						 *(float*) ((char*) eax + 0x1a4) * *(float*) ((char*) edi + 0xc4);
	edx = edi[1];
	ecx = edi[0];
	(void) edx;
	(void) ecx;
	return 0;
}
