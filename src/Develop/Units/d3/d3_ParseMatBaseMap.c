
const char str_space[] = " ";
const char str_dquote[] = "\"";
char* strtok(char*, const char*);
char* strrchr(char*, int);
void d3_ValidateTextureDimensions(char*, int);

/* ADDRESS: GOLDDETL 0x00442d20 */
/* ADDRESS: GOLDDE 0x0044e6f0 */
void d3_ParseMatBaseMap(int unused, int* o)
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
	d = (char*) o[4] + o[2] * 0xe0;
	do {
		c = *q++;
		*d++ = c;
	} while (c != 0);
	d3_ValidateTextureDimensions((char*) o[4] + o[2] * 0xe0, 1);
}
