#include <stdio.h>
#include <string.h>

#include "Develop/Units/d2.v1/d2_gui.h"
extern char str_dollar_C[];

struct netinfo {
	short a;
	short b;
	short size;
	char name[0x20];
	unsigned char mode;
	char pad;
	short port;
	char rest[0x40];
};
struct netslot {
	struct netinfo info;
	int x;
};

extern int d2_NetLobbyForm;
extern struct netslot g_9baa70;
extern int d2_CurrentWindowId;
extern char* d2_Controls;
extern char s_6a2e24[];
extern char s_6a2e38[];

void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_FindResourceByName(char* name);
int __cdecl d2_AddElementToWindow(int, int, int, int);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x578eb0: native addresses 0x578ec6, 0x578fbc, 0x578fc7 */
#define ADDR_14B5D34 0x145ac94
#define ADDR_6A9BB8 0x653d5c
#define D2_CTRL_ARR ((D2_CONTROL_TL*) (d2_Controls))
#elif defined(REBREW_GOLD)
#define ADDR_14B5D34 0x144abd4
#define ADDR_6A9BB8 0x62aaa4
#define D2_CTRL_ARR ((D2_CONTROL_GOLD*) g_00f8f080)
#else
#define ADDR_14B5D34 0x14b5d34
#define ADDR_6A9BB8 0x6a9bb8
#define D2_CTRL_ARR ((D2_CONTROL_TL*) (d2_Controls))
#endif
/* ADDRESS: GOLDTL 0x00593200 */
/* ADDRESS: GOLDDE 0x00578eb0 */
void __cdecl d2_DrawCityCoatOfArms(void)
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
	if (g_9baa70.x == 0x3f) {
		strcpy(s1, g_9baa70.info.name);
		strcpy(s2, g_9baa70.info.name);
		strupr(s1);
		flag = g_9baa70.info.mode;
	} else {
		strcpy(s1, g_9baa70.info.name);
		strcpy(s2, g_9baa70.info.name);
		strupr(s1);
		flag = g_9baa70.info.mode;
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
