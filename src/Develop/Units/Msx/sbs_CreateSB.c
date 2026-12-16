#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_set_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
extern char str_sbs_CreateSB[];
int sbs_DestroySB(void);

/* ADDRESS: GOLDTL 0x00423d50 */
int sbs_CreateSB(char* root_set_name)
{
	int clear_bytes;

	sbs_DestroySB();
	if (sbs_BankManager == 0 && root_set_name != 0) {
		sbs_BankManager = m_alloc(sizeof(SBS_SET_RECORD), str_sbs_CreateSB);
		if (sbs_BankManager != 0) {
			clear_bytes = sizeof(SBS_SET_RECORD);
			__asm {
				mov edi, sbs_BankManager
				mov ebx, clear_bytes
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
			strncpy(
				((SBS_SET_RECORD*) sbs_BankManager)->set_name,
				root_set_name,
				sizeof(((SBS_SET_RECORD*) sbs_BankManager)->set_name)
			);
			sbs_BankCount++;
			return 0;
		}
	}
	return -1;
}
