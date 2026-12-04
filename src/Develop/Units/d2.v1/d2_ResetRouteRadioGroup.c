extern int d2_RouteRadioGroupId;


void d2_ClearRadioGroup(int);

/* ADDRESS: GOLDDE 0x004abee0 */
void d2_ResetRouteRadioGroup(void)
{
	if (*&d2_RouteRadioGroupId != -1) {
		d2_ClearRadioGroup(*&d2_RouteRadioGroupId);
	}
	*&d2_RouteRadioGroupId = -1;
}
