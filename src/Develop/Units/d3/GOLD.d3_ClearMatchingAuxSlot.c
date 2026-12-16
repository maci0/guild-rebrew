void d3_ReleaseResourceSlot(int* holder);
/* ADDRESS: GOLD 0x0045cd50 */
char d3_ClearMatchingAuxSlot(char* this, int id)
{
	int i;

	if ((*(unsigned char*) (this + 0x211) & 4) != 0 && *(int*) (this + 0x1ec) != 0) {
		for (i = 0; i < 0x200; i += 0x80) {
			if (*(int*) (*(int*) (this + 0x1ec) + i + 0x754) != 0 &&
			    *(int*) (*(int*) (this + 0x1ec) + i + 0x758) == id) {
				d3_ReleaseResourceSlot((int*) (*(int*) (this + 0x1ec) + i + 0x754));
				*(int*) (*(int*) (this + 0x1ec) + i + 0x758) = 0;
				*(int*) (*(int*) (this + 0x1ec) + i + 0x76c) = 0;
				*(int*) (*(int*) (this + 0x1ec) + i + 0x770) = 0;
				*(int*) (*(int*) (this + 0x1ec) + i + 0x774) = 0;
			}
		}
	}
	return 1;
}
