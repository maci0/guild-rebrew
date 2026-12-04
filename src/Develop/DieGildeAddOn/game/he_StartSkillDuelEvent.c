extern int gm_GameTime;

extern int gm_GameTime;
/* ADDRESS: GOLDTL 0x0054b420 */
/* ADDRESS: GOLDDE 0x005318e0 */
void he_StartSkillDuelEvent(char* entry)
{
	entry += 0x52;
	*(int*) entry = gm_GameTime;
	*(int*) (entry + 4) = *(int*) ((char*) &gm_GameTime + 4);
	*(int*) (entry + 8) = *(int*) ((char*) &gm_GameTime + 8);
	*(unsigned short*) (entry + 0xc) = *(unsigned short*) ((char*) &gm_GameTime + 0xc);
}
