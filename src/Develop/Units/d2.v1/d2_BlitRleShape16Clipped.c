#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
void d2_BlitRleShape16Clipped(int x, int y, int dstBase, void* shape)
{
	int pitch;
	int rowStep;
	unsigned short sh;
	int clipTop;
	int curY;
	int over;
	int rows;
	unsigned int* src;
	unsigned int* dst;
	unsigned int spans;
	unsigned int cnt;
	unsigned short* sh16;
	unsigned char mode;
	unsigned int* mask;
	unsigned int* clipL;
	unsigned int* clipR;
	unsigned int* clipT;
	unsigned int* clipB;
	unsigned int* halfMask;
	unsigned int* blendMask;
	unsigned int* blendMask2;
	unsigned int* blendMask3;
	unsigned int* blendMask4;
	unsigned int* blendMask5;
	unsigned int* blendMask6;
	unsigned int* blendMask7;
	unsigned int* blendMask8;
	unsigned int* blendMask9;
	unsigned int* blendMask10;
	unsigned int* blendMask11;
	unsigned int* blendMask12;
	unsigned int* blendMask13;
	unsigned int* blendMask14;
	unsigned int* blendMask15;
	unsigned int* blendMask16;
	unsigned int* blendMask17;
	unsigned int* blendMask18;
	unsigned int* blendMask19;
	unsigned int* blendMask20;
	unsigned int* blendMask21;
	unsigned int* blendMask22;
	unsigned int* blendMask23;
	unsigned int* blendMask24;
	unsigned int* blendMask25;
	unsigned int* blendMask26;
	unsigned int* blendMask27;
	unsigned int* blendMask28;
	unsigned int* blendMask29;
	unsigned int* blendMask30;
	unsigned int* blendMask31;
	unsigned int* blendMask32;
	unsigned int* blendMask33;
	unsigned int* blendMask34;
	unsigned int* blendMask35;
	unsigned int* blendMask36;
	unsigned int* blendMask37;
	unsigned int* blendMask38;
	unsigned int* blendMask39;
	unsigned int* blendMask40;
	unsigned int* blendMask41;
	unsigned int* blendMask42;
	unsigned int* blendMask43;
	unsigned int* blendMask44;
	unsigned int* blendMask45;
	unsigned int* blendMask46;
	unsigned int* blendMask47;
	unsigned int* blendMask48;
	unsigned int* blendMask49;
	unsigned int* blendMask50;
	unsigned int* blendMask51;
	unsigned int* blendMask52;
	unsigned int* blendMask53;
	unsigned int* blendMask54;
	unsigned int* blendMask55;
	unsigned int* blendMask56;
	unsigned int* blendMask57;
	unsigned int* blendMask58;
	unsigned int* blendMask59;
	unsigned int* blendMask60;
	unsigned int* blendMask61;
	unsigned int* blendMask62;
	unsigned int* blendMask63;
	unsigned int* blendMask64;
	unsigned int* blendMask65;
	unsigned int* blendMask66;
	unsigned int* blendMask67;
	unsigned int* blendMask68;
	unsigned int* blendMask69;
	unsigned int* blendMask70;
	unsigned int* blendMask71;
	unsigned int* blendMask72;
	unsigned int* blendMask73;
	unsigned int* blendMask74;
	unsigned int* blendMask75;
	unsigned int* blendMask76;
	unsigned int* blendMask77;
	unsigned int* blendMask78;
	unsigned int* blendMask79;
	unsigned int* blendMask80;
	unsigned int* blendMask81;
	unsigned int* blendMask82;
	unsigned int* blendMask83;
	unsigned int* blendMask84;
	unsigned int* blendMask85;
	unsigned int* blendMask86;
	unsigned int* blendMask87;
	unsigned int* blendMask88;
	unsigned int* blendMask89;
	unsigned int* blendMask90;
	unsigned int* blendMask91;
	unsigned int* blendMask92;
	unsigned int* blendMask93;
	unsigned int* blendMask94;
	unsigned int* blendMask95;
	unsigned int* blendMask96;
	unsigned int* blendMask97;
	unsigned int* blendMask98;
	unsigned int* blendMask99;
	unsigned int* blendMask100;
	unsigned int* blendMask101;
	unsigned int* blendMask102;
	unsigned int* blendMask103;
	unsigned int* blendMask104;
	unsigned int* blendMask105;
	unsigned int* blendMask106;
	unsigned int* blendMask107;
	unsigned int* blendMask108;
	unsigned int* blendMask109;
	unsigned int* blendMask110;
	unsigned int* blendMask111;
	unsigned int* blendMask112;
	unsigned int* blendMask113;
	unsigned int* blendMask114;
	unsigned int* blendMask115;
	unsigned int* blendMask116;
	unsigned int* blendMask117;
	unsigned int* blendMask118;
	unsigned int* blendMask119;
	unsigned int* blendMask120;
	unsigned int* blendMask121;
	unsigned int* blendMask122;
	unsigned int* blendMask123;
	unsigned int* blendMask124;
	unsigned int* blendMask125;
	unsigned int* blendMask126;
	unsigned int* blendMask127;
	unsigned int* blendMask128;
	unsigned int* blendMask129;
	unsigned int* blendMask130;
	unsigned int* blendMask131;
	unsigned int* blendMask132;
	unsigned int* blendMask133;
	unsigned int* blendMask134;
	unsigned int* blendMask135;
	unsigned int* blendMask136;
	unsigned int* blendMask137;
	unsigned int* blendMask138;
	unsigned int* blendMask139;
	unsigned int* blendMask140;
	unsigned int* blendMask141;
	unsigned int* blendMask142;
	unsigned int* blendMask143;
	unsigned int* blendMask144;
	unsigned int* blendMask145;
	unsigned int* blendMask146;
	unsigned int* blendMask147;
	unsigned int* blendMask148;
	unsigned int* blendMask149;
	unsigned int* blendMask150;
	unsigned int* blendMask151;
	unsigned int* blendMask152;
	unsigned int* blendMask153;
	unsigned int* blendMask154;
	unsigned int* blendMask155;
	unsigned int* blendMask156;
	unsigned int* blendMask157;
	unsigned int* blendMask158;
	unsigned int* blendMask159;
	unsigned int* blendMask160;
	unsigned int* blendMask161;
	unsigned int* blendMask162;
	unsigned int* blendMask163;
	unsigned int* blendMask164;
	unsigned int* blendMask165;
	unsigned int* blendMask166;
	unsigned int* blendMask167;
	unsigned int* blendMask168;
	unsigned int* blendMask169;
	unsigned int* blendMask170;
	unsigned int* blendMask171;
	unsigned int* blendMask172;
	unsigned int* blendMask173;
	unsigned int* blendMask174;
	unsigned int* blendMask175;
	unsigned int* blendMask176;
	unsigned int* blendMask177;
	unsigned int* blendMask178;
	unsigned int* blendMask179;
	unsigned int* blendMask180;
	unsigned int* blendMask181;
	unsigned int* blendMask182;
	unsigned int* blendMask183;
	unsigned int* blendMask184;
	unsigned int* blendMask185;
	unsigned int* blendMask186;
	unsigned int* blendMask187;
	unsigned int* blendMask188;
	unsigned int* blendMask189;
	unsigned int* blendMask190;
	unsigned int* blendMask191;
	unsigned int* blendMask192;
	unsigned int* blendMask193;
	unsigned int* blendMask194;
	unsigned int* blendMask195;
	unsigned int* blendMask196;
	unsigned int* blendMask197;
	unsigned int* blendMask198;
	unsigned int* blendMask199;
	unsigned int* blendMask200;
	unsigned int* blendMask201;
	unsigned int* blendMask202;
	unsigned int* blendMask203;
	unsigned int* blendMask204;
	unsigned int* blendMask205;
	unsigned int* blendMask206;
	unsigned int* blendMask207;
	unsigned int* blendMask208;
	unsigned int* blendMask209;
	unsigned int* blendMask210;
	unsigned int* blendMask211;
	unsigned int* blendMask212;
	unsigned int* blendMask213;
	unsigned int* blendMask214;
	unsigned int* blendMask215;
	unsigned int* blendMask216;
	unsigned int* blendMask217;
	unsigned int* blendMask218;
	unsigned int* blendMask219;
	unsigned int* blendMask220;
	unsigned int* blendMask221;
	unsigned int* blendMask222;
	unsigned int* blendMask223;
	unsigned int* blendMask224;
	unsigned int* blendMask225;
	unsigned int* blendMask226;
	unsigned int* blendMask227;
	unsigned int* blendMask228;
	unsigned int* blendMask229;
	unsigned int* blendMask230;
	unsigned int* blendMask231;
	unsigned int* blendMask232;
	unsigned int* blendMask233;
	unsigned int* blendMask234;
	unsigned int* blendMask235;
	unsigned int* blendMask236;
	unsigned int* blendMask237;
	unsigned int* blendMask238;
	unsigned int* blendMask239;
	unsigned int* blendMask240;
	unsigned int* blendMask241;
	unsigned int* blendMask242;
	unsigned int* blendMask243;
	unsigned int* blendMask244;
	unsigned int* blendMask245;
	unsigned int* blendMask246;
	unsigned int* blendMask247;
	unsigned int* blendMask248;
	unsigned int* blendMask249;
	unsigned int* blendMask250;
	unsigned int* blendMask251;
	unsigned int* blendMask252;
	unsigned int* blendMask253;
	unsigned int* blendMask254;
	unsigned int* blendMask255;
	unsigned int* blendMask256;

	*(int*) 0xf8a108 = x;
	*(int*) 0xf8a10c = y;
	*(int*) 0xf8a110 = x;
	sh16 = (unsigned short*) shape;
	cnt = 0;
	*(unsigned short*) &cnt = sh16[5];
	sh = sh16[5];
	if (y + cnt <= *(int*) 0x6f045c || y >= *(int*) 0x5fed60) {
		return;
	}
	pitch = d2_RenderSurfaceWidth;
	*(unsigned short*) &pitch -= sh16[3];
	rowStep = pitch * 2;
	dst = (unsigned int*) (dstBase + x * 2);
	*(int*) 0xf8a114 = rowStep;
	rows = 0;
	*(unsigned short*) &rows = sh16[5];
	*(unsigned int*) 0xf8a118 = rows;
	*(int*) 0x5feee0 = 0x32;
	clipTop = *(int*) 0x6f045c - y;
	curY = y;
	if (clipTop > 0) {
		*(int*) 0x5feee0 = *(int*) ((char*) shape + clipTop * 4 + *(int*) ((char*) shape + 0x2a));
		*(int*) 0xf8a118 -= clipTop;
		curY = *(int*) 0x6f045c;
	}
	pitch = y;
	*(unsigned short*) &pitch += sh16[5];
	over = pitch - *(int*) 0x5fed60;
	if (over > 0) {
		*(int*) 0xf8a118 -= over;
		if (*(int*) 0xf8a118 <= 0) {
			return;
		}
	}
	rows = *(int*) 0xf8a118;
	if (rows == 0) {
		return;
	}
	pitch = d2_RenderSurfaceWidth;
	dst = (unsigned int*) ((char*) dst + (unsigned int) pitch * 2 * (unsigned int) curY);
	*(unsigned short*) 0x6f044c = sh16[3];
	cnt = 0;
	*(unsigned short*) &cnt = sh16[5];
	*(unsigned short*) 0x6f044e = (unsigned short) cnt;
	src = (unsigned int*) ((char*) shape + *(int*) 0x5feee0);
	mode = ((unsigned char*) shape)[0xd];
	if (mode == 0) {
		;
	}
	else if (mode == 1) {
		goto mode1;
	}
	else if (mode == 2) {
		goto mode2;
	}
	else if (mode == 3) {
		goto mode3;
	}
	else if (mode == 4) {
		goto mode4;
	}
	else if (mode == 5) {
		goto mode5;
	}
	{
		while (rows != 0) {
			spans = *src++;
			do {
				dst = (unsigned int*) ((char*) dst + src[0]);
				*(int*) 0xf8a108 += (int) (src[0] >> 1);
				cnt = src[1];
				src += 2;
				if (cnt != 0) {
					do {
						if (*(int*) 0xf8a108 > d2_ClipLeft && *(int*) 0xf8a108 < d2_ClipRight) {
							*(unsigned short*) dst = *(unsigned short*) src;
						}
						dst = (unsigned int*) ((char*) dst + 2);
						src = (unsigned int*) ((char*) src + 2);
						(*(int*) 0xf8a108)++;
					} while (--cnt != 0);
				}
			} while (--spans != 0);
			dst = (unsigned int*) ((char*) dst + rowStep);
			*(int*) 0xf8a108 = *(int*) 0xf8a110;
			rows--;
		}
	}
	return;
mode2: {
	do {
		spans = *src++;
		do {
			dst = (unsigned int*) ((char*) dst + src[0]);
			cnt = src[1];
			*(int*) 0xf8a108 += (int) (src[0] >> 1);
			src += 2;
			if (cnt != 0) {
				if (cnt & 1) {
					*(unsigned short*) dst = *(unsigned short*) dst >> 1 & shp_HalfPixelMask16;
					dst = (unsigned int*) ((char*) dst + 2);
				}
				cnt >>= 1;
				if (cnt != 0) {
					do {
						if (*(int*) 0xf8a108 > d2_ClipLeft && *(int*) 0xf8a108 < d2_ClipRight) {
							*dst = *dst >> 1 & *(unsigned int*) 0xf8a640;
						}
						dst++;
						(*(int*) 0xf8a108)++;
					} while (--cnt != 0);
				}
			}
			src = (unsigned int*) ((char*) src + (unsigned int) (*(unsigned short*) &src[-1]) * 2);
		} while (--spans != 0);
		dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
		*(int*) 0xf8a108 = *(int*) 0xf8a110;
	} while (--rows != 0);
}
	return;
mode1: {
	mask = *(unsigned int**) 0x6f0460;
	do {
		spans = *src++;
		do {
			dst = (unsigned int*) ((char*) dst + src[0]);
			*(int*) 0xf8a108 += (int) (src[0] >> 1);
			cnt = src[1];
			src += 2;
			if (cnt != 0) {
				do {
					if (*(int*) 0xf8a108 > d2_ClipLeft && *(int*) 0xf8a108 < d2_ClipRight) {
						*(unsigned short*) dst = *(unsigned short*) ((char*) mask + *(unsigned short*) dst * 2);
					}
					(*(int*) 0xf8a108)++;
					dst = (unsigned int*) ((char*) dst + 2);
				} while (--cnt != 0);
				src = (unsigned int*) ((char*) src + (unsigned int) (*(unsigned short*) &src[-1]) * 2);
			}
		} while (--spans != 0);
		dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
		*(int*) 0xf8a108 = *(int*) 0xf8a110;
	} while (--rows != 0);
}
	return;
mode3: {
	do {
		spans = *src++;
		do {
			dst = (unsigned int*) ((char*) dst + src[0]);
			cnt = src[1];
			src += 2;
			if (cnt != 0) {
				if (cnt & 1) {
					*(unsigned short*) dst = (*(unsigned short*) dst >> 1 & 0x3def) + *(unsigned short*) src;
					src = (unsigned int*) ((char*) src + 2);
					dst = (unsigned int*) ((char*) dst + 2);
				}
				cnt >>= 1;
				if (cnt != 0) {
					do {
						*dst = (*dst >> 1 & 0x3defbdef) + *src;
						dst++;
						src++;
					} while (--cnt != 0);
				}
			}
		} while (--spans != 0);
		dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
	} while (--rows != 0);
}
	return;
mode4: {
	do {
		spans = *src++;
		do {
			dst = (unsigned int*) ((char*) dst + src[0]);
			cnt = src[1];
			src += 2;
			if (cnt != 0) {
				if (cnt & 1) {
					*(unsigned short*) dst = (*(unsigned short*) dst >> 1 & 0x3def) + *(unsigned short*) src;
					src = (unsigned int*) ((char*) src + 2);
					dst = (unsigned int*) ((char*) dst + 2);
				}
				cnt >>= 1;
				if (cnt != 0) {
					do {
						*dst = (*dst >> 1 & 0x3defbdef) + *src;
						dst++;
						src++;
					} while (--cnt != 0);
				}
			}
		} while (--spans != 0);
		dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
	} while (--rows != 0);
}
	return;
mode5: {
	mask = (unsigned int*) *(int*) 0xf8a638;
	do {
		spans = *src++;
		do {
			dst = (unsigned int*) ((char*) dst + src[0]);
			*(int*) 0xf8a108 += (int) (src[0] >> 1);
			cnt = src[1];
			src += 2;
			if (cnt != 0) {
				do {
					if (*(int*) 0xf8a108 > d2_ClipLeft && *(int*) 0xf8a108 < d2_ClipRight) {
						*(unsigned short*) dst = (unsigned short) (int) mask;
					}
					(*(int*) 0xf8a108)++;
					dst = (unsigned int*) ((char*) dst + 2);
				} while (--cnt != 0);
				src = (unsigned int*) ((char*) src + (unsigned int) (*(unsigned short*) &src[-1]) * 2);
			}
		} while (--spans != 0);
		dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
		*(int*) 0xf8a108 = *(int*) 0xf8a110;
	} while (--rows != 0);
}
	return;
}
