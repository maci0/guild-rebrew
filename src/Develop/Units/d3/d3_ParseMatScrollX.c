

int __cdecl strtok(int, void*);
int __cdecl atoi(int);

extern char str_space[];
void __cdecl d3_ParseMatScrollX(int unused, char* ctx)
{
	char v;

	v = (char) atoi(strtok(0, (void*) str_space));
	*(char*) (*(int*) (ctx + 0x10) + *(int*) (ctx + 8) * 0xe0 + 0xc8) = v;
}
