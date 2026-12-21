typedef struct Ent {
	char pad0[2];
	unsigned char kind;
	char pad3;
	int handle;
	char pad8[0x170 - 8];
	char* home;
	char pad174[0x1ec - 0x174];
	int flags;
} Ent;
/* SIZE 0x1f0 */

typedef struct Cmd {
	unsigned short* rec;
	char pad4[8];
	int shown;
	int done;
} Cmd;
/* SIZE 0x14 */

#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
#include "offer.h"
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
#include "Develop/Units/d2.v1/d2_gui.h"
extern pos14_7f4c00 gm_GameTime;
extern int g_7f4c0a;

char* gm_LookupSpecialObject(int);
double gm_RandomFloat01(void);
void d2_DispatchTutorialInput(int, int, int, int);
void cm_RequestChangeBits(int, int, int, int, int);

int cm_AppendPacketFieldDelta(unsigned char, unsigned char, unsigned short, void*);
void cm_RequestChangeAttribute(void);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void gm_TryRecordCrime(int, int, int, int, int);
void io_FormatTextBuffer(char*, int, ...);

/* ADDRESS: GOLDDETL 0x005bd4b0 */
/* ADDRESS: GOLDDE 0x005cf8a0 */
int gm_UseSpecialObject(Ent* ent, Cmd* cmd)
{
	char one;
	int result;
	int reuse_value_or_offer_index;
	int reuse_delay;
	char text[0x800];
	Offer* d;
	Offer* rec;

	if (ent == 0) {
		return -1;
	}
	if (cmd == 0) {
		return -2;
	}
	cmd->done = 0;
	if (cmd->rec == 0) {
		return -3;
	}
	d = (Offer*) gm_LookupSpecialObject(*cmd->rec);
	if (d == 0) {
		return -4;
	}
	if (ent->flags & d->flags) {
		return -5;
	}
	cmd->shown = *cmd->rec != 0x175 || gm_RandomFloat01() >= 0.66;
	if (d->run != 0) {
		result = d->run(ent, cmd);
	}
	else {
		result = 1;
	}
	if (result != 0) {
		d2_DispatchTutorialInput(0x2d, 0, 0, *cmd->rec);
		if (d->flags != 0) {
			cm_RequestChangeBits(ent->handle, 0x1ec, 4, d->flags, 0);
		}
		if (d->reuseDelay != 0) {
			reuse_delay = d->reuseDelay;
			reuse_value_or_offer_index = 1;
			one = 1;
			cm_BeginPacketFieldDelta((char*) cmd->rec, *(int*) (cmd->rec + 1));
			cm_AppendPacketFieldDelta(4, 1, ((char*) cmd->rec - cm_PacketDeltaBase + 0x1c), &reuse_delay);
			cm_AppendPacketFieldDelta(
				4,
				1,
				((char*) cmd->rec - cm_PacketDeltaBase + 0x21),
				&reuse_value_or_offer_index
			);
			cm_AppendPacketFieldDelta(1, 1, ((char*) cmd->rec - cm_PacketDeltaBase + 0x20), &one);
			cm_AppendPacketFieldDelta(4, 1, ((char*) cmd->rec - cm_PacketDeltaBase + 0x2d), &(*(int*) &gm_GameTime));
			cm_AppendPacketFieldDelta(
				2,
				1,
				((char*) cmd->rec - cm_PacketDeltaBase + 0x31),
				&(*(short*) &gm_GameTimeHour)
			);
			cm_AppendPacketFieldDelta(4, 1, ((char*) cmd->rec - cm_PacketDeltaBase + 0x33), &gm_GameTimeMinute);
			cm_AppendPacketFieldDelta(4, 1, ((char*) cmd->rec - cm_PacketDeltaBase + 0x37), &g_7f4c0a);
			cm_RequestChangeAttribute();
		}
		if (d->reuseDelay == 0) {
			cm_SendSellObjekt(-1, ent->handle, *cmd->rec, 1, gm_ActiveTownIndex, 0);
		}
		if (d->crimeKind != -1) {
			if (ent->home) {
				gm_TryRecordCrime(d->crimeKind, 1, ent->handle, -1, *(int*) (ent->home + 1));
			}
			else {
				gm_TryRecordCrime(d->crimeKind, 1, ent->handle, -1, -1);
			}
		}
		if (ent->kind == 6 && cmd->done == 0) {
			rec = (Offer*) gm_LookupSpecialObjectRecord(*cmd->rec, &reuse_value_or_offer_index);
			if (cmd->shown == 1) {
				io_FormatTextBuffer(text, 0xfe8, rec->textId + 1);
			}
			d2_ShowUseObjDialog(text);
		}
	}
	return result;
}
