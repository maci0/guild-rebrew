#pragma pack(2)
/* SIZE 0xe */
struct pos14 {
	int a;
	int b;
	int c;
	short d;
};
#pragma pack()

/* ADDRESS: GOLDDETL 0x0053b280 */
/* ADDRESS: GOLDDE 0x0054cc20 */
void he_InitAction0x69(char* e)
{
	*(struct pos14*) (e + 0x52) = *(struct pos14*) (e + 0x44);
	*(int*) (e + 0x70) = 0;
	*(int*) (e + 0xb4) = 0;
}
