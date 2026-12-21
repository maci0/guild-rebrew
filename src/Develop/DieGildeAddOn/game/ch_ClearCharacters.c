extern char ch_CharacterSlots[];

void ch_DestroyCharacter(int);

/* ADDRESS: GOLDDETL 0x0040af70 */
/* ADDRESS: GOLDDE 0x0040b240 */
void ch_ClearCharacters(void)
{
	int a;
	int v;

	for (a = (int) &ch_CharacterSlots; a < ((int) &ch_CharacterSlots + 0xc00); a += 4) {
		v = *(int*) a;
		if (v != 0) {
			ch_DestroyCharacter(v);
			*(int*) a = 0;
		}
	}
}
