int __cdecl ai_DispatchDunkleEcke(char* e, char* a, char* b);
int __cdecl ai_RequestBuyGood(char* e, char* a, char* b);
void __cdecl cm_RequestChangeBits(int id, int a2, int a3, int a4, int a5);

#ifdef REBREW_GOLD
#define fcn_004ab3e0 ai_RequestBuyGood
#endif

/* ADDRESS: GOLD 0x0049ee20 */
/* ADDRESS: GOLDTL 0x0049e860 */
/* ADDRESS: GOLDDE 0x0048d290 */
int __cdecl ai_RunDunkleEcke(char* e, char* a, char* b)
{
	if (a[0] == 4 && b[0] == 1) {
		if (ai_DispatchDunkleEcke(e, a, b)) {
			return 0x32;
		}
	} else if (a[0] == 0x13 && b[0] == 4) {
		cm_RequestChangeBits(*(int*) (e + 4), 0x1cc, 4, 0x2000000, 0);
		if (ai_RequestBuyGood(e, a, b)) {
			return 0x32;
		}
	} else if (a[0] == 0) {
		cm_RequestChangeBits(*(int*) (e + 4), 0x1cc, 4, 0x2000000, 0);
		return 0x32;
	}
	return 0;
}
