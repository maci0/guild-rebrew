/* SIZE 0x6 */
typedef struct {
	char c[6];
} Name6;

/* SIZE 0x5 */
typedef struct {
	char c[5];
} Name5;

extern char d2_MenuPlayerSetup[];
extern unsigned char g_7e23e1;
extern unsigned char g_7e23e2;
extern char d2_PlayerProfession;
extern int d2_PlayerCoatOfArms;
extern char d2_PlayerGender;
extern char d2_PlayerFaith;
extern char d2_PlayerFirstName[];
extern char d2_PlayerFamilyName[];
extern char g_7e2430[5];
extern int d2_PlayerHeadIcon;
extern char* g_14b4fa8;
extern char* g_14b4fac;
extern char str_patrizier_MANN2[];

char* strcpy(char*, const char*);
#pragma intrinsic(strcpy)
int gm_FindHeadIconIndex(char*);
Name6 gm_GetStatRecord(int);

/* ADDRESS: GOLDDETL 0x0056a2a0 */
void d2_InitDefaultMenueProfile(void)
{
	Name6 r;

	(*(unsigned char*) d2_MenuPlayerSetup) = 0x4b;
	g_7e23e1 = 0x18;
	(*(unsigned char*) &d2_PlayerProfession) = 0x33;
	g_7e23e2 = 0x10;
	d2_PlayerCoatOfArms = 0x59a;
	(*(unsigned char*) &d2_PlayerGender) = 0;
	(*(unsigned char*) &d2_PlayerFaith) = 0;
	d2_PlayerHeadIcon = gm_FindHeadIconIndex(str_patrizier_MANN2) + 0x639;
	strcpy(d2_PlayerFirstName, g_14b4fa8);
	strcpy(d2_PlayerFamilyName, g_14b4fac);
	r = gm_GetStatRecord((*(unsigned char*) &d2_PlayerProfession));
	*(Name5*) g_7e2430 = *(Name5*) &r;
}
