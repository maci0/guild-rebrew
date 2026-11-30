#if defined(REBREW_GOLDDE)
#define SKILL_DUEL_TIME_VA 0x79cca0
#else
#define SKILL_DUEL_TIME_VA 0x7f4c00
#endif

/* ADDRESS: GOLDTL 0x0054b420 */
/* ADDRESS: GOLDDE 0x005318e0 */
void __cdecl he_StartSkillDuelEvent(char* entry)
{
	entry += 0x52;
	*(int*) entry = *(int*) SKILL_DUEL_TIME_VA;
	*(int*) (entry + 4) = *(int*) (SKILL_DUEL_TIME_VA + 4);
	*(int*) (entry + 8) = *(int*) (SKILL_DUEL_TIME_VA + 8);
	*(unsigned short*) (entry + 0xc) = *(unsigned short*) (SKILL_DUEL_TIME_VA + 0xc);
}
