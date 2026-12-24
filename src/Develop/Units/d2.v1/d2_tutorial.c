extern int d2_CompletedTutorialFlags[5];
extern char str_dollar_C[];
extern int* const d2_TutorialState;
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_SetFormVisibility(int, int);
extern char d2_TutorialActive[];

void d2_DestroyForm(int);
int d2_StartTutorial();

/* ADDRESS: GOLD 0x00577e20 */
/* ADDRESS: GOLDTL 0x005803f0 */
/* ADDRESS: GOLDDETL 0x00566190 */
/* ADDRESS: GOLDDE 0x00577b60 */
void d2_HideTutorialHint(void)
{
	d2_SetForm(*(int*) (*(int*) &d2_TutorialState + 0x24), 0);
	io_AppendText((char*) ((int) &str_dollar_C));
	d2_SetFormVisibility(*(int*) (*(int*) &d2_TutorialState + 0x24), 0);
}

/* ADDRESS: GOLDTL 0x005805e0 */
/* ADDRESS: GOLDDETL 0x00566380 */
/* ADDRESS: GOLDDE 0x00577d60 */
void d2_CloseTutorialProgress(void)
{
	int dialog;

	dialog = *(int*) (((char*) d2_TutorialState) + 0x68);
	if (dialog != -1) {
		d2_DestroyForm(dialog);
		*(int*) (((char*) d2_TutorialState) + 0x68) = -1;
	}
}

#if defined(REBREW_GOLDDETL)
#define TUTORIAL_STATE ((int) &d2_TutorialState)
#elif defined(REBREW_GOLD)
#define TUTORIAL_STATE ((int) &d2_TutorialState)
#else
#define TUTORIAL_STATE ((int) &d2_TutorialState)
#endif

/* ADDRESS: GOLDTL 0x005809d0 */
/* ADDRESS: GOLDDETL 0x00566770 */
/* ADDRESS: GOLDDE 0x00578150 */
void d2_ResetTutorialStep(void)
{
	*(int*) (*(int*) TUTORIAL_STATE + 0x1c) = 0;
	*(int*) (*(int*) TUTORIAL_STATE + 0x20) = -1;
}

/* ADDRESS: GOLDTL 0x005809f0 */
/* ADDRESS: GOLDDETL 0x00566790 */
/* ADDRESS: GOLDDE 0x00578170 */
int d2_IsTutorialInactive(void)
{
	return *(int*) &d2_TutorialActive == 0;
}

/* ADDRESS: GOLDTL 0x00580a00 */
int d2_StartTutorialWithPages(int count, int flags)
{
	if (count != 5) {
		return -2;
	}
	*(int*) d2_CompletedTutorialFlags = *(int*) flags;
	*(char*) ((char*) d2_CompletedTutorialFlags + 0x4) = *(char*) (flags + 4);
	return d2_StartTutorial();
}
