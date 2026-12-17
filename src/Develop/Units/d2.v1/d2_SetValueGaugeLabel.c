extern char d2_Controls[];

void strncpy(int, int, int);

/* ADDRESS: GOLDDETL 0x0045c500 */
void d2_SetValueGaugeLabel(int slot, int label)
{
	strncpy(*(int*) &d2_Controls + slot * 0x2f4 + 0xa8, label, 0x3f);
}
