#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
extern unsigned short* cut_CombatDefenderEntity;
extern int cut_AttackerOrderSampleBank;
extern int cut_DefenderOrderSampleBank;
extern char str_K_C2C_BEFEHL_ERHALTEN[];

int gm_GetEntityControlMask(int, char*);
char cut_DispatchTacticalOrder(int, char*);
int d3snd_PlaySoundEffect(int, int, int, int);

#if defined(REBREW_GOLD)
#define SELBOX_TINT_OFF 0x212
#define SELBOX_TINT_MASK 2
#else
#define SELBOX_TINT_OFF 0x215
#define SELBOX_TINT_MASK 0x80
#endif

/* ADDRESS: GOLDTL 0x004d1790 */
/* ADDRESS: GOLDDETL 0x004bea80 */
void cut_UpdateCombatSelectionBox(int a0)
{
	char** q;
	char* o;
	char* p;
	char sel;
	unsigned char flags;

	if (io_LeftButtonDoubleClicked == 0) {
		if (d3_SelectionBoxActive != 0) {
			d3_ClearSelectionBox();
		}
	}
	if (io_LeftButtonDoubleClicked != 0 && io_RightButtonHeld == 0) {
		if (d3_SelectionBoxActive == 0 && CursorOsBypass != 0 && d2_CurrentElementId == -1) {
			cut_ClearStatusOverlaySlots();
			d3_BeginSelectionBox();
		}
	}
	else {
		if (io_LeftButtonClicked != 0) {
			for (q = ch_ContextCharacters; (int) q < (int) &d3_DaylightCloudFactor; q++) {
				o = *q;
				if (o == 0) {
					continue;
				}
				if (o[0x188] == 0) {
					continue;
				}
				if ((gm_GetEntityControlMask(*cut_ActivePlayerEntity, o) & 0x800) == 0) {
					continue;
				}
				if (*(int*) (o + 0x184) == 0) {
					continue;
				}
				if (o[8] == 0) {
					continue;
				}
				if (!cut_DispatchTacticalOrder(a0, o)) {
					continue;
				}
				if (cut_ActivePlayerEntity == cut_CombatDefenderEntity) {
					d3snd_PlaySoundEffect(
						*(unsigned short*) o,
						cut_AttackerOrderSampleBank,
						(int) str_K_C2C_BEFEHL_ERHALTEN,
						-1
					);
				}
				else {
					d3snd_PlaySoundEffect(
						*(unsigned short*) o,
						cut_DefenderOrderSampleBank,
						(int) str_K_C2C_BEFEHL_ERHALTEN,
						-1
					);
				}
				o[0x188] = 0;
			}
		}
	}
	{
		char** qq;
		char* ee;
		char* bb;
		char* pp;
		unsigned char mm;

		mm = SELBOX_TINT_MASK;
		for (qq = ch_ContextCharacters; (int) qq < (int) &d3_DaylightCloudFactor; qq++) {
			ee = *qq;
			if (ee == 0) {
				continue;
			}
			bb = (char*) *(int*) (ee + 0x184);
			if (bb[0x8c] & 0x40) {
				continue;
			}
			if (ee[0x188] != 0) {
				pp = (char*) *(int*) (bb + 0x34);
				if ((mm & *(unsigned char*) (pp + SELBOX_TINT_OFF)) == 0) {
					d3_SetObjectGreyTint((int) pp, 1);
				}
			}
			else {
				pp = (char*) *(int*) (bb + 0x34);
				if ((*(unsigned char*) (pp + SELBOX_TINT_OFF) & mm) == mm) {
					d3_SetObjectGreyTint((int) pp, 0);
				}
			}
		}
	}
	if (io_RightButtonReleased != 0) {
		cut_ClearStatusOverlaySlots();
	}
}
