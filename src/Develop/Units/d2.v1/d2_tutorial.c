extern char str_dollar_C[];
extern int* d2_TutorialState;
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
void __cdecl d2_SetFormVisibility(int, int);
extern int* d2_TutorialState; extern char d2_TutorialActive[];

void __cdecl d2_DestroyForm(int);
int __cdecl d2_StartTutorial();

/* ADDRESS: GOLDTL 0x005803f0 */
/* ADDRESS: GOLDDE 0x00566190 */
void __cdecl d2_HideTutorialHint(void)
{
	d2_SetForm(*(int*) (*(int*) &d2_TutorialState + 0x24), 0);
	io_AppendText((char*) ((int) &str_dollar_C));
	d2_SetFormVisibility(*(int*) (*(int*) &d2_TutorialState + 0x24), 0);
}

/* ADDRESS: GOLDTL 0x005805e0 */
/* ADDRESS: GOLDDE 0x00566380 */
void __cdecl d2_CloseTutorialProgress(void)
{
	int dialog;

	dialog = *(int*) (((char*) d2_TutorialState) + 0x68);
	if (dialog != -1) {
		d2_DestroyForm(dialog);
		*(int*) (((char*) d2_TutorialState) + 0x68) = -1;
	}
}

#if defined(REBREW_GOLDDE)
#define TUTORIAL_STATE 0x618de0
#else
#define TUTORIAL_STATE 0x665f08
#endif

/* ADDRESS: GOLDTL 0x005809d0 */
/* ADDRESS: GOLDDE 0x00566770 */
void __cdecl d2_ResetTutorialStep(void)
{
	*(int*) (*(int*) TUTORIAL_STATE + 0x1c) = 0;
	*(int*) (*(int*) TUTORIAL_STATE + 0x20) = -1;
}

/* ADDRESS: GOLDTL 0x005809f0 */
/* ADDRESS: GOLDDE 0x00566790 */
int __cdecl d2_IsTutorialInactive(void)
{
	return *(int*) &d2_TutorialActive == 0;
}

/* ADDRESS: GOLDTL 0x00580a00 */
int __cdecl d2_StartTutorialWithPages(int count, int flags)
{
	if (count != 5) {
		return -2;
	}
	*(int*) 0x6a81dc = *(int*) flags;
	*(char*) 0x6a81e0 = *(char*) (flags + 4);
	return d2_StartTutorial();
}
