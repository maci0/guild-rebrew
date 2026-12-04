extern char str_dollar_C[];
void __cdecl d2_SetForm(int a, int b);
void __cdecl io_AppendText(int a);
void __cdecl d2_SetFormVisibility(int a, int b);

extern int * d2_TutorialState;
/* ADDRESS: GOLD 0x00577e20 */
void __cdecl d2_HideActionStatusPanel(void)
{
	d2_SetForm(*(int *)(*(int *) &d2_TutorialState + 0x24), 0);
	io_AppendText((int) str_dollar_C);
	d2_SetFormVisibility(*(int *)(*(int *) &d2_TutorialState + 0x24), 0);
}
