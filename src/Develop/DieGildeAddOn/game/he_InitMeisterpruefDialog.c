typedef struct {
	short w[7];
} Rec14;
/* SIZE 0xe */

void gm_AddTime(char*, int, int, int);

/* ADDRESS: GOLDDETL 0x00536d70 */
/* ADDRESS: GOLDDE 0x00548750 */
void he_InitMeisterpruefDialog(char* e)
{
	*(Rec14*) (e + 0x52) = *(Rec14*) (e + 0x44);
	gm_AddTime(e + 0x52, 3, 0, 0);
}
