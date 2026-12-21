/* SIZE 0x6 */
typedef struct {
	char c[6];
} Name6;

/* SIZE 0x5 */
typedef struct {
	char c[5];
} Name5;

extern char d2_MenuPlayerSetup[];
extern char d2_PlayerProfession;
extern int d2_PlayerCoatOfArms;
extern char d2_PlayerGender;
extern char d2_PlayerFaith;
extern char d2_PlayerFirstName[];
extern char d2_PlayerFamilyName[];
extern int d2_PlayerHeadIcon;
extern char* txt_TextEntries[];
extern char str_patrizier_MANN2[];

char* strcpy(char*, const char*);
#pragma intrinsic(strcpy)
int gm_FindHeadIconIndex(char*);
Name6 gm_GetStatRecord(int);

/* ADDRESS: GOLDDETL 0x0056a2a0 */
/* ADDRESS: GOLDDE 0x0057bc30 */
void d2_InitDefaultMenueProfile(void)
{
	Name6 r;

	(*(unsigned char*) d2_MenuPlayerSetup) = 0x4b;
	d2_MenuPlayerSetup[1] = 0x18;
	(*(unsigned char*) &d2_PlayerProfession) = 0x33;
	d2_MenuPlayerSetup[2] = 0x10;
	d2_PlayerCoatOfArms = 0x59a;
	(*(unsigned char*) &d2_PlayerGender) = 0;
	(*(unsigned char*) &d2_PlayerFaith) = 0;
	d2_PlayerHeadIcon = gm_FindHeadIconIndex(str_patrizier_MANN2) + 0x639;
	strcpy(d2_PlayerFirstName, txt_TextEntries[16162]);
	strcpy(d2_PlayerFamilyName, txt_TextEntries[16163]);
	r = gm_GetStatRecord((*(unsigned char*) &d2_PlayerProfession));
	*(Name5*) (d2_MenuPlayerSetup + 0x50) = *(Name5*) &r;
}
