


// SIZE 0x6
typedef struct {
	char c[6];
} Name6;

// SIZE 0x5
typedef struct {
	char c[5];
} Name5;

extern char d2_MenuPlayerSetup[];
extern unsigned char g_7e23e1;
extern unsigned char g_7e23e2;
extern char g_7e23e3;
extern int g_7e23e4;
extern char g_7e23e8;
extern char g_7e23e9;
extern char g_7e23ea[];
extern char g_7e240a[];
extern char g_7e2430[5];
extern int g_7e2468;
extern char* g_14b4fa8;
extern char* g_14b4fac;
extern char str_patrizier_MANN2[];

char* __cdecl strcpy(char*, const char*);
#pragma intrinsic(strcpy)
int __cdecl gm_FindHeadIconIndex(char*);
Name6 __cdecl gm_GetStatRecord(int);

/* ADDRESS: GOLDDE 0x0056a2a0 */
void __cdecl d2_InitDefaultMenueProfile(void)
{
	Name6 r;

	(*(unsigned char*)d2_MenuPlayerSetup) = 0x4b;
	g_7e23e1 = 0x18;
	(*(unsigned char*)&g_7e23e3) = 0x33;
	g_7e23e2 = 0x10;
	g_7e23e4 = 0x59a;
	(*(unsigned char*)&g_7e23e8) = 0;
	(*(unsigned char*)&g_7e23e9) = 0;
	g_7e2468 = gm_FindHeadIconIndex(str_patrizier_MANN2) + 0x639;
	strcpy(g_7e23ea, g_14b4fa8);
	strcpy(g_7e240a, g_14b4fac);
	r = gm_GetStatRecord((*(unsigned char*)&g_7e23e3));
	*(Name5*) g_7e2430 = *(Name5*) &r;
}
