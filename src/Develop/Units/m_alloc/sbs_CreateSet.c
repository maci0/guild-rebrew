#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sbs_set_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
extern char str_sbs_AddVar[11];

char* sbs_FindSet(char* set_name);

/* ADDRESS: GOLDTL 0x00423e10 */
int sbs_CreateSet(char* set_name)
{
	SBS_SET_RECORD* last_set;
	char* new_set;

	if (sbs_BankManager == 0 || sbs_FindSet(set_name) != 0) {
		return -1;
	}
	last_set = sbs_GetLastSet();
	if (last_set != 0) {
		new_set = m_alloc(sizeof(SBS_SET_RECORD), str_sbs_AddVar);
		last_set->next_set.p = new_set;
		if (new_set != 0) {
			int zero_byte_count = sizeof(SBS_SET_RECORD);
			char* zero_destination = new_set;
			__asm {
				mov edi, zero_destination
				mov ebx, zero_byte_count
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
			strncpy(last_set->next_set.p, set_name, sizeof(last_set->set_name));
			sbs_BankCount++;
			return 0;
		}
	}
	else {
		char* zero_destination;
		new_set = m_alloc(sizeof(SBS_SET_RECORD), str_sbs_AddVar);
		zero_destination = new_set;
		if (new_set != 0) {
			int zero_byte_count = sizeof(SBS_SET_RECORD);
			__asm {
				mov edi, zero_destination
				mov ebx, zero_byte_count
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
			strncpy(new_set, set_name, sizeof(last_set->set_name));
			((SBS_SET_RECORD*) sbs_BankManager)->next_set.p = new_set;
			sbs_BankCount++;
			return 0;
		}
	}
	return -1;
}
