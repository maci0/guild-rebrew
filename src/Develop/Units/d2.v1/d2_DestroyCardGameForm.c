extern int g_6ad568;
void d2_DestroyForm(int);

/* ADDRESS: GOLDTL 0x005e6dd0 */
/* ADDRESS: GOLDDE 0x005c8090 */
void d2_DestroyCardGameForm(void)
{
	d2_DestroyForm(*&g_6ad568);
	*&g_6ad568 = -1;
}
