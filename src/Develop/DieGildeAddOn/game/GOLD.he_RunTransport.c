/* ADDRESS: GOLD 0x00556850 */
int __cdecl he_RunTransport(void)
{
	extern int _gm_CurrentYear;
	extern int gm_GameTimeHour;
	extern int gm_GameTimeSliceDword;
	extern short gm_GameTimeTailWord;
	extern int gm_EntityIdField;
	extern unsigned char _g_7f4ca2;
	extern int d3_SnowEffect;
	extern int d3_RainEffect;
	extern unsigned char gm_ActiveTownIndex;
	extern int d2_VisitedBuilding;
	extern int d2_InteriorBuilding;
	extern int d3snd_CartSampleBank;
	extern int* gm_CityEntity;
	typedef int(__cdecl * FI)(int);
	typedef int(__cdecl * FII)(int, int);
	typedef int(__cdecl * FIII)(int, int, int);
	typedef int(__cdecl * FIIII)(int, int, int, int);
	typedef int(__cdecl * FIIIII)(int, int, int, int, int);
	char* esi = *(char**) ((char*) &esi + 24);
	int* s70 = (int*) ((char*) esi + 0x70);
	int* s78 = (int*) ((char*) esi + 0x78);
	int* s84 = (int*) ((char*) esi + 0x84);
	int* sac = (int*) ((char*) esi + 0xac);
	int* sb0 = (int*) ((char*) esi + 0xb0);
	int* sb4 = (int*) ((char*) esi + 0xb4);
	int* sc8 = (int*) ((char*) esi + 0xc8);
	int* sd4 = (int*) ((char*) esi + 0xd4);
	int* sec = (int*) ((char*) esi + 0xec);
	int edi;
	int ebx;
	int ebp;
	int tmpv;
	int state;
	int eax;
	float travel;
	int outp;
	int rnd;
	int ent;
	char buf[1024];
	char tim[124];
	if ((*(unsigned char*) s78 & 2) && *s84 != -1) {
		if (!((FI) 0xfff6d290)(*s84)) {
			return 0;
		}
		*s84 = -1;
	}
	edi = ((FIII) 0xfffaa940)(1, 0, 0x44);
	ebp = ((FIII) 0xfffaa940)(1, 0, 0x45);
	tmpv = ((FIII) 0xfffaa940)(1, 1, *sb0);
	ebx = ((FIII) 0xfffaa940)(1, 1, *sb4);
	if (!edi || !tmpv || !ebx || !ebp) {
		*s70 = -1;
	}
	ebp = ((FI) 0xfffa8130)(*sac);
	if (!ebp) {
		goto cleanup;
	}
	state = *s70 + 2;
	if ((unsigned) state > 7) {
		return 0;
	}
	switch (state) {
	case 0:
		if (!(*(unsigned char*) s78 & 2)) {
			return 0;
		}
		*(int*) ((char*) esi + 0xe8) = -1;
		((FIIII) 0xfffa78f0)(esi + 0x52, 0, 0, 1);
		*s84 = ((FII) 0xfff6e410)(*s70 + 1, (int) esi);
		return;
	case 1:
		if (!(*(unsigned char*) s78 & 2)) {
			return 0;
		}
		if (((FII) 0xfffa79c0)((int) (esi + 0x52), _gm_CurrentYear) >= 0) {
			return 0;
		}
		if (*sec != -1 && !((FI) 0xfff6d290)(*sec)) {
			return 0;
		}
		if (*sec != -1 && ((FI) 0xfff6d290)(*sec) == 2) {
			goto l6ed;
		}
		eax = *sc8;
		*sec = -1;
		if (eax == 2) {
			((FI) 0xffffed50)((int) esi);
		}
		else if (eax == 1) {
			((FI) 0xfffff090)((int) esi);
			goto l1b6;
		}
		else if (eax == 3) {
			((FI) 0xfffff560)((int) esi);
			goto l1b6;
		}
		else if (eax == 4) {
			((FI) 0xfffffa80)((int) esi);
			goto l1b6;
		}
		else {
			((FI) 0xffecba60)(0x62739c);
		}
	l1b6:
		*sd4 += 1;
		eax = (int) (esi + 0x60);
		*(int*) eax = _gm_CurrentYear;
		*(int*) (eax + 4) = gm_GameTimeHour;
		*(int*) (eax + 8) = gm_GameTimeSliceDword;
		*(short*) (eax + 12) = gm_GameTimeTailWord;
		edi = (int) (esi + 0x52);
		*(int*) edi = _gm_CurrentYear;
		*(int*) (edi + 4) = gm_GameTimeHour;
		*(int*) (edi + 8) = gm_GameTimeSliceDword;
		*(short*) (edi + 12) = gm_GameTimeTailWord;
		((FIIII) 0xfffa78f0)(edi, 0, 5, 0);
		if (*sd4 == 5) {
			((FIIII) 0xfffa8200)(0, (int) &outp, 0, *sac);
			if ((unsigned short) ((FI) 0xffed83b0)(0x1e) > *(unsigned char*) ((char*) outp + 0x12)) {
				ent = *(unsigned short*) outp;
				((FIII) 0xfffc0eb0)((int) buf, 0x1c46, ent + ent + 0x9a8);
				((FIIIII) 0xfffe77b0)(
					*(int*) ((char*) &gm_EntityIdField + *(unsigned short*) ((char*) esi + 8) * 540),
					-1,
					(int) buf,
					0,
					0x5ec
				);
				((FI) 0xfff6f220)(*(int*) ((char*) buf + 2));
				*s84 = ((FII) 0xfff6e410)(-1, (int) esi);
				return;
			}
		}
		if (*(unsigned char*) ((char*) esi + 0xf1)) {
			return 0;
		}
		if (*sd4 < 5) {
			return 0;
		}
		travel = 0;
		((FIIII) 0xfffa8200)(0, (int) &outp, 0, *sac);
		eax = ((FI) 0xfffab7d0)(*(int*) ((char*) outp + 0x1c));
		if (eax) {
			travel = ((FIII) 0xfffb2ac0)(eax, 2, 1);
			travel += 100;
		}
		if (d3_SnowEffect && *(int*) d3_SnowEffect > 100) {
			travel -= 15;
		}
		else if (d3_RainEffect && *(int*) d3_RainEffect > 200) {
			travel -= 10;
		}
		rnd = ((FI) 0xffed83b0)(0x69) & 0xffff;
		if ((double) rnd <= (travel * 0.01) * (double) *(unsigned char*) ((char*) outp + 0x12)) {
			ent = *(unsigned short*) ((char*) esi + 8);
			if ((*(unsigned char*) ((char*) &_g_7f4ca2 + ent * 540) == 6 ||
				 *(unsigned char*) ((char*) &_g_7f4ca2 + ent * 540) == 7) &&
				!(*(unsigned char*) ((char*) outp + 0x20) & 1)) {
				((FIII) 0xfffc0eb0)((int) buf, 0x1c45, 0);
				((FIIIII) 0xfffe77b0)(
					*(int*) ((char*) &gm_EntityIdField + *(unsigned short*) ((char*) esi + 8) * 540),
					-1,
					(int) (buf + 16),
					0,
					0x608
				);
			}
			((FII) 0xfffb6200)(*(int*) ((char*) outp + 2), -10);
			*(unsigned char*) ((char*) esi + 0xf1) = 2;
			return;
		}
		*(unsigned char*) ((char*) esi + 0xf1) = 1;
		return;
	case 2:
		if ((*(unsigned char*) s78 == 0) & 2) {
			return 0;
		}
		if (*sec != -1 && !((FI) 0xfff6d290)(*sec)) {
			return 0;
		}
		eax = *sb4;
		*sec = -1;
		edi = ((FIII) 0xfffaa940)(1, 1, eax);
		*(int*) tim = _gm_CurrentYear;
		*(int*) (tim + 4) = gm_GameTimeHour;
		*(int*) (tim + 8) = gm_GameTimeSliceDword;
		*(short*) (tim + 12) = gm_GameTimeTailWord;
		((FIIII) 0xfffa78f0)((int) tim, 0, 0, 1);
		edi = ((FIII) 0xfffaa940)(1, 1, *sb4);
		*(int*) tim = *(int*) ((char*) edi + 1);
		((FII) 0xfff6e560)(4, (int) tim);
		if (d2_VisitedBuilding == edi || d2_InteriorBuilding == edi) {
			((int(__cdecl*)(int, int, int, int, int, int, int)
			) 0xffed0750)(d3snd_CartSampleBank, 0x62738c, 1, 0x3f, 0x7f, 0, 0);
		}
		*s84 = ((FII) 0xfff6e410)(3, (int) esi);
		return;
	case 3:
		if (!(*(unsigned char*) s78 & 2)) {
			return 0;
		}
		if (!(*(unsigned char*) ((char*) esi + 0xf2))) {
			*s84 = ((FII) 0xfff6e410)(-1, (int) esi);
		}
		else {
			*s84 = ((FII) 0xfff6e410)(4, (int) esi);
		}
		return;
	case 4:
		if (!(*(unsigned char*) s78 & 2)) {
			return 0;
		}
		eax = ((FIII) 0xfffaa940)(1, 1, *sb4);
		*(unsigned char*) &outp = *(char*) eax == 0x47 ? *(unsigned char*) ((char*) eax + 0x65) : gm_ActiveTownIndex;
		((FII) 0xfff691f0)(ebp, *(int*) &outp);
		*s84 = ((FII) 0xfff6e410)(5, (int) esi);
		return;
	case 5:
		if (!(*(unsigned char*) s78 & 2)) {
			return 0;
		}
		eax = ((FII) 0xfff67230)(*(int*) ((char*) ebp + 0x29), *(int*) ((char*) ebp + 0x2d));
		if (!eax) {
			goto l6ed;
		}
		edi = ((FI) 0xfffab7d0)(*(int*) ((char*) eax + 4));
		if (!edi) {
			goto l6ed;
		}
		if (((FIII) 0x47a70)(edi, 0, 0)) {
			*(unsigned char*) &outp =
				*(char*) edi == 0x47 ? *(unsigned char*) ((char*) edi + 0x65) : gm_ActiveTownIndex;
			((FII) 0xfff69410)(ebp, *(int*) &outp);
			*s84 = ((FII) 0xfff6e410)(-1, (int) esi);
			return;
		}
		eax = (int) (esi + 0x52);
		*(int*) eax = _gm_CurrentYear;
		*(int*) (eax + 4) = gm_GameTimeHour;
		*(int*) (eax + 8) = gm_GameTimeSliceDword;
		*(short*) (eax + 12) = gm_GameTimeTailWord;
		((FIIII) 0xfffa78f0)(eax, 0, 0xf, 0);
		return;
	case 6:
		ent = *(unsigned short*) gm_CityEntity;
		((FII) 0xfffeac60)((int) esi, ent);
		if (*((int*) esi + 0xc4 / 4) == *(int*) ((char*) edi + 1)) {
		l6cc:
			*s84 = ((FII) 0xfff6e410)(1, (int) esi);
			return;
		}
		if (*((int*) esi + 0xc4 / 4) == *(int*) ((char*) ebx + 1)) {
		l6ed:
			*s84 = ((FII) 0xfff6e410)(-1, (int) esi);
			return;
		}
		if (*((int*) esi + 0xc4 / 4) == *(int*) ((char*) tmpv + 1)) {
			goto l6cc;
		}
		return 0;
	case 7:
		edi = ((FIIIII) 0xfffa9640)(0, 2, 7, 1, *sac);
		if ((*(unsigned char*) s78 & 2) && edi) {
			if ((unsigned short) ((FI) 0xffed83b0)(0x64) > 0x4b) {
				((FII) 0xfffb6200)(*(int*) ((char*) edi + 2), -2);
			}
			if (*(int*) ((char*) esi + 0xe8) != -1) {
				((FI) 0xfff1c480)(*(int*) ((char*) esi + 0xe8));
			}
		}
		if (edi) {
			*(int*) ((char*) edi + 0x24) = 0;
			*(unsigned char*) ((char*) edi + 0x13) &= 0xbf;
		}
		goto cleanup;
	}
	return 0;
cleanup:
	((FI) 0xfffe7c00)((int) esi);
	return 0;
}
