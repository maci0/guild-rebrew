extern int d2_CardGameFormId;
void d2_DestroyForm(int);

/* ADDRESS: GOLDTL 0x005e6dd0 */
/* ADDRESS: GOLDDETL 0x005c8090 */
void d2_DestroyCardGameForm(void)
{
	d2_DestroyForm(*&d2_CardGameFormId);
	*&d2_CardGameFormId = -1;
}
