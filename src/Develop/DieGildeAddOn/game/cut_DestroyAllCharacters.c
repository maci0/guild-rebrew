/* cut_DestroyAllCharacters -- for table: if(*p) cut_DestroyActiveCharacter(*p). */

extern char* cut_CutsceneSpectators[];

int cut_DestroyActiveCharacter(int);

/* ADDRESS: GOLDDE 0x004d8c40 */
void cut_DestroyAllCharacters(void)
{
	int p;
	for (p = (int) &cut_CutsceneSpectators; p < ((int) &cut_CutsceneSpectators + 0x40); p += 4) {
		if (*(int*) p != 0) {
			cut_DestroyActiveCharacter(*(int*) p);
		}
	}
}
