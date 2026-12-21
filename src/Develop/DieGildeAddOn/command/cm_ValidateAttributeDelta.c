#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/command/command_internal.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

/* ADDRESS: GOLDTL 0x004c7140 */
/* ADDRESS: GOLDDETL 0x004b4930 */
/* ADDRESS: GOLDDE 0x004c65b0 */
int cm_ValidateAttributeDelta(unsigned char* packet)
{
	char* stat;
	unsigned int k;
	char* dyn;
	char* exist;
	char* base;
	ENTITY_SLOT* e;
	unsigned char* p;
	char* addr;
	int size;
	unsigned int n;
	unsigned int j;

	*(int*) (packet + 0x10) = cm_ResolveSpecialEntityId((char*) packet, *(int*) (packet + 0x10));
	if (gm_ResolveEntityById((void**) (&dyn), (void**) (&exist), (void**) (&stat), *(int*) (packet + 0x10)) == 0) {
		return 1;
	}
	if (dyn != 0) {
		base = dyn;
	}
	else if (exist != 0) {
		base = exist;
	}
	else {
		base = stat;
	}
	p = packet + 0x15;
	for (k = 0; k < packet[0x14]; k++) {
		size = (signed char) *p++;
		n = (signed char) *p++;
		addr = base + *(unsigned short*) p;
		p += 2;
		if (stat != 0) {
			if (addr == stat + 4) {
				return 1;
			}
			if (addr == stat + 0x5c) {
				addr = (char*) *(int*) p;
				addr += ((ENTITY_SLOT*) stat)->spouse_entity_id;
				e = (ENTITY_SLOT*) gm_LookupEntityRecordById((int) addr);
				if (e == 0) {
					return 1;
				}
				if (e->spouse_entity_id != -1 && e->spouse_entity_id != ((ENTITY_SLOT*) stat)->entity_id.s32) {
					return 1;
				}
			}
		}
		switch (size) {
		case 1:
			for (j = 0; j < n; j++) {
				p++;
			}
			break;
		case 2:
			for (j = 0; j < n; j++) {
				p += 2;
			}
			break;
		case 4:
			for (j = 0; j < n; j++) {
				p += 4;
			}
			break;
		}
	}
	return 0;
}
