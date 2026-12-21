extern char str_dollar_C[];
void d2_SetForm(int a, int b);
void io_AppendText(int a);
void d2_SetFormVisibility(int a, int b);

extern int* d2_TutorialState;
/* ADDRESS: GOLD 0x00577e20 */
/* ADDRESS: GOLDDE 0x00577b60 */
void d2_HideActionStatusPanel(void)
{
	d2_SetForm(*(int*) (*(int*) &d2_TutorialState + 0x24), 0);
	io_AppendText((int) str_dollar_C);
	d2_SetFormVisibility(*(int*) (*(int*) &d2_TutorialState + 0x24), 0);
}
