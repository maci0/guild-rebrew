extern int sv_ClickedObjekt;

int main_RunFrameLoop(void*, int);
int strcmpi(void*, int);
void d2_RunTechTreeDialog(char* a0, int a1);

/* ADDRESS: GOLDDETL 0x00580370 */
/* ADDRESS: GOLDDE 0x00592230 */
void d2_RunUpgradeTechTreeHud(int a)
{
	while (main_RunFrameLoop(d2_RunUpgradeTechTreeHud, 0x67fff)) {
		if (sv_ClickedObjekt != 0 && strcmpi("UPGRADE", sv_ClickedObjekt) == 0) {
			d2_RunTechTreeDialog((char*) a, 0x2c);
		}
	}
}
