


extern float flt_6;

int ahm_CheckFlag(void*);
int ahm_CountActiveSlots(char*);
float ahm_GetEssenceValue(char*, int);

/* ADDRESS: GOLDDE 0x004d8df0 */
int ahm_HasRecipeSlotCapacity(char* entity)
{
	int count;

	if (ahm_CheckFlag(entity) == 0) {
		return 0;
	}
	count = ahm_CountActiveSlots(entity);
	return (int) (ahm_GetEssenceValue(entity, 2) * flt_6) > count;
}
