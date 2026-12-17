extern char* cut_CutsceneSpectators[];

void cut_DestroyActiveCharacter(int);

/* ADDRESS: GOLDDETL 0x004c6f70 */
void cut_DestroyAllActiveCharacters(void)
{
	int a;
	int v;

	for (a = (int) &cut_CutsceneSpectators; a < ((int) &cut_CutsceneSpectators + 0x40); a += 4) {
		v = *(int*) a;
		if (v != 0) {
			cut_DestroyActiveCharacter(v);
		}
	}
}
