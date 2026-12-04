


char* gm_LookupEntityRecordById(int);
float gm_RandomFloat01(void);
void he_RewardRandomItemOrGold0a4(char*);
void he_GrantSmallSkillOrFavor0a4(char*);
void he_GrantScaledGold0a4(char*);
void he_FreeAction(char*);

/* ADDRESS: GOLDDE 0x005639d0 */
void he_UpdateEvent0a4(char* o)
{
	char* x;
	float r;

	x = gm_LookupEntityRecordById(*(int*) (o + 0xc));
	if (*(int*) (o + 0x70) != -1 && *(int*) (o + 0x70) != -2 && x != 0) {
		r = gm_RandomFloat01();
		if (r > 0.8f) {
			he_RewardRandomItemOrGold0a4(x);
		} else if (r > 0.4f) {
			he_GrantSmallSkillOrFavor0a4(x);
		} else {
			he_GrantScaledGold0a4(x);
		}
	}
	he_FreeAction(o);
}
