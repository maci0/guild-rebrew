/* ADDRESS: GOLDTL 0x004f5910 */
int cm_HasStraftatEntry(int owner, int key)
{
	int found;
	int* p;

	found = 0;
	for (p = (int*) 0x99f804; (int) p < 0x9a3804; p += 2) {
		if (p[-1] == owner && p[0] == key) {
			found = 1;
			break;
		}
	}
	return found;
}
