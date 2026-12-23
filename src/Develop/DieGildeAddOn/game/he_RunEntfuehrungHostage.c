#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern int g_14b5280;
extern char* cm_PacketDeltaBase;
extern float flt_665ecc;
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
extern char str_Loesegeld[9];
ENTITY_SLOT* gm_LookupEntityRecordById(int);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
void io_FormatTextBuffer(char*, char*, ...);
int he_PostEntityMessage(int, int, char*, unsigned char, int, char*);
int ch_StartMovement(int, int, int, int, int, int);
void cm_BeginPacketFieldDelta(char*, int);
int cm_AppendPacketFieldDelta(unsigned char, unsigned char, unsigned short, char*);
void cm_RequestChangeAttribute(void);
void he_FreeAction(char*);
char* gm_FindBuildingOwner(int);
char* he_RegisterApEvent(int, char*, int, int);
int gm_CalcPersonWealth(unsigned short);
void cm_SendCopyEntityData(int);

/* Entity event handler: state 0 builds and posts the event message, state -1
 * clears the entity's event flag and frees its track. */
/* ADDRESS: GOLD 0x00561480 */
/* ADDRESS: GOLDTL 0x00569760 */
/* ADDRESS: GOLDDETL 0x0054f7a0 */
/* ADDRESS: GOLDDE 0x00561190 */
void he_RunEntfuehrungHostage(char* eventTrack)
{
	float anteil;
	ENTITY_SLOT* gebaeude_slot;
	int vermoegen;
	ENTITY_SLOT* geisel;
	BUILDING_RECORD* gebaeude;
	char* besitzer;
	int geisel_id;
	int loesegeld;
	char text[0x200];

	if (((HE_ACTION_RECORD*) eventTrack)->action_state < -2) {
		return;
	}
	if (((HE_ACTION_RECORD*) eventTrack)->action_state >= 0) {
		if (((HE_ACTION_RECORD*) eventTrack)->action_state != 0) {
			return;
		}

		geisel = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) eventTrack)->f_ac.s32);
		gebaeude = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) eventTrack)->f_b0);
		if (gebaeude == 0 || geisel == 0) {
			((HE_ACTION_RECORD*) eventTrack)->action_state = -1;
			return;
		}
		gebaeude_slot = (ENTITY_SLOT*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gebaeude->slot_index.u16];
		if (gebaeude->f_65.s32 == -1) {
			gebaeude->f_65.s32 = geisel->entity_id.s32;
		}
		if (geisel->f_1b1.u8 <= 0) {
			int kein_halter;
			kein_halter = -1;
			if ((((HE_ACTION_RECORD*) eventTrack)->flags.u8 & 2) != 0) {
				io_FormatTextBuffer(text, (char*) 0x19da);
				he_PostEntityMessage(geisel->entity_id.s32, geisel->entity_id.s32, text, 0, 0x5fb, 0);
				if (geisel->character_instance.s32 != 0) {
					int heim_x;
					int heim_y;
					if (he_GetEntityHomeTarget((char*) geisel, &heim_x, &heim_y, 0) != 0) {
						ch_StartMovement(geisel->entity_id.s32, heim_x, heim_y, 0, 0, (int) str_Loesegeld);
					}
				}
				cm_BeginPacketFieldDelta((char*) gebaeude, gebaeude->entity_id.s32);
				cm_AppendPacketFieldDelta(
					4,
					1,
					((int) gebaeude - (int) cm_PacketDeltaBase + 0x65),
					(char*) &kein_halter
				);
				cm_RequestChangeAttribute();
			}
			he_FreeAction(eventTrack);
			return;
		}

		besitzer = gm_FindBuildingOwner((int) gebaeude);
		if ((((HE_ACTION_RECORD*) eventTrack)->flags.u8 & 2) == 0) {
			return;
		}
		he_RegisterApEvent(gebaeude_slot->entity_index.u16, (char*) g_14b5280, -2, 0);
		io_FormatTextBuffer(text, (char*) 0x19c2, eventTrack + 0xb4);
		he_PostEntityMessage(geisel->entity_id.s32, geisel->entity_id.s32, text, 0, 0x5f0, 0);
		if (besitzer == 0) {
			return;
		}
		if ((besitzer[0x1b4] & 1) == 0) {
			return;
		}
		if (geisel->f_1b1.u8 >= 4) {
			anteil = 0.1f;
		}
		else if (geisel->f_1b1.u8 == 3) {
			anteil = 0.06f;
		}
		else if (geisel->f_1b1.u8 == 2) {
			anteil = 0.04f;
		}
		else if (geisel->f_1b1.u8 == 1) {
			anteil = 0.02f;
		}
		vermoegen = gm_CalcPersonWealth(geisel->entity_index.u16);
		loesegeld = ((flt_665ecc < (float) vermoegen ? flt_665ecc : (float) vermoegen) * anteil);
		{
		struct { char nachricht[0xf8]; } buf;
		geisel_id = geisel->entity_id.s32;
		*(unsigned char*) (buf.nachricht + 4) = 0x3e;
		*(int*) (buf.nachricht + 8) = geisel_id;
		*(int*) (buf.nachricht + 0xc) = gebaeude->entity_id.s32;
		*(unsigned char*) (buf.nachricht + 0x36) = 9;
		*(int*) (buf.nachricht + 0x58) = geisel_id;
		*(int*) (buf.nachricht + 0x60) = loesegeld;
		*(int*) (buf.nachricht + 0x5c) =
			((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) eventTrack)->house].entity_id;
		cm_SendCopyEntityData((int) buf.nachricht);
		}
	}
	else {
		geisel = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) eventTrack)->f_ac.s32);
		if (geisel != 0) {
			geisel->f_1b1.c = 0;
		}
		he_FreeAction(eventTrack);
	}
}
