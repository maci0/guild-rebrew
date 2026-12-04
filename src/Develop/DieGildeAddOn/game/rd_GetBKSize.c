


extern int g_10058e0;
typedef struct BoxRec BoxRec;
extern BoxRec* g_10058e4;
extern char g_6816ac[];

int strcmpi(char*, char*);
int sprintf(char*, char*, ...);

/* ADDRESS: GOLDDE 0x004abac0 */
char* rd_GetBKSize(char* name)
{
	char buf[0x40];
	int i;

	for (i = 0; i < g_10058e0; i++) {
		if (strcmpi(name, (char*) g_10058e4 + i * 0x60) == 0)
			return (char*) g_10058e4 + i * 0x60;
	}
	sprintf(buf, g_6816ac, name);
	return 0;
}
