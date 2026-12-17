/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int ai_StartGraveyardOwner(void);
int ai_StartHandleGrave(void);

/* ADDRESS: GOLD 0x00490c00 */
/* ADDRESS: GOLDTL 0x004901d0 */
/* ADDRESS: GOLDDETL 0x0047f080 */
int ai_RegisterGraveyardMethods(char* e)
{
	AM_METHOD d;

	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
		/* clang-format off */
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
		/* clang-format on */
	}
	d.type = 0x3d;
	strcpy(d.name, "Graveyard Owner");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartGraveyardOwner;
	d.run = ai_RunGraveyardOwner;
	d.flags = 0x1c3;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
		/* clang-format off */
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
		/* clang-format on */
	}
	d.type = 0x3e;
	strcpy(d.name, "Handle Grave");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartHandleGrave;
	d.run = ai_RunHandleGrave;
	d.flags = 1;
	if (am_RegisterMethod(&d, e) == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(d);
		p = (char*) &d;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
		/* clang-format off */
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
		/* clang-format on */
	}
	d.type = 0x3f;
	strcpy(d.name, "Use Seance");
	d.score = ai_ComputeBaseActionScore;
	d.start = ai_StartUseSeance;
	d.run = ai_RunUseSeance;
	d.flags = 1;
	return am_RegisterMethod(&d, e) != 0;
}
