typedef struct {
	short w[7];
} Rec14;
/* SIZE 0xe */

void gm_AddTime(char*, int, int, int);

/* ADDRESS: GOLDTL 0x0055ffa0 */
/* ADDRESS: GOLDDETL 0x00546170 */
/* ADDRESS: GOLD 0x00557d80 */
/* ADDRESS: GOLDDE 0x00557b30 */
void he_StartLagerErweitern(char* e)
{
	*(Rec14*) (e + 0x52) = *(Rec14*) (e + 0x44);
	gm_AddTime(e + 0x52, 2, 0, 0);
}
