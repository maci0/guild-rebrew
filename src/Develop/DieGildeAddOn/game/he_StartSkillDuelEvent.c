
extern int gm_GameTime;
/* ADDRESS: GOLDTL 0x0054b420 */
/* ADDRESS: GOLDDE 0x005318e0 */
void __cdecl he_StartSkillDuelEvent(char* entry)
{
	entry += 0x52;
	*(int*) entry = gm_GameTime;
	*(int*) (entry + 4) = *(int*) ((int) &gm_GameTime + 4);
	*(int*) (entry + 8) = *(int*) ((int) &gm_GameTime + 8);
	*(unsigned short*) (entry + 0xc) = *(unsigned short*) ((int) &gm_GameTime + 0xc);
}
