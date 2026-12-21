extern int main_MessageFilterMask;

/* ADDRESS: GOLDDETL 0x00563d40 */
/* ADDRESS: GOLDDE 0x00575710 */
void d2_ToggleMessageFilterFlag(int id, int on)
{
	switch (id) {
	case 0x605:
		if (on) {
			main_MessageFilterMask |= 1;
		}
		else {
			main_MessageFilterMask &= ~1;
		}
		break;
	case 0x606:
		if (on) {
			main_MessageFilterMask |= 2;
		}
		else {
			main_MessageFilterMask &= ~2;
		}
		break;
	case 0x607:
		if (on) {
			main_MessageFilterMask |= 4;
		}
		else {
			main_MessageFilterMask &= ~4;
		}
		break;
	case 0x608:
		if (on) {
			main_MessageFilterMask |= 8;
		}
		else {
			main_MessageFilterMask &= ~8;
		}
		break;
	case 0x609:
		if (on) {
			main_MessageFilterMask |= 0x10;
		}
		else {
			main_MessageFilterMask &= ~0x10;
		}
		break;
	case 0x60a:
		if (on) {
			main_MessageFilterMask |= 0x20;
		}
		else {
			main_MessageFilterMask &= ~0x20;
		}
		break;
	case 0x60b:
		if (on) {
			main_MessageFilterMask |= 0x40;
		}
		else {
			main_MessageFilterMask &= ~0x40;
		}
		break;
	case 0x60c:
		if (on) {
			main_MessageFilterMask |= 0x80;
		}
		else {
			main_MessageFilterMask &= ~0x80;
		}
		break;
	case 0x60d:
		if (on) {
			main_MessageFilterMask |= 0x100;
		}
		else {
			main_MessageFilterMask &= ~0x100;
		}
		break;
	}
}
