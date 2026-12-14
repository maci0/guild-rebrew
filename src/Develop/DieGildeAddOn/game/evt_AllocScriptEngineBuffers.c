#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <string.h>
extern char str_evt_commandLine[16];
extern char str_evt_command_entry[18];
extern char str_evt_console[12];
extern char str_evt_errorline[14];
extern char str_evt_script[11];
extern char str_space_lit[2];
extern char evt_KeywordWhile[];
extern char evt_KeywordIf[];
extern void * evt_ScriptErrorLog;
extern char str_and[3];

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x424340: addresses read from its body (D18) */
#define ADDR_6B7EA0 0x6611c0
#define ADDR_14CB8C2 0x1470842
#define ADDR_679794 0x62449c
#define ADDR_67978E 0x624496
#define ADDR_679780 0x624488
#define ADDR_67977C 0x624484
#define ADDR_679288 0x623fb0
#define ADDR_679284 0x623fac
#define ADDR_679770 0x624478
#define ADDR_679764 0x62446c
#define ADDR_67975E 0x624466
#define ADDR_679750 0x624458
#define ADDR_67974C 0x624454
#define ADDR_679680 0x624388
#define ADDR_67974A 0x624452
#define ADDR_679742 0x62444a
#define ADDR_14CB414 0x1470394
#define ADDR_14CB3F8 0x1470378
#else
#define ADDR_6B7EA0 0x6b7ea0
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
#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x424340: paired native operands (D18) */
#define ADDR_6790C4 0x623de8
#define ADDR_6796E8 0x6243f0
#define ADDR_6796EC 0x6243f4
#define ADDR_6796F0 0x6243f8
#define ADDR_6796F2 0x6243fa
#define ADDR_6796F4 0x6243fc
#define ADDR_6796F8 0x624400
#define ADDR_6796FC 0x624404
#define ADDR_679700 0x624408
#define ADDR_679704 0x62440c
#define ADDR_679708 0x624410
#define ADDR_67970C 0x624414
#define ADDR_679710 0x624418
#define ADDR_679714 0x62441c
#define ADDR_679718 0x624420
#define ADDR_67971A 0x624422
#define ADDR_67971C 0x624424
#define ADDR_679720 0x624428
#define ADDR_679724 0x62442c
#define ADDR_679728 0x624430
#define ADDR_67972A 0x624432
#define ADDR_67972C 0x624434
#define ADDR_67972E 0x624436
#define ADDR_679730 0x624438
#define ADDR_679738 0x624440
#define ADDR_67973C 0x624444
#define ADDR_679740 0x624448
#define ADDR_679744 0x62444c
#define ADDR_679748 0x624450
#define ADDR_67974E 0x624456
#define ADDR_679754 0x62445c
#define ADDR_679758 0x624460
#define ADDR_67975C 0x624464
#define ADDR_679760 0x624468
#define ADDR_679768 0x624470
#define ADDR_67976C 0x624474
#define ADDR_679774 0x62447c
#define ADDR_679778 0x624480
#define ADDR_67977E 0x624486
#define ADDR_679782 0x62448a
#define ADDR_679784 0x62448c
#define ADDR_679788 0x624490
#define ADDR_67978A 0x624492
#define ADDR_67978C 0x624494
#define ADDR_679790 0x624498
#define ADDR_14CB3A0 0x1470320
#define ADDR_14CB3A2 0x1470322
#define ADDR_14CB3B0 0x1470330
#define ADDR_14CB3B4 0x1470334
#define ADDR_14CB3C0 0x1470340
#define ADDR_14CB3C2 0x1470342
#define ADDR_14CB3D0 0x1470350
#define ADDR_14CB3D4 0x1470354
#define ADDR_14CB3D6 0x1470356
#define ADDR_14CB3E0 0x1470360
#define ADDR_14CB3E4 0x1470364
#define ADDR_14CB3F0 0x1470370
#define ADDR_14CB3F4 0x1470374
#define ADDR_14CB400 0x1470380
#define ADDR_14CB404 0x1470384
#define ADDR_14CB408 0x1470388
#define ADDR_14CB410 0x1470390
#define ADDR_14CB418 0x1470398
#define ADDR_14CB420 0x14703a0
#define ADDR_14CB424 0x14703a4
#define ADDR_14CB428 0x14703a8
#define ADDR_14CB42A 0x14703aa
#define ADDR_14CB845 0x14707c5
#define ADDR_14CB847 0x14707c7
#define ADDR_14CB84A 0x14707ca
#define ADDR_14CB84F 0x14707cf
#define ADDR_14CB851 0x14707d1
#define ADDR_14CB854 0x14707d4
#define ADDR_14CB859 0x14707d9
#define ADDR_14CB85B 0x14707db
#define ADDR_14CB85E 0x14707de
#define ADDR_14CB863 0x14707e3
#define ADDR_14CB865 0x14707e5
#define ADDR_14CB868 0x14707e8
#define ADDR_14CB86D 0x14707ed
#define ADDR_14CB872 0x14707f2
#define ADDR_14CB877 0x14707f7
#define ADDR_14CB87C 0x14707fc
#define ADDR_14CB881 0x1470801
#define ADDR_14CB886 0x1470806
#define ADDR_14CB88B 0x147080b
#define ADDR_14CB88D 0x147080d
#define ADDR_14CB890 0x1470810
#define ADDR_14CB892 0x1470812
#define ADDR_14CB895 0x1470815
#define ADDR_14CB89A 0x147081a
#define ADDR_14CB89C 0x147081c
#define ADDR_14CB89F 0x147081f
#define ADDR_14CB8A4 0x1470824
#define ADDR_14CB8A9 0x1470829
#define ADDR_14CB8AE 0x147082e
#define ADDR_14CB8B0 0x1470830
#define ADDR_14CB8B3 0x1470833
#define ADDR_14CB8B5 0x1470835
#define ADDR_14CB8B8 0x1470838
#define ADDR_14CB8BD 0x147083d
#define ADDR_14CB8C7 0x1470847
#define ADDR_14CB8CC 0x147084c
#define ADDR_14CB8D1 0x1470851
#define ADDR_14CB8E8 0x1470868
#else
#define ADDR_6790C4 0x6790c4
#define ADDR_6796E8 0x6796e8
#define ADDR_6796EC 0x6796ec
#define ADDR_6796F0 0x6796f0
#define ADDR_6796F2 0x6796f2
#define ADDR_6796F4 0x6796f4
#define ADDR_6796F8 0x6796f8
#define ADDR_6796FC 0x6796fc
#define ADDR_679700 0x679700
#define ADDR_679704 0x679704
#define ADDR_679708 0x679708
#define ADDR_67970C 0x67970c
#define ADDR_679710 0x679710
#define ADDR_679714 0x679714
#define ADDR_679718 0x679718
#define ADDR_67971A 0x67971a
#define ADDR_67971C 0x67971c
#define ADDR_679720 0x679720
#define ADDR_679724 0x679724
#define ADDR_679728 0x679728
#define ADDR_67972A 0x67972a
#define ADDR_67972C 0x67972c
#define ADDR_67972E 0x67972e
#define ADDR_679730 0x679730
#define ADDR_679738 0x679738
#define ADDR_67973C 0x67973c
#define ADDR_679740 0x679740
#define ADDR_679744 0x679744
#define ADDR_679748 0x679748
#define ADDR_67974E 0x67974e
#define ADDR_679754 0x679754
#define ADDR_679758 0x679758
#define ADDR_67975C 0x67975c
#define ADDR_679760 0x679760
#define ADDR_679768 0x679768
#define ADDR_67976C 0x67976c
#define ADDR_679774 0x679774
#define ADDR_679778 0x679778
#define ADDR_67977E 0x67977e
#define ADDR_679782 0x679782
#define ADDR_679784 0x679784
#define ADDR_679788 0x679788
#define ADDR_67978A 0x67978a
#define ADDR_67978C 0x67978c
#define ADDR_679790 0x679790
#define ADDR_14CB3A0 0x14cb3a0
#define ADDR_14CB3A2 0x14cb3a2
#define ADDR_14CB3B0 0x14cb3b0
#define ADDR_14CB3B4 0x14cb3b4
#define ADDR_14CB3C0 0x14cb3c0
#define ADDR_14CB3C2 0x14cb3c2
#define ADDR_14CB3D0 0x14cb3d0
#define ADDR_14CB3D4 0x14cb3d4
#define ADDR_14CB3D6 0x14cb3d6
#define ADDR_14CB3E0 0x14cb3e0
#define ADDR_14CB3E4 0x14cb3e4
#define ADDR_14CB3F0 0x14cb3f0
#define ADDR_14CB3F4 0x14cb3f4
#define ADDR_14CB400 0x14cb400
#define ADDR_14CB404 0x14cb404
#define ADDR_14CB408 0x14cb408
#define ADDR_14CB410 0x14cb410
#define ADDR_14CB418 0x14cb418
#define ADDR_14CB420 0x14cb420
#define ADDR_14CB424 0x14cb424
#define ADDR_14CB428 0x14cb428
#define ADDR_14CB42A 0x14cb42a
#define ADDR_14CB845 0x14cb845
#define ADDR_14CB847 0x14cb847
#define ADDR_14CB84A 0x14cb84a
#define ADDR_14CB84F 0x14cb84f
#define ADDR_14CB851 0x14cb851
#define ADDR_14CB854 0x14cb854
#define ADDR_14CB859 0x14cb859
#define ADDR_14CB85B 0x14cb85b
#define ADDR_14CB85E 0x14cb85e
#define ADDR_14CB863 0x14cb863
#define ADDR_14CB865 0x14cb865
#define ADDR_14CB868 0x14cb868
#define ADDR_14CB86D 0x14cb86d
#define ADDR_14CB872 0x14cb872
#define ADDR_14CB877 0x14cb877
#define ADDR_14CB87C 0x14cb87c
#define ADDR_14CB881 0x14cb881
#define ADDR_14CB886 0x14cb886
#define ADDR_14CB88B 0x14cb88b
#define ADDR_14CB88D 0x14cb88d
#define ADDR_14CB890 0x14cb890
#define ADDR_14CB892 0x14cb892
#define ADDR_14CB895 0x14cb895
#define ADDR_14CB89A 0x14cb89a
#define ADDR_14CB89C 0x14cb89c
#define ADDR_14CB89F 0x14cb89f
#define ADDR_14CB8A4 0x14cb8a4
#define ADDR_14CB8A9 0x14cb8a9
#define ADDR_14CB8AE 0x14cb8ae
#define ADDR_14CB8B0 0x14cb8b0
#define ADDR_14CB8B3 0x14cb8b3
#define ADDR_14CB8B5 0x14cb8b5
#define ADDR_14CB8B8 0x14cb8b8
#define ADDR_14CB8BD 0x14cb8bd
#define ADDR_14CB8C7 0x14cb8c7
#define ADDR_14CB8CC 0x14cb8cc
#define ADDR_14CB8D1 0x14cb8d1
#define ADDR_14CB8E8 0x14cb8e8
#endif
/* ADDRESS: GOLDTL 0x00429920 */
/* ADDRESS: GOLDDE 0x00424340 */
int evt_AllocScriptEngineBuffers(void)
{
	unsigned long* p;
	int i;
	int n;
	unsigned long single_head;
	unsigned long single_tail;
	int zero;
	unsigned short wa;
	unsigned short wc;
	unsigned short wd;
	unsigned char ba;
	unsigned char bc;
	unsigned char bd;
	unsigned long la;

	evt_CommandEntryTable = m_alloc(0x4c00, (const char*) str_evt_command_entry);
	*(void**) ADDR_6B7EA0 = m_alloc(0x20, (const char*) str_evt_commandLine);
	evt_ConsoleBuffer = m_alloc(0x400, (const char*) str_evt_console);
	evt_ScriptErrorLog = m_alloc(0x1080, (const char*) str_evt_errorline);
	*(void**) &evt_ScriptSlots = m_alloc(0x64c00, (const char*) str_evt_script);
	p = *(unsigned long**) &evt_ScriptSlots;
	memset(p, 0, 0x19300 * 4);
	n = 0xffffffff;
	i = 0;
	do {
		i = i + 0xc98;
		*(unsigned long*) (i - 0xb98 + *(long*) &evt_ScriptSlots) = (unsigned long) n;
	} while (i < 0x64c00);
	*(unsigned long*) evt_CommandEntryTable = 0;
	wc = *(unsigned short*) str_space_lit;
	*(unsigned short*) ADDR_14CB8C2 = wc;
	wa = *(unsigned short*) ADDR_679794;
	wd = *(unsigned short*) ADDR_6790C4;
	wc = *(unsigned short*) ADDR_679790;
	*(unsigned short*) ADDR_14CB8D1 = wd;
	wd = *(unsigned short*) ADDR_67978C;
	*(unsigned short*) ADDR_14CB85E = wa;
	ba = *(unsigned char*) ADDR_67978E;
	*(unsigned short*) ADDR_14CB854 = wc;
	wc = *(unsigned short*) ADDR_679788;
	*(unsigned short*) ADDR_14CB859 = wd;
	bd = *(unsigned char*) ADDR_67978A;
	*(unsigned char*) ADDR_14CB85B = ba;
	wa = *(unsigned short*) ADDR_679784;
	*(unsigned short*) ADDR_14CB84F = wc;
	wc = *(unsigned short*) ADDR_679780;
	*(unsigned char*) ADDR_14CB851 = bd;
	bd = *(unsigned char*) ADDR_679782;
	*(unsigned short*) ADDR_14CB84A = wa;
	wa = *(unsigned short*) ADDR_67977C;
	*(unsigned short*) ADDR_14CB845 = wc;
	bc = *(unsigned char*) ADDR_67977E;
	*(unsigned char*) ADDR_14CB847 = bd;
	wd = *(unsigned short*) ADDR_679288;
	*(unsigned short*) ADDR_14CB863 = wa;
	wa = *(unsigned short*) ADDR_679284;
	*(unsigned char*) ADDR_14CB865 = bc;
	wc = *(unsigned short*) ADDR_679778;
	*(unsigned short*) ADDR_14CB868 = wd;
	wd = *(unsigned short*) ADDR_679774;
	*(unsigned short*) ADDR_14CB86D = wa;
	wa = *(unsigned short*) ADDR_679770;
	*(unsigned short*) ADDR_14CB8C7 = wc;
	wc = *(unsigned short*) ADDR_67976C;
	*(unsigned short*) ADDR_14CB8CC = wd;
	wd = *(unsigned short*) ADDR_679768;
	*(unsigned short*) ADDR_14CB87C = wa;
	wa = *(unsigned short*) ADDR_679764;
	*(unsigned short*) ADDR_14CB881 = wc;
	wc = *(unsigned short*) ADDR_679760;
	*(unsigned short*) ADDR_14CB886 = wd;
	wd = *(unsigned short*) ADDR_67975C;
	*(unsigned short*) ADDR_14CB872 = wa;
	ba = *(unsigned char*) ADDR_67975E;
	*(unsigned short*) ADDR_14CB877 = wc;
	wc = *(unsigned short*) ADDR_679758;
	*(unsigned short*) ADDR_14CB88B = wd;
	wd = *(unsigned short*) ADDR_679754;
	*(unsigned char*) ADDR_14CB88D = ba;
	wa = *(unsigned short*) ADDR_679750;
	*(unsigned short*) ADDR_14CB895 = wc;
	wc = *(unsigned short*) ADDR_67974C;
	*(unsigned short*) ADDR_14CB8B8 = wd;
	bd = *(unsigned char*) ADDR_67974E;
	*(unsigned short*) ADDR_14CB8BD = wa;
	wa = *(unsigned short*) ADDR_679680;
	*(unsigned short*) ADDR_14CB8AE = wc;
	bc = *(unsigned char*) (ADDR_679680 + 0x2);
	*(unsigned char*) ADDR_14CB8B0 = bd;
	wd = *(unsigned short*) ADDR_679748;
	*(unsigned short*) ADDR_14CB8B3 = wa;
	ba = *(unsigned char*) ADDR_67974A;
	*(unsigned char*) ADDR_14CB8B5 = bc;
	wc = *(unsigned short*) ADDR_679744;
	*(unsigned short*) ADDR_14CB890 = wd;
	wd = *(unsigned short*) ADDR_679740;
	*(unsigned char*) ADDR_14CB892 = ba;
	ba = *(unsigned char*) ADDR_679742;
	*(unsigned short*) ADDR_14CB89F = wc;
	wc = *(unsigned short*) ADDR_67973C;
	*(unsigned short*) ADDR_14CB89A = wd;
	wd = *(unsigned short*) ADDR_679738;
	*(unsigned char*) ADDR_14CB89C = ba;
	la = *(unsigned long*) ADDR_679730;
	*(unsigned short*) ADDR_14CB8A4 = wc;
	wc = *(unsigned short*) (ADDR_679730 + 0x4);
	*(unsigned short*) ADDR_14CB8A9 = wd;
	*(unsigned long*) ADDR_14CB3B0 = la;
	ba = *(unsigned char*) ADDR_67972E;
	*(unsigned char*) ADDR_14CB3A2 = ba;
	wd = *(unsigned short*) ADDR_67972C;
	la = *(unsigned long*) ADDR_679724;
	*(unsigned long*) ADDR_14CB3D0 = la;
	*(unsigned short*) ADDR_14CB3B4 = wc;
	wc = *(unsigned short*) ADDR_679718;
	*(unsigned short*) ADDR_14CB3A0 = wd;
	bd = *(unsigned char*) ADDR_67971A;
	la = *(unsigned long*) ADDR_67971C;
	*(unsigned long*) ADDR_14CB3E0 = la;
	la = *(unsigned long*) ADDR_679710;
	*(unsigned short*) ADDR_14CB3C0 = wc;
	wc = *(unsigned short*) ADDR_679728;
	*(unsigned char*) ADDR_14CB3C2 = bd;
	bd = *(unsigned char*) ADDR_67972A;
	*(unsigned long*) ADDR_14CB3F4 = la;
	la = *(unsigned long*) ADDR_679704;
	*(unsigned short*) ADDR_14CB3D4 = wc;
	wc = *(unsigned char*) ADDR_679720;
	*(unsigned char*) ADDR_14CB3D6 = bd;
	la = *(unsigned long*) ADDR_679704;
	*(unsigned long*) ADDR_14CB404 = la;
	la = *(unsigned long*) ADDR_6796F8;
	*(unsigned char*) ADDR_14CB3E4 = *(unsigned char*) ADDR_679720;
	ba = *(unsigned char*) ADDR_679714;
	*(unsigned long*) ADDR_14CB3F0 = *(unsigned long*) ADDR_67970C;
	la = 0;
	single_head = *(unsigned long*) ADDR_679700;
	*(unsigned long*) ADDR_14CB414 = la;
	la = *(unsigned long*) ADDR_6796EC;
	*(unsigned char*) ADDR_14CB3F8 = ba;
	single_tail = *(unsigned long*) ADDR_679708;
	*(unsigned long*) ADDR_14CB400 = single_head;
	*(unsigned long*) ADDR_14CB424 = la;
	single_head = *(unsigned long*) ADDR_6796F4;
	*(unsigned long*) ADDR_14CB408 = single_tail;
	single_tail = *(unsigned long*) ADDR_6796FC;
	*(unsigned long*) ADDR_14CB410 = single_head;
	single_head = *(unsigned long*) ADDR_6796E8;
	*(unsigned long*) &evt_GlobalVariables = la;
	*(unsigned long*) ADDR_14CB418 = single_tail;
	wa = *(unsigned short*) ADDR_6796F0;
	*(unsigned long*) ADDR_14CB420 = single_head;
	ba = *(unsigned char*) ADDR_6796F2;
	*(unsigned long*) &evt_GlobalVariableCount = la;
	*(unsigned long*) ADDR_14CB8E8 = la;
	*(unsigned short*) ADDR_14CB428 = wa;
	*(unsigned char*) ADDR_14CB42A = ba;
	return 1;
}
