/* clang-format off */
#include <string.h>
#include "DieGildeAddOn/windows/windows_storage.h"
#include <stdio.h>
/* clang-format on */

__declspec(dllimport) unsigned int __stdcall GetPrivateProfileIntA(const char*, const char*, int, const char*);
__declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);

int main_MessageFilterMask = 0;
/* The tutorial state is reached through the pointer only; its size is the distance to the next variable. */
MESSAGE_FILTER_STORAGE message_filter_Storage;

/* ADDRESS: GOLDDETL 0x00563bf0 */
/* ADDRESS: GOLD 0x00575880 */
/* ADDRESS: GOLDDE 0x005755c0 */
void main_LoadMessageFilterMask(char* text)
{
	strcpy(message_filter_Storage.main_MessageFilterIniPath, text);
	main_MessageFilterMask =
		GetPrivateProfileIntA("Game", "message_filter_mask", 0, message_filter_Storage.main_MessageFilterIniPath);
}

/* ADDRESS: GOLDDETL 0x00563c30 */
/* ADDRESS: GOLDDE 0x00575600 */
void io_SaveMessageFilterMask(void)
{
	char buf[12];

	sprintf(buf, "%d", main_MessageFilterMask);
	WritePrivateProfileStringA("Game", "message_filter_mask", buf, message_filter_Storage.main_MessageFilterIniPath);
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0057de40 */
int io_TestMessageFilterMask(int v)
{
	return main_MessageFilterMask & v;
}

void io_SetMessageFilterMask(int mask, int on)
{
	if (on) {
		main_MessageFilterMask |= mask;
	}
	else {
		main_MessageFilterMask &= ~mask;
	}
}

#endif
/* ADDRESS: GOLD 0x00575900 */
/* ADDRESS: GOLDTL 0x0057de80 */
/* ADDRESS: GOLDDETL 0x00563c70 */
/* ADDRESS: GOLDDE 0x00575640 */
int d2_IsPrivilegeMessageEnabled(unsigned int message)
{
	switch (message) {
	case 0x605:
		if (main_MessageFilterMask & 1) {
			return 1;
		}
		break;
	case 0x606:
		if (main_MessageFilterMask & 2) {
			return 1;
		}
		break;
	case 0x607:
		if (main_MessageFilterMask & 4) {
			return 1;
		}
		break;
	case 0x608:
		if (main_MessageFilterMask & 8) {
			return 1;
		}
		break;
	case 0x609:
		if (main_MessageFilterMask & 0x10) {
			return 1;
		}
		break;
	case 0x60a:
		if (main_MessageFilterMask & 0x20) {
			return 1;
		}
		break;
	case 0x60b:
		if (main_MessageFilterMask & 0x40) {
			return 1;
		}
		else {
			return 0;
		}
	case 0x60c:
		if (main_MessageFilterMask & 0x80) {
			return 1;
		}
		break;
	case 0x60d:
		if (main_MessageFilterMask & 0x100) {
			return 1;
		}
		break;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x00563d40 */
/* ADDRESS: GOLDDE 0x00575710 */
void d2_ToggleMessageFilterFlag(int id, int on)
{
	switch (id) {
	case 0x605:
		if (on) {
			main_MessageFilterMask |= 1;
		}
		else {
			main_MessageFilterMask &= ~1;
		}
		break;
	case 0x606:
		if (on) {
			main_MessageFilterMask |= 2;
		}
		else {
			main_MessageFilterMask &= ~2;
		}
		break;
	case 0x607:
		if (on) {
			main_MessageFilterMask |= 4;
		}
		else {
			main_MessageFilterMask &= ~4;
		}
		break;
	case 0x608:
		if (on) {
			main_MessageFilterMask |= 8;
		}
		else {
			main_MessageFilterMask &= ~8;
		}
		break;
	case 0x609:
		if (on) {
			main_MessageFilterMask |= 0x10;
		}
		else {
			main_MessageFilterMask &= ~0x10;
		}
		break;
	case 0x60a:
		if (on) {
			main_MessageFilterMask |= 0x20;
		}
		else {
			main_MessageFilterMask &= ~0x20;
		}
		break;
	case 0x60b:
		if (on) {
			main_MessageFilterMask |= 0x40;
		}
		else {
			main_MessageFilterMask &= ~0x40;
		}
		break;
	case 0x60c:
		if (on) {
			main_MessageFilterMask |= 0x80;
		}
		else {
			main_MessageFilterMask &= ~0x80;
		}
		break;
	case 0x60d:
		if (on) {
			main_MessageFilterMask |= 0x100;
		}
		else {
			main_MessageFilterMask &= ~0x100;
		}
		break;
	}
}
