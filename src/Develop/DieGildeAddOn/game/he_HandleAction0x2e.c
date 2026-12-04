


#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern pos14_7f4c00 gm_GameTime;

int __cdecl cm_GetCommandStatus(int);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
void __cdecl io_FormatTextBuffer(char*, int, ...);
int __cdecl he_PostEntityMessage(int, int, char*, unsigned char, int, char*);
void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
int __cdecl cm_SendSetHE(int, char*);
void __cdecl he_FreeAction(char*);

/* ADDRESS: GOLDDE 0x00531770 */
void __cdecl he_HandleAction0x2e(char* u)
{
	char text[0x100];
	ENTITY_SLOT* a;
	ENTITY_SLOT* b;

	if (*(int*) (u + 0x70) != -1 && *(int*) (u + 0x70) != -2) {
		if (u[0x78] & 4) {
			return;
		}
		if (*(int*) (u + 0x84) != -1 && cm_GetCommandStatus(*(int*) (u + 0x84)) == 0) {
			return;
		}
		*(int*) (u + 0x84) = -1;
		a = gm_LookupEntityRecordById(*(int*) (u + 0xac));
		b = gm_LookupEntityRecordById(*(int*) (u + 0xb0));
		if (b == 0 || a == 0) {
			*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
			*(int*) (u + 0x84) = cm_SendSetHE(-1, u);
			return;
		}
		if (*(int*) (u + 0x70) != 0) {
			return;
		}
		if (u[0x78] & 2) {
			io_FormatTextBuffer(text, 0x175d, a->entity_index.u16);
			he_PostEntityMessage(b->entity_id.s32, -1, text, 0, 0x5fa, 0);
		}
		*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 1, 0);
		*(int*) (u + 0x84) = cm_SendSetHE(-1, u);
	} else {
		he_FreeAction(u);
	}
}
