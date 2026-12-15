extern int d2_LoadFormDirectFlag;

int d2_LoadForm(int posX, int posY, char* formName);

/* ADDRESS: GOLDTL 0x00471160 */
int d2_LoadFormDirect(int posX, int posY, char* formName)
{
	d2_LoadFormDirectFlag = 1;
	return d2_LoadForm(posX, posY, formName);
}
