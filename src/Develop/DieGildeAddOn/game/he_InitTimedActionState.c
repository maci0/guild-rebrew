#pragma pack(push, 1)
struct blk14 {
	int a;
	int b;
	int c;
	short d;
};
#pragma pack(pop)

extern struct blk14 gm_CurrentYear;

/* ADDRESS: GOLD 0x0054c710 */
/* ADDRESS: GOLDDE 0x0054c4c0 */
void he_InitTimedActionState(char* p)
{
	int z;

	*(struct blk14*) (p + 0x52) = gm_CurrentYear;
	z = 0;
	*(short*) (p + 0x56) = 10;
	*(int*) (p + 0x58) = z;
	*(int*) (p + 0x5c) = z;
	*(int*) (p + 0xac) = z;
	*(int*) (p + 0xb0) = z;
	*(int*) (p + 0xb4) = z;
}
