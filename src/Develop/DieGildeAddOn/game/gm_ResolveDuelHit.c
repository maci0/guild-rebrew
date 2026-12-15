#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/weapon_spec.h"
#include "Develop/Units/d3/d3_object.h"
#include "game_data.h"

#include <string.h>
WEAPON_SPEC* gm_GetEquippedCombatGear(char*);
int d3sm_GetObjectSuperMap(char*);
float gm_CalcEntityFlatDistance(char*, unsigned int);
unsigned short* gm_FindEntityActiveItem(char*);
void cm_AppendPacketFieldValue(int, int, int, int*);
void cm_RequestChangeAttribute(void);
unsigned int cut_RandMod(unsigned int);
int d3snd_QueueSound(int, int, char*, int, int);
void* sb_PlayVoice(char*, char*, int, int, int, int, int);
#include "Develop/DieGildeAddOn/game/ch_queue.h"
extern char str_Daneben_s[10];
extern char str_K_C2C_SCHMERZ[15];
extern char str_Schmerzschrei[14];
extern char str_Treffer[8];
extern char str_kampf_ausweichen_seite[23];
extern char str_kampf_stich_abwehr[19];
extern char str_schuss_s[9];
int io_FormatTextBuffer(void*, ...);
void d2_ShowStatusBanner(char*);

/* Message-dialog handler: look up the topic text and the current page, pick
   the reply text by message kind, then lay out the portrait, the speaker and
   the page counter. */
#define ADDR_772ECC ((int) cut_PistolSampleBank)
#define ADDR_772EC8 ((int) cut_DaggerSampleBank)
#define ADDR_772ED0 ((int) cut_SwordSampleBank)
/* ADDRESS: GOLDTL 0x004d4950 */
/* ADDRESS: GOLDDE 0x004c18a0 */
void gm_ResolveDuelHit(int ctx)
{
	char* attacker;
	unsigned short* target;
	WEAPON_SPEC* attacker_weapon;
	WEAPON_SPEC* target_weapon;
	int weapon_in_range;
	int hit_timer;
	char animations[2][0x20] = {"kampf/arm_greifen", "kampf/bauch_greifen"};
	char message[0x100];
	int active_item_or_animation_action;
	int r;

	attacker = *(char**) (ctx + 0x180);
	target = *(unsigned short**) (ctx + 0x17c);
	hit_timer = *(int*) (ctx + 0x184);
	weapon_in_range = 1;
	target_weapon = gm_GetEquippedCombatGear((char*) target);
	attacker_weapon = gm_GetEquippedCombatGear(attacker);
	d3sm_GetObjectSuperMap((char*) *(int*) ((char*) target + 0x184));
	if (!attacker_weapon ||
		attacker_weapon->f_c <
			gm_CalcEntityFlatDistance(attacker, *(unsigned int*) (*(int*) ((char*) target + 0x184) + 0x34))) {
		hit_timer = 0;
		weapon_in_range = 0;
	}
	if (*(int*) ((char*) cut_ActivePlayerEntity + 4) == cut_CombatActive &&
		(attacker_weapon->f_58 == 1 || attacker_weapon->f_58 == 2)) {
		active_item_or_animation_action = (int) gm_FindEntityActiveItem(attacker);
		if (active_item_or_animation_action) {
			int cleared_item_state;
			cleared_item_state = -1;
			cm_BeginPacketFieldDelta(
				(char*) active_item_or_animation_action,
				*(int*) (active_item_or_animation_action + 2)
			);
			cm_AppendPacketFieldValue(
				4,
				1,
				(active_item_or_animation_action - (int) cm_PacketDeltaBase) + 0x20,
				&cleared_item_state
			);
			cm_RequestChangeAttribute();
		}
	}
	if (hit_timer) {
		r = cut_RandMod(10);
		if ((int) cut_CombatDefenderEntity == *(int*) ((char*) target + 0x16c)) {
			d3_ScheduleActionTimer((char*) target, hit_timer, 1);
		}
		else {
			d3_ScheduleActionTimer((char*) target, hit_timer, 2);
		}
		if (r > 8) {
			if (*(int*) (ctx + 0x188) != *(int*) ((int) cut_CombatDefenderEntity + 4)) {
				d3snd_QueueSound(*target, cut_AttackerPainSampleBank, str_K_C2C_SCHMERZ, -1, 500);
			}
			else {
				d3snd_QueueSound(*target, cut_DefenderPainSampleBank, str_K_C2C_SCHMERZ, -1, 500);
			}
		}
		else if (r > 5) {
			sb_PlayVoice((char*) 0, str_Schmerzschrei, 1, 0x3f, 0x7f, 0, 0);
		}
	}
	if (!*((char*) target + 8)) {
		return;
	}
	if (!attacker[8]) {
		return;
	}
	if (!weapon_in_range) {
		return;
	}
	if (attacker_weapon->f_0 == 0x156 || attacker_weapon->f_0 == 0x158) {
		if (hit_timer) {
			sb_PlayVoice(0, str_Treffer, 1, 0x3f, 0x7f, 0, 0);
		}
		else {
			sb_PlayVoice(*(char**) ADDR_772ED0, str_Daneben_s, 1, 0x3f, 0x7f, 0, 0);
		}
	}
	else if (attacker_weapon->f_0 == 0x154 || attacker_weapon->f_0 == 0x16e || attacker_weapon->f_0 == 0x172) {
		if (hit_timer) {
			sb_PlayVoice(0, str_Treffer, 1, 0x3f, 0x7f, 0, 0);
		}
		else {
			sb_PlayVoice(*(char**) ADDR_772EC8, str_Daneben_s, 1, 0x3f, 0x7f, 0, 0);
		}
	}
	else if (attacker_weapon->f_0 == 0x15e) {
		sb_PlayVoice(*(char**) ADDR_772ECC, str_schuss_s, 1, 0x3f, 0x7f, 0, 0);
	}
	else {
		if (attacker_weapon->f_0 == 0x160) {
			if (!hit_timer) {
				goto draw;
			}
		}
		else if (attacker_weapon->f_0) {
			goto draw;
		}
		sb_PlayVoice(0, str_Treffer, 1, 0x3f, 0x7f, 0, 0);
	}
draw:
	if (cut_HandleUnitDefeat((char*) target)) {
		return;
	}
	if (hit_timer) {
		d3_SpawnBlutEffect(
			*(unsigned int*) (*(int*) ((char*) target + 0x184) + 0x34),
			0x40,
			0x3e800000,
			0x3dcccccd,
			0x3e0f5c29,
			0x425c0000
		);
		active_item_or_animation_action = *(int*) (*(int*) ((char*) target + 0x184) + 0x128);
		if (!active_item_or_animation_action || *(char*) (active_item_or_animation_action + 9) == ';') {
			ch_CancelActionQueue((char*) *(int*) ((char*) target + 0x184));
			ch_NewAnimationAction(*(unsigned int*) ((char*) target + 0x184), animations[cut_RandMod(2)], 1, 1.4f);
		}
		if (attacker_weapon->f_0 == 0x16e) {
			*((char*) target + 8) = 4;
			io_FormatTextBuffer(message, 0x1188, target_weapon->f_54, *target);
			d2_ShowStatusBanner(message);
			return;
		}
	}
	else {
		active_item_or_animation_action = *(int*) (*(int*) ((char*) target + 0x184) + 0x128);
		if (!active_item_or_animation_action || *(char*) (active_item_or_animation_action + 9) == ';') {
			ch_CancelActionQueue((char*) *(int*) ((char*) target + 0x184));
			if (attacker_weapon->f_0 != 0x15e && attacker_weapon->f_0 != 0x160) {
				ch_NewAnimationAction(*(unsigned int*) ((char*) target + 0x184), str_kampf_stich_abwehr, 1, 1.4f);
				return;
			}
			ch_NewAnimationAction(*(unsigned int*) ((char*) target + 0x184), str_kampf_ausweichen_seite, 1, 1.4f);
			return;
		}
	}
}
