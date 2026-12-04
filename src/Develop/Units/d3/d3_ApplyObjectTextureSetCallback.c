extern char str_pfl[5];
extern char str_vg[4];
extern char str_vg_2[5];
int __cdecl strncmp(void*, char*, int);
void __cdecl SelectTextureSet(int, int, int, int);

/* ADDRESS: GOLDTL 0x004e6da0 */
char __cdecl d3_ApplyObjectTextureSetCallback(char* obj, int* id)
{
	int kind;
	int who;

	who = *id;
	kind = *(int*) (obj + 0x220);
	if (kind != 2 && kind != 4 && kind != 3) {
		if (strncmp(obj, str_pfl, 4) != 0
		    && strncmp(obj, str_vg, 3) != 0
		    && strncmp(obj, str_vg_2, 4) != 0) {
			SelectTextureSet((int) obj, *(int*) (obj + 0x1cc), who, 1);
		}
	}
	return 1;
}
