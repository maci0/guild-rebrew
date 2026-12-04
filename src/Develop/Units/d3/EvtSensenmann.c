#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/Msx/client_sound.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"

// Plague event ("Sensenmann") state step: plays the plague track, then walks
// the event state at +0x70 (0 = pick the next target building, 2 = act on
// it). The target search tries up to 256 slots of the 0x90e094 table,
// stepping by +0xbc modulo 256, for a building whose kind bit is in the
// 0x807c4110 / bit-32 mask.

#include "Develop/DieGildeAddOn/game/he_action_record.h"
#pragma pack(push, 1)
typedef struct Bld {
	unsigned char kind;
	int id;
	char pad5[0x22];
	unsigned short x27;
	char pad29[0x80];
} Bld;
// SIZE 0xa9

typedef struct Level {
	unsigned char kind;
	char pad1[0x24c];
} Level;
// SIZE 0x24d

// SIZE 0xe
struct pos14 {
	int a;
	int b;
	int c;
	short d;
};
#pragma pack(pop)

extern struct pos14 gm_GameTime;
extern int he_SensenmannMusicActive;
extern unsigned char* lpGebaeudeINST;
extern unsigned char* lpGebaeudePROT;

int __cdecl he_SpawnSensenmann(char* e);
void __cdecl he_FreeAction(char* e);
void __cdecl msx_RestoreMusicIfAllowed(void);
void __cdecl msx_StartMusicIfAllowed(char* name);
void __cdecl gm_AddTime(char* t, int a, int b, int c);
int __cdecl he_AimSensenmann(char* e);
void __cdecl he_BroadcastReaperEvent(void);
int __cdecl he_StepSensenmannMove(char* e);
unsigned int __cdecl he_PlaceSensenmannCamera(char* e);

void __cdecl io_FormatTextBuffer(char*, char*, ...);

/* ADDRESS: GOLDDE 0x0053f1e0 */
void __cdecl EvtSensenmann(char* e)
{
	int n;
	char buf[0x200];
	int r;
	int idx;
	unsigned int lo;
	unsigned int hi;
	Bld* p;
	BUILDING_PROTOTYPE* q;

	if (((HE_ACTION_RECORD*) e)->f_70 == -2 || ((HE_ACTION_RECORD*) e)->f_70 == -1) {
		if (((HE_ACTION_RECORD*) e)->f_c8.s32 != 0) {
			d3_DestroyObject((D3_OBJECT*) (((HE_ACTION_RECORD*) e)->f_c8.s32));
		}
		if (he_SensenmannMusicActive != 0) {
			msx_RestoreMusicIfAllowed();
		}
		he_SensenmannMusicActive = 0;
		he_FreeAction(e);
		return;
	}
	if (((HE_ACTION_RECORD*) e)->f_c8.s32 == 0 && he_SpawnSensenmann(e) == 0) {
		he_FreeAction(e);
		if (he_SensenmannMusicActive != 0) {
			msx_RestoreMusicIfAllowed();
		}
		he_SensenmannMusicActive = 0;
		return;
	}
	if (he_SensenmannMusicActive == 0) {
		msx_StartMusicIfAllowed("cd2\\DerSeuchenzug.mp3");
		if (tp_msx_CurrentTrack != 0) {
			he_SensenmannMusicActive = 1;
		}
	}
	*(struct pos14*) (e + 0x52) = gm_GameTime;
	switch (((HE_ACTION_RECORD*) e)->f_70) {
	case 0:
		r = he_StepSensenmannMove(e);
		if (r == 1) {
			((HE_ACTION_RECORD*) e)->f_70 = 0;
			gm_AddTime(e + 0x52, 0, 2, 0);
			return;
		}
		if (r == 2) {
			((HE_ACTION_RECORD*) e)->f_b0 = ((HE_ACTION_RECORD*) e)->f_b4.s32;
			if (((HE_ACTION_RECORD*) e)->f_c0 <= 0) {
				if (((HE_ACTION_RECORD*) e)->f_c0 == 0) {
					((HE_ACTION_RECORD*) e)->f_b4.s32 = ((HE_ACTION_RECORD*) e)->f_ac.s32;
					if (he_PlaceSensenmannCamera(e)) {
						gm_AddTime(e + 0x52, 0, 0xf, 0);
						((HE_ACTION_RECORD*) e)->f_70 = 2;
						((HE_ACTION_RECORD*) e)->f_c0 = ((HE_ACTION_RECORD*) e)->f_c0 - 1;
						return;
					}
					gm_AddTime(e + 0x52, 0, 2, 0);
					((HE_ACTION_RECORD*) e)->f_70 = -1;
					return;
				}
				((HE_ACTION_RECORD*) e)->f_70 = -1;
				return;
			}
			n = 0x100;
			idx = ((HE_ACTION_RECORD*) e)->f_b8;
			do {
				lo = 0;
				p = &((Bld*) lpGebaeudeINST)[idx];
				q = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p->kind];
				hi = 0;
				if (q->category > 0x1f) {
					hi = 1 << (q->category - 0x20);
				} else {
					lo = 1 << q->category;
				}
				if (p->x27 != 0xffff && ((lo & 0x807c4110) || (hi & 1))) {
					break;
				}
				p = 0;
				n--;
				idx = (idx + ((HE_ACTION_RECORD*) e)->f_bc) % 256;
			} while (n != 0);
			((HE_ACTION_RECORD*) e)->f_b8 = (((HE_ACTION_RECORD*) e)->f_bc + idx) % 256;
			if (p == 0) {
				((HE_ACTION_RECORD*) e)->f_70 = -1;
				return;
			}
			io_FormatTextBuffer(buf, "EvtSensenmann: next target = %G", p);
			((HE_ACTION_RECORD*) e)->f_b4.s32 = p->id;
			((HE_ACTION_RECORD*) e)->f_c0 = ((HE_ACTION_RECORD*) e)->f_c0 - 1;
			if (he_PlaceSensenmannCamera(e)) {
				gm_AddTime(e + 0x52, 0, 0xf, 0);
				((HE_ACTION_RECORD*) e)->f_70 = 2;
				return;
			}
			gm_AddTime(e + 0x52, 0, 2, 0);
			((HE_ACTION_RECORD*) e)->f_70 = -1;
			return;
		}
		gm_AddTime(e + 0x52, 0, 2, 0);
		((HE_ACTION_RECORD*) e)->f_70 = -1;
		return;
	case 2:
		gm_AddTime(e + 0x52, 0, 2, 0);
		if (he_AimSensenmann(e)) {
			((HE_ACTION_RECORD*) e)->f_70 = 0;
			return;
		}
		he_BroadcastReaperEvent();
		((HE_ACTION_RECORD*) e)->f_70 = -1;
		return;
	}
}
