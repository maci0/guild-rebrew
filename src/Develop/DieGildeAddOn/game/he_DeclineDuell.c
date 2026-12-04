#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/entity_slot.h"
typedef struct {
	int v[6];
} Row_54f4a0;

extern pos14_7f4c00 gm_GameTime;
extern float g_662924;

void __cdecl io_FormatTextBuffer(void*, int, ...);
void __cdecl he_PostEntityMessage(int, int, void*, int, int, void*);
void __cdecl cm_RequestChangeBits(int, int, int, int, int);
int __cdecl srv_GetEntityOfficeSlot(unsigned char*, void*, void*);
float __cdecl gm_GetEntitySkill(char*, int);
unsigned short __cdecl gm_RandomMod(unsigned short);
void __cdecl amt_AdjustOfficeHoldersFavor(unsigned char*, int, int);
void __cdecl cm_RequestCopyEntityData(int, int, int, int);
void __cdecl cm_SendSetHE(int, char*);

/* ADDRESS: GOLD 0x00547520 */
/* ADDRESS: GOLDTL 0x0054f4a0 */
/* ADDRESS: GOLDDE 0x00535940 */
void __cdecl he_DeclineDuell(char* a0, ENTITY_SLOT* firstEntity, ENTITY_SLOT* secondEntity)
{
	Row_54f4a0 role;
	Row_54f4a0 slot;
	char buf[0x400];
	int ret;
	int textId;

	ret = 0;
	if (firstEntity->entity_state.c == 6 || firstEntity->entity_state.c == 7) {
		if (secondEntity->gender.u8 != 0) {
			textId = 0x1d69;
		} else {
			textId = 0x1d68;
		}
		io_FormatTextBuffer(buf, 0x1d81, secondEntity->entity_index.u16, secondEntity->entity_index.u16, textId);
		he_PostEntityMessage(firstEntity->entity_id.s32, firstEntity->entity_id.s32, buf, 0, 0x5fb, 0);
		cm_RequestChangeBits(firstEntity->entity_id.s32, 0x1c8, 4, 0, 0x400);
		cm_RequestChangeBits(secondEntity->entity_id.s32, 0x1c8, 4, 0, 0x400);
	}
	if (secondEntity->f_166.u8 != 0) {
		if (srv_GetEntityOfficeSlot((unsigned char *) secondEntity, &role, &slot) != 0) {
			ret = role.v[1];
		}
		else {
			ret = (unsigned short) gm_RandomMod(3) + 1;
		}
	}
	amt_AdjustOfficeHoldersFavor((unsigned char *) secondEntity, ret, -9 - (int) (gm_GetEntitySkill((char *) firstEntity, 4) * 8.0f) - (gm_RandomMod(8) & 0xffff));
	cm_RequestCopyEntityData(firstEntity->entity_id.s32, secondEntity->entity_id.s32, -0x14, 1);
	*(pos14_7f4c00*) (a0 + 0x52) = gm_GameTime;
	cm_SendSetHE(-1, a0);
}
