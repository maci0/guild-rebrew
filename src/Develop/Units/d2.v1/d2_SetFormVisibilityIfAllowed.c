extern int cut_SkipMode;

void d2_SetFormVisibility(int k, int flag);

/* ADDRESS: GOLD 0x004e2bd0 */
/* ADDRESS: GOLDTL 0x004e4450 */
/* ADDRESS: GOLDDETL 0x004d0e40 */
/* ADDRESS: GOLDDE 0x004e2bd0 */
void d2_SetFormVisibilityIfAllowed(int k, int flag)
{
	if (cut_SkipMode != 0) {
		*(float*) &flag = 0.0f;
	}
	d2_SetFormVisibility(k, flag);
}
