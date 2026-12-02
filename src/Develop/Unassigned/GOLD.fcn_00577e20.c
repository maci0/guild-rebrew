void __cdecl d2_SetForm(int a, int b);
void __cdecl io_AppendText(int a);
void __cdecl d2_SetFormVisibility(int a, int b);

/* ADDRESS: GOLD 0x00577e20 */
void __cdecl d2_HideActionStatusPanel(void)
{
	d2_SetForm(*(int *)(*(int *)0x5eec60 + 0x24), 0);
	io_AppendText(0x602548);
	d2_SetFormVisibility(*(int *)(*(int *)0x5eec60 + 0x24), 0);
}
