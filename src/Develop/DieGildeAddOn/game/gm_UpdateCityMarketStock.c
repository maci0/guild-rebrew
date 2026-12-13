/* ADDRESS: GOLD 0x004fec10 */
int gm_UpdateCityMarketStock(void)
{
	typedef int(__cdecl * F0)(void);
	typedef int(__cdecl * F1)(int);
	typedef int(__cdecl * F2)(int, int);
	typedef int(__cdecl * F3)(int, int, int);
	typedef int(__cdecl * F4)(int, int, int, int);
	typedef int(__cdecl * F5)(int, int, int, int, int);
	typedef int(__cdecl * F6)(int, int, int, int, int, int);
	struct S {
		char d[128];
	};
	struct S copy;
	extern char gm_MarketEntity;
	extern char gm_ActiveTownIndex;
	extern char gm_MarketStockTable;
	extern char g_entity_type_table;
	extern char g_item_def_table;
	extern char cm_PacketDeltaBase;
	int ids[8];
	int i;
	int k;
	int m;
	int val;
	char* cnt;
	char* p;
	char* q;
	char* e;
	char* e2;
	char* e3;
	char* it;
	unsigned short w;
	unsigned char b;

	ids[0] = 0x92;
	ids[1] = 0x93;
	ids[2] = 0x94;
	ids[3] = 0x95;
	ids[4] = 0x96;
	ids[5] = 0x97;
	ids[6] = 0x2db;
	ids[7] = 0;
	*(char**) &gm_MarketEntity = (char*) ((F3) (void*) 0x2580)(1, 5, 10);
	if (*(char**) &gm_MarketEntity != 0) {
		val = *(volatile int*) ((char*) &i + 176);
		k = *(unsigned char*) &gm_ActiveTownIndex;
		cnt = (char*) &gm_MarketStockTable + (val * 681 << 4);
		if (val == k) {
			p = (char*) cnt + 4;
			for (k = 0x55; k != 0; k--) {
				*(int*) p = 0;
				p += 0x80;
			}
			e = (char*) ((F2) (void*) 0x2580)(1, 6);
			if (e != 0) {
				for (;;) {
					if (*(unsigned char*) ((char*) *(char**) &g_entity_type_table + *(unsigned char*) e * 589) != 10) {
						e2 = (char*) ((F4) (void*) 0x1280)(*(int*) (e + 0x5d), 1, 0, 255);
						if (e2 != 0) {
							p = (char*) cnt;
							i = 0;
							while (1) {
								if (i >= 0x55) {
									break;
								}
								if (*(unsigned short*) p != 0) {
									e3 = (char*) ((F4) (void*) 0x1280)(*(int*) (e2 + 0x14), 1, 0, *(unsigned short*) p);
									if (e3 != 0) {
										w = *(unsigned short*) p;
										*(int*) (p + 4) = 1;
										it = (char*) *(char**) &g_item_def_table + w * 64;
										it += w;
										it += 0x2e;
										q = (char*) cnt;
										for (k = 0x55; k != 0; k--) {
											w = *(unsigned short*) q;
											e3 = it;
											for (m = 4; m != 0; m--) {
												if (w == *(unsigned short*) e3) {
													*(int*) (q + 4) = 1;
												}
												e3 += 2;
											}
											q += 0x80;
										}
									}
								}
								i++;
								p += 0x80;
							}
						}
					}
					e = (char*) ((F0) (void*) 0x2420)();
					if (e == 0) {
						break;
					}
				}
			}
			q = cnt;
			p = q;
			k = 0x55;
			do {
				copy = *(struct S*) q;
				val = *(unsigned short*) (p + 0x3c);
				e = (char*) ((F4) (void*) 0x1280)(*(int*) (*(char**) &gm_MarketEntity + 0x5d), 1, 0, val);
				if (e != 0) {
					e2 = (char*) ((F4) (void*) 0x1280)(*(int*) (e + 0x14), 1, 0, 255);
					if (e2 == 0) {
						e2 = (char*) ((F6) (void*) 0xfffc5c70)(
							*(int*) (e + 2),
							-1,
							255,
							1,
							*(unsigned char*) &gm_ActiveTownIndex,
							0
						);
						while (((F1) (void*) 0xfffc4ed0)((int) e2) == 0) {
							((F0) (void*) 0x31220)();
						}
						e2 = (char*) ((F1) (void*) 0xfffc4f00)((int) e2);
					}
					if (*(int*) (p + 4) != 0) {
						val = *(unsigned short*) p;
						if (((F4) (void*) 0x1280)(*(int*) (e2 + 0x14), 1, 0, val) == 0) {
							e2 = (char*) ((F6) (void*) 0xfffc5c70)(
								*(int*) (e2 + 2),
								-1,
								*(unsigned short*) p,
								1,
								*(unsigned char*) &gm_ActiveTownIndex,
								0
							);
							while (((F1) (void*) 0xfffc4ed0)((int) e2) == 0) {
								((F0) (void*) 0x31220)();
							}
						}
					}
					else {
						val = *(unsigned short*) p;
						e3 = (char*) ((F4) (void*) 0x1280)(*(int*) (e2 + 0x14), 1, 0, val);
						if (e3 != 0) {
							e2 = (char*) ((F6) (void*) 0xfffc5c70)(
								-1,
								*(int*) (e2 + 2),
								*(unsigned short*) p,
								*(int*) (e3 + 0xe),
								*(unsigned char*) &gm_ActiveTownIndex,
								0
							);
							while (((F1) (void*) 0xfffc4ed0)((int) e2) == 0) {
								((F0) (void*) 0x31220)();
							}
						}
					}
					((F2) (void*) 0xfffc6ac0)((int) copy.d, *(volatile int*) ((char*) &i + 176));
				}
				q += 0x80;
				p += 0x80;
			} while (--k != 0);
			val = 0x92;
			it = (char*) ids;
			do {
				i = 0;
				e = (char*) ((F4) (void*) 0x1280)(*(int*) (*(char**) &gm_MarketEntity + 0x5d), 1, 0, val);
				if (e != 0) {
					e2 = (char*) ((F4) (void*) 0x1280)(*(int*) (e + 0x14), 1, 0, 255);
					if (e2 != 0) {
						e3 = (char*) ((F3) (void*) 0x1280)(*(int*) (e2 + 0x14), 1, 5);
						if (e3 != 0) {
							do {
								i++;
							} while (((F0) (void*) 0x10b0)() != 0);
						}
						e2 = (char*) ((F4) (void*) 0x1280)(*(int*) (e + 0x14), 1, 4, 0x11);
						if (e2 != 0) {
							val = *(unsigned char*) (e2 + 0x1c);
							if (val < i) {
								i -= val;
								((F2) (void*) 0xfffc4f90)((int) e2, *(int*) (e2 + 2));
								((F4) (void*) 0xfffc50f0)(
									1,
									1,
									(int) (e2 - *(char**) &cm_PacketDeltaBase + 0x1c),
									(int) &i
								);
								((F0) (void*) 0xfffc5d90)();
							}
						}
					}
				}
				it += 4;
				val = *(int*) it;
			} while (val != 0);
		}
		else {
			e = (char*) ((F1) (void*) 0x23f0)(val);
			if (e != 0) {
				e2 = (char*) ((F5) (void*) 0x1280)(*(int*) (e + 0x5d), 2, 0, 0x1db, 6);
				if (e2 != 0) {
					e3 = (char*) ((F5) (void*) 0x1280)(*(int*) (e + 0x5d), 2, 0, 0x1dc, 6);
					if (e3 != 0) {
						((F0) (void*) 0xfffc4f20)();
						q = cnt;
						for (k = 0x55; k != 0; k--, q += 0x80) {
							copy = *(struct S*) q;
							if (*(unsigned short*) copy.d != 0) {
								if (((F4) (void*) 0x1280)(*(int*) (e2 + 0x14), 1, 0, *(unsigned short*) copy.d) != 0) {
									if (copy.d[0x28] == 0) {
										b = (unsigned char) ((F1) (void*) 0xfff2fff0)(255);
										copy.d[0x28] = b;
										*(int*) (copy.d + 4) = (b <= 0x80) ? 1 : 0;
									}
									else {
										b = (unsigned char) (copy.d[0x2c] +
															 (unsigned char) (((F1) (void*) 0xfff2fff0)(8) + 0x18));
										copy.d[0x28] = b;
										*(int*) (copy.d + 4) = (b <= 0x80) ? 1 : 0;
									}
								}
								else if (((F4) (void*) 0x1280)(*(int*) (e3 + 0x14), 1, 0, *(unsigned short*) copy.d) !=
										 0) {
									if (copy.d[0x28] == 0) {
										b = (unsigned char) ((F1) (void*) 0xfff2fff0)(255);
										copy.d[0x28] = b;
										*(int*) (copy.d + 4) = (b <= 0x80) ? 1 : 0;
									}
									else {
										b = (unsigned char) (copy.d[0x2c] +
															 (unsigned char) (((F1) (void*) 0xfff2fff0)(8) + 0x18));
										copy.d[0x28] = b;
										*(int*) (copy.d + 4) = (b <= 0x80) ? 1 : 0;
									}
								}
								else {
									*(int*) (copy.d + 4) = 0;
								}
								((F2) (void*) 0xfffc6ac0)((int) copy.d, *(volatile int*) ((char*) &i + 176));
							}
						}
						((F0) (void*) 0xfffc4f30)();
						while (((F0) (void*) 0xfffc4f40)() == 0) {
							((F0) (void*) 0x31220)();
						}
					}
				}
			}
		}
	}
	return 0;
}
