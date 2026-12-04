extern int sv_ClickedObjekt;
extern int sv_ClickedObjekt;



int main_RunFrameLoop(void*, int);
int strcmpi(void*, int);
void d2_RunTechTreeDialog(int, int);

/* ADDRESS: GOLDDE 0x00580370 */
void d2_RunUpgradeTechTreeHud(int a)
{
	while (main_RunFrameLoop(d2_RunUpgradeTechTreeHud, 0x67fff)) {
		if (sv_ClickedObjekt != 0 && strcmpi("UPGRADE", sv_ClickedObjekt) == 0) {
			d2_RunTechTreeDialog(a, 0x2c);
		}
	}
}
