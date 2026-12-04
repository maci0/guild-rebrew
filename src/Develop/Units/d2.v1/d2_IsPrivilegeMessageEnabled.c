extern int main_MessageFilterMask;
/* ADDRESS: GOLDTL 0x0057de80 */
/* ADDRESS: GOLDDE 0x00563c70 */
int __cdecl d2_IsPrivilegeMessageEnabled(unsigned int a0)
{
	int v;

	switch (a0) {
	case 0x605:
		if (*(unsigned char*) &main_MessageFilterMask & 1)
			return 1;
		break;
	case 0x606:
		if (*(unsigned char*) &main_MessageFilterMask & 2)
			return 1;
		break;
	case 0x607:
		if (*(unsigned char*) &main_MessageFilterMask & 4)
			return 1;
		break;
	case 0x608:
		if (*(unsigned char*) &main_MessageFilterMask & 8)
			return 1;
		break;
	case 0x609:
		if (*(unsigned char*) &main_MessageFilterMask & 0x10)
			return 1;
		break;
	case 0x60a:
		if (*(unsigned char*) &main_MessageFilterMask & 0x20)
			return 1;
		break;
	case 0x60b:
		return (*(signed char*) &main_MessageFilterMask & 0x40) != 0;
	case 0x60c:
		if ((*(unsigned char*) &main_MessageFilterMask & 0x80) == 0)
			break;
		return 1;
	case 0x60d:
		if (*(unsigned int*) &main_MessageFilterMask & 0x100)
			return 1;
		break;
	}
	return 0;
}
