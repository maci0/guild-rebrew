void gm_ModifyHealth(int, int);

/* ADDRESS: GOLDDETL 0x005bd770 */
/* ADDRESS: GOLDDE 0x005cfb60 */
int gm_ObjGrant2ActionPoints(char* p)
{
	gm_ModifyHealth(*(int*) (p + 4), 2);
	return 1;
}
