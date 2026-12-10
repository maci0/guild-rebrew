#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>

extern void * evt_ScriptErrorLog;
void* m_alloc(int size, const char* tag);

/* ADDRESS: GOLD 0x0042b050 */
int evt_InitScriptEngine(void)
{
	unsigned int* slots;
	unsigned int i;
	unsigned int n;
	unsigned int v;

	slots = (unsigned int*) m_alloc(0x4c00, "evt:command_entry");
	*(void**) 0x6332bc = slots;
	slots = (unsigned int*) m_alloc(0x20, "evt:commandLine");
	*(void**) 0x6332c0 = slots;
	slots = (unsigned int*) m_alloc(0x400, "evt:console");
	*(void**) 0x6332c4 = slots;
	slots = (unsigned int*) m_alloc(0x1080, "evt:errorline");
	*(void**) 0x14607b0 = slots;
	slots = (unsigned int*) m_alloc(0x64c00, "evt:script");
	*(void**) 0x6332b4 = slots;
	n = 0x19300;
	v = 0;
	while (n) {
		*slots++ = v;
		n--;
	}
	i = 0xc98;
	do {
		*(unsigned int*) ((char*) slots + i - 0xb98) = 0xffffffff;
		i += 0xc98;
	} while (i < 0x64c00);
	**(unsigned int**) 0x6332bc = 0;
	*(unsigned short*) 0x1460782 = *(unsigned short*) 0x5f70c4;
	*(unsigned short*) 0x1460791 = *(unsigned short*) 0x5f8328;
	*(unsigned short*) 0x146071e = *(unsigned short*) 0x5f89d0;
	*(unsigned char*) 0x1460714 = *(unsigned char*) 0x5f89d2;
	*(unsigned short*) 0x1460719 = *(unsigned short*) 0x5f89d4;
	*(unsigned char*) 0x146071b = *(unsigned char*) 0x5f89ce;
	*(unsigned short*) 0x146070f = *(unsigned short*) 0x5f89cc;
	*(unsigned char*) 0x1460711 = *(unsigned char*) 0x5f89c6;
	*(unsigned short*) 0x146070a = *(unsigned short*) 0x5f89c8;
	*(unsigned short*) 0x1460705 = *(unsigned short*) 0x5f89c0;
	*(unsigned char*) 0x1460707 = *(unsigned char*) 0x5f89c2;
	*(unsigned short*) 0x1460723 = *(unsigned short*) 0x5f84f0;
	*(unsigned char*) 0x1460725 = *(unsigned char*) 0x5f89c2;
	*(unsigned short*) 0x1460728 = *(unsigned short*) 0x5f89bc;
	*(unsigned short*) 0x146072d = *(unsigned short*) 0x5f89b8;
	*(unsigned short*) 0x1460787 = *(unsigned short*) 0x5f89b4;
	*(unsigned short*) 0x146078c = *(unsigned short*) 0x5f6714;
	*(unsigned short*) 0x146073c = *(unsigned short*) 0x5f89b0;
	*(unsigned short*) 0x1460741 = *(unsigned short*) 0x5f89ac;
	*(unsigned short*) 0x1460746 = *(unsigned short*) 0x5f89a8;
	*(unsigned short*) 0x1460732 = *(unsigned short*) 0x5f89a4;
	*(unsigned char*) 0x1460737 = *(unsigned char*) 0x5f89a6;
	*(unsigned short*) 0x146074b = *(unsigned short*) 0x5f89a0;
	*(unsigned char*) 0x146074d = *(unsigned char*) 0x5f89a6;
	*(unsigned short*) 0x1460755 = *(unsigned short*) 0x5f8998;
	*(unsigned short*) 0x1460778 = *(unsigned short*) 0x5f8994;
	*(unsigned char*) 0x146077d = *(unsigned char*) 0x5f8996;
	*(unsigned short*) 0x146076e = *(unsigned short*) 0x5f88c8;
	*(unsigned char*) 0x1460770 = *(unsigned char*) 0x5f88ca;
	*(unsigned short*) 0x1460773 = *(unsigned short*) 0x5f8990;
	*(unsigned char*) 0x1460775 = *(unsigned char*) 0x5f8992;
	*(unsigned short*) 0x1460750 = *(unsigned short*) 0x5f898c;
	*(unsigned char*) 0x1460752 = *(unsigned char*) 0x5f8988;
	*(unsigned char*) 0x146075f = *(unsigned char*) 0x5f898a;
	*(unsigned short*) 0x146075a = *(unsigned short*) 0x5f8984;
	*(unsigned char*) 0x146075c = *(unsigned char*) 0x5f8980;
	*(unsigned short*) 0x1460764 = *(unsigned short*) 0x5f897c;
	*(unsigned short*) 0x1460769 = *(unsigned short*) 0x5f8974;
	*(unsigned int*) 0x1460270 = *(unsigned int*) 0x5f8978;
	*(unsigned char*) 0x1460262 = *(unsigned char*) 0x5f8976;
	*(unsigned int*) 0x1460290 = *(unsigned int*) 0x5f896c;
	*(unsigned short*) 0x1460274 = *(unsigned short*) 0x5f8964;
	*(unsigned short*) 0x1460260 = *(unsigned short*) 0x5f8960;
	*(unsigned char*) 0x1460282 = *(unsigned char*) 0x5f8962;
	*(unsigned int*) 0x14602a0 = *(unsigned int*) 0x5f8958;
	*(unsigned short*) 0x1460280 = *(unsigned short*) 0x5f8970;
	*(unsigned char*) 0x1460296 = *(unsigned char*) 0x5f8972;
	*(unsigned int*) 0x14602b4 = *(unsigned int*) 0x5f894c;
	*(unsigned short*) 0x1460294 = *(unsigned short*) 0x5f8968;
	*(unsigned char*) 0x14602a4 = *(unsigned char*) 0x5f8968;
	*(unsigned int*) 0x14602c4 = *(unsigned int*) 0x5f8954;
	*(unsigned int*) 0x14602b0 = *(unsigned int*) 0x5f8940;
	*(unsigned char*) 0x14602b8 = *(unsigned char*) 0x5f895c;
	*(unsigned int*) 0x14602d4 = *(unsigned int*) 0x5f8948;
	*(unsigned int*) 0x14602e4 = *(unsigned int*) 0x5f8934;
	*(unsigned int*) 0x14602c0 = *(unsigned int*) 0x5f8950;
	*(unsigned int*) 0x14602e0 = *(unsigned int*) 0x5f8930;
	i = 0;
	*(unsigned int*) 0x14602c8 = *(unsigned int*) 0x5f8950;
	*(unsigned int*) 0x14602d0 = *(unsigned int*) 0x5f8944;
	*(unsigned int*) 0x14607a0 = i;
	*(unsigned int*) 0x14602d8 = *(unsigned int*) 0x5f8944;
	*(unsigned int*) 0x14607a4 = i;
	*(unsigned int*) 0x14607a8 = i;
	*(unsigned short*) 0x14602e8 = *(unsigned short*) 0x5f8938;
	*(unsigned char*) 0x14602ea = *(unsigned char*) 0x5f893a;
	return 1;
}
