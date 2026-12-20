/* d2_SetTooltipPanelVisible -- if([0x62571c]!=-1) d2_SetFormVisibility([0x6faa60], a). */

extern int d2_ActionPopupFormId;
extern int d2_ActionPopupSelectedIndex;
int d2_SetFormVisibility(int, int);

void d2_SetTooltipPanelVisible(int visible)
{
	if (d2_ActionPopupSelectedIndex != -1) {
		d2_SetFormVisibility(d2_ActionPopupFormId, visible);
	}
}
