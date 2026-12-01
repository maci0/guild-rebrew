#include <string.h>

#include "Develop/DieGildeAddOn/game/client_method_registry.h"

int __cdecl ai_ComputeBaseActionScore(float* s1, float* s2, int idx, char* e);
int __cdecl am_StartDummyRechtschaffenheit(int a1, int a2, int a3);
int __cdecl am_RunDummyRechtschaffenheit(void);
int __cdecl am_StartDummySicherheit(int actorKind, int unused, int busy);
int __cdecl am_RunDummySicherheit(void);
int __cdecl ai_StartDummyFortpflanzung(int action, int entity, int phase);
int __cdecl am_RunDummyFortpflanzung(void);
#ifdef REBREW_GOLD
int __cdecl fcn_00496020(int cmd, int dummy, int result);
#else
int __cdecl cm_TestCommandResult(int cmd, int dummy, char* result);
#endif
int __cdecl cm_RunDummyUnversehrtheit(void);
int __cdecl ai_StartDummyBeruf(int a1, int a2, int a3);
int __cdecl cm_RunDummyBeruf(void);
int __cdecl ai_StartDummyVergnuegen(int mode, int unused, int flag);
int __cdecl ai_RunDummyVergnuegen(void);
int __cdecl ai_StartBildung(void);
int __cdecl ai_RunBildung(void);
int __cdecl ai_StartBildungBeruf(void);
int __cdecl ai_RunBildungBeruf(void);
int __cdecl ai_ScoreBestechung(void);
int __cdecl ai_StartBestechung(void);
int __cdecl ai_RunBestechung(void);
int __cdecl ai_ScoreAmtsbewerbung(float* o1, float* o2, int actionIdx, char* entity, int skip, int extraA, int extraB);
int __cdecl ai_StartAmtsbewerbung(void);
int __cdecl ai_RunAmtsbewerbung(void);
int __cdecl ai_StartBuyObjekt(void);
int __cdecl ai_RunBuyObject(void);
int __cdecl am_StartBuyObjektAP(void);
int __cdecl am_RunBuyObjektAP(void);
int __cdecl ai_StartRaumKaufen(void);
int __cdecl ai_RunRaumKaufen(int unused, char* it, char* x);
int __cdecl ai_StartRepairBuilding(void);
int __cdecl ai_RunRepairBuilding(void);
int __cdecl ai_StartWohnsitzKaufen(void);
int __cdecl ai_RunWohnsitzKaufen(void);
int __cdecl ai_StartWohnsitzBauen(void);
int __cdecl ai_RunWohnsitzBauen(void);
int __cdecl ai_StartWohnsitzUpgraden(void);
int __cdecl ai_RunWohnsitzUpgraden(void);
int __cdecl ai_StartBetriebBauen(void);
int __cdecl ai_RunBetriebBauen(void);
int __cdecl am_StartBetriebUpgradenAP(void);
int __cdecl ai_RunBetriebUpgradenAP(void);
int __cdecl ai_StartBetriebUpgraden(void);
int __cdecl ai_RunBetriebUpgraden(void);
int __cdecl ai_StartMedicusAufsuchen(void);
int __cdecl ai_RunMedicusAufsuchen(void);
int __cdecl ai_ScoreSabotieren(float* firstScore, float* secondScore, int idx, char* entity, int extraA, int extraB, int extraC);
int __cdecl ai_StartSabotieren(void);
int __cdecl ai_RunSabotieren(void);
int __cdecl ai_ScoreVerpruegeln(void);
int __cdecl ai_StartBeatUp(void);
int __cdecl ai_RunBeatUp(void);
int __cdecl PrepareBuergerrecht(void*, char*, int, char*);
int __cdecl ai_RunBuergerrecht(void);
int __cdecl ai_StartApsSparen(void);
int __cdecl cm_RunApsSparen(void);
int __cdecl ai_StartUseObjectMilitary(void);
int __cdecl ai_RunUseObjectMilitary(char* e, int* p, int* q);
int __cdecl ai_StartUseObjectAnsehen(void);
int __cdecl ai_RunUseObjectAnsehen(char* e, int* p, int* q);
int __cdecl ai_StartUseObjectAps(void);
int __cdecl ai_RunUseObjectAps(void);
int __cdecl ai_StartEducationObject(void);
int __cdecl ai_RunEducationObject(char* entity, int* action);
int __cdecl ai_StartUseObjectUnversehrtheit(void);
int __cdecl ai_RunUseObjectUnversehrtheit(char* entity, int* args);
int __cdecl ai_StartUseDynastyObject(void);
int __cdecl ai_RunUseDynastyObject(char* entity, int* itemReq, int* targetReq);
int __cdecl ai_StartUseObjectGemeinheit(void);
int __cdecl ai_RunUseObjectGemeinheit(void);
int __cdecl ai_StartUseObjectSicherheit(void);
int __cdecl ai_RunSecurityObject(char* e, int* p);
int __cdecl ai_ScoreUseParfuem(float* o1, float* o2, int idx, char* entity, int extra_a, int extra_b, char* p);
int __cdecl ai_StartUseParfuem(int a1, int a2, int a3, unsigned char* a4);
int __cdecl ai_RunUseParfuem(char* actor, int* itemArgs, int* animData);
int __cdecl ai_ScoreUseTrank(void);
int __cdecl cm_StartUseTrank(int a1, int a2, int a3, unsigned char* a4);
int __cdecl ai_RunUseTrank(void);
int __cdecl ai_StartSpionage(void);
int __cdecl ai_RunSpionage(void);
int __cdecl ai_StartObjektKaufen(int a1, int a2, int k, char* it, char* out);
int __cdecl ai_RunObjektKaufen(int* a, char* e, int* b);
int __cdecl ai_StartAblassKaufen(void);
int __cdecl ai_RunAblassKaufen(void);
int __cdecl ai_StartUseAmt(void);
int __cdecl ai_RunUseAmt(int a1, int a2, int a3);
int __cdecl ai_ScoreDrohen(void);
int __cdecl ai_StartDrohen(void);
int __cdecl ai_RunDrohen(int actor, int a2, int a3);
int __cdecl ai_ScorePamphlete(void);
int __cdecl ai_StartPamphlete(void);
int __cdecl ai_RunPamphlete(char* a, int b, int c);
int __cdecl ai_StartAnschwaerzen(void);
int __cdecl ai_RunAnschwaerzen(char* a, int b, int c);
int __cdecl ai_ScoreBeleidigen(float* o1, float* o2, int a3, char* e, int skip, int a6, int a7);
int __cdecl ai_StartBeleidigen(void);
int __cdecl ai_RunBeleidigen(int a1, int a2, int a3);
int __cdecl ai_ScoreErpressen(void);
int __cdecl ai_StartErpressen(void);
int __cdecl ai_RunErpressen(int a1, int a2, int a3);
int __cdecl ai_StartUsePrivs(void);
int __cdecl ai_RunUsePrivs(void);
int __cdecl ai_ScoreBuergermeister(void);
int __cdecl ai_StartBuergermeister(void);
#include "Develop/DieGildeAddOn/game/client_actions.h"
int __cdecl ai_StartBuergermeisterUpgrade(void);
int __cdecl am_RunBuergermeisterUpgrade(void);
int __cdecl ai_StartBuergermeisterRathaus(void);
int __cdecl ai_RunBuergermeisterRathaus(void);
int __cdecl ai_StartBuergermeisterKerker(void);
int __cdecl ai_RunBuergermeisterKerker(void);
int __cdecl ai_StartBaumeister(void);
int __cdecl ai_RunBaumeister(void);
int __cdecl ai_ScoreDunkleEcke(void);
int __cdecl ai_StartDunkleEcke(void);
int __cdecl ai_RunDunkleEcke(char* e, char* a, char* b);
int __cdecl ai_StartKreditNehmen(void);
int __cdecl ai_RunKreditNehmen(void);
int __cdecl ai_ScoreChangeProfession(float* firstScore, float* secondScore, int a3, char* e, int skip, int a6, int a7);
int __cdecl ai_StartChangeProfession(void);
int __cdecl ai_RunChangeProfession(char* a, char* b, int c);
int __cdecl ai_StartStammtisch(void);
int __cdecl ai_RunStammtisch(void);
int __cdecl ai_StartZunftPreismanipulation(void);
int __cdecl ai_RunZunftPreismanipulation(void);
int __cdecl ai_StartZunftAufruhr(void);
int __cdecl ai_RunZunftAufruhr(int a, char* e);
int __cdecl ai_StartZunftLevel3(int a1, char* e, int a3, char* out);
int __cdecl ai_RunZunftLevel3(int a, char* e);
int __cdecl ai_ScoreUpgradeZunft(void);
int __cdecl ai_StartUpgradeZunft(void);
int __cdecl ai_RunUpgradeZunft(void);
int __cdecl ai_ScoreBerufsausbildung(float* s1, float* s2, int idx, char* actor, int flag, int a6, int a7);
int __cdecl ai_StartBerufsausbildung(void);
int __cdecl ai_RunBerufsausbildung(char* actor, char* x, char* y);
int __cdecl ai_StartStudium(void);
int __cdecl ai_RunStudium(void);

/* ADDRESS: GOLDTL 0x004a1130 */
/* ADDRESS: GOLDDE 0x0048fb60 */
int __cdecl am_RegisterGameMethods(char* e)
{
	AM_METHOD d;

	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L1
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L1:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x1;
	strcpy(d.name, "DummyUnversehrtheit");
	d.score = ai_ComputeBaseActionScore;
#ifdef REBREW_GOLD
	d.start = fcn_00496020;
#else
	d.start = cm_TestCommandResult;
#endif
	d.run = cm_RunDummyUnversehrtheit;
	d.flags = 0x1;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L2
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L2:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x2;
	strcpy(d.name, "DummyBeruf");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartDummyBeruf;
	d.run = cm_RunDummyBeruf;
	d.flags = 0x1;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L3
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L3:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x3;
	strcpy(d.name, "DummyVergnuegen");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartDummyVergnuegen;
	d.run = ai_RunDummyVergnuegen;
	d.flags = 0x1;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L4
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L4:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x4;
	strcpy(d.name, "Bildung");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartBildung;
	d.run = ai_RunBildung;
	d.flags = 0x1;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L5
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L5:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x5;
	strcpy(d.name, "Bildung (Beruf)");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartBildungBeruf;
	d.run = ai_RunBildungBeruf;
	d.flags = 0x1;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L6
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L6:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x6;
	strcpy(d.name, "DummyRechtschaffenheit");
	d.score = ai_ComputeBaseActionScore;
	d.start = am_StartDummyRechtschaffenheit;
	d.run = am_RunDummyRechtschaffenheit;
	d.flags = 0x1;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L7
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L7:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x7;
	strcpy(d.name, "DummySicherheit");
	d.score = ai_ComputeBaseActionScore;
	d.start = am_StartDummySicherheit;
	d.run = am_RunDummySicherheit;
	d.flags = 0x1;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L8
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L8:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x8;
	strcpy(d.name, "DummyFortpflanzung");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartDummyFortpflanzung;
	d.run = am_RunDummyFortpflanzung;
	d.flags = 0x1;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L9
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L9:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x9;
	strcpy(d.name, "Bestechung");
	d.score = ai_ScoreBestechung;
	d.start = ai_StartBestechung;
	d.run = ai_RunBestechung;
	d.flags = 0x19;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L10
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L10:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0xa;
	strcpy(d.name, "Amtsbewerbung");
	d.score = ai_ScoreAmtsbewerbung;
	d.start = ai_StartAmtsbewerbung;
	d.run = ai_RunAmtsbewerbung;
	d.flags = 0x1b;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L11
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L11:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0xb;
	strcpy(d.name, "Objekt kaufen");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartBuyObjekt;
	d.run = ai_RunBuyObject;
	d.flags = 0x1;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L12
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L12:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0xd;
	strcpy(d.name, "Objekt kaufen (AP)");
	d.score = ai_ComputeBaseActionScore;
	d.start = am_StartBuyObjektAP;
	d.run = am_RunBuyObjektAP;
	d.flags = 0x1;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L13
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L13:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0xe;
	strcpy(d.name, "Raum kaufen");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartRaumKaufen;
	d.run = ai_RunRaumKaufen;
	d.flags = 0xff;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L14
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L14:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0xf;
	strcpy(d.name, "Repair Building");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartRepairBuilding;
	d.run = ai_RunRepairBuilding;
	d.flags = 0xff;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L15
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L15:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x10;
	strcpy(d.name, "Wohnsitz kaufen");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartWohnsitzKaufen;
	d.run = ai_RunWohnsitzKaufen;
	d.flags = 0x3;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L16
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L16:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x11;
	strcpy(d.name, "Wohnsitz bauen");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartWohnsitzBauen;
	d.run = ai_RunWohnsitzBauen;
	d.flags = 0x3;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L17
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L17:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x12;
	strcpy(d.name, "Wohnsitz upgraden (Credits)");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartWohnsitzUpgraden;
	d.run = ai_RunWohnsitzUpgraden;
	d.flags = 0x3;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L18
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L18:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x13;
	strcpy(d.name, "Betrieb bauen");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartBetriebBauen;
	d.run = ai_RunBetriebBauen;
	d.flags = 0x3;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L19
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L19:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x14;
	strcpy(d.name, "Betrieb upgraden (AP)");
	d.score = ai_ComputeBaseActionScore;
	d.start = am_StartBetriebUpgradenAP;
	d.run = ai_RunBetriebUpgradenAP;
	d.flags = 0x3;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L20
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L20:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x15;
	strcpy(d.name, "Betrieb upgraden (Credits)");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartBetriebUpgraden;
	d.run = ai_RunBetriebUpgraden;
	d.flags = 0x3;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L21
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L21:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x16;
	strcpy(d.name, "Medicus ausfsuchen");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartMedicusAufsuchen;
	d.run = ai_RunMedicusAufsuchen;
	d.flags = 0x3b;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L22
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L22:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x17;
	strcpy(d.name, "Sabotieren");
	d.score = ai_ScoreSabotieren;
	d.start = ai_StartSabotieren;
	d.run = ai_RunSabotieren;
	d.flags = 0x1c3;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L23
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L23:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x18;
	strcpy(d.name, "Verpruegeln");
	d.score = ai_ScoreVerpruegeln;
	d.start = ai_StartBeatUp;
	d.run = ai_RunBeatUp;
	d.flags = 0x1c9;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L24
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L24:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x19;
	strcpy(d.name, "Buergerrecht");
	d.score = ai_ComputeBaseActionScore;
	d.start = PrepareBuergerrecht;
	d.run = ai_RunBuergerrecht;
	d.flags = 0x1b;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L25
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L25:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x1a;
	strcpy(d.name, "ApsSparen");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartApsSparen;
	d.run = cm_RunApsSparen;
	d.flags = 0x1;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L26
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L26:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x1b;
	strcpy(d.name, "UseObject (Military)");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartUseObjectMilitary;
	d.run = ai_RunUseObjectMilitary;
	d.flags = 0x3;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L27
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L27:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x1c;
	strcpy(d.name, "UseObject (Ansehen)");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartUseObjectAnsehen;
	d.run = ai_RunUseObjectAnsehen;
	d.flags = 0x19;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L28
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L28:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x1d;
	strcpy(d.name, "UseObject (APS)");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartUseObjectAps;
	d.run = ai_RunUseObjectAps;
	d.flags = 0x39;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L29
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L29:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x1e;
	strcpy(d.name, "UseObject (Bildung)");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartEducationObject;
	d.run = ai_RunEducationObject;
	d.flags = 0x3b;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L30
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L30:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x1f;
	strcpy(d.name, "UseObject (Unversehrtheit)");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartUseObjectUnversehrtheit;
	d.run = ai_RunUseObjectUnversehrtheit;
	d.flags = 0x3f;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L31
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L31:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x20;
	strcpy(d.name, "UseObject (Dynastie)");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartUseDynastyObject;
	d.run = ai_RunUseDynastyObject;
	d.flags = 0x17;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L32
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L32:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x21;
	strcpy(d.name, "UseObject (Gemeinheit)");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartUseObjectGemeinheit;
	d.run = ai_RunUseObjectGemeinheit;
	d.flags = 0xc9;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L33
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L33:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x22;
	strcpy(d.name, "UseObject (Sicherheit)");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartUseObjectSicherheit;
	d.run = ai_RunSecurityObject;
	d.flags = 0x39;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L34
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L34:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x23;
	strcpy(d.name, "Use Parfuem");
	d.score = ai_ScoreUseParfuem;
	d.start = ai_StartUseParfuem;
	d.run = ai_RunUseParfuem;
	d.flags = 0xff;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L35
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L35:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x24;
	strcpy(d.name, "Use Trank");
	d.score = ai_ScoreUseTrank;
	d.start = cm_StartUseTrank;
	d.run = ai_RunUseTrank;
	d.flags = 0xff;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L36
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L36:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x25;
	strcpy(d.name, "Spionage");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartSpionage;
	d.run = ai_RunSpionage;
	d.flags = 0x69;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L37
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L37:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0xc;
	strcpy(d.name, "Objekt Kaufen (Markt)");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartObjektKaufen;
	d.run = ai_RunObjektKaufen;
	d.flags = 0xff;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L38
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L38:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x26;
	strcpy(d.name, "Ablass Kaufen");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartAblassKaufen;
	d.run = ai_RunAblassKaufen;
	d.flags = 0x39;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L39
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L39:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x27;
	strcpy(d.name, "UseAmt");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartUseAmt;
	d.run = ai_RunUseAmt;
	d.flags = 0xff;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L40
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L40:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x28;
	strcpy(d.name, "Drohen");
	d.score = ai_ScoreDrohen;
	d.start = ai_StartDrohen;
	d.run = ai_RunDrohen;
	d.flags = 0x5d;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L41
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L41:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x29;
	strcpy(d.name, "Pamphlete");
	d.score = ai_ScorePamphlete;
	d.start = ai_StartPamphlete;
	d.run = ai_RunPamphlete;
	d.flags = 0x5d;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L42
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L42:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x2a;
	strcpy(d.name, "Anschwaerzen");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartAnschwaerzen;
	d.run = ai_RunAnschwaerzen;
	d.flags = 0x39;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L43
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L43:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x2b;
	strcpy(d.name, "Beleidigen");
	d.score = ai_ScoreBeleidigen;
	d.start = ai_StartBeleidigen;
	d.run = ai_RunBeleidigen;
	d.flags = 0xc9;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L44
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L44:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x2c;
	strcpy(d.name, "Erpressen");
	d.score = ai_ScoreErpressen;
	d.start = ai_StartErpressen;
	d.run = ai_RunErpressen;
	d.flags = 0xc9;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L45
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L45:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x2d;
	strcpy(d.name, "UsePrivs");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartUsePrivs;
	d.run = ai_RunUsePrivs;
	d.flags = 0xff;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L46
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L46:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x2e;
	strcpy(d.name, "Buergermeister");
	d.score = ai_ScoreBuergermeister;
	d.start = ai_StartBuergermeister;
	d.run = RunBuergermeister;
	d.flags = 0x39;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L47
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L47:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x2f;
	strcpy(d.name, "Baumeister");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartBaumeister;
	d.run = ai_RunBaumeister;
	d.flags = 0x3b;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L48
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L48:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x30;
	strcpy(d.name, "Buergermeister upgrade");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartBuergermeisterUpgrade;
	d.run = am_RunBuergermeisterUpgrade;
	d.flags = 0x39;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L49
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L49:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x31;
	strcpy(d.name, "Buergermeister Rathaus");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartBuergermeisterRathaus;
	d.run = ai_RunBuergermeisterRathaus;
	d.flags = 0x39;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L50
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L50:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x3c;
	strcpy(d.name, "Buergermeister Kerker");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartBuergermeisterKerker;
	d.run = ai_RunBuergermeisterKerker;
	d.flags = 0x39;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L51
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L51:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x32;
	strcpy(d.name, "Dunkle Ecke");
	d.score = ai_ScoreDunkleEcke;
	d.start = ai_StartDunkleEcke;
	d.run = ai_RunDunkleEcke;
	d.flags = 0x69;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L52
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L52:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x33;
	strcpy(d.name, "Kredit Nehmen");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartKreditNehmen;
	d.run = ai_RunKreditNehmen;
	d.flags = 0x7;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L53
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L53:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x34;
	strcpy(d.name, "Change Profession");
	d.score = ai_ScoreChangeProfession;
	d.start = ai_StartChangeProfession;
	d.run = ai_RunChangeProfession;
	d.flags = 0x7;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L54
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L54:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x35;
	strcpy(d.name, "Stammtisch");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartStammtisch;
	d.run = ai_RunStammtisch;
	d.flags = 0x19;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L55
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L55:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x36;
	strcpy(d.name, "Zunft Preismanipulation");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartZunftPreismanipulation;
	d.run = ai_RunZunftPreismanipulation;
	d.flags = 0x3;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L56
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L56:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x37;
	strcpy(d.name, "Zunft Aufruhr");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartZunftAufruhr;
	d.run = ai_RunZunftAufruhr;
	d.flags = 0x43;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L57
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L57:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x38;
	strcpy(d.name, "Zunft Level 3");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartZunftLevel3;
	d.run = ai_RunZunftLevel3;
	d.flags = 0x4b;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L58
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L58:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x39;
	strcpy(d.name, "Upgrade Zunft");
	d.score = ai_ScoreUpgradeZunft;
	d.start = ai_StartUpgradeZunft;
	d.run = ai_RunUpgradeZunft;
	d.flags = 0x1b;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L59
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L59:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x3a;
	strcpy(d.name, "Berufsausbildung");
	d.score = ai_ScoreBerufsausbildung;
	d.start = ai_StartBerufsausbildung;
	d.run = ai_RunBerufsausbildung;
	d.flags = 0x1f;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see docs/codegen-walls.md section 6b */
		__asm {
			mov edi, p
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L60
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L60:
			add ecx, ebx
			rep stosb
		}
	}
	d.type = 0x3b;
	strcpy(d.name, "Studium");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartStudium;
	d.run = ai_RunStudium;
	d.flags = 0x13;
	return am_RegisterMethod(&d, e) != 0;
}
