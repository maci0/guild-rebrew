extern int main_MessageFilterMask;

/* ADDRESS: GOLD 0x00575900 */
/* ADDRESS: GOLDTL 0x0057de80 */
/* ADDRESS: GOLDDETL 0x00563c70 */
/* ADDRESS: GOLDDE 0x00575640 */
int d2_IsPrivilegeMessageEnabled(unsigned int message)
{
	switch (message) {
	case 0x605:
		if (main_MessageFilterMask & 1) {
			return 1;
		}
		break;
	case 0x606:
		if (main_MessageFilterMask & 2) {
			return 1;
		}
		break;
	case 0x607:
		if (main_MessageFilterMask & 4) {
			return 1;
		}
		break;
	case 0x608:
		if (main_MessageFilterMask & 8) {
			return 1;
		}
		break;
	case 0x609:
		if (main_MessageFilterMask & 0x10) {
			return 1;
		}
		break;
	case 0x60a:
		if (main_MessageFilterMask & 0x20) {
			return 1;
		}
		break;
	case 0x60b:
		if (main_MessageFilterMask & 0x40) {
			return 1;
		}
		else {
			return 0;
		}
	case 0x60c:
		if (main_MessageFilterMask & 0x80) {
			return 1;
		}
		break;
	case 0x60d:
		if (main_MessageFilterMask & 0x100) {
			return 1;
		}
		break;
	}
	return 0;
}
