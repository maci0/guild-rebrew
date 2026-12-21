#if defined(REBREW_GOLD)
extern char d2_GoldWindowActiveView[];    /* 0x00f8f3a0 */
extern char d2_GoldWindowElementIdView[]; /* 0x00f8f38c */

void d2_DestroyGuiElement(int);

/* ADDRESS: GOLD 0x00472cd0 */
/* ADDRESS: GOLDDE 0x00472ce0 */
int d2_CloseWindow(int index)
{
	char* entry;

	entry = d2_GoldWindowActiveView + index * 0x3c4;
	if (*(int*) entry != 0) {
		d2_DestroyGuiElement(*(int*) (d2_GoldWindowElementIdView + index * 0x3c4));
		return 1;
	}
	return 0;
}
#else
extern char d2_WindowActiveView[];
extern char d2_WindowElementIdView[];

void d2_DestroyElement(int);

/* ADDRESS: GOLDTL 0x0046f280 */
/* ADDRESS: GOLDDETL 0x00462810 */
int d2_CloseWindow(int index)
{
	char* p;

	p = d2_WindowActiveView + index * 0x3cc;
	if (*(int*) p != 0) {
		d2_DestroyElement(*(int*) (d2_WindowElementIdView + index * 0x3cc));
		return 1;
	}
	return 0;
}
#endif
