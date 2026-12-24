extern const char d2_TutorialState[];
/* ADDRESS: GOLDTL 0x0057fbb0 */
/* ADDRESS: GOLDDETL 0x00565950 */
/* ADDRESS: GOLDDE 0x00577320 */
int d2_GetTutSubStepIndex(void)
{
	return *(int*) (*(int*) &d2_TutorialState + 0x38);
}
