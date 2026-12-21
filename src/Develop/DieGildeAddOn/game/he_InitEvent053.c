typedef struct {
	short w[7];
} Rec14;
/* SIZE 0xe */

int gm_RandomMod(int);

/* ADDRESS: GOLDDETL 0x005369c0 */
/* ADDRESS: GOLDDE 0x005483a0 */
void he_InitEvent053(char* e)
{
	*(int*) (e + 0xb0) = -1;
	*(Rec14*) (e + 0x52) = *(Rec14*) (e + 0x44);
	*(short*) (e + 0x56) += gm_RandomMod(4) + 2;
	*(int*) (e + 0x70) = 0;
}
