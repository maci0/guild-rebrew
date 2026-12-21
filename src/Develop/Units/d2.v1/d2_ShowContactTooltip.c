#include <string.h>
extern char str_HILFE_s_0[];
extern char str_ToolTip_ToolTip_Contact[];
extern char str_Z_s[];

char* strcpy(char*, const char*);
#pragma intrinsic(strcpy)
int txt_FindEntryIndex(char*);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);

/* ADDRESS: GOLDDETL 0x00577090 */
/* ADDRESS: GOLDDE 0x00588bb0 */
int d2_ShowContactTooltip(char* name)
{
	char base[0x80];
	char path[0x100];
	int idx;
	int h;

	strcpy(base, name);
	_strupr(base);
	sprintf(path, str_HILFE_s_0, base);
	idx = txt_FindEntryIndex(path);
	if (idx == -1) {
		return -1;
	}
	h = d2_LoadForm(0, 0, str_ToolTip_ToolTip_Contact);
	d2_CenterDialogWindows(h);
	d2_SetForm(0, 1);
	io_AppendText(str_Z_s, idx);
	d2_SetForm(0, 2);
	io_AppendText((char*) (idx + 1));
	return h;
}
