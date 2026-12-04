#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
extern unsigned short* cut_CombatDefenderEntity;
extern int cut_AttackerOrderSampleBank;
extern int cut_DefenderOrderSampleBank;
extern char str_K_C2C_BEFEHL_ERHALTEN[];

int __cdecl gm_GetEntityControlMask(int, char*);
char __cdecl cut_DispatchTacticalOrder(int, char*);
int __cdecl d3snd_PlaySoundEffect(int, int, int, int);

#if defined(REBREW_GOLD)
#define SELBOX_TINT_OFF 0x212
#define SELBOX_TINT_MASK 2
#else
#define SELBOX_TINT_OFF 0x215
#define SELBOX_TINT_MASK 0x80
#endif

/* ADDRESS: GOLDTL 0x004d1790 */
/* ADDRESS: GOLDDE 0x004bea80 */
void __cdecl cut_UpdateCombatSelectionBox(int a0)
{
	char** q;
	char* o;
	char* p;
	char sel;
	unsigned char flags;

	if (io_LeftButtonDoubleClicked == 0) {
		if (d3_SelectionBoxActive != 0)
			d3_ClearSelectionBox();
	}
	if (io_LeftButtonDoubleClicked != 0 && io_RightButtonHeld == 0) {
		if (d3_SelectionBoxActive == 0 && CursorOsBypass != 0 && d2_CurrentElementId == -1) {
			cut_ClearStatusOverlaySlots();
			d3_BeginSelectionBox();
		}
	} else {
		if (io_LeftButtonClicked != 0) {
			for (q = ch_ContextCharacters; (int) q < (int) (ch_ContextCharacters + 32); q++) {
				o = *q;
				if (o == 0)
					continue;
				if (o[0x188] == 0)
					continue;
				if ((gm_GetEntityControlMask(*cut_ActivePlayerEntity, o) & 0x800) == 0)
					continue;
				if (*(int*) (o + 0x184) == 0)
					continue;
				if (o[8] == 0)
					continue;
				if (!cut_DispatchTacticalOrder(a0, o))
					continue;
				if (cut_ActivePlayerEntity == cut_CombatDefenderEntity)
					d3snd_PlaySoundEffect(*(unsigned short*) o, cut_AttackerOrderSampleBank, (int) str_K_C2C_BEFEHL_ERHALTEN, -1);
				else
					d3snd_PlaySoundEffect(*(unsigned short*) o, cut_DefenderOrderSampleBank, (int) str_K_C2C_BEFEHL_ERHALTEN, -1);
				o[0x188] = 0;
			}
		}
	}
	for (q = ch_ContextCharacters; (int) q < (int) (ch_ContextCharacters + 32); q++) {
		o = *q;
		if (o == 0)
			continue;
		if (*(int*) (*(int*) (o + 0x184) + 0x8c) & 0x40)
			continue;
		sel = o[0x188];
		p = (char*) *(int*) (*(int*) (o + 0x184) + 0x34);
		flags = *(unsigned char*) (p + SELBOX_TINT_OFF);
		if (sel != 0) {
			if ((SELBOX_TINT_MASK & flags) == 0)
				d3_SetObjectGreyTint((int) p, 1);
		} else {
			if ((flags & SELBOX_TINT_MASK) == SELBOX_TINT_MASK)
				d3_SetObjectGreyTint((int) p, 0);
		}
	}
	if (io_RightButtonReleased != 0)
		cut_ClearStatusOverlaySlots();
}
