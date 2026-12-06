
/* d2_SetTooltipPanelVisible -- if([0x62571c]!=-1) d2_SetFormVisibility([0x6faa60], a). */

int d2_SetFormVisibility(int, int);

void d2_SetTooltipPanelVisible(int visible)
{
	if (*(int*) 0x62571c != -1) {
		d2_SetFormVisibility(*(int*) 0x6faa60, visible);
	}
}
