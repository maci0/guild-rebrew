


extern char str_dquote[];

char* __cdecl strtok(char*, char*);
char* __cdecl strrchr(char*, int);
void __cdecl d3_ValidateTextureDimensions(char*, int);

/* ADDRESS: GOLDDE 0x00442d90 */
void __cdecl d3_ParseMatBumpMap(int unused, int* o)
{
	char* s;
	char* p;
	char* d;
	char c;
	char* q;

	s = strtok(0, str_dquote);
	p = strrchr(s, '.');
	if (p != 0) {
		*p = 0;
	}
	q = s;
	d = (char*) o[4] + o[2] * 0xe0 + 0x40;
	do {
		c = *q++;
		*d++ = c;
	} while (c != 0);
	d3_ValidateTextureDimensions((char*) o[4] + o[2] * 0xe0 + 0x40, 1);
}
