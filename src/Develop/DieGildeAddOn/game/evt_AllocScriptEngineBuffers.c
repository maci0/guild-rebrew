#include <string.h>
extern char g_14cb3b0[];
extern char g_14cb3c0[];
extern void *__cdecl m_alloc(unsigned int size, const char *tag);
extern int evt_GlobalVariableCount;
extern void * evt_GlobalVariables;
extern void * evt_ScriptErrorLog;
extern char * evt_ScriptSlots;

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x424340: addresses read from its body (D18) */
#define ADDR_6797D0 0x6244d8
#define ADDR_6797C0 0x6244c8
#define ADDR_6B7E9C 0x6611bc
#define ADDR_6797B4 0x6244bc
#define ADDR_6B7EA0 0x6611c0
#define ADDR_6797A4 0x6244ac
#define ADDR_6B7EA4 0x6611c4
#define ADDR_679798 0x6244a0
#define ADDR_677C94 0x622b84
#define ADDR_14CB8C2 0x623de8
#define ADDR_679794 0x624498
#define ADDR_67978E 0x624490
#define ADDR_679780 0x62448a
#define ADDR_67977C 0x624486
#define ADDR_679288 0x623fac
#define ADDR_679284 0x624480
#define ADDR_679770 0x624474
#define ADDR_679764 0x624468
#define ADDR_67975E 0x624460
#define ADDR_679750 0x624454
#define ADDR_67974C 0x624456
#define ADDR_679680 0x62438a
#define ADDR_67974A 0x62444c
#define ADDR_679742 0x624444
#define ADDR_14CB414 0x6243f4
#define ADDR_14CB3F8 0x624410
#else
#define ADDR_6797D0 0x6797d0
#define ADDR_6797C0 0x6797c0
#define ADDR_6B7E9C 0x6b7e9c
#define ADDR_6797B4 0x6797b4
#define ADDR_6B7EA0 0x6b7ea0
#define ADDR_6797A4 0x6797a4
#define ADDR_6B7EA4 0x6b7ea4
#define ADDR_679798 0x679798
#define ADDR_677C94 0x677c94
#define ADDR_14CB8C2 0x14cb8c2
#define ADDR_679794 0x679794
#define ADDR_67978E 0x67978e
#define ADDR_679780 0x679780
#define ADDR_67977C 0x67977c
#define ADDR_679288 0x679288
#define ADDR_679284 0x679284
#define ADDR_679770 0x679770
#define ADDR_679764 0x679764
#define ADDR_67975E 0x67975e
#define ADDR_679750 0x679750
#define ADDR_67974C 0x67974c
#define ADDR_679680 0x679680
#define ADDR_67974A 0x67974a
#define ADDR_679742 0x679742
#define ADDR_14CB414 0x14cb414
#define ADDR_14CB3F8 0x14cb3f8
#endif
/* ADDRESS: GOLDTL 0x00429920 */
/* ADDRESS: GOLDDE 0x00424340 */
int __cdecl evt_AllocScriptEngineBuffers(void)
{
	unsigned long *p;
	int i;
	int n;
	unsigned long single_head;
	unsigned long single_tail;

	*(void **)ADDR_6B7E9C = m_alloc(0x4c00, (const char *)ADDR_6797D0);
	*(void **)ADDR_6B7EA0 = m_alloc(0x20, (const char *)ADDR_6797C0);
	*(void **)ADDR_6B7EA4 = m_alloc(0x400, (const char *)ADDR_6797B4);
	evt_ScriptErrorLog = m_alloc(0x1080, (const char *)ADDR_6797A4);
	*(void **) &evt_ScriptSlots = m_alloc(0x64c00, (const char *)ADDR_679798);
	p = *(unsigned long **) &evt_ScriptSlots;
	n = 0x19300;
	memset(p, 0, n * 4);
	p = (unsigned long *) *(void **) &evt_ScriptSlots;
	for (i = 0; i < 0x64c00; i = i + 0xc98)
		*(unsigned long *)(i + 0x100 + (long)p) = 0xffffffff;
	*(unsigned long *)*(void **)ADDR_6B7E9C = 0;
    *(unsigned short *)ADDR_14CB8C2 = *(unsigned short *)ADDR_677C94;
    *(unsigned short *)0x14cb8d1 = *(unsigned short *)0x6790c4;
    *(unsigned short *)0x14cb85e = *(unsigned short *)ADDR_679794;
    *(unsigned short *)0x14cb854 = *(unsigned short *)0x679790;
    *(unsigned short *)0x14cb859 = *(unsigned short *)0x67978c;
    *(unsigned char *)0x14cb85b = *(unsigned char *)ADDR_67978E;
    *(unsigned short *)0x14cb84f = *(unsigned short *)0x679788;
    *(unsigned char *)0x14cb851 = *(unsigned char *)0x67978a;
    *(unsigned short *)0x14cb84a = *(unsigned short *)0x679784;
    *(unsigned short *)0x14cb845 = *(unsigned short *)ADDR_679780;
    *(unsigned char *)0x14cb847 = *(unsigned char *)0x679782;
    *(unsigned short *)0x14cb863 = *(unsigned short *)ADDR_67977C;
    *(unsigned char *)0x14cb865 = *(unsigned char *)0x67977e;
    *(unsigned short *)0x14cb868 = *(unsigned short *)ADDR_679288;
    *(unsigned short *)0x14cb86d = *(unsigned short *)ADDR_679284;
    *(unsigned short *)0x14cb8c7 = *(unsigned short *)0x679778;
    *(unsigned short *)0x14cb8cc = *(unsigned short *)0x679774;
    *(unsigned short *)0x14cb87c = *(unsigned short *)ADDR_679770;
    *(unsigned short *)0x14cb881 = *(unsigned short *)0x67976c;
    *(unsigned short *)0x14cb886 = *(unsigned short *)0x679768;
    *(unsigned short *)0x14cb872 = *(unsigned short *)ADDR_679764;
    *(unsigned short *)0x14cb877 = *(unsigned short *)0x679760;
    *(unsigned short *)0x14cb88b = *(unsigned short *)0x67975c;
    *(unsigned char *)0x14cb88d = *(unsigned char *)ADDR_67975E;
    *(unsigned short *)0x14cb895 = *(unsigned short *)0x679758;
    *(unsigned short *)0x14cb8b8 = *(unsigned short *)0x679754;
    *(unsigned short *)0x14cb8bd = *(unsigned short *)ADDR_679750;
    *(unsigned short *)0x14cb8ae = *(unsigned short *)ADDR_67974C;
    *(unsigned char *)0x14cb8b0 = *(unsigned char *)0x67974e;
    *(unsigned short *)0x14cb8b3 = *(unsigned short *)ADDR_679680;
    *(unsigned char *)0x14cb8b5 = *(unsigned char *)0x679682;
    *(unsigned short *)0x14cb890 = *(unsigned short *)0x679748;
    *(unsigned char *)0x14cb892 = *(unsigned char *)ADDR_67974A;
    *(unsigned short *)0x14cb89f = *(unsigned short *)0x679744;
    *(unsigned short *)0x14cb89a = *(unsigned short *)0x679740;
    *(unsigned char *)0x14cb89c = *(unsigned char *)ADDR_679742;
    *(unsigned short *)0x14cb8a4 = *(unsigned short *)0x67973c;
    *(unsigned short *)0x14cb8a9 = *(unsigned short *)0x679738;
    strcpy(g_14cb3b0, "while");
    *(unsigned char *)0x14cb3a2 = *(unsigned char *)0x67972e;
    *(unsigned long *)0x14cb3d0 = *(unsigned long *)0x679724;

    *(unsigned short *)0x14cb3a0 = *(unsigned short *)0x67972c;
    *(unsigned long *)0x14cb3e0 = *(unsigned long *)0x67971c;
    strcpy(g_14cb3c0, "if");

    *(unsigned long *)0x14cb3f4 = *(unsigned long *)0x679710;
    *(unsigned short *)0x14cb3d4 = *(unsigned short *)0x679728;
    *(unsigned char *)0x14cb3d6 = *(unsigned char *)0x67972a;
    single_head = *(unsigned long *)0x679700;
    single_tail = *(unsigned long *)0x679708;
    *(unsigned long *)0x14cb404 = *(unsigned long *)0x679704;
    *(unsigned char *)0x14cb3e4 = *(unsigned char *)0x679720;
    *(unsigned long *)0x14cb3f0 = *(unsigned long *)0x67970c;
    *(unsigned long *)ADDR_14CB414 = *(unsigned long *)0x6796f8;
    *(unsigned char *)ADDR_14CB3F8 = *(unsigned char *)0x679714;
    *(unsigned long *)0x14cb400 = single_head;
    *(unsigned long *)0x14cb424 = *(unsigned long *)0x6796ec;
    *(unsigned long *)0x14cb408 = single_tail;
    *(unsigned long *)0x14cb410 = *(unsigned long *)0x6796f4;
    *(unsigned long *) &evt_GlobalVariables = 0;
    *(unsigned long *)0x14cb418 = *(unsigned long *)0x6796fc;
    *(unsigned long *)0x14cb420 = *(unsigned long *)0x6796e8;
    *(unsigned long *) &evt_GlobalVariableCount = 0;
    *(unsigned long *)0x14cb8e8 = 0;
    *(unsigned short *)0x14cb428 = *(unsigned short *)0x6796f0;
    *(unsigned char *)0x14cb42a = *(unsigned char *)0x6796f2;
	return 1;
}
