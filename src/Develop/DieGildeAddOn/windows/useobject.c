/* clang-format off */
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Units/units_storage.h"
#include "Units/d2.v1/d2_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include <stdlib.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/offer.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* clang-format on */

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

typedef struct Ent_gm_ObjBoostEntityHealth {
	char pad0[2];
	unsigned char kind;
	char pad3;
	int handle;
	char pad8[0x1c - 8];
	float mood;
} Ent_gm_ObjBoostEntityHealth;

/* SIZE 0x20 */
typedef struct Cmd_gm_ObjBoostEntityHealth {
	char pad0[0xc];
	int shown;
	int done;
} Cmd_gm_ObjBoostEntityHealth;

typedef struct {
	int h;
	unsigned char type;
	char p5[3];
	int id;
	int target;
	char p10[0x18];
	int y28;
	int y2c;
	int y30;
	short s34;
	char x36;
	char p37[0x21];
	int i58;
	char p5c[0x12];
	short s6e;
	char p70[0x88];
} Msg;

typedef struct {
	int a;
	int size;
	__int64 cd;
	int kind;
	int pad14[2];
	int ids[8];
	int pad3c[5];
} Req;

/* SIZE 0xf8 */
struct msg {
	int f0;
	char b4;
	char pad5[3];
	int f8;
	int fc;
	char pad10[0x26];
	char b36;
	char pad37[0x21];
	char b58;
	char b59;
	char pad5a[2];
	float f5c;
	float f60;
	int f64;
	char pad68[0x90];
};

/* SIZE 0x50 */
typedef struct {
	int a;
	int size;
	int c;
	int d;
	int kind;
	int pad[14];
	int id;
} Req_gm_UseSkillModifier82Stats0And4;

typedef struct {
	short w;
	char kind;
	char p3;
	int id;
} Obj;

/* SIZE 0xf8 */
typedef struct {
	int h;
	unsigned char type;
	char p5[3];
	int id;
	int target;
	char p10[0x26];
	char x36;
	char p37[0x21];
	char x58;
	char x59;
	char p5a[2];
	float f5c;
	float f60;
	int i64;
	char p68[0x90];
} Msg_gm_UseSkillModifier82Stats0And4;

typedef struct Ent_gm_ObjHalveWorkerLevel {
	char pad0[4];
	int f4;
	char pad8[0x16c - 8];
	int owner;
	char pad170[0x1c5 - 0x170];
	unsigned char level;
	char pad1c6[0x21c - 0x1c6];
} Ent_gm_ObjHalveWorkerLevel;

typedef struct {
	int a;
	int size;
	__int64 cd;
	int kind;
	int f14;
	int pad18;
	int ids[8];
	int pad3c[5];
} Req_gm_ObjGrantAffinity25;

/* SIZE 0x21c */
typedef struct {
	char pad0[9];
	unsigned char b9;
	char pada[0x212];
} House;

typedef struct Ent_gm_ObjBefriendThreeRivals {
	unsigned short id;
	unsigned char kind;
	char pad3;
	int handle;
	char pad8;
	char side;
	char pada[0x166 - 0xa];
	char ready;
	char pad167[0x21c - 0x167];
} Ent_gm_ObjBefriendThreeRivals;

/* SIZE 0x50 */
typedef struct {
	int a;
	int size;
	int c;
	int d;
	int kind;
	int pad[14];
	int id;
} Req_gm_ObjCreateMutualRivalry;

typedef struct {
	char b[14];
} Stamp;

/* SIZE 0x50 */
typedef struct {
	int a;
	int size;
	int c;
	int d;
	int kind;
	int pad[14];
	int id;
} Req_gm_ObjSetEntityFlag0x100000;

/* SIZE 0x50 */
typedef struct {
	int a;
	int size;
	int c;
	int d;
	int kind;
	int pad[14];
	int id;
} Req_gm_ObjDrainRandomSkill;

typedef struct {
	int a;
	int size;
	__int64 cd;
	int kind;
	int f14;
	int pad18;
	unsigned short ids[16];
	int pad3c[5];
} Req_gm_ObjSabotageBuildingHealth;

#pragma pack(push, 1)
/* SIZE 0x29 */
typedef struct {
	char pad0[0x27];
	unsigned short w27;
} Unit;

#pragma pack(pop)
/* SIZE 0x21c */
typedef struct {
	unsigned short id;
	unsigned char b2;
	char pad3;
	int f4;
	char pad8[0x14];
	float f1c;
	char pad20[0x14c];
	Unit* f16c;
	char pad170[0xac];
} House_gm_ObjSabotageBuildingHealth;

/* SIZE 0x50 */
typedef struct {
	int a;
	int size;
	__int64 cd;
	int kind;
	int f14;
	int pad18;
	int ids[8];
	int pad3c[5];
} Req_gm_ObjDisruptTargetRivals;

/* SIZE 0x50 */
typedef struct {
	int a;
	int size;
	int c;
	int d;
	int kind;
	int pad[14];
	int id;
} Req_gm_ObjApplyAction0x5b;

/* SIZE 0x50 */
typedef struct {
	int a;
	int size;
	int c;
	int d;
	int kind;
	int pad[14];
	int id;
} Req_gm_UseSkillModifier82Stats3And5;

/* SIZE 0xf8 */
typedef struct {
	int h;
	unsigned char type;
	char p5[3];
	int id;
	int target;
	char p10[0x26];
	char x36;
	char p37[0x21];
	char x58;
	char x59;
	char p5a[2];
	float f5c;
	float f60;
	int i64;
	char p68[0x90];
} Msg_gm_UseSkillModifier82Stats3And5;

/* SIZE 0x50 */
typedef struct {
	int a;
	int size;
	int c;
	int d;
	int kind;
	int pad[14];
	int id;
} Req_gm_ObjSetBuildingFlag0x2000;

/* SIZE 0xf8 */
typedef struct {
	int h0;
	unsigned char kind;
	char p5[3];
	int owner;
	int entity;
	char p10[0x18];
	pos14_7f4c00 timestamp;

	unsigned char flag;
	char p37[0xc1];
} Msg_gm_ObjSendMsg0xa4;

/* SIZE 0x50 */
typedef struct {
	int a;
	int size;
	int c;
	int d;
	int kind;
	int pad[14];
	int id;
} Req_gm_ObjSetBuildingFlag0x1000;

/* SIZE 0x50 */
typedef struct {
	int a;
	int size;
	int c;
	int d;
	int kind;
	int pad[14];
	int id;
} Req_gm_ObjSendTargetMsg0xa3;

/* SIZE 0xf8 */
typedef struct {
	int h0;
	unsigned char kind;
	char p5[3];
	int owner;
	int entity;
	char p10[0x26];
	unsigned char flag;
	char p37[0x21];
	unsigned char mode;
	unsigned char count;
	char p5a[2];
	float dx;
	float dy;
	int speed;
	char p68[0x90];
} Msg_gm_ObjAdjustSkills;

/* SIZE 0x50 */
typedef struct {
	int a;
	int size;
	int c;
	int d;
	int kind;
	int pad[14];
	int id;
} Req_gm_ObjSetEntityFlag0x400000;

int d2_LoadForm(int, int, char*);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_SetOverlayAnimation(int, int);
int main_RunFrameLoop(void*, int);

#if defined(REBREW_GOLD)
#endif
char* gm_LookupSpecialObject(int);
double gm_RandomFloat01(void);
void d2_DispatchTutorialInput(int, int, int, int);
void cm_RequestChangeBits(int, int, int, int, int);
int cm_AppendPacketFieldDelta(unsigned char, unsigned char, unsigned short, void*);
void cm_RequestChangeAttribute(void);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void io_FormatTextBuffer(char*, int, ...);
void gm_ModifyHealth(int, int);
/* SIZE 0x14 */
void cm_RequestChangeFloat(int, int, float);
char* d2_RunCityScrollMapDialog(int a, int* b, char* c, int d, int e);
void cm_SendCopyEntityData(void* msg);
unsigned short* gm_StartFilteredEntitySearch(int a, ...);
int gm_HasActiveSpecialObject(void* slot, int mode);
int he_PostEntityMessage(int a, int b, char* buf, unsigned char c, int d, char* e);
int gm_ApplyRandomDisease(char* entity, unsigned int* selectionOut, float* valueOut);
void* gm_LookupEntityRecordById(int);
void* d2_OpenTargetPicker(void*, char*, int, int);
int d2_OpenEntityPicker(void* unused, void* buf);
void cm_RequestCopyEntityData(int, int, int, int);
void gm_GenerateShuffledIndices(int, int*);
unsigned int gm_RandomMod(int);
char* he_StartHandlungSearch(int, int, int);
char* he_fn_Handlung(void);
void he_NotifyAction0x35Blocked(char*, char*);
int gm_QueryEntities(int container_id, int arg_count, ...);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
int d2_CheckActionBlocker(char*, int);
char* gm_SearchTable67(int);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0053ba90 */
/* ADDRESS: GOLDDE 0x0053b830 */
int gm_AlwaysAllowSpecialObjectUse(void)
{
	return 1;
}
#endif

/* ADDRESS: GOLD 0x5cf970 */
/* ADDRESS: GOLDDETL 0x005bd430 */
/* ADDRESS: GOLD 0x005cf970 */
/* ADDRESS: GOLDDE 0x005cf820 */
void d2_ShowUseObjDialog(char* text)
{
	int h;

	h = d2_LoadForm(0, 0, "panel\\useobj");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText("%s", text);
	d2_SetOverlayAnimation(0, 0);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(d2_ShowUseObjDialog, 0x677c7) != 0);
	d2_DestroyForm(h);
}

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
			cm_AppendPacketFieldDelta(4, 1, ((char*) cmd->rec - cm_AttrDeltaBase + 0x1c), &reuse_delay);
			cm_AppendPacketFieldDelta(4, 1, ((char*) cmd->rec - cm_AttrDeltaBase + 0x21), &reuse_value_or_offer_index);
			cm_AppendPacketFieldDelta(1, 1, ((char*) cmd->rec - cm_AttrDeltaBase + 0x20), &one);
			cm_AppendPacketFieldDelta(
				4,
				1,
				((char*) cmd->rec - cm_AttrDeltaBase + 0x2d),
				((int*) &gm_ClockTimestampNow)
			);
			cm_AppendPacketFieldDelta(
				2,
				1,
				((char*) cmd->rec - cm_AttrDeltaBase + 0x31),
				&(*(short*) ((char*) &gm_ClockTimestampNow + 0x4))
			);
			cm_AppendPacketFieldDelta(
				4,
				1,
				((char*) cmd->rec - cm_AttrDeltaBase + 0x33),
				((int*) ((char*) &gm_ClockTimestampNow + 0x6))
			);
			cm_AppendPacketFieldDelta(
				4,
				1,
				((char*) cmd->rec - cm_AttrDeltaBase + 0x37),
				((int*) ((char*) &gm_ClockTimestampNow + 0xa))
			);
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

/* ADDRESS: GOLDDETL 0x005bd770 */
/* ADDRESS: GOLDDE 0x005cfb60 */
int gm_ObjGrant2ActionPoints(char* p)
{
	gm_ModifyHealth(*(int*) (p + 4), 2);
	return 1;
}

/* ADDRESS: GOLDDETL 0x005bd790 */
/* ADDRESS: GOLDDE 0x005cfb80 */
int gm_ObjBoostEntityHealth(Ent_gm_ObjBoostEntityHealth* ent, Cmd_gm_ObjBoostEntityHealth* cmd)
{
	char text[0x800];

	if (cmd->shown == 1) {
		cm_RequestChangeFloat(ent->handle, 0x1c, ent->mood * 0.1f);
		return 1;
	}
	if (cmd->shown == 0 && ent->kind == 6) {
		cmd->done = 1;
		io_FormatTextBuffer(text, 0xff0);
		d2_ShowUseObjDialog(text);
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x005dc270 */
/* ADDRESS: GOLDDETL 0x005bd810 */
/* ADDRESS: GOLD 0x005cfd50 */
/* ADDRESS: GOLDDE 0x005cfc00 */
int gm_ObjInflictTargetAffliction(char* cmd, char* action)
{
	int dlg[0x14];
	char txt[0x100];
	char line[0x800];
	char* esi;
	char* slot;
	short h;
	int i;

	if ((unsigned char) cmd[2] == 6) {
		memset(dlg, 0, 0x50);
		memset(&dlg[7], 0xff, 0x20);
		io_FormatTextBuffer(txt, 0x9a);
		dlg[0] = 1;
		dlg[1] = -1;
		dlg[4] = 6;
		dlg[2] = 4;
		esi = d2_RunCityScrollMapDialog(1, dlg, txt, 0, 0);
		if (esi == 0 || *(short*) (esi + 0x27) == 0) {
			return 0;
		}
		{
			Msg msg;

			msg.id = *(int*) (cmd + 4);
			msg.y28 = (*(int*) &gm_ClockTimestampNow);
			msg.y2c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
			msg.y30 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
			msg.type = 0x76;
			msg.target = -1;
			msg.s34 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
			msg.x36 = 0xa;
			msg.i58 = *(int*) (esi + 1);
			msg.s6e = 0x177;
			cm_SendCopyEntityData((char*) &msg);
		}
		cm_BeginPacketFieldDelta(*(char**) action, *(int*) ((char*) *(char**) action + 2));
		h = *(short*) action;
		cm_AppendPacketFieldDelta(4, 1, h - (short) (int) cm_AttrDeltaBase + 0x25, esi + 1);
		cm_RequestChangeAttribute();
		gm_ApplyRandomDisease(
			((char*) spiel_ActorSlots.gm_EntitySlotTable) + *(unsigned short*) (esi + 0x27) * 0x21c,
			0,
			0
		);
		if ((((char*) spiel_ActorSlots.gm_EntitySlotTable) + *(unsigned short*) (esi + 0x27) * 0x21c)[2] == 6 ||
			(((char*) spiel_ActorSlots.gm_EntitySlotTable) + *(unsigned short*) (esi + 0x27) * 0x21c)[2] == 7) {
			io_FormatTextBuffer(line, 0xff1);
			he_PostEntityMessage(
				*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + *(unsigned short*) (esi + 0x27) * 0x21c + 4),
				-1,
				line,
				0,
				0x5fb,
				0
			);
		}
		return 1;
	}
	esi = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (action + 4));
	if (esi == 0 || *(short*) (esi + 0x27) == 0) {
		return 0;
	}
	{
		Msg msg;

		msg.id = *(int*) (cmd + 4);
		msg.y28 = (*(int*) &gm_ClockTimestampNow);
		msg.y2c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
		msg.y30 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
		msg.type = 0x76;
		msg.target = -1;
		msg.s34 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
		msg.x36 = 0xa;
		msg.i58 = *(int*) (esi + 1);
		msg.s6e = 0x177;
		cm_SendCopyEntityData((char*) &msg);
	}
	cm_BeginPacketFieldDelta(*(char**) action, *(int*) ((char*) *(char**) action + 2));
	h = *(short*) action;
	cm_AppendPacketFieldDelta(4, 1, h - (short) (int) cm_AttrDeltaBase + 0x25, esi + 1);
	cm_RequestChangeAttribute();
	if (gm_HasActiveSpecialObject(
			((char*) spiel_ActorSlots.gm_EntitySlotTable) + *(unsigned short*) (esi + 0x27) * 0x21c,
			0x2c4
		) == 0 ||
		0.75f < (float) gm_RandomFloat01()) {
		gm_ApplyRandomDisease(
			((char*) spiel_ActorSlots.gm_EntitySlotTable) + *(unsigned short*) (esi + 0x27) * 0x21c,
			0,
			0
		);
	}
	if ((((char*) spiel_ActorSlots.gm_EntitySlotTable) + *(unsigned short*) (esi + 0x27) * 0x21c)[2] == 6 ||
		(((char*) spiel_ActorSlots.gm_EntitySlotTable) + *(unsigned short*) (esi + 0x27) * 0x21c)[2] == 7) {
		io_FormatTextBuffer(line, 0xff1);
		he_PostEntityMessage(
			*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + *(unsigned short*) (esi + 0x27) * 0x21c + 4),
			-1,
			line,
			0,
			0x5fb,
			0
		);
	}
	return 1;
}

__inline static void fill0_5dc5e0(char* dst, int size)
{
	char* d;
	int n;

	n = size;
	d = dst;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (d);
		int fill_len_ = (int) (n);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, d           ; edi = destination
		mov ebx, n           ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L1         ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	L1:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
	/* clang-format on */
#endif
}

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x005dc5e0 */
/* ADDRESS: GOLDDETL 0x005bdb80 */
/* ADDRESS: GOLDDE 0x005cff70 */
int gm_UseSmokeOrUnkendunkEffect(char* entity, int* target)
{
	int set[0x14];
	char name[0x100];
	char text[0x800];
	char* pkt;
	unsigned int ent;
	char kind;
	int res;

	res = 0;
	if (entity[2] == 6) {
		memset(set, 0, sizeof(set));
		memset(&set[7], 0xff, 0x20);
		io_FormatTextBuffer(name, 0x9b);
		set[0] = 1;
		set[1] = -1;
		set[4] = 6;
		set[2] = 0xa0744300;
		set[3] = 1;
		pkt = (char*) d2_RunCityScrollMapDialog(1, set, name, 0, 0);
		if (pkt != 0) {
			Msg msg;

			fill0_5dc5e0((char*) &msg, sizeof(msg));
			msg.id = *(int*) (entity + 4);
			msg.y28 = (*(int*) &gm_ClockTimestampNow);
			msg.y2c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
			msg.y30 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
			msg.type = 0x76;
			msg.target = -1;
			msg.s34 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
			msg.x36 = 0xa;
			msg.i58 = ((BUILDING_RECORD*) pkt)->entity_id.s32;
			msg.s6e = 0x178;
			cm_SendCopyEntityData((char*) &msg);
			fill0_5dc5e0((char*) &msg, sizeof(msg));
			msg.id = *(int*) (entity + 4);
			msg.y28 = (*(int*) &gm_ClockTimestampNow);
			msg.y2c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
			msg.y30 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
			msg.type = 0x77;
			msg.target = -1;
			msg.s34 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
			msg.x36 = 1;
			msg.i58 = ((BUILDING_RECORD*) pkt)->entity_id.s32;
			cm_SendCopyEntityData((char*) &msg);
			cm_BeginPacketFieldDelta((char*) *target, *(int*) (*target + 2));
			cm_AppendPacketFieldDelta(4, 1, (char*) *target + 0x25 - cm_AttrDeltaBase, pkt + 1);
			cm_RequestChangeAttribute();
			cm_RequestChangeBits(((BUILDING_RECORD*) pkt)->entity_id.s32, 0x5a, 2, 0x20, 0);
			if (((BUILDING_RECORD*) pkt)->slot_index.u16 != 0xffff) {
				ent = ((BUILDING_RECORD*) pkt)->slot_index.u16;
				kind = ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2))[ent].kind;
				if (kind == 6 || kind == 7) {
					io_FormatTextBuffer(text, 0xff2, pkt);
					ent = ((BUILDING_RECORD*) pkt)->slot_index.u16;
					he_PostEntityMessage(
						*(int*) (&((unsigned int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))[ent * 0x87]),
						-1,
						text,
						0,
						0x5fb,
						0
					);
				}
			}
			res = 1;
		}
	}
	else {
		pkt = (char*) gm_StartFilteredEntitySearch(1, 1, target[1]);
		if (pkt != 0) {
			Msg msg;

			fill0_5dc5e0((char*) &msg, sizeof(msg));
			msg.id = *(int*) (entity + 4);
			msg.y28 = (*(int*) &gm_ClockTimestampNow);
			msg.y2c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
			msg.y30 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
			msg.type = 0x76;
			msg.target = -1;
			msg.s34 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
			msg.x36 = 0xa;
			msg.i58 = ((BUILDING_RECORD*) pkt)->entity_id.s32;
			msg.s6e = 0x178;
			cm_SendCopyEntityData((char*) &msg);
			fill0_5dc5e0((char*) &msg, sizeof(msg));
			msg.id = *(int*) (entity + 4);
			msg.y28 = (*(int*) &gm_ClockTimestampNow);
			msg.y2c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
			msg.y30 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
			msg.type = 0x77;
			msg.target = -1;
			msg.s34 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
			msg.x36 = 1;
			msg.i58 = ((BUILDING_RECORD*) pkt)->entity_id.s32;
			cm_SendCopyEntityData((char*) &msg);
			cm_BeginPacketFieldDelta((char*) *target, *(int*) (*target + 2));
			cm_AppendPacketFieldDelta(4, 1, (char*) *target + 0x25 - cm_AttrDeltaBase, pkt + 1);
			cm_RequestChangeAttribute();
			cm_RequestChangeBits(((BUILDING_RECORD*) pkt)->entity_id.s32, 0x5a, 2, 0x20, 0);
			if (((BUILDING_RECORD*) pkt)->slot_index.u16 != 0xffff) {
				ent = ((BUILDING_RECORD*) pkt)->slot_index.u16;
				kind = ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2))[ent].kind;
				if (kind == 6 || kind == 7) {
					io_FormatTextBuffer(text, 0xff2, pkt);
					ent = ((BUILDING_RECORD*) pkt)->slot_index.u16;
					he_PostEntityMessage(
						*(int*) (&((unsigned int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))[ent * 0x87]),
						-1,
						text,
						0,
						0x5fb,
						0
					);
				}
			}
			res = 1;
		}
	}
	return res;
}
#pragma optimize("", on)

/* One result variable set on every path keeps the two arms' tails apart (no
   cross-jump). Each arm has its own message struct: with one shared struct,
   arm 2's b4 store written before the e+4 load issues ahead of the push. */
/* ADDRESS: GOLDDETL 0x005bdf30 */
/* ADDRESS: GOLDDE 0x005d0320 */
int gm_UseSkillModifier82Stats3And2(unsigned char* obj, int* request)
{
	Req req;
	char text[0x100];
	char text2[0x800];
	unsigned char* e;
	int result;

	if (obj[2] == 6) {
		memset(&req, 0, sizeof(req));
		memset(req.ids, 0xff, sizeof(req.ids));
		io_FormatTextBuffer(text, 0x9c);
		req.a = 0;
		req.size = 0x400;
		req.kind = 6;
		req.cd = gm_TargetPersonTypeMask;
		e = d2_OpenTargetPicker(&req, text, 0, 0);
		if (e != 0) {
			struct msg m;

			m.f8 = ((ENTITY_SLOT*) e)->entity_id.s32;
			m.b4 = 0x82;
			m.fc = -1;
			m.b36 = 2;
			m.b58 = 3;
			m.f5c = -0.16666667f;
			m.b59 = 2;
			m.f60 = -0.16666667f;
			m.f64 = 0x18;
			cm_SendCopyEntityData(&m);
			if (e[2] == 6 || e[2] == 7) {
				io_FormatTextBuffer(text2, 0xff8);
				he_PostEntityMessage(((ENTITY_SLOT*) e)->entity_id.s32, -1, text2, 0, 0x5fb, 0);
			}
			result = 1;
		}
		else {
			result = 0;
		}
	}
	else {
		e = gm_LookupEntityRecordById(request[1]);
		if (e != 0) {
			struct msg m;

			m.b4 = 0x82;
			m.f8 = ((ENTITY_SLOT*) e)->entity_id.s32;
			m.fc = -1;
			m.b36 = 2;
			m.b58 = 3;
			m.f5c = -0.16666667f;
			m.b59 = 2;
			m.f60 = -0.16666667f;
			m.f64 = 0x18;
			cm_SendCopyEntityData(&m);
			if (e[2] == 6 || e[2] == 7) {
				io_FormatTextBuffer(text2, 0xff8);
				he_PostEntityMessage(((ENTITY_SLOT*) e)->entity_id.s32, -1, text2, 0, 0x5fb, 0);
			}
			result = 1;
		}
		else {
			result = 0;
		}
	}
	return result;
}

__inline static void send_hit(int id)
{
	Msg_gm_UseSkillModifier82Stats0And4 s;

	s.type = 0x82;
	s.id = id;
	s.target = -1;
	s.x36 = 2;
	s.x58 = 0;
	s.f5c = -0.16666667f;
	s.x59 = 4;
	s.f60 = -0.33333334f;
	s.i64 = 0x18;
	cm_SendCopyEntityData(&s);
}

#if !defined(REBREW_GOLDDETL) && !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x005dcba0 */
int gm_AlwaysAllowSpecialObjectUse(void)
{
	return 1;
}
#endif

/* ADDRESS: GOLDTL 0x005dcbb0 */
/* ADDRESS: GOLDDETL 0x005be150 */
/* ADDRESS: GOLDDE 0x005d0530 */
int gm_UseSkillModifier82Stats0And4(char* e, char* request)
{
	Req_gm_UseSkillModifier82Stats0And4 req;
	char text[0x100];
	char msg[0x800];
	Obj* r;

	if (e[2] == 6) {
		memset(&req, 0, sizeof(req));
		memset(&req.pad[2], -1, 0x20);
		io_FormatTextBuffer(text, 0x9c);
		req.c = (*(int*) &gm_TargetPersonTypeMask);
		req.a = 0;
		req.size = 0x400;
		req.kind = 6;
		req.d = ((int*) &gm_TargetPersonTypeMask)[1];
		r = d2_OpenTargetPicker(&req, text, 0, 0);
		if (r != 0) {
			send_hit(r->id);
			if (r->kind == 6 || r->kind == 7) {
				io_FormatTextBuffer(msg, 0xff6);
				he_PostEntityMessage(r->id, -1, msg, 0, 0x5fb, 0);
			}
			return 1;
		}
	}
	else {
		r = gm_LookupEntityRecordById(*(int*) (request + 4));
		if (r != 0) {
			if (r->kind == 6 || r->kind == 7) {
				io_FormatTextBuffer(msg, 0xff6);
				he_PostEntityMessage(r->id, -1, msg, 0, 0x5fb, 0);
			}
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x005be300 */
/* ADDRESS: GOLDDE 0x005d06e0 */
int gm_ObjCureFirstAffliction(char* entity)
{
	int afflictions;
	int clear_mask;

	afflictions = *(int*) (entity + 0x2c);
	if (afflictions != 0) {
		clear_mask = 0;
		if (afflictions & 0xf) {
			clear_mask = 7;
		}
		else if (afflictions & 0xf0) {
			clear_mask = 0x30;
		}
		else if (afflictions & 0xf00) {
			clear_mask = 0x300;
		}
		else if (afflictions & 0x3000) {
			clear_mask = 0x1000;
		}
		else if (afflictions & 0x1c000) {
			clear_mask = 0xc000;
		}
		else if (afflictions & 0xe0000) {
			clear_mask = 0x20000;
		}
		else if (afflictions & 0x700000) {
			clear_mask = 0x100000;
		}
		else if (afflictions & 0x1800000) {
			clear_mask = 0x800000;
		}
		else if (afflictions & 0x1e000000) {
			clear_mask = 0x6000000;
		}
		cm_RequestChangeBits(*(int*) (entity + 4), 0x2c, 4, 0, clear_mask);
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x005be3a0 */
/* ADDRESS: GOLDDE 0x005d0780 */
int gm_ObjHalveWorkerLevel(char* cmd, char* arg)
{
	char val;
	int desc[20];
	char name[0x100];
	int obj;
	int ok;
	int i;

	ok = 0;
	if (cmd[2] == 6) {
		memset(desc, 0, sizeof(desc));
		memset(desc + 7, 0xff, 8 * sizeof(int));
		io_FormatTextBuffer(name, 0x9b);
		desc[0] = 1;
		desc[1] = -1;
		desc[4] = 4;
		desc[2] = 0x90010;
		desc[3] = 0;
		obj = (int) d2_RunCityScrollMapDialog(1, desc, name, 0, 0);
		if (obj == 0) {
			goto end;
		}
		ok = 1;
	}
	else {
		obj = (int) gm_StartFilteredEntitySearch(1, 1, *(int*) (arg + 4));
		if (obj == 0) {
			goto end;
		}
		ok = 1;
	}
	for (i = 0; i < 768; i++) {
		if ((*(int*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].ptr_16c) == obj) {
			val = (*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].level_1c5) % 2 +
				  (*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].level_1c5) / 2;
			cm_BeginPacketFieldDelta(
				(char*) ((Ent_gm_ObjHalveWorkerLevel*) &(
					(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
				)[i]),
				(*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_id)
			);
			cm_AppendPacketFieldDelta(
				1,
				1,
				((char*) &(*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].level_1c5) -
				 cm_AttrDeltaBase),
				&val
			);
			cm_RequestChangeAttribute();
		}
	}
end:
	return ok;
}

/* ADDRESS: GOLDDETL 0x005be4e0 */
/* ADDRESS: GOLDDE 0x005d08c0 */
int gm_IncreaseEntitySkill(unsigned char* e, int idx)
{
	int cur;
	unsigned char add;
	float t1;
	float t2;

	if (idx >= 5 || e[idx + 0x80] >= 252.0f) {
		return 0;
	}
	{
		t1 = (252.0f - e[idx + 0x80]) * 0.003968254f;
		t2 = t1;
		t2 *= 0.6f;
		t2 += 0.2f;
		t2 = ((float) gm_RandomFloat01() * t2 + (1.0f - t2)) * 42.0f;
		add = (t2 * t1 + 1.0f);
		cur = e[idx + 0x80];
		if (add + cur > 252.0f) {
			add = (252.0f - cur);
		}
		if (add != 0) {
			cm_RequestModifyEntityLevel(*(int*) (e + 4), idx, add);
		}
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x005dd050 */
/* ADDRESS: GOLDDETL 0x005be5f0 */
/* ADDRESS: GOLDDE 0x005d09d0 */
int gm_BoostEntitySkill1(void* entity, void* request)
{
	char buf[0x100];
	int r;

	if (*((char*) entity + 2) == 6) {
		io_FormatTextBuffer(buf, 0x9d);
		r = d2_OpenEntityPicker(entity, buf);
		if (r) {
			gm_IncreaseEntitySkill((unsigned char*) r, 1);
			return 1;
		}
		return 0;
	}
	r = (int) gm_LookupEntityRecordById(*(int*) ((char*) request + 4));
	if (r) {
		gm_IncreaseEntitySkill((unsigned char*) r, 1);
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x005dd0c0 */
/* ADDRESS: GOLDDETL 0x005be660 */
/* ADDRESS: GOLDDE 0x005d0a40 */
int gm_BoostEntitySkill3(void* actor, void* request)
{
	char buf[0x100];
	int r;

	if (*((char*) actor + 2) == 6) {
		io_FormatTextBuffer(buf, 0x9d);
	}
	else {
		r = (int) gm_LookupEntityRecordById(*(int*) ((char*) request + 4));
		if (r != 0) {
			gm_IncreaseEntitySkill((unsigned char*) r, 3);
			return 1;
		}
		return 0;
	}
	r = d2_OpenEntityPicker(actor, buf);
	if (r != 0) {
		gm_IncreaseEntitySkill((unsigned char*) r, 3);
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x005dd130 */
/* ADDRESS: GOLDDETL 0x005be6d0 */
/* ADDRESS: GOLDDE 0x005d0ab0 */
int gm_BoostEntitySkill4(char* entity, int* request)
{
	char buf[0x100];
	int r;

	if (entity[2] == 6) {
		io_FormatTextBuffer(buf, 0x9d);
		r = d2_OpenEntityPicker(entity, buf);
		if (r != 0) {
			gm_IncreaseEntitySkill((unsigned char*) r, 4);
			return 1;
		}
		return 0;
	}
	else {
		r = (int) gm_LookupEntityRecordById(request[1]);
		if (r != 0) {
			gm_IncreaseEntitySkill((unsigned char*) r, 4);
			return 1;
		}
		return 0;
	}
}

/* ADDRESS: GOLDDETL 0x005be740 */
/* ADDRESS: GOLDDE 0x005d0b20 */
int gm_ObjGrantAffinity25(unsigned char* obj, int* arg)
{
	Req_gm_ObjGrantAffinity25 req;
	char text[0x100];
	char text2[0x400];
	unsigned char* e;
	int result;
	int k;

	result = 0;
	if (obj[2] == 6) {
		memset(&req, 0, sizeof(req));
		memset(req.ids, 0xff, sizeof(req.ids));
		io_FormatTextBuffer(text, 0x9c);
		result = 1;
		req.kind = 6;
		req.a = 1;
		req.size = (((House*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].b9 ? 1 : 2) | 0x400;
		req.cd = gm_TargetPersonTypeMask;
		e = d2_OpenTargetPicker(&req, text, 0, 0);
		if (e == 0) {
			return 0;
		}
	}
	else {
		e = gm_LookupEntityRecordById(arg[1]);
		if (e != 0) {
			result = 1;
		}
	}
	if (result) {
		k = (gm_HasActiveSpecialObject(obj, 0x2c5) != 0) + 1;
		cm_RequestCopyEntityData(*(int*) (obj + 4), ((ENTITY_SLOT*) e)->entity_id.s32, k * 25, 1);
		if (e[2] == 6 || e[2] == 7) {
			io_FormatTextBuffer(text2, 0xfe9, *(unsigned short*) obj);
			he_PostEntityMessage(((ENTITY_SLOT*) e)->entity_id.s32, -1, text2, 0, 0x5ec, 0);
		}
	}
	return result;
}

/* ADDRESS: GOLDTL 0x005dd2f0 */
/* ADDRESS: GOLDDETL 0x005be890 */
/* ADDRESS: GOLD 0x005d0dc0 */
/* ADDRESS: GOLDDE 0x005d0c70 */
unsigned int gm_ObjLowerMutualAffinity(int actorRec, int eventArgs)
{
	unsigned int q[20];
	char buf[0x100];
	char name[0x400];
	unsigned short* firstTarget;
	unsigned short* secondTarget;
	int effectDelta;
	int secondId;
	char kind;
	int zero;

	memset(&zero, 0, sizeof(zero));
	if (*(char*) (actorRec + 2) == 6) {
		memset(q, 0, 0x50);
		memset(q + 7, 0xff, 0x20);
		io_FormatTextBuffer(buf, 0x9c);
		q[0] = zero;
		q[1] = 0x400;
		q[4] = 6;
		*(__int64*) (q + 2) = gm_TargetPersonTypeMask;
		firstTarget = d2_OpenTargetPicker(q, buf, zero, zero);
		if (firstTarget != (unsigned short*) zero) {
			q[5] = 3;
			*(unsigned short*) &q[7] = *firstTarget;
			io_FormatTextBuffer(buf, 0x9e);
			secondTarget = d2_OpenTargetPicker(q, buf, zero, zero);
			if (secondTarget == (unsigned short*) zero) {
				return zero;
			}
		}
		else {
			return zero;
		}
	}
	else {
		firstTarget = (unsigned short*) gm_LookupEntityRecordById(*(int*) (eventArgs + 4));
		secondTarget = (unsigned short*) gm_LookupEntityRecordById(*(int*) (eventArgs + 8));
		if (firstTarget == 0 || secondTarget == 0) {
			return 0;
		}
	}
	effectDelta = gm_HasActiveSpecialObject((void*) actorRec, 0x2c5);
	effectDelta = (effectDelta != 0) + 1;
	secondId = ((ENTITY_SLOT*) secondTarget)->entity_id.u32;
	effectDelta = -effectDelta * 0x28;
	cm_RequestCopyEntityData(((ENTITY_SLOT*) firstTarget)->entity_id.u32, secondId, effectDelta, 1);
	cm_RequestCopyEntityData(
		((ENTITY_SLOT*) secondTarget)->entity_id.u32,
		((ENTITY_SLOT*) firstTarget)->entity_id.u32,
		effectDelta,
		1
	);
	kind = *((char*) firstTarget + 2);
	if (kind == 6 || kind == 7) {
		io_FormatTextBuffer(name, 0xfea, *secondTarget);
		he_PostEntityMessage(((ENTITY_SLOT*) firstTarget)->entity_id.u32, -1, name, 1, 0x5fb, 0);
	}
	kind = *((char*) secondTarget + 2);
	if (kind == 6 || kind == 7) {
		io_FormatTextBuffer(name, 0xfeb, *firstTarget, *firstTarget);
		he_PostEntityMessage(((ENTITY_SLOT*) secondTarget)->entity_id.u32, -1, name, 1, 0x5fb, 0);
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x005bea80 */
/* ADDRESS: GOLDDE 0x005d0e60 */
int gm_ObjBoostOneSkill(unsigned char* e, int* action)
{
	int ids[5];
	char text[0x800];
	int last;
	int i;
	int count;

	last = 0;
	action[4] = 1;
	gm_GenerateShuffledIndices(5, ids);
	i = 0;
	count = 0;
	while (count < 1 && i < 5) {
		if (e[ids[i] + 0x80] < 0xfc) {
			gm_IncreaseEntitySkill(e, ids[i]);
			last = ids[i];
			count++;
		}
		i++;
	}
	if (e[2] == 6) {
		cm_RequestUpdateResidenceDecor(*(int*) (e + 4));
		io_FormatTextBuffer(text, 0xfe8, **(unsigned short**) action * 2 + 0xd71, last + 0x16b7);
		d2_ShowUseObjDialog(text);
	}
	return 1;
}

/* ADDRESS: GOLD 0x005d1070 */
/* ADDRESS: GOLDTL 0x005dd5a0 */
/* ADDRESS: GOLDDETL 0x005beb40 */
/* ADDRESS: GOLDDE 0x005d0f20 */
unsigned int gm_LowerTargetStandingWithPeers(ENTITY_RECORD_VIEW* actor, unsigned int* request)
{
	char pickerTitle[256];
	char messageText[2048];
	unsigned int query[20];
	ENTITY_RECORD_VIEW* peers[3];
	char itemSlot[4];
	int remaining;
	int zeroFlag;
	int remainingSecond;
	int targetIndexSecond;
	int targetIndexThird;
	int remainingThird;
	ENTITY_RECORD_VIEW* target;
	int slotIdx;
	int idxOrDelta;
	unsigned char entityType;

	request[4] = 1;
	zeroFlag = 0;
	entityType = actor->entity_type;
	if (entityType == 6) {
		for (idxOrDelta = 0; idxOrDelta < 0x14; idxOrDelta++) {
			query[idxOrDelta] = 0;
		}
		for (idxOrDelta = 0; idxOrDelta < 8; idxOrDelta++) {
			query[idxOrDelta + 7] = 0xffffffff;
		}
		io_FormatTextBuffer(pickerTitle, 0x9c);
		query[0] = zeroFlag;
		query[1] = 0x400;
		query[2] = *(unsigned int*) &gm_TargetPersonTypeMask;
		query[4] = 6;
		query[3] = ((int*) &gm_TargetPersonTypeMask)[1];
		target = (ENTITY_RECORD_VIEW*) d2_OpenTargetPicker((int*) query, pickerTitle, zeroFlag, zeroFlag);
	}
	else {
		target = (ENTITY_RECORD_VIEW*) gm_LookupEntityRecordById(request[1]);
	}
	if (target != zeroFlag) {
		zeroFlag = (gm_HasActiveSpecialObject(actor, 0x2c5) != 0) + 1;
		slotIdx = gm_RandomMod(0x300) & 0xffff;
		remaining = 0x300;
		do {
			if (slotIdx != target->entity_index && slotIdx != actor->entity_index) {
				if (((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slotIdx].entity_index !=
						0xffff &&
					((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slotIdx].entity_type < 10 &&
					((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slotIdx].class_166 != 0) {
					peers[0] = &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slotIdx];
					break;
				}
			}
			remaining -= 1;
			slotIdx = (slotIdx + 1) % 0x300;
		} while (remaining != 0);
		slotIdx = gm_RandomMod(0x300) & 0xffff;
		remainingSecond = 0x300;
		targetIndexSecond = target->entity_index;
		do {
			if (slotIdx != targetIndexSecond && slotIdx != actor->entity_index && slotIdx != peers[0]->entity_index) {
				if (((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slotIdx].entity_index !=
						0xffff &&
					((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slotIdx].entity_type < 10 &&
					((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slotIdx].class_166 != 0) {
					peers[1] = &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slotIdx];
					break;
				}
			}
			remainingSecond -= 1;
			slotIdx = (slotIdx + 7) % 0x300;
		} while (remainingSecond != 0);
		slotIdx = gm_RandomMod(0x300) & 0xffff;
		remainingThird = 0x300;
		while (remainingThird != 0) {
			if (slotIdx != target->entity_index && slotIdx != actor->entity_index &&
				slotIdx != peers[0]->entity_index && slotIdx != peers[1]->entity_index &&
				((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slotIdx].entity_index != 0xffff &&
				((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slotIdx].entity_type < 10 &&
				((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slotIdx].class_166 != 0) {
				peers[2] = &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slotIdx];
				break;
			}
			remainingThird--;
			slotIdx = (slotIdx + 0xd) % 0x300;
		}
		cm_RequestCopyEntityData(target->entity_id, peers[0]->entity_id, zeroFlag * -0x14, 1);
		cm_RequestCopyEntityData(target->entity_id, peers[1]->entity_id, zeroFlag * -0x14, 1);
		cm_RequestCopyEntityData(target->entity_id, peers[2]->entity_id, zeroFlag * -0x14, 1);
		zeroFlag = 1;
		if (target->entity_type == 6 || target->entity_type == 7) {
			io_FormatTextBuffer(
				messageText,
				0xfec,
				peers[0]->entity_index,
				peers[1]->entity_index,
				peers[2]->entity_index
			);
			he_PostEntityMessage(target->entity_id, 0xffffffff, messageText, 1, 0x5fb, 0);
		}
		io_FormatTextBuffer(messageText, 0xfed, target->entity_index);
		for (idxOrDelta = 0; idxOrDelta < 3; idxOrDelta++) {
			entityType = peers[idxOrDelta]->entity_type;
			if (entityType == 6 || entityType == 7) {
				he_PostEntityMessage(peers[idxOrDelta]->entity_id, 0xffffffff, messageText, 0, 0x5fb, 0);
			}
		}
		if (actor->entity_type == 6) {
			idxOrDelta = (int) gm_LookupSpecialObjectRecord(*(unsigned short*) *request, (int*) itemSlot);
			io_FormatTextBuffer(
				messageText,
				0xfe8,
				*(unsigned short*) (idxOrDelta + 0x18) + 1,
				peers[0]->entity_index,
				peers[1]->entity_index,
				peers[2]->entity_index
			);
			d2_ShowUseObjDialog(messageText);
		}
	}
	return zeroFlag;
}

/* ADDRESS: GOLDDETL 0x005bef20 */
/* ADDRESS: GOLDDE 0x005d1300 */
int gm_ObjBoostTwoSkills(unsigned char* e, int* ctx)
{
	int first;
	int ids[5];
	char text[0x800];
	int second;
	int i;
	int n;

	second = 0;
	first = 0;
	ctx[4] = 1;
	gm_GenerateShuffledIndices(5, ids);
	i = 0;
	n = 0;
	while (n < 2 && i < 5) {
		if (e[ids[i] + 0x80] < 0xfc) {
			gm_IncreaseEntitySkill(e, ids[i]);
			n++;
			if (n == 1) {
				first = ids[i];
			}
			else if (n == 2) {
				second = ids[i];
			}
		}
		i++;
	}
	if (e[2] == 6) {
		cm_RequestUpdateResidenceDecor(*(int*) (e + 4));
		io_FormatTextBuffer(text, 0xfe8, **(unsigned short**) ctx * 2 + 0xd71, second + 0x16b7, first + 0x16b7);
		d2_ShowUseObjDialog(text);
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x005bf000 */
/* ADDRESS: GOLDDE 0x005d13e0 */
int gm_ObjBefriendThreeRivals(Ent_gm_ObjBefriendThreeRivals* ent, int* arg)
{
	Ent_gm_ObjBefriendThreeRivals* picks[3];
	int tmp;
	char text[0x800];
	char* rec;
	int r;
	int n;
	int m;
	int i;

	arg[4] = 1;
	r = ((int) gm_RandomMod(0x300)) & 0xffff;
	n = 0x300;
	while (n != 0) {
		if (r != ent->id &&
			((Ent_gm_ObjBefriendThreeRivals*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[r].id != 0xffff &&
			((Ent_gm_ObjBefriendThreeRivals*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[r].kind < 10 &&
			((Ent_gm_ObjBefriendThreeRivals*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[r].side != ent->side &&
			((Ent_gm_ObjBefriendThreeRivals*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[r].ready != 0) {
			picks[0] = &((Ent_gm_ObjBefriendThreeRivals*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[r];
			break;
		}
		n--;
		r = (r + 1) % 0x300;
	}
	r = ((int) gm_RandomMod(0x300)) & 0xffff;
	m = 0x300;
	while (m != 0) {
		if (r != ent->id && r != picks[0]->id &&
			((Ent_gm_ObjBefriendThreeRivals*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[r].id != 0xffff &&
			((Ent_gm_ObjBefriendThreeRivals*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[r].kind < 10 &&
			((Ent_gm_ObjBefriendThreeRivals*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[r].side != ent->side) {
			picks[1] = &((Ent_gm_ObjBefriendThreeRivals*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[r];
			break;
		}
		m--;
		r = (r + 7) % 0x300;
	}
	r = ((int) gm_RandomMod(0x300)) & 0xffff;
	m = 0x300;
	while (m != 0) {
		if (r != ent->id && r != picks[0]->id && r != picks[1]->id &&
			((Ent_gm_ObjBefriendThreeRivals*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[r].id != 0xffff &&
			((Ent_gm_ObjBefriendThreeRivals*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[r].kind < 10 &&
			((Ent_gm_ObjBefriendThreeRivals*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[r].side != ent->side) {
			picks[2] = &((Ent_gm_ObjBefriendThreeRivals*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[r];
			break;
		}
		m--;
		r = (r + 13) % 0x300;
	}
	cm_RequestCopyEntityData(ent->handle, picks[0]->handle, 0x14, 1);
	cm_RequestCopyEntityData(ent->handle, picks[1]->handle, 0x14, 1);
	cm_RequestCopyEntityData(ent->handle, picks[2]->handle, 0x14, 1);
	io_FormatTextBuffer(text, 0xfef, ent->id);
	for (i = 0; i < 3; i++) {
		if (picks[i]->kind == 6 || picks[i]->kind == 7) {
			he_PostEntityMessage(picks[i]->handle, -1, text, 0, 0x5ec, 0);
		}
	}
	if (ent->kind == 6) {
		rec = gm_LookupSpecialObjectRecord(**(unsigned short**) arg, &tmp);
		io_FormatTextBuffer(text, 0xfe8, *(unsigned short*) (rec + 0x18) + 1, picks[0]->id, picks[1]->id, picks[2]->id);
		d2_ShowUseObjDialog(text);
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x005bf2a0 */
/* ADDRESS: GOLDDE 0x005d1680 */
int gm_ObjCreateMutualRivalry(char* e, char* request)
{
	Req_gm_ObjCreateMutualRivalry req;
	char text[0x100];
	char msg[0x400];
	char* a;
	char* b;
	int result;

	result = 0;
	if (e[2] == 6) {
		memset(&req, 0, sizeof(req));
		memset(&req.pad[2], -1, 0x20);
		io_FormatTextBuffer(text, 0x9c);
		req.c = (*(int*) &gm_TargetPersonTypeMask);
		req.a = 0;
		req.size = 0x400;
		req.kind = 6;
		req.d = ((int*) &gm_TargetPersonTypeMask)[1];
		a = d2_OpenTargetPicker(&req, text, 0, 0);
		if (a == 0) {
			goto done;
		}
		req.pad[0] = 3;
		*(short*) &req.pad[2] = ((ENTITY_SLOT*) a)->entity_index.s16;
		io_FormatTextBuffer(text, 0x9e);
		b = d2_OpenTargetPicker(&req, text, 0, 0);
	}
	else {
		a = gm_LookupEntityRecordById(*(int*) (request + 4));
		b = gm_LookupEntityRecordById(*(int*) (request + 8));
		if (a == 0) {
			goto done;
		}
	}
	if (b != 0) {
		result = 1;
		cm_RequestCopyEntityData(((ENTITY_SLOT*) a)->entity_id.s32, ((ENTITY_SLOT*) b)->entity_id.s32, -0x19, result);
		cm_RequestCopyEntityData(((ENTITY_SLOT*) b)->entity_id.s32, ((ENTITY_SLOT*) a)->entity_id.s32, -0x19, result);
		if (a[2] == 6 || a[2] == 7) {
			io_FormatTextBuffer(msg, 0xfee, ((ENTITY_SLOT*) b)->entity_index.u16);
			he_PostEntityMessage(((ENTITY_SLOT*) a)->entity_id.s32, -1, msg, 0, 0x5fb, 0);
		}
		if (b[2] == 6 || b[2] == 7) {
			io_FormatTextBuffer(msg, 0xfee, ((ENTITY_SLOT*) a)->entity_index.u16);
			he_PostEntityMessage(((ENTITY_SLOT*) b)->entity_id.s32, -1, msg, 0, 0x5fb, 0);
		}
	}
done:
	return result;
}

/* ADDRESS: GOLDDETL 0x005bf450 */
/* ADDRESS: GOLDDE 0x005d1830 */
int gm_ObjTriggerAction0x35(char* e)
{
	char* p;

	for (p = he_StartHandlungSearch(1, 0, 0x35); p != 0; p = he_fn_Handlung()) {
		if (*(int*) (e + 4) == ((HE_ACTION_RECORD*) p)->f_bc) {
			he_NotifyAction0x35Blocked(
				e,
				((char*) &(
					(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
				)[((HE_ACTION_RECORD*) p)->house])
			);
			*(Stamp*) (p + 0x52) = (*(Stamp*) &gm_ClockTimestampNow);
			cm_SendSetHE(-1, (unsigned char*) p);
		}
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x005bf4e0 */
/* ADDRESS: GOLDDE 0x005d18c0 */
int gm_ObjSetEntityFlag0x100000(char* e, char* action)
{
	Req_gm_ObjSetEntityFlag0x100000 req;
	char text[0x100];
	char* r;

	if (e[2] == 6) {
		memset(&req, 0, sizeof(req));
		memset(&req.pad[2], -1, 0x20);
		io_FormatTextBuffer(text, 0x9c);
		req.c = (*(int*) &gm_TargetPersonTypeMask);
		req.a = 0;
		req.size = 0x400;
		req.kind = 6;
		req.d = ((int*) &gm_TargetPersonTypeMask)[1];
		r = d2_OpenTargetPicker(&req, text, 0, 0);
	}
	else {
		r = gm_LookupEntityRecordById(*(int*) (action + 4));
	}
	if (r == 0) {
		return 0;
	}
	cm_RequestChangeBits(((ENTITY_SLOT*) r)->entity_id.s32, 0x1cc, 4, 0x100000, 0);
	return 1;
}

/* ADDRESS: GOLDDETL 0x005bf5b0 */
/* ADDRESS: GOLDDE 0x005d1990 */
int gm_ObjDrainRandomSkill(unsigned char* e, char* request)
{
	int ids[5];
	Req_gm_ObjDrainRandomSkill req;
	char text[0x200];
	char msg[0x800];
	char* r;
	int i;
	int* p;

	if (e[2] == 6) {
		memset(&req, 0, sizeof(req));
		memset(&req.pad[2], -1, 0x20);
		io_FormatTextBuffer(text, 0x9c);
		req.c = (*(int*) &gm_TargetPersonTypeMask);
		req.a = 0;
		req.size = 0x400;
		req.kind = 6;
		req.d = ((int*) &gm_TargetPersonTypeMask)[1];
		r = d2_OpenTargetPicker(&req, text, 0, 0);
	}
	else {
		r = gm_LookupEntityRecordById(*(int*) (request + 4));
	}
	if (r == 0) {
		return 0;
	}
	gm_GenerateShuffledIndices(5, ids);
	for (i = 0; i < 5; i++) {
		if (e[ids[i] + 0x80] > 0x15) {
			goto found;
		}
	}
	goto done;
found:
	p = &ids[i];
	cm_RequestModifyEntityLevel(((ENTITY_SLOT*) r)->entity_id.s32, *p, -0x15);
	if (r[2] == 6 || r[2] == 7) {
		io_FormatTextBuffer(msg, 0x100a, *p + 0x16b7);
		he_PostEntityMessage(((ENTITY_SLOT*) r)->entity_id.s32, -1, msg, 0, 0x5fb, 0);
	}
	if (e[2] == 6) {
		io_FormatTextBuffer(text, 0x1099, ((ENTITY_SLOT*) r)->entity_index.u16, *p + 0x16b7);
		io_FormatTextBuffer(msg, 0xfe8, text);
		d2_ShowUseObjDialog(msg);
	}
done:
	*(int*) (request + 0x10) = 1;
	return 1;
}

/* ADDRESS: GOLDDETL 0x005bf750 */
/* ADDRESS: GOLDDE 0x005d1b30 */
int gm_ObjSabotageBuildingHealth(unsigned char* obj, int* arg)
{
	Unit* q;
	Req_gm_ObjSabotageBuildingHealth req;
	char text2[0x200];
	char text[0x800];
	unsigned char* e;
	int i;

	if (obj[2] == 6) {
		memset(&req, 0, sizeof(req));
		memset(req.ids, 0xff, sizeof(req.ids));
		req.a = 1;
		req.size = -1;
		req.kind = 6;
		req.cd = 0x1a0744300;
		q = (Unit*)
			d2_RunCityScrollMapDialog(1, (int*) &req, txt_TextTable.txt_TextEntries[TXT_TARGET_BUILDING_PROMPT], 0, 0);
		if (q == 0) {
			return 0;
		}
		req.f14 = 3;
		req.ids[0] = q->w27;
		req.size = 0x400;
		req.kind = 6;
		req.cd = gm_TargetPersonTypeMask;
		e = d2_OpenTargetPicker(&req, txt_TextTable.txt_TextEntries[156], 0, 0);
		if (e == 0) {
			return 0;
		}
	}
	else {
		e = gm_LookupEntityRecordById(arg[1]);
		if (e == 0) {
			return 0;
		}
		gm_ResolveEntityById((void**) (&q), 0, 0, arg[2]);
		if (q == 0) {
			return 0;
		}
	}
	cm_RequestCopyEntityData(
		((ENTITY_SLOT*) e)->entity_index.u16,
		((House_gm_ObjSabotageBuildingHealth*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[q->w27].f4,
		-20 - (unsigned short) gm_RandomMod(0x20),
		1
	);
	for (i = 0; i < 768; i++) {
		if (((House_gm_ObjSabotageBuildingHealth*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].b2 == 0 &&
			((House_gm_ObjSabotageBuildingHealth*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].f16c == q) {
			gm_ApplyEntityHealthDelta(
				i,
				-(((float) gm_RandomFloat01() * 0.2f + 0.1f) *
				  ((House_gm_ObjSabotageBuildingHealth*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].f1c)
			);
		}
	}
	if (e[2] == 6 || e[2] == 7) {
		io_FormatTextBuffer(text, 0x100b, q->w27, q->w27, q);
		he_PostEntityMessage(((ENTITY_SLOT*) e)->entity_id.s32, -1, text, 0, 0x5fb, 0);
	}
	if (obj[2] == 6) {
		io_FormatTextBuffer(text2, 0x109b, ((ENTITY_SLOT*) e)->entity_index.u16, q->w27, q);
		io_FormatTextBuffer(text, 0xfe8, text2);
		d2_ShowUseObjDialog(text);
	}
	arg[4] = 1;
	return 1;
}

/* ADDRESS: GOLDTL 0x005de420 */
/* ADDRESS: GOLDDETL 0x005bf9c0 */
/* ADDRESS: GOLD 0x005d1ef0 */
/* ADDRESS: GOLDDE 0x005d1da0 */
int gm_ObjForceSellBuildingStock(char* actor, char* action)
{
	int one;
	int recordAddr;
	int request[0x14];
	char detail[0x200];
	char text[0x800];
	char* base;
	int* rec;
	OBJECT_INSTANCE* e;
	OBJECT_INSTANCE* f;
	int quantity;

	one = 1;
	if (actor[2] == 6) {
		memset(request, 0, 0x50);
		memset(&request[7], -1, 0x20);
		request[0] = one;
		request[1] = -1;
		request[4] = 6;
		request[2] = 0xa0744300;
		request[3] = one;
		recordAddr = (int)
			d2_RunCityScrollMapDialog(one, request, txt_TextTable.txt_TextEntries[TXT_TARGET_BUILDING_PROMPT], 0, 0);
		if (recordAddr == 0) {
			return 0;
		}
	}
	else {
		gm_ResolveEntityById((void**) &recordAddr, 0, 0, *(int*) (action + 4));
		if (recordAddr == 0) {
			return 0;
		}
	}

	rec = (int*) recordAddr;
	base = (char*) ((int*) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) +
					(int) ((BUILDING_RECORD*) recordAddr)->slot_index.u16 * 135);
	e = (OBJECT_INSTANCE*) gm_QueryEntities(((BUILDING_RECORD*) rec)->object_list_head.s32, 2, 6, 0, 0x2a);
	if (e != 0) {
		gm_QueryEntities(e->children, one, 5); /* result unused */
		f = (OBJECT_INSTANCE*) gm_QueryEntities(e->children, one, 5);
		while (f != 0) {
			if (f->quantity > one) {
				quantity = (((int) (((float) gm_RandomFloat01() * 0.2f + 0.1f) * f->quantity)) < one)
							   ? one
							   : (int) (((float) gm_RandomFloat01() * 0.2f + 0.1f) * f->quantity);
				cm_SendSellObjekt(-1, e->entity_id.s32, f->type.u16, quantity, gm_ActiveTownIndex, 0);
			}
			f = gm_NextEntityQueryMatch();
		}
	}

	if (base[2] == 6 || base[2] == 7) {
		io_FormatTextBuffer(text, 0x100c, recordAddr);
		he_PostEntityMessage(*(int*) (base + 4), -1, text, 0, 0x5fb, 0);
	}
	if (actor[2] == 6) {
		io_FormatTextBuffer(detail, 0x109d, ((BUILDING_RECORD*) recordAddr)->slot_index.u16, recordAddr);
		io_FormatTextBuffer(text, 0xfe8, detail);
		d2_ShowUseObjDialog(text);
	}
	*(int*) (action + 0x10) = one;
	return one;
}

/* ADDRESS: GOLDDETL 0x005bfbd0 */
/* ADDRESS: GOLDDE 0x005d1fb0 */
int gm_ObjDisruptTargetRivals(ENTITY_RECORD* obj, int* arg)
{
	ENTITY_RECORD* picks[3];
	Req_gm_ObjDisruptTargetRivals req;
	char text[0x800];
	char text2[0x200];
	ENTITY_RECORD* e;
	int start;
	int step;
	int n;
	int i;

	if (obj->entity_state == 6) {
		memset(&req, 0, sizeof(req));
		memset(req.ids, 0xff, sizeof(req.ids));
		req.f14 = 3;
		req.size = 0x400;
		req.kind = 6;
		req.cd = gm_TargetPersonTypeMask;
		e = (ENTITY_RECORD*) d2_OpenTargetPicker(&req, txt_TextTable.txt_TextEntries[156], 0, 0);
		if (e == 0) {
			return 0;
		}
	}
	else {
		e = (ENTITY_RECORD*) gm_LookupEntityRecordById(arg[1]);
		if (e == 0) {
			return 0;
		}
	}
	start = ((unsigned short (*)(int)) gm_RandomMod)(0x300);
	step = ai_SlotSearchStepTable[(unsigned short) gm_RandomMod(0x10)];
	n = 3;
	do {
		if (((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[start].entity_index != 0xffff &&
			((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[start].class_166 &&
			((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[start]) != obj &&
			((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[start]) != e) {
			n--;
			picks[n] = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[start]);
		}
		start = (start + step) % 0x300;
	} while (n != 0);
	for (i = 0; i < 3; i++) {
		cm_RequestCopyEntityData(e->entity_id, picks[i]->entity_id, (unsigned short) gm_RandomMod(0x20) + 0x14, 1);
	}
	gm_ApplyEntityHealthDelta(e->entity_index, -0x32 - (unsigned short) gm_RandomMod(0x40));
	if (e->entity_state == 6 || e->entity_state == 7) {
		io_FormatTextBuffer(
			text,
			0x100d,
			picks[0]->entity_index,
			picks[0]->entity_index,
			picks[1]->entity_index,
			picks[2]->entity_index
		);
		he_PostEntityMessage(e->entity_id, -1, text, 1, 0x5fb, 0);
	}
	if (picks[0]->entity_state == 6 || picks[0]->entity_state == 7) {
		io_FormatTextBuffer(text, 0x100e, e->entity_index, picks[1]->entity_index, picks[2]->entity_index);
		he_PostEntityMessage(picks[0]->entity_id, -1, text, 1, 0x5fb, 0);
	}
	if (picks[1]->entity_state == 6 || picks[1]->entity_state == 7) {
		io_FormatTextBuffer(text, 0x100f, e->entity_index, picks[0]->entity_index, picks[2]->entity_index);
		he_PostEntityMessage(picks[1]->entity_id, -1, text, 1, 0x5fb, 0);
	}
	if (picks[2]->entity_state == 6 || picks[2]->entity_state == 7) {
		io_FormatTextBuffer(text, 0x100f, e->entity_index, picks[0]->entity_index, picks[1]->entity_index);
		he_PostEntityMessage(picks[2]->entity_id, -1, text, 1, 0x5fb, 0);
	}
	arg[4] = 1;
	if (obj->entity_state == 6) {
		io_FormatTextBuffer(
			text2,
			0x10a1,
			e->entity_index,
			picks[0]->entity_index,
			picks[1]->entity_index,
			picks[2]->entity_index
		);
		io_FormatTextBuffer(text, 0xfe8, text2);
		d2_ShowUseObjDialog(text);
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x005bff00 */
/* ADDRESS: GOLDDE 0x005d22e0 */
int gm_ObjSpendThreeActionPoints(char* e)
{
	if (e[2] == 6) {
		if (d2_CheckActionBlocker(e, 3) == 0) {
			return 0;
		}
	}
	else if (*(int*) (e + 0x194) < 3) {
		return 0;
	}
	gm_ModifyHealth(*(int*) (e + 4), -3);
	return 1;
}

/* ADDRESS: GOLDTL 0x005de9a0 */
/* ADDRESS: GOLDDETL 0x005bff40 */
/* ADDRESS: GOLD 0x005d2470 */
/* ADDRESS: GOLDDE 0x005d2320 */
int gm_ObjSetEntityFlag0x200000(char* actor, char* action)
{
	char desc[0x50];
	char bufA[0x200];
	char bufB[0x400];
	void* p;

	if (actor[2] == 6) {
		memset(desc, 0, 0x50);
		memset(desc + 0x1c, 0xff, 0x20);
		io_FormatTextBuffer(bufA, 0x9c);

		*(int*) (desc + 0x00) = 0;
		*(int*) (desc + 0x04) = 0x400;
		*(int*) (desc + 0x10) = 6;
		*(__int64*) (desc + 0x08) = gm_TargetPersonTypeMask;
		p = d2_OpenTargetPicker(desc, bufA, 0, 0);
	}
	else {
		p = gm_LookupEntityRecordById(*(int*) (action + 4));
	}
	if (p == 0) {
		return 0;
	}
	cm_RequestChangeBits(((ENTITY_SLOT*) p)->entity_id.s32, 0x1cc, 4, 0x200000, 0);
	*(int*) (action + 0x10) = 1;
	if (actor[2] == 6) {
		io_FormatTextBuffer(bufA, 0x10a7, ((ENTITY_SLOT*) p)->entity_index.u16);
		io_FormatTextBuffer(bufB, 0xfe8, bufA);
		d2_ShowUseObjDialog(bufB);
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x005c0060 */
/* ADDRESS: GOLDDE 0x005d2440 */
int gm_ObjApplyAction0x5b(char* e, char* action)
{
	Req_gm_ObjApplyAction0x5b req;
	char text[0x200];
	char msg[0x400];
	char* r;

	if (e[2] == 6) {
		memset(&req, 0, sizeof(req));
		memset(&req.pad[2], -1, 0x20);
		io_FormatTextBuffer(text, 0x9c);
		req.c = (*(int*) &gm_TargetPersonTypeMask);
		req.a = 0;
		req.size = 0x400;
		req.kind = 6;
		req.d = ((int*) &gm_TargetPersonTypeMask)[1];
		r = d2_OpenTargetPicker(&req, text, 0, 0);
	}
	else {
		r = gm_LookupEntityRecordById(*(int*) (action + 4));
	}
	if (r == 0) {
		return 0;
	}
	if (gm_HasActiveSpecialObject(r, 0x2c4) == 0 || (float) gm_RandomFloat01() > 0.75f) {
		cm_SendBlockCharacter(((ENTITY_SLOT*) r)->entity_id.s32, 1, 0);
	}
	*(int*) (action + 0x10) = 1;
	if (e[2] == 6) {
		io_FormatTextBuffer(text, 0x10a9, ((ENTITY_SLOT*) r)->entity_index.u16);
		io_FormatTextBuffer(msg, 0xfe8, text);
		d2_ShowUseObjDialog(msg);
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x005c01a0 */
/* ADDRESS: GOLDDE 0x005d2580 */
int gm_ObjBefriendSameGender(char* ent, int* arg)
{
	int tmp;
	int desc[20];
	char name[0x100];
	char text[0x400];
	char* obj;
	char* rec;
	int ok;

	ok = 0;
	if (ent[2] == 6) {
		memset(desc, 0, sizeof(desc));
		memset(desc + 7, 0xff, 8 * sizeof(int));
		io_FormatTextBuffer(name, 0x9c);
		desc[0] = 1;
		desc[1] =
			((((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].gender != 0) + 1) |
			0x400;
		desc[4] = 6;
		desc[2] = (*(int*) &gm_TargetPersonTypeMask);
		desc[3] = ((int*) &gm_TargetPersonTypeMask)[1];
		obj = d2_OpenTargetPicker(desc, name, 0, 0);
		if (obj == 0) {
			goto end;
		}
		ok = 1;
	}
	else {
		obj = gm_LookupEntityRecordById(arg[1]);
		if (obj == 0) {
			goto end;
		}
		ok = 1;
	}
	cm_RequestCopyEntityData(*(int*) (ent + 4), ((ENTITY_SLOT*) obj)->entity_id.s32, 0x19, ok);
	if (obj[2] == 6 || obj[2] == 7) {
		io_FormatTextBuffer(text, 0xffa, *(unsigned short*) ent);
		he_PostEntityMessage(((ENTITY_SLOT*) obj)->entity_id.s32, -1, text, 0, 0x5ec, 0);
	}
	if (ent[2] == 6) {
		rec = gm_LookupSpecialObjectRecord(**(unsigned short**) arg, &tmp);
		arg[4] = ok;
		io_FormatTextBuffer(text, 0xfe8, *(unsigned short*) (rec + 0x18) + 1, ((ENTITY_SLOT*) obj)->entity_index.u16);
		d2_ShowUseObjDialog(text);
	}
end:
	return ok;
}

__inline static void send_hit_gm_UseSkillModifier82Stats3And5(int id)
{
	Msg_gm_UseSkillModifier82Stats3And5 s;

	s.type = 0x82;
	s.id = id;
	s.target = -1;
	s.x36 = 2;
	s.x58 = 3;
	s.f5c = -0.35f;
	s.x59 = 5;
	s.i64 = 0x30;
	cm_SendCopyEntityData(&s);
}

/* ADDRESS: GOLDTL 0x005deda0 */
/* ADDRESS: GOLDDETL 0x005c0340 */
/* ADDRESS: GOLDDE 0x005d2720 */
int gm_UseSkillModifier82Stats3And5(char* e, char* request)
{
	int out;
	Req_gm_UseSkillModifier82Stats3And5 req;
	char text[0x100];
	char msg[0x800];
	char* r;
	char* p;

	if (e[2] == 6) {
		memset(&req, 0, sizeof(req));
		memset(&req.pad[2], -1, 0x20);
		io_FormatTextBuffer(text, 0x9c);
		req.c = (*(int*) &gm_TargetPersonTypeMask);
		req.a = 0;
		req.size = 0x400;
		req.kind = 6;
		req.d = ((int*) &gm_TargetPersonTypeMask)[1];
		r = d2_OpenTargetPicker(&req, text, 0, 0);
		if (r != 0) {
			send_hit_gm_UseSkillModifier82Stats3And5(((ENTITY_SLOT*) r)->entity_id.s32);
			if (r[2] == 6 || r[2] == 7) {
				io_FormatTextBuffer(msg, 0xffb);
				he_PostEntityMessage(((ENTITY_SLOT*) r)->entity_id.s32, -1, msg, 0, 0x5fb, 0);
			}
			p = gm_LookupSpecialObjectRecord(**(unsigned short**) request, &out);
			*(int*) (request + 0x10) = 1;
			io_FormatTextBuffer(msg, 0xfe8, *(unsigned short*) (p + 0x18) + 1, ((ENTITY_SLOT*) r)->entity_index.u16);
			d2_ShowUseObjDialog(msg);
			return 1;
		}
	}
	else {
		r = gm_LookupEntityRecordById(*(int*) (request + 4));
		if (r != 0) {
			send_hit_gm_UseSkillModifier82Stats3And5(((ENTITY_SLOT*) r)->entity_id.s32);
			if (r[2] == 6 || r[2] == 7) {
				io_FormatTextBuffer(msg, 0xffb);
				he_PostEntityMessage(((ENTITY_SLOT*) r)->entity_id.s32, -1, msg, 0, 0x5fb, 0);
			}
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x005c0580 */
/* ADDRESS: GOLDDE 0x005d2960 */
int gm_ObjTriggerRandomCrime(char* ent, int* arg)
{
	int ok;
	int tmp;
	int desc[20];
	int list[29];
	char name[0x100];
	char text[0x400];
	char* obj;
	char* rec;
	int twice;
	int n;
	int r;
	int i;

	ok = 0;
	if (ent[2] == 6) {
		memset(desc, 0, sizeof(desc));
		memset(desc + 7, 0xff, 8 * sizeof(int));
		io_FormatTextBuffer(name, 0x9c);
		desc[2] = (*(int*) &gm_TargetPersonTypeMask);
		desc[0] = 1;
		desc[1] = 0x400;
		desc[4] = 6;
		desc[3] = ((int*) &gm_TargetPersonTypeMask)[1];
		obj = d2_OpenTargetPicker(desc, name, 0, 0);
		if (obj == 0) {
			goto end;
		}
		ok = 1;
	}
	else {
		obj = gm_LookupEntityRecordById(arg[1]);
		if (obj == 0) {
			goto end;
		}
		ok = 1;
	}
	twice = gm_HasActiveSpecialObject(ent, 0x2c5) != 0;
	n = 0;
	for (i = 0; i < 29; i++) {
		if (((GM_LAW_ENTRY*) gm_LawEntries)[i].category == 2 && ((GM_LAW_ENTRY*) gm_LawEntries)[i].comparison &&
			((GM_LAW_ENTRY*) gm_LawEntries)[i].value) {
			list[n++] = ((GM_LAW_ENTRY*) gm_LawEntries)[i].id;
		}
	}
	if (n == 0) {
		io_FormatTextBuffer(text, 0xffe);
		he_PostEntityMessage(((ENTITY_SLOT*) obj)->entity_id.s32, -1, text, 0, 0x5fa, 0);
		return 0;
	}
	r = rand() % n;
	gm_TryRecordCrime(
		list[r],
		1,
		((ENTITY_SLOT*) obj)->entity_id.s32,
		*(int*) (ent + 4),
		*(char**) (ent + 0x170) ? *(int*) (*(char**) (ent + 0x170) + 1) : -1
	);
	if (twice) {
		r = rand() % n;
		gm_TryRecordCrime(
			list[r],
			1,
			((ENTITY_SLOT*) obj)->entity_id.s32,
			*(int*) (ent + 4),
			*(char**) (ent + 0x170) ? *(int*) (*(char**) (ent + 0x170) + 1) : -1
		);
	}
	if (obj[2] == 6 || obj[2] == 7) {
		io_FormatTextBuffer(text, 0xffe);
		he_PostEntityMessage(((ENTITY_SLOT*) obj)->entity_id.s32, -1, text, 0, 0x5fb, 0);
	}
	if (ent[2] == 6) {
		rec = gm_LookupSpecialObjectRecord(**(unsigned short**) arg, &tmp);
		arg[4] = 1;
		io_FormatTextBuffer(text, 0xfe8, *(unsigned short*) (rec + 0x18) + 1, ((ENTITY_SLOT*) obj)->entity_index.u16);
		d2_ShowUseObjDialog(text);
	}
end:
	return ok;
}

/* ADDRESS: GOLDDETL 0x005c07e0 */
/* ADDRESS: GOLDDE 0x005d2bc0 */
int gm_ObjTriggerMultiCrimes(char* ent, int* arg)
{
	int ok;
	int tmp;
	int desc[20];
	int list[29];
	char name[0x100];
	char text[0x400];
	char* obj;
	char* rec;
	int twice;
	int n;
	int r;
	int i;

	ok = 0;
	if (ent[2] == 6) {
		memset(desc, 0, sizeof(desc));
		memset(desc + 7, 0xff, 8 * sizeof(int));
		io_FormatTextBuffer(name, 0x9c);
		desc[2] = (*(int*) &gm_TargetPersonTypeMask);
		desc[0] = 1;
		desc[1] = 0x400;
		desc[4] = 6;
		desc[3] = ((int*) &gm_TargetPersonTypeMask)[1];
		obj = d2_OpenTargetPicker(desc, name, 0, 0);
		if (obj == 0) {
			goto end;
		}
		ok = 1;
	}
	else {
		obj = gm_LookupEntityRecordById(arg[1]);
		if (obj == 0) {
			goto end;
		}
		ok = 1;
	}
	twice = gm_HasActiveSpecialObject(ent, 0x2c5) != 0;
	n = 0;
	for (i = 0; i < 29; i++) {
		if (((GM_LAW_ENTRY*) gm_LawEntries)[i].category == 2 && ((GM_LAW_ENTRY*) gm_LawEntries)[i].comparison &&
			((GM_LAW_ENTRY*) gm_LawEntries)[i].value) {
			list[n++] = ((GM_LAW_ENTRY*) gm_LawEntries)[i].id;
		}
	}
	if (n == 0) {
		io_FormatTextBuffer(text, 0xfff);
		he_PostEntityMessage(((ENTITY_SLOT*) obj)->entity_id.s32, -1, text, 0, 0x5fa, 0);
		return 0;
	}
	r = rand() % n;
	gm_TryRecordCrime(
		list[r],
		1,
		((ENTITY_SLOT*) obj)->entity_id.s32,
		*(int*) (ent + 4),
		*(char**) (ent + 0x170) ? *(int*) (*(char**) (ent + 0x170) + 1) : -1
	);
	r = rand() % n;
	gm_TryRecordCrime(
		list[r],
		1,
		((ENTITY_SLOT*) obj)->entity_id.s32,
		*(int*) (ent + 4),
		*(char**) (ent + 0x170) ? *(int*) (*(char**) (ent + 0x170) + 1) : -1
	);
	if (twice) {
		r = rand() % n;
		gm_TryRecordCrime(
			list[r],
			1,
			((ENTITY_SLOT*) obj)->entity_id.s32,
			*(int*) (ent + 4),
			*(char**) (ent + 0x170) ? *(int*) (*(char**) (ent + 0x170) + 1) : -1
		);
		r = rand() % n;
		gm_TryRecordCrime(
			list[r],
			1,
			((ENTITY_SLOT*) obj)->entity_id.s32,
			*(int*) (ent + 4),
			*(char**) (ent + 0x170) ? *(int*) (*(char**) (ent + 0x170) + 1) : -1
		);
	}
	if (obj[2] == 6 || obj[2] == 7) {
		io_FormatTextBuffer(text, 0xfff);
		he_PostEntityMessage(((ENTITY_SLOT*) obj)->entity_id.s32, -1, text, 0, 0x5fb, 0);
	}
	if (ent[2] == 6) {
		rec = gm_LookupSpecialObjectRecord(**(unsigned short**) arg, &tmp);
		arg[4] = 1;
		io_FormatTextBuffer(text, 0xfe8, *(unsigned short*) (rec + 0x18) + 1, ((ENTITY_SLOT*) obj)->entity_index.u16);
		d2_ShowUseObjDialog(text);
	}
end:
	return ok;
}

/* ADDRESS: GOLDDETL 0x005c0aa0 */
/* ADDRESS: GOLDDE 0x005d2e80 */
int gm_ObjSetBuildingFlag0x2000(char* e, char* request)
{
	Req_gm_ObjSetBuildingFlag0x2000 req;
	char* r;

	if (e[2] == 6) {
		memset(&req, 0, sizeof(req));
		req.size = 0x410;
		req.kind = 4;
		req.c = 0xa0400300;
		req.d = 1;
		req.a = 0;
		r = d2_RunCityScrollMapDialog(1, (int*) &req, txt_TextTable.txt_TextEntries[TXT_TARGET_BUILDING_PROMPT], 0, 0);
	}
	else {
		r = gm_SearchTable67(*(int*) (request + 4));
	}
	if (r == 0) {
		return 0;
	}
	cm_RequestChangeBits(((BUILDING_RECORD*) r)->entity_id.s32, 0x5a, 2, 0x2000, 0);
	return 1;
}

/* ADDRESS: GOLDDETL 0x005c0b40 */
/* ADDRESS: GOLDDE 0x005d2f20 */
int gm_ObjSendMsg0xa4(char* obj)
{
	Msg_gm_ObjSendMsg0xa4 msg;

	msg.kind = 0xa4;
	msg.owner = *(int*) (obj + 4);
	msg.entity = -1;
	msg.timestamp.a = (*(int*) &gm_ClockTimestampNow);
	msg.timestamp.b = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	msg.timestamp.c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	msg.timestamp.d = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
	msg.flag = 1;
	cm_SendCopyEntityData(&msg);
	return 1;
}

/* ADDRESS: GOLDDETL 0x005c0bb0 */
/* ADDRESS: GOLDDE 0x005d2f90 */
int gm_ObjSetBuildingFlag0x1000(char* e, char* context)
{
	Req_gm_ObjSetBuildingFlag0x1000 req;
	char* entry;

	if (e[2] == 6) {
		memset(&req, 0, sizeof(req));
		req.size = 0x410;
		req.kind = 4;
		req.c = 0xa0747980;
		req.d = 1;
		req.a = 0;
		entry = d2_RunCityScrollMapDialog(1, (int*) &req, "", 0, 0);
		if (entry == 0) {
			return 0;
		}
	}
	else {
		entry = gm_SearchTable67(*(int*) (context + 4));
		if (entry == 0) {
			return 0;
		}
	}
	cm_RequestChangeBits(((BUILDING_RECORD*) entry)->entity_id.s32, 0x5a, 2, 0x1000, 0);
	return 1;
}

/* ADDRESS: GOLDDETL 0x005c0c50 */
/* ADDRESS: GOLDDE 0x005d3030 */
int gm_ObjSendTargetMsg0xa3(char* e, char* request)
{
	int out;
	Req_gm_ObjSendTargetMsg0xa3 req;
	char msg[0xf8];
	char text[0x100];
	char buf[0x200];
	char line[0x400];
	char* r;
	char* p;

	if (e[2] == 6) {
		memset(&req, 0, sizeof(req));
		memset(&req.pad[2], -1, 0x20);
		io_FormatTextBuffer(text, 0x9c);
		req.c = (*(int*) &gm_TargetPersonTypeMask);
		req.a = 1;
		req.size = 0x400;
		req.kind = 6;
		req.d = ((int*) &gm_TargetPersonTypeMask)[1];
		r = d2_OpenTargetPicker(&req, text, 0, 0);
	}
	else {
		r = gm_LookupEntityRecordById(*(int*) (request + 4));
	}
	if (r == 0) {
		return 0;
	}
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = ((ENTITY_SLOT*) r)->entity_id.s32;
	msg[4] = 0xa3;
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_ClockTimestampNow);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
	msg[0x36] = 1;
	cm_SendCopyEntityData(msg);
	if (e[2] == 6) {
		p = gm_LookupSpecialObjectRecord(**(unsigned short**) request, &out);
		io_FormatTextBuffer(buf, *(unsigned short*) (p + 0x18) + 1, ((ENTITY_SLOT*) r)->entity_index.u16);
		io_FormatTextBuffer(line, 0xfe8, buf);
		d2_ShowUseObjDialog(line);
	}
	*(int*) (request + 0x10) = 1;
	return 1;
}

/* ADDRESS: GOLDDETL 0x005c0de0 */
/* ADDRESS: GOLDDE 0x005d31c0 */
int gm_ObjAdjustSkills(char* subject)
{
	Msg_gm_ObjAdjustSkills msg;

	msg.kind = 0x82;
	msg.owner = *(int*) (subject + 4);
	msg.entity = -1;
	msg.flag = 2;
	msg.mode = 0;
	msg.dx = 1.0f / 6.0f;
	msg.count = 4;
	msg.dy = 1.0f / 6.0f;
	msg.speed = 0x18;
	cm_SendCopyEntityData(&msg);
	msg.kind = 0x82;
	msg.owner = *(int*) (subject + 4);
	msg.entity = -1;
	msg.flag = 2;
	msg.mode = 3;
	msg.dx = -1.0f / 6.0f;
	msg.count = 2;
	msg.dy = -1.0f / 6.0f;
	msg.speed = 0x18;
	cm_SendCopyEntityData(&msg);
	return 1;
}

/* ADDRESS: GOLDDETL 0x005c0e90 */
/* ADDRESS: GOLDDE 0x005d3270 */
int gm_ObjSetEntityFlag0x400000(char* e, char* action)
{
	int out;
	Req_gm_ObjSetEntityFlag0x400000 req;
	char text[0x100];
	char buf[0x200];
	char line[0x400];
	char* r;
	char* p;

	if (e[2] == 6) {
		memset(&req, 0, sizeof(req));
		memset(&req.pad[2], -1, 0x20);
		io_FormatTextBuffer(text, 0x9c);
		req.c = (*(int*) &gm_TargetPersonTypeMask);
		req.a = 1;
		req.size = 0x400;
		req.kind = 6;
		req.d = ((int*) &gm_TargetPersonTypeMask)[1];
		r = d2_OpenTargetPicker(&req, text, 0, 0);
	}
	else {
		r = gm_LookupEntityRecordById(*(int*) (action + 4));
	}
	if (r == 0) {
		return 0;
	}
	cm_RequestChangeBits(((ENTITY_SLOT*) r)->entity_id.s32, 0x1cc, 4, 0x400000, 0);
	if (e[2] == 6) {
		p = gm_LookupSpecialObjectRecord(**(unsigned short**) action, &out);
		io_FormatTextBuffer(buf, *(unsigned short*) (p + 0x18) + 1, ((ENTITY_SLOT*) r)->entity_index.u16);
		io_FormatTextBuffer(line, 0xfe8, buf);
		d2_ShowUseObjDialog(line);
	}
	*(int*) (action + 0x10) = 1;
	return 1;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x005dfa30 */
int gm_GetDefaultObjektActionResult(void)
{
	return 0;
}

#endif
