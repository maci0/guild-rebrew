#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sbs_set_record.h"

#include <string.h>
extern char str_sbs_AddVar[11];

SBS_SET_RECORD* sbs_FindSet(char* s);
#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLDTL 0x00423e10 */
int sbs_CreateSet(char* set_name)
{
	SBS_SET_RECORD* last_set;
	char* new_set;
	char* zero_destination;
	int zero_byte_count;

	if (sbs_BankManager == 0 || sbs_FindSet(set_name) != 0) {
		return -1;
	}
	last_set = sbs_GetLastSet();
	new_set = m_alloc(0x40, str_sbs_AddVar);
	if (last_set != 0) {
		last_set->next_set.p = new_set;
		if (new_set == 0) {
			return -1;
		}
		zero_byte_count = 0x40;
		zero_destination = new_set;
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
		strncpy(last_set->next_set.p, set_name, 0x32);
		sbs_BankCount++;
		return 0;
	}
	if (new_set == 0) {
		return -1;
	}
	zero_destination = new_set;
	zero_byte_count = 0x40;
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
	strncpy(new_set, set_name, 0x32);
	*(char**) (sbs_BankManager + 0x3c) = new_set;
	sbs_BankCount++;
	return 0;
}
