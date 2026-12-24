#ifdef REBREW_GOLD
extern unsigned int g_6f263c;

/* ADDRESS: GOLD 0x00575900 */
/* ADDRESS: GOLDDE 0x00575640 */
unsigned int d2_IsPrivilegeMessageEnabled(unsigned int id)
{
	unsigned int v;

	switch (id) {
	case 0x605:
		if (g_6f263c & 1) {
			return 1;
		}
		break;
	case 0x606:
		if (g_6f263c & 2) {
			return 1;
		}
		break;
	case 0x607:
		if (g_6f263c & 4) {
			return 1;
		}
		break;
	case 0x608:
		if (g_6f263c & 8) {
			return 1;
		}
		break;
	case 0x609:
		if (g_6f263c & 0x10) {
			return 1;
		}
		break;
	case 0x60a:
		if (g_6f263c & 0x20) {
			return 1;
		}
		break;
	case 0x60b:
		v = (signed char) g_6f263c;
		if (v & 0x40) {
			return 1;
		}
		else {
			return 0;
		}
	case 0x60c:
		if (g_6f263c & 0x80) {
			return 1;
		}
		break;
	case 0x60d:
		if (g_6f263c & 0x100) {
			return 1;
		}
		break;
	}
	return 0;
}
#else
extern int g_7749f4;

/* ADDRESS: GOLDDETL 0x00563c70 */
/* ADDRESS: GOLDTL 0x0057de80 */
int d2_IsPrivilegeMessageEnabled(unsigned int message)
{
	switch (message) {
	case 0x605:
		if (*(signed char*) &g_7749f4 & 1) {
			return 1;
		}
		break;
	case 0x606:
		if (*(signed char*) &g_7749f4 & 2) {
			return 1;
		}
		break;
	case 0x607:
		if (*(signed char*) &g_7749f4 & 4) {
			return 1;
		}
		break;
	case 0x608:
		if (*(signed char*) &g_7749f4 & 8) {
			return 1;
		}
		break;
	case 0x609:
		if (*(signed char*) &g_7749f4 & 0x10) {
			return 1;
		}
		break;
	case 0x60a:
		if (*(signed char*) &g_7749f4 & 0x20) {
			return 1;
		}
		break;
	case 0x60b:
		if (*(signed char*) &g_7749f4 & 0x40) {
			return 1;
		}
		else {
			return 0;
		}
	case 0x60c:
		if (*(unsigned char*) &g_7749f4 & 0x80) {
			return 1;
		}
		break;
	case 0x60d:
		if (g_7749f4 & 0x100) {
			return 1;
		}
		break;
	}
	return 0;
}
#endif
