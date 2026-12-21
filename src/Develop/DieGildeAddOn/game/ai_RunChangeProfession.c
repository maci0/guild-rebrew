int amt_ExecGebaeudeBauen(int actor, char* building_spec, char* site_spec);
void cm_RequestChangeBits(int, int, int, int, int);
void cm_RequestSetEntityLevel(int, int);
void gm_ModifyHealth(int, int);

/* ADDRESS: GOLD 0x0049f7f0 */
/* ADDRESS: GOLDTL 0x0049f230 */
/* ADDRESS: GOLDDETL 0x0048dc60 */
/* ADDRESS: GOLDDE 0x0049f7f0 */
int ai_RunChangeProfession(char* a, char* b, int c)
{
	if (((int (*)(char*, char*, int)) amt_ExecGebaeudeBauen)(a, b, c) != 0) {
		cm_RequestChangeBits(*(int*) (a + 4), 0x1c8, 4, 0x1000000, 0);
		cm_RequestSetEntityLevel(*(int*) (a + 4), *(int*) (b + 0x10));
		gm_ModifyHealth(*(int*) (a + 4), 8);
		return 0x34;
	}
	return 0;
}
