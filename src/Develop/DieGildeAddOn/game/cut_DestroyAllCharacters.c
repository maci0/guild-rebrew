
// cut_DestroyAllCharacters — for table: if(*p) cut_DestroyActiveCharacter(*p).

int __cdecl cut_DestroyActiveCharacter(int);

void __cdecl cut_DestroyAllCharacters(void)
{
	int p;
	for (p = 0x92ca80; p < 0x92cac0; p += 4) {
		if (*(int*) p != 0) {
			cut_DestroyActiveCharacter(*(int*) p);
		}
	}
}
