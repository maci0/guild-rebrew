void ch_EnsureCharacterMeshes(int);
void d3_RemoveObjectAnimation(int, int);

/* ADDRESS: GOLD 0x004059c0 */
/* ADDRESS: GOLDDE 0x004059c0 */
void ch_ClearSittingAnimation(int s)
{
	int a;

	if ((*(unsigned char*) (s + 0x8c) & 0x10) == 0) {
		return;
	}
	if (*(int*) (s + 0x74) != 0) {
		if (*(int*) (*(int*) (s + 0x34) + 0x1cc) == 0) {
			ch_EnsureCharacterMeshes(s);
		}
		a = *(int*) (*(int*) (s + 0x74) + 0x68);
		if (a != 0) {
			d3_RemoveObjectAnimation(*(int*) (*(int*) (s + 0x34) + 0x1ec) + 0xf4, a);
		}
		*(int*) (s + 0x74) = 0;
	}
	*(unsigned char*) (s + 0x8c) &= 0xef;
}
