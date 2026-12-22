#include "Develop/Units/d2.v1/d2_gui.h"

#include <stdio.h>
#include <string.h>
extern char* txt_TextEntries[];

struct NT_SESSION_INFO {
	short a;
	short b;
	short record_size;
	char player_name[0x20];
	unsigned char player_count;
	char pad;
	short server_port;
	char rest[0x40];
};
struct NT_PUBLISHED_SESSION_SLOT {
	struct NT_SESSION_INFO info;
	int slot_state;
};

extern int d2_NetLobbyForm;
extern struct NT_PUBLISHED_SESSION_SLOT nt_PublishedSessionSlot;
extern char s_6a2e24[];
extern char s_6a2e38[];

void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_FindResourceByName(char* name);
int d2_AddElementToWindow(int, int, int, int);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x578eb0: native addresses 0x578ec6, 0x578fbc, 0x578fc7 */
#define ADDR_14B5D34 ((int) txt_TextEntries + 0x10a14)
#define ADDR_6A9BB8 "%s: %d"
#define D2_CTRL_ARR ((D2_CONTROL_TL*) (d2_Controls))
#elif defined(REBREW_GOLD)
#define ADDR_14B5D34 ((int) txt_TextEntries + 0x10a14)
#define ADDR_6A9BB8 "%s: %d"
#define D2_CTRL_ARR ((D2_CONTROL_GOLD*) d2_Controls)
#else
#define ADDR_14B5D34 ((int) txt_TextEntries + 0x10a14)
#define ADDR_6A9BB8 "%s: %d"
#define D2_CTRL_ARR ((D2_CONTROL_TL*) (d2_Controls))
#endif
/* ADDRESS: GOLD 0x0058ad00 */
/* ADDRESS: GOLDTL 0x00593200 */
/* ADDRESS: GOLDDETL 0x00578eb0 */
/* ADDRESS: GOLDDE 0x0058aa30 */
void d2_DrawCityCoatOfArms(void)
{
	char s1[0x100];
	char s2[0x100];
	char s3[0x100];
	int flag;
	int slot;
	int row;
	int x;

	d2_SetForm(d2_NetLobbyForm, 2);
	io_AppendText(str_dollar_C);
	if (nt_PublishedSessionSlot.slot_state == 0x3f) { /* NOLINT(bugprone-branch-clone): keep native branch layout. */
		strcpy(s1, nt_PublishedSessionSlot.info.player_name);
		strcpy(s2, nt_PublishedSessionSlot.info.player_name);
		strupr(s1);
		flag = nt_PublishedSessionSlot.info.player_count;
	}
	else {
		strcpy(s1, nt_PublishedSessionSlot.info.player_name);
		strcpy(s2, nt_PublishedSessionSlot.info.player_name);
		strupr(s1);
		flag = nt_PublishedSessionSlot.info.player_count;
	}
	sprintf(s3, s_6a2e38, s1);
	slot = d2_FindResourceByName(s3);
	if (slot == -1) {
		slot = d2_FindResourceByName(s_6a2e24);
	}
	slot = d2_AddElementToWindow(5, 5, slot, d2_CurrentWindowId);
	x = D2_CTRL_ARR[slot].width + 0xf;
	row = d2_ShowTxt(x, 0x19, s2, d2_CurrentWindowId);
	sprintf(s1, (char*) ADDR_6A9BB8, *(int*) ADDR_14B5D34, flag);
	d2_ShowTxt(x, D2_CTRL_ARR[row].height + 0x1b, s1, d2_CurrentWindowId);
}
