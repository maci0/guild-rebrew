#ifdef REBREW_GOLD
#define VA_14CE8E0 0x14673a0
#define VA_14CE8E4 0x14673a4
#define VA_14CE8E8 0x14673a8
#define VA_14CE8EC 0x14673ac
#define VA_14CE940 0x1467400
#define VA_14CE944 0x1467404
#define VA_14CE948 0x1467408
#define VA_14CE94C 0x146740c
#define VA_14CF920 0x14683e0
#define VA_14CF924 0x14683e4
#define VA_14CF928 0x14683e8
#define VA_14CF92C 0x14683ec
#else
#define VA_14CE8E0 0x14ce8e0
#define VA_14CE8E4 0x14ce8e4
#define VA_14CE8E8 0x14ce8e8
#define VA_14CE8EC 0x14ce8ec
#define VA_14CE940 0x14ce940
#define VA_14CE944 0x14ce944
#define VA_14CE948 0x14ce948
#define VA_14CE94C 0x14ce94c
#define VA_14CF920 0x14cf920
#define VA_14CF924 0x14cf924
#define VA_14CF928 0x14cf928
#define VA_14CF92C 0x14cf92c
#endif


/* ADDRESS: GOLD 0x00410690 */
/* ADDRESS: GOLDTL 0x00411740 */
/* ADDRESS: GOLDDE 0x004103a0 */
void __cdecl io_ClearMouseAndKeyState(void)
{
	*(int*) VA_14CE8EC = 0;
	*(int*) VA_14CF92C = 0;
	*(int*) VA_14CE94C = 0;
	*(int*) VA_14CE8E0 = 0;
	*(int*) VA_14CF920 = 0;
	*(int*) VA_14CE940 = 0;
	*(int*) VA_14CE8E4 = 0;
	*(int*) VA_14CF924 = 0;
	*(int*) VA_14CE944 = 0;
	*(int*) VA_14CE8E8 = 0;
	*(int*) VA_14CF928 = 0;
	*(int*) VA_14CE948 = 0;
}
