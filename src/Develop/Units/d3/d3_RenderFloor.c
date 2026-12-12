/* ADDRESS: GOLD 0x004439e0 */
int d3_RenderFloor(void)
{
	int* edi;
	int* eax;
	int ecx;
	int edx;
	if (*(unsigned char*) 0x633450 == 0) {
		return 0;
	}
	eax = *(int**) 0xfc2dec;
	if (eax == 0) {
		return 0;
	}
	edi = *(int**) ((char*) &eax + 8);
	ecx = edi[1];
	edx = edi[0];
	*(int*) ((char*) eax - 0xb0) = ecx;
	ecx = edi[7];
	*(int*) ((char*) eax - 0xa0) = ecx;
	ecx = edi[5];
	*(int*) ((char*) eax - 0x88) = edx;
	edx = edi[4];
	*(int*) ((char*) eax - 0x20) = ecx;
	*(int*) ((char*) eax - 0xac) = edx;
	edx = edi[2];
	*(int*) ((char*) eax - 0xa8) = edx;
	if (((unsigned char*) edi)[0x1c70] & 2) {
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
		*(int*) 0xfbbd20 = *(int*) 0x5fcc78;
		*(int*) 0xfbbd24 = *(int*) 0x5fcc7c;
		*(int*) 0xfbbd28 = *(int*) 0x5fcc80;
		*(int*) 0xfbb880 = *(int*) 0x633b1c;
		*(int*) 0xfbb884 = *(int*) 0x633b20;
		*(int*) 0xfbb888 = *(int*) 0x633b24;
		*(int*) 0xfbb860 = edi[0x34];
		*(int*) 0xfbb864 = edi[0x35];
		*(int*) 0xfbb868 = edi[0x36];
	}
	*(float*) 0xfbbd30 = ((float*) edi)[0x24] - ((float*) eax)[0x13] * ((float*) eax)[0x6b] -
						 ((float*) eax)[0x67] * ((float*) eax)[0x66] - ((float*) eax)[0x63] * ((float*) eax)[0x64];
	*(float*) 0xfbbd34 = ((float*) edi)[0x25] - ((float*) eax)[0x14] * ((float*) eax)[0x6c] -
						 ((float*) eax)[0x68] * ((float*) eax)[0x65] - ((float*) eax)[0x62] * ((float*) eax)[0x64];
	*(float*) 0xfbbd38 = ((float*) edi)[0x26] - ((float*) eax)[0x15] * ((float*) eax)[0x6d] -
						 ((float*) eax)[0x69] * ((float*) eax)[0x66] - ((float*) eax)[0x63] * ((float*) eax)[0x65];
	return 0;
}
