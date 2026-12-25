/* clang-format off */
#define gm_LawEntries gm_LawEntries_in_header
#include <stdio.h>
#include "Develop/DieGildeAddOn/command/cm_set_law_body.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/Error/error.h"
#include "Develop/DieGildeAddOn/command/command_internal.h"
#include "Develop/DieGildeAddOn/game/client_straftat.h"
#include "Develop/DieGildeAddOn/game/evidence_link.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#undef gm_LawEntries
/* clang-format on */

/* The state field of the first crime record. */
#define CRIME_STATE_FIELD ((int) cm_CrimeRecords + 0x25)
#define EVIDENCE_KIND_FIELD ((int) cm_CrimeRecords + 0x1c)
#define EVIDENCE_ENTITY_FIELD ((int) cm_CrimeRecords + 0x16)

#if !defined(REBREW_GOLD)
#define ENTITY_SLOT_gm_FindMostWantedCrimeTarget ENTITY_SLOT
#define EVIDENCE_END ((int) &cm_CrimeEvidenceLinks + 0x4004)
#endif

typedef int (*GM_LAW_CHECK)(int actor, int kind, int* out);

#pragma pack(push, 1)
/* SIZE 0x2d */
typedef struct {
	int id;
	char timestamp[0xe];
	int owner_id;
	int target_id;
	short count;
	unsigned char kind;
	int reported_value;
	int location_entity_id;
	int state;
	char random_seed[4];
} SAVED_CRIME_RECORD;

#pragma pack(pop)
typedef struct {
	int owner_entity_id;
	int crime_record_id;
} CRIME_EVIDENCE_LINK_RECORD;

#pragma pack(push, 1)
typedef struct {
	int id;
	char timestamp[0xe];
	int owner_id;
	int target_id;
	short count;
	char kind;
	int reported_value;
	int location_entity_id;
	int state;
	char random_seed[4];
} CRIME_RECORD;

#pragma pack(pop)
/* SIZE 0x2d */
typedef struct {
	int owner_entity_id;
	int crime_record_id;
} CRIME_PAIR;

typedef struct {
	int a;
	pos14_7f4c00 timestamp;
	char b[4];
	char c[4];
	char d[2];
	char e;
	char reported_value[4];
	char location_entity_id[4];
	char h[4];
	char i[4];
} CRIME_REPORT_MSG;

/* Same by-value request struct as gs_FormatStraftatTextMid: caller 0x4f56b0 copies 0x2d bytes. */
/* SIZE 0x2d */
typedef struct tag_req_2d_b {
	char raw[0x2d];
} GS_STRAFTAT_REC;

typedef struct tag_req_2d {
	char raw[0x2d];
} STRAFTAT_TEXT_REQ;

typedef struct tag_GS_STRAFTAT_REC_HIGH {
	char raw[0x2d];
} S2d;

typedef struct {
	char b[0x2d];
} S2d_gs_FormatStraftatText;

typedef Rec2d_9a3800 Rec2d;

typedef Pair_99f800 Pair;

/* SIZE 0x21c */
typedef struct {
	unsigned short id;
	unsigned char type;
	char pad3;
	int owner;
	char pad8[0x21c - 8];
} Obj;

/* SIZE 0x21c */
typedef struct {
	char pad0[4];
	int owner;
	char pad8[0x21c - 8];
} Obj_gs_RemoveStraftat;

#pragma pack(push, 1)
typedef Rec2d_9a3800 Rec2d_cm_UpdateStraftatState;

#pragma pack(pop)
/* SIZE 0x2d */
typedef struct {
	int a;
	int b;
} Pair_cm_UpdateStraftatState;

#pragma pack(push, 1)
/* SIZE 0x2d */
typedef struct {
	int id;
	char pad4[0x2d - 4];
} Order;

typedef Rec2d_9a3800 Rec2d_gs_CollectEvidenceIndicesForTarget;

#pragma pack(pop)
/* SIZE 0x2d */
typedef struct {
	int a;
	int b;
} Pair_gs_CollectEvidenceIndicesForTarget;

#pragma pack(push, 1)
typedef Rec2d_9a3800 Rec2d_gs_CollectEvidenceForTarget;

#pragma pack(pop)
/* SIZE 0x2d */
typedef struct {
	int a;
	int b;
} Pair_gs_CollectEvidenceForTarget;

#if defined(REBREW_GOLD)
typedef struct {
	union {
		short s16;
		unsigned short u16;
	} entity_index;
	union {
		short s16;
		char c;
		unsigned char u8;
	} entity_state;
	union {
		int s32;
		unsigned int u32;
		void* vp;
	} entity_id;
} ENTITY_SLOT_gm_FindMostWantedCrimeTarget;

#endif
#pragma pack(push, 1)
typedef struct {
	int id;
	char p4[0xe];
	int x12;
	int x16;
	char p1a[2];
	unsigned char x1c;
	char p1d[8];
	unsigned int x25;
	char p29[4];
} Rec2d_d2_SortCrimeRecordsByKind;

#pragma pack(pop)

int ai_EvaluateLaw0x00(char*, int, int*);
int ai_EvaluateLaw0x01(char*, int, int*);
int ai_EvaluateConfessionLaw(char*, int, int*);
int ai_EvaluateLaw0x03(char*, int, int*);
int ai_EvaluateLaw0x04(char*, int, int*);
int ai_EvaluateLaw0x05(void*, int, int*);
int ai_EvaluateBuildingCostLaw(char*, int, int*);
int ai_CheckLaw0x07(void*, int, int*);
int ai_EvaluateLaw0x08(char*, int, int*);
int ai_EvaluateLaw0x09(char*, int, int*);
int ai_EvaluateLaw0x0a(char*, int, int*);
int ai_EvaluateLaw0x0b(void*, int, int*);
int ai_EvaluateLaw0x0c(void*, int, int*);
int ai_EvaluateLaw0x0d(void*, int, int*);
int ai_EvaluateLaw0x0e(void*, int, int*);
int ai_EvalSteuernLaw0f(char*, char*, int*);
int ai_EvaluateLaw0x10(char*, int, int*);
int ai_EvaluateLaw0x11(char*, int, int*);
int ai_EvaluateLaw0x12(char*, int, int*);
int ai_EvalStrafrechtLaw13(char*, int, int*);
int ai_EvaluateLaw0x14(char*, int, int*);
int ai_CheckLaw0x15(char*, int, int*);
int ai_EvaluateLaw0x16(char*, int, int*);
int ai_EvalStrafrechtLaw17(char*, int, int*);
int ai_EvaluateLaw0x18(char*, int, int*);
int ai_EvalStrafrechtLaw19(char*, int, int*);
int ai_CheckLaw0x1a(char*, int, int*);
int ai_EvalStrafrechtLaw1b(char*, int, int*);
int ai_EvaluateLaw0x1c(char*, int, int*);
void he_NotifyLawChange(char* o, char* buf);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
int cm_RequestSetLaw(CM_SET_LAW_BODY* body);
int vfs_fwrite(void*, int, int, int);
extern unsigned char* lpGebaeudeINST;
int gm_GetBuildingTechEffect(unsigned char* rec, int a, int b);
float gm_RandomFloat01(void);
int gm_HasActiveSpecialObject(char* entity, int objId);
void io_FormatTextBuffer(void*, int, ...);
/* he_StartHandlungSearch and cm_StepCommandQueue have no header declaration. */
char* he_StartHandlungSearch(int a1, int a2, int a3);
void cm_StepCommandQueue(void);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern char str_empty[];
void he_PostEntityMessage(int, int, void*, int, int, void*);
#endif
extern unsigned char g_85a0a2[];
extern char gm_SlotTableKindView[];

#if defined(REBREW_GOLD)
extern int gm_GameTimeHour;
#endif
int gm_RandomMod(int);
void gm_AddTime(GAME_TIMESTAMP*, int, int, int);
void cm_SendCopyEntityData(char*);
void cm_BeginPacketFieldDelta(void*, int);
void cm_AppendPacketFieldDelta(int, int, int, void*);
void cm_RequestChangeAttribute(void);
int srv_GetEntityOfficeSlot(unsigned char*, void*, void*);
int amt_SendOfficeCommand(unsigned char, int, int, int, int);

#if defined(REBREW_GOLD)
extern unsigned char gm_PlayerCount;
#endif
extern unsigned short* gm_QueryEntities(int, int, ...);
extern void cm_RequestChangeBits(int, int, int, int, int);
extern void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
/* gm_UpdateAllTitles -- for(i=0;i<0x300;i++) gm_AdvanceTitle(i). */
void gm_AdvanceTitle(unsigned int);
int gm_FormatLawName(void* buf, int a2);

#if !defined(REBREW_GOLD)
void* gm_FindMostWantedCrimeTarget(ENTITY_SLOT_gm_FindMostWantedCrimeTarget* a1, int cap, int* out, int* out_count);
#endif
char str_Hm_das_ist_doch_nicht_verboten[] = "Hm, das ist doch nicht verboten";

/* ADDRESS: GOLDTL 0x0068ff68 */
/* ADDRESS: GOLDDETL 0x0063a4e8 */
/* ADDRESS: GOLD 0x00611238 */
/* ADDRESS: GOLDDE 0x00611258 */
GM_LAW_ENTRY gm_LawEntries[29] = {
	/* ID, category, minimum, maximum, severity, initial count, comparison, value, kind, sub, crime or -1, check. */
	{0, 1, {0}, 0, 4, 0, 0, 1, {0}, 2, 0x18, 1, {-1}, (GM_LAW_CHECK) ai_EvaluateLaw0x00},
	{1, 2, {0}, 0, 1, 0, 0, 0, {0}, 0, 0x18, 2, {-1}, (GM_LAW_CHECK) ai_EvaluateLaw0x01},
	{2, 3, {0}, 0, 2, 2, 6, 7, {0}, 0, 0x1a, 1, {0}, (GM_LAW_CHECK) ai_EvaluateConfessionLaw},
	{3, 2, {0}, 0, 1, 2, 6, 1, {0}, 0, 0x12, 1, {1}, (GM_LAW_CHECK) ai_EvaluateLaw0x03},
	{4, 2, {0}, 0, 1, 4, 10, 1, {0}, 0, 0x16, 1, {2}, (GM_LAW_CHECK) ai_EvaluateLaw0x04},
	{5, 1, {0}, 0, 4, 0, 0, 0, {0}, 2, 0x0e, 1, {-1}, (GM_LAW_CHECK) ai_EvaluateLaw0x05},
	{6, 1, {0}, 0, 4, 0, 0, 0, {0}, 2, 0x0a, 1, {-1}, (GM_LAW_CHECK) ai_EvaluateBuildingCostLaw},
	{7, 1, {0}, 0, 4, 0, 0, 0, {0}, 2, 0x0b, 1, {-1}, (GM_LAW_CHECK) ai_CheckLaw0x07},
	{8, 2, {0}, 0, 1, 4, 0, 1, {0}, 0, 0x1b, 1, {3}, (GM_LAW_CHECK) ai_EvaluateLaw0x08},
	{9, 0, {0}, 8, 18, 0, 0, 0, {0}, 10, 0x0f, 1, {-1}, (GM_LAW_CHECK) ai_EvaluateLaw0x09},
	{10, 0, {0}, 6, 18, 0, 0, 0, {0}, 10, 0x0f, 2, {-1}, (GM_LAW_CHECK) ai_EvaluateLaw0x0a},
	{11, 0, {0}, 6, 10, 0, 0, 0, {0}, 8, 0x15, 1, {-1}, (GM_LAW_CHECK) ai_EvaluateLaw0x0b},
	{12, 0, {0}, 5, 11, 0, 0, 0, {0}, 8, 0x0c, 1, {-1}, (GM_LAW_CHECK) ai_EvaluateLaw0x0c},
	{13, 0, {0}, 10, 25, 0, 0, 0, {0}, 16, 0x0e, 2, {-1}, (GM_LAW_CHECK) ai_EvaluateLaw0x0d},
	{14, 0, {0}, 10, 25, 3, 10, 5, {0}, 16, 0x10, 1, {4}, (GM_LAW_CHECK) ai_EvaluateLaw0x0e},
	{15, 1, {0}, 0, 4, 0, 0, 0, {0}, 2, 0x19, 1, {-1}, (GM_LAW_CHECK) ai_EvalSteuernLaw0f},
	{16, 2, {0}, 0, 1, 3, 12, 1, {0}, 0, 0x0d, 1, {5}, (GM_LAW_CHECK) ai_EvaluateLaw0x10},
	{17, 2, {0}, 0, 1, 3, 12, 1, {0}, 0, 0x19, 2, {6}, (GM_LAW_CHECK) ai_EvaluateLaw0x11},
	{18, 2, {0}, 0, 1, 3, 12, 1, {0}, 0, 0x12, 1, {7}, (GM_LAW_CHECK) ai_EvaluateLaw0x12},
	{19, 2, {0}, 0, 1, 3, 12, 1, {0}, 0, 0x13, 1, {8}, (GM_LAW_CHECK) ai_EvalStrafrechtLaw13},
	{20, 2, {0}, 0, 1, 2, 12, 1, {0}, 0, 0x13, 2, {9}, (GM_LAW_CHECK) ai_EvaluateLaw0x14},
	{21, 2, {0}, 0, 1, 5, 12, 1, {0}, 1, 0x11, 1, {10}, (GM_LAW_CHECK) ai_CheckLaw0x15},
	{22, 2, {0}, 0, 1, 4, 12, 1, {0}, 1, 0x14, 1, {11}, (GM_LAW_CHECK) ai_EvaluateLaw0x16},
	{23, 2, {0}, 0, 1, 5, 12, 1, {0}, 1, 0x17, 1, {12}, (GM_LAW_CHECK) ai_EvalStrafrechtLaw17},
	{24, 2, {0}, 0, 1, 5, 12, 1, {0}, 1, 0x16, 2, {13}, (GM_LAW_CHECK) ai_EvaluateLaw0x18},
	{25, 2, {0}, 0, 1, 5, 12, 1, {0}, 1, 0x17, 2, {14}, (GM_LAW_CHECK) ai_EvalStrafrechtLaw19},
	{26, 2, {0}, 0, 1, 5, 12, 1, {0}, 1, 0x14, 2, {15}, (GM_LAW_CHECK) ai_CheckLaw0x1a},
	{27, 2, {0}, 0, 1, 5, 12, 1, {0}, 0, 0x1a, 2, {16}, (GM_LAW_CHECK) ai_EvalStrafrechtLaw1b},
	{28, 2, {0}, 0, 1, 5, 12, 1, {0}, 0, 0x1b, 2, {17}, (GM_LAW_CHECK) ai_EvaluateLaw0x1c},
};
CRIME_EVIDENCE_LINK cm_CrimeEvidenceLinks[0x800];
STRAFTAT_RECORD cm_CrimeRecords[512];
int d2_ActiveCannonUiState[8];

/* ADDRESS: GOLDTL 0x004f4830 */
/* ADDRESS: GOLDDETL 0x004e08f0 */
/* ADDRESS: GOLDDE 0x004f2720 */
int gm_GetLawEntry(int idx, void* dst)
{
	if (idx >= 0x1d) {
		return 0;
	}
	memcpy(dst, &((GM_LAW_ENTRY*) ((char*) gm_LawEntries))[idx], sizeof(GM_LAW_ENTRY));
	return 1;
}

/* ADDRESS: GOLDDETL 0x004e0920 */
/* ADDRESS: GOLDDE 0x004f2750 */
int gm_SetLawValue(unsigned short* entity, int lawId, int value)
{
	CM_SET_LAW_REQUEST request;
	GM_LAW_ENTRY info;
	int id;

	if (!((int (*)(unsigned char, GM_LAW_ENTRY*)) gm_GetLawEntry)(lawId, &info)) {
		return -1;
	}
	if (entity == 0) {
		id = -1;
	}
	else {
		if (*entity == 0xffff) {
			return -1;
		}
		id = *(int*) (entity + 2);
	}
	if (value < info.minimum) {
		value = info.minimum;
	}
	else if (value > info.maximum) {
		value = info.maximum;
	}
	request.body.entity_id = id;
	request.body.law_id = lawId;
	request.body.law_value = value;
	return cm_RequestSetLaw(&request.body);
}

/* ADDRESS: GOLD 0x004f27d0 */
/* ADDRESS: GOLDTL 0x004f48e0 */
/* ADDRESS: GOLDDETL 0x004e09a0 */
/* ADDRESS: GOLDDE 0x004f27d0 */
int gm_ApplyLawChange(char* msg)
{
	CM_SET_LAW_BODY* body;
	int rec[9];
	char buf[0x100];
	char* entity;

	body = (CM_SET_LAW_BODY*) msg;
	if (gm_GetLawEntry(body->law_id, rec) == 0) {
		return 0;
	}
	((GM_LAW_ENTRY*) ((char*) gm_LawEntries))[body->law_id].value = body->law_value;
	if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id != body->entity_id) {
		entity = gm_LookupEntityRecordById(body->entity_id);
		if (entity != 0) {
			gm_FormatLawName(buf, body->law_id);
			he_NotifyLawChange(entity, buf);
		}
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x004e0a40 */
/* ADDRESS: GOLDDE 0x004f2870 */
int gm_FindLawByKindAndSub(char* obj, int sub, GM_LAW_ENTRY* out)
{
	int i;

	for (i = 0; i < 29; i++) {
		if (obj[0x166] == ((GM_LAW_ENTRY*) ((char*) gm_LawEntries))[i].kind &&
			sub == ((GM_LAW_ENTRY*) ((char*) gm_LawEntries))[i].sub) {
			*out = ((GM_LAW_ENTRY*) ((char*) gm_LawEntries))[i];
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004e0aa0 */
/* ADDRESS: GOLD 0x004f28d0 */
/* ADDRESS: GOLDDE 0x004f28d0 */
int ls_SaveCrimeRecords(int fp)
{
	int n1;
	int n2;
	int ver;
	int i;

	ver = 0x1d;
	n1 = 0;
	n2 = 0;
	if (fp == 0) {
		return 0;
	}
	if (vfs_fwrite(&ver, 4, 1, fp) == 0) {
		return 0;
	}
	for (i = 0; i < 29; i++) {
		if (vfs_fwrite(&gm_LawEntries[i].value, 4, 1, fp) == 0) {
			return 0;
		}
	}
	if (vfs_fwrite(&cm_LastCrimeId, 4, 1, fp) == -1) {
		return 0;
	}
	for (i = 0; i < 512; i++) {
		if (((SAVED_CRIME_RECORD*) ((Rec2d_9a3800*) cm_CrimeRecords))[i].id != -1) {
			n1++;
		}
	}
	for (i = 0; i < 0x800; i++) {
		if (((CRIME_EVIDENCE_LINK_RECORD*) ((Pair_99f800*) cm_CrimeEvidenceLinks))[i].owner_entity_id != -1 &&
			((CRIME_EVIDENCE_LINK_RECORD*) ((Pair_99f800*) cm_CrimeEvidenceLinks))[i].crime_record_id != -1) {
			n2++;
		}
	}
	if (vfs_fwrite(&n1, 4, 1, fp) == -1) {
		return 0;
	}
	if (vfs_fwrite(&n2, 4, 1, fp) == -1) {
		return 0;
	}
	for (i = 0; i < 512; i++) {
		if (((SAVED_CRIME_RECORD*) ((Rec2d_9a3800*) cm_CrimeRecords))[i].id != -1) {
			if (vfs_fwrite(&((SAVED_CRIME_RECORD*) ((Rec2d_9a3800*) cm_CrimeRecords))[i].id, 4, 1, fp) == -1) {
				return 0;
			}
			if (vfs_fwrite(((SAVED_CRIME_RECORD*) ((Rec2d_9a3800*) cm_CrimeRecords))[i].timestamp, 0xe, 1, fp) == -1) {
				return 0;
			}
			if (vfs_fwrite(&((SAVED_CRIME_RECORD*) ((Rec2d_9a3800*) cm_CrimeRecords))[i].owner_id, 4, 1, fp) == -1) {
				return 0;
			}
			if (vfs_fwrite(&((SAVED_CRIME_RECORD*) ((Rec2d_9a3800*) cm_CrimeRecords))[i].target_id, 4, 1, fp) == -1) {
				return 0;
			}
			if (vfs_fwrite(&((SAVED_CRIME_RECORD*) ((Rec2d_9a3800*) cm_CrimeRecords))[i].count, 2, 1, fp) == -1) {
				return 0;
			}
			if (vfs_fwrite(&((SAVED_CRIME_RECORD*) ((Rec2d_9a3800*) cm_CrimeRecords))[i].kind, 1, 1, fp) == -1) {
				return 0;
			}
			if (vfs_fwrite(&((SAVED_CRIME_RECORD*) ((Rec2d_9a3800*) cm_CrimeRecords))[i].reported_value, 4, 1, fp) ==
				-1) {
				return 0;
			}
			if (vfs_fwrite(
					&((SAVED_CRIME_RECORD*) ((Rec2d_9a3800*) cm_CrimeRecords))[i].location_entity_id,
					4,
					1,
					fp
				) == -1) {
				return 0;
			}
			if (vfs_fwrite(&((SAVED_CRIME_RECORD*) ((Rec2d_9a3800*) cm_CrimeRecords))[i].state, 4, 1, fp) == -1) {
				return 0;
			}
		}
	}
	for (i = 0; i < 0x800; i++) {
		if (((CRIME_EVIDENCE_LINK_RECORD*) ((Pair_99f800*) cm_CrimeEvidenceLinks))[i].owner_entity_id != -1 &&
			((CRIME_EVIDENCE_LINK_RECORD*) ((Pair_99f800*) cm_CrimeEvidenceLinks))[i].crime_record_id != -1) {
			if (vfs_fwrite(
					&((CRIME_EVIDENCE_LINK_RECORD*) ((Pair_99f800*) cm_CrimeEvidenceLinks))[i].owner_entity_id,
					4,
					1,
					fp
				) == -1) {
				return 0;
			}
			if (vfs_fwrite(
					&((CRIME_EVIDENCE_LINK_RECORD*) ((Pair_99f800*) cm_CrimeEvidenceLinks))[i].crime_record_id,
					4,
					1,
					fp
				) == -1) {
				return 0;
			}
		}
	}
	return 1;
}

/* ADDRESS: GOLD 0x004f2b30 */
/* ADDRESS: GOLDTL 0x004f4c40 */
/* ADDRESS: GOLDDETL 0x004e0d00 */
/* ADDRESS: GOLDDE 0x004f2b30 */
int ls_LoadCrimeRecords(void* stream)
{
	int saveFormatVersion;
	unsigned int activeCrimeCount;
	unsigned int evidenceLinkCount;
	int entryIndex;

	activeCrimeCount = 0x80;
	evidenceLinkCount = 0x200;
	if (stream == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(&saveFormatVersion, 4, 1, stream) == 0) {
		return 0;
	}
	if (saveFormatVersion != 0x1d) {
		return 0;
	}
	for (entryIndex = 0; entryIndex < 0x1d; entryIndex++) {
		if (ls_ReadVfsDataChecked(&((GM_LAW_ENTRY*) ((char*) gm_LawEntries))[entryIndex].value, 4, 1, stream) == 0) {
			return 0;
		}
	}
	if (ls_ReadVfsDataChecked(&cm_LastCrimeId, 4, 1, stream) == 0) {
		return 0;
	}
	if (ls_FileVersion >= 0x10041) {
		if (ls_ReadVfsDataChecked(&activeCrimeCount, 4, 1, stream) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(&evidenceLinkCount, 4, 1, stream) == 0) {
			return 0;
		}
	}
	for (entryIndex = 0; (unsigned int) entryIndex < activeCrimeCount; entryIndex++) {
		if (ls_ReadVfsDataChecked(&((CRIME_RECORD*) ((Rec2d_9a3800*) cm_CrimeRecords))[entryIndex].id, 4, 1, stream) ==
			0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(
				((CRIME_RECORD*) ((Rec2d_9a3800*) cm_CrimeRecords))[entryIndex].timestamp,
				0xe,
				1,
				stream
			) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(
				&((CRIME_RECORD*) ((Rec2d_9a3800*) cm_CrimeRecords))[entryIndex].owner_id,
				4,
				1,
				stream
			) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(
				&((CRIME_RECORD*) ((Rec2d_9a3800*) cm_CrimeRecords))[entryIndex].target_id,
				4,
				1,
				stream
			) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(
				&((CRIME_RECORD*) ((Rec2d_9a3800*) cm_CrimeRecords))[entryIndex].count,
				2,
				1,
				stream
			) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(
				&((CRIME_RECORD*) ((Rec2d_9a3800*) cm_CrimeRecords))[entryIndex].kind,
				1,
				1,
				stream
			) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(
				&((CRIME_RECORD*) ((Rec2d_9a3800*) cm_CrimeRecords))[entryIndex].reported_value,
				4,
				1,
				stream
			) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(
				&((CRIME_RECORD*) ((Rec2d_9a3800*) cm_CrimeRecords))[entryIndex].location_entity_id,
				4,
				1,
				stream
			) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(
				&((CRIME_RECORD*) ((Rec2d_9a3800*) cm_CrimeRecords))[entryIndex].state,
				4,
				1,
				stream
			) == 0) {
			return 0;
		}
	}
	for (; entryIndex < 0x200; entryIndex++) {
		((CRIME_RECORD*) ((Rec2d_9a3800*) cm_CrimeRecords))[entryIndex].id = -1;
		((CRIME_RECORD*) ((Rec2d_9a3800*) cm_CrimeRecords))[entryIndex].owner_id = -1;
		((CRIME_RECORD*) ((Rec2d_9a3800*) cm_CrimeRecords))[entryIndex].target_id = -1;
		((CRIME_RECORD*) ((Rec2d_9a3800*) cm_CrimeRecords))[entryIndex].count = 0;
		((CRIME_RECORD*) ((Rec2d_9a3800*) cm_CrimeRecords))[entryIndex].state = 0;
	}
	memset(((CRIME_PAIR*) ((Pair_99f800*) cm_CrimeEvidenceLinks)), 0xff, 0x800 * sizeof(CRIME_PAIR));
	for (entryIndex = 0; (unsigned int) entryIndex < evidenceLinkCount; entryIndex++) {
		if (ls_ReadVfsDataChecked(
				&((CRIME_PAIR*) ((Pair_99f800*) cm_CrimeEvidenceLinks))[entryIndex].owner_entity_id,
				4,
				1,
				stream
			) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(
				&((CRIME_PAIR*) ((Pair_99f800*) cm_CrimeEvidenceLinks))[entryIndex].crime_record_id,
				4,
				1,
				stream
			) == 0) {
			return 0;
		}
	}
	return 1;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004f4eb0 */
int gm_GetDefaultCrimeLoadResult(void)
{
	return 0;
}

/* ADDRESS: GOLDTL 0x004f4ec0 */
int gm_GetDefaultCrimeResult(void)
{
	return 0;
}

#endif
/* ADDRESS: GOLDDETL 0x004e0f70 */
/* ADDRESS: GOLDDE 0x004f2da0 */
float gm_CalcCrimeReportChance(unsigned short* key)
{
	unsigned char* rec;
	int best;
	int v;
	int i;

	best = 0;
	rec = lpGebaeudeINST;
	for (i = 0; i < 256; i++, rec += 0xa9) {
		if (rec[0] != 0 && *(unsigned short*) (rec + 0x27) == *key &&
			((BUILDING_PROTOTYPE*) lpGebaeudePROT)[rec[0]].category == 7) {
			v = gm_GetBuildingTechEffect(rec, 10, 1);
			if (v == 0x4b) {
				return 0.75f;
			}
			if (v > best) {
				best = v;
			}
		}
	}
	return best * 0.01f;
}

/* Inferred name. */
/* ADDRESS: GOLDTL 0x004f4f60 */
/* ADDRESS: GOLDDETL 0x004e1000 */
/* ADDRESS: GOLD 0x004f2e30 */
/* ADDRESS: GOLDDE 0x004f2e30 */
int gm_TryRecordCrime(int idx, int id, int actorId, int targetId, int locationId)
{
	GM_LAW_ENTRY rec;
	CRIME_REPORT_MSG msg;
	char* h1;
	float f;

	if (!gm_GetLawEntry(idx, &rec)) {
		goto fail;
	}
	h1 = gm_LookupEntityRecordById(actorId);
	gm_LookupEntityRecordById(targetId);
	{
		char* ent;
		gm_ResolveEntityById(&ent, 0, 0, locationId);
	}
	switch (rec.comparison) {
	case 1:
		if (rec.value != id) {
			goto fail;
		}
		break;
	case 2:
		if (rec.value == id) {
			goto fail;
		}
		break;
	case 6:
		if (rec.value > id) {
			goto fail;
		}
		break;
	case 5:
		if (rec.value >= id) {
			goto fail;
		}
		break;
	case 4:
		if (rec.value < id) {
			goto fail;
		}
		break;
	case 3:
		if (rec.value <= id) {
			goto fail;
		}
		break;
	case 7:
		if (rec.value == id || rec.value == 2) {
			goto fail;
		}
		break;
	default:
		goto fail;
	}
	f = gm_CalcCrimeReportChance((unsigned short*) h1);
	if (gm_RandomFloat01() < f) {
		goto fail;
	}
	if (gm_HasActiveSpecialObject(h1, 0x22a) != 0) {
		if (gm_RandomFloat01() > 0.5) {
			goto fail;
		}
	}
	msg.timestamp = gm_GameTime;
	*(int*) msg.reported_value = id;
	msg.e = rec.id;
	*(int*) msg.b = targetId;
	*(int*) msg.c = actorId;
	*(short*) msg.d = (short) rec.initial_count;
	*(int*) msg.h = 1;
	*(int*) msg.location_entity_id = locationId;
	return cm_SendAddStraftat(&msg);
fail:
	return -1;
}

/* ADDRESS: GOLDDETL 0x004e11b0 */
/* ADDRESS: GOLDDE 0x004f2fe0 */
int gm_FormatLawName(void* buf, int a2)
{
	GM_LAW_ENTRY local;
	unsigned char a;
	unsigned char b;
	int formatId;
	int r = 1;

	if (!gm_GetLawEntry(a2, &local)) {
		return 0;
	}
	a = local.id;
	b = local.category;
	formatId = a * 5 + 0x13fd;
	switch (b) {
	case 0:
		io_FormatTextBuffer(buf, formatId + 1, formatId, local.value);
		break;
	case 1:
		io_FormatTextBuffer(buf, formatId + 1, formatId, local.value + 0x13dd);
		break;
	case 2:
		io_FormatTextBuffer(buf, formatId + 1, formatId, local.value + 0x13e6);
		break;
	case 3:
		io_FormatTextBuffer(buf, formatId + 1, formatId, local.value + 0x13ec);
		break;
	default:
		r = 0;
		break;
	}
	return r;
}

/* ADDRESS: GOLDDETL 0x004e1270 */
/* ADDRESS: GOLDDE 0x004f30a0 */
int gs_FormatStraftatTextLow(void* dst, GS_STRAFTAT_REC rec, int count)
{
	unsigned short targetId;
	ENTITY_SLOT* entity;
	int result = 1;
	int fmtOffset = (count <= result);

	entity = gm_LookupEntityRecordById(*(int*) ((char*) &rec + 0x12));
	if (entity != 0) {
		targetId = entity->entity_index.u16;
	}
	else {
		targetId = 0xfffe;
	}
	switch (*(int*) ((char*) &rec + 0x1c) & 0xff) {
	case 2:
		if (*(int*) ((char*) &rec + 4) < 0x75) {
			io_FormatTextBuffer(dst, fmtOffset + 0x140a, (char*) &rec + 4, *(int*) ((char*) &rec + 0x1d) + 0x13f9);
		}
		else {
			io_FormatTextBuffer(dst, fmtOffset + 0x140a, (char*) &rec + 4, *(int*) ((char*) &rec + 0x1d) + 0x13fb);
		}
		break;
	case 3:
		io_FormatTextBuffer(dst, fmtOffset + 0x140f, (char*) &rec + 4);
		break;
	case 4:
		io_FormatTextBuffer(dst, fmtOffset + 0x1414, (char*) &rec + 4, targetId);
		break;
	case 8:
		io_FormatTextBuffer(dst, fmtOffset + 0x1428, (char*) &rec + 4);
		break;
	default:
		memcpy(dst, str_Hm_das_ist_doch_nicht_verboten, 0x20);
		result = 0;
		break;
	}
	return result;
}

/* ADDRESS: GOLDDETL 0x004e13a0 */
/* ADDRESS: GOLDDE 0x004f31d0 */
int gs_FormatStraftatTextMid(void* output, STRAFTAT_TEXT_REQ s, int b)
{
	unsigned short w;
	ENTITY_SLOT* p;
	int r = 1;
	int v = (b <= r);

	p = gm_LookupEntityRecordById(*(int*) ((char*) &s + 0x12));
	if (p != 0) {
		w = p->entity_index.u16;
	}
	else {
		w = 0xfffe;
	}
	switch (*(int*) ((char*) &s + 0x1c) & 0xff) {
	case 0xe:
		io_FormatTextBuffer(output, v + 0x1446, (char*) &s + 4, w);
		break;
	case 0x10:
		io_FormatTextBuffer(output, v + 0x1450, w, (char*) &s + 4);
		break;
	default:
		memcpy(output, str_Hm_das_ist_doch_nicht_verboten, 0x20);
		r = 0;
		break;
	}
	return r;
}

/* ADDRESS: GOLDDETL 0x004e1440 */
/* ADDRESS: GOLDDE 0x004f3270 */
int gs_FormatStraftatTextHigh(int output, S2d request, int count)
{
	char* buildingName;
	char name[0x80] = "Geb\xe4ude";
	unsigned short entityId;
	ENTITY_SLOT* victim;
	int formatOffset = (count <= 1);

	gm_ResolveEntityById((void**) (&buildingName), 0, 0, *(int*) ((char*) &request + 0x21));
	if (buildingName != 0) {
		io_FormatTextBuffer(name, (int) "%1G", buildingName);
	}
	victim = gm_LookupEntityRecordById(*(int*) ((char*) &request + 0x12));
	if (victim != 0) {
		entityId = victim->entity_index.u16;
	}
	else {
		entityId = 0xfffe;
	}
	switch (*(int*) ((char*) &request + 0x1c) & 0xff) {
	case 0x11:
		io_FormatTextBuffer((void*) output, formatOffset + 0x1455, (char*) &request + 4);
		break;
	case 0x12:
		io_FormatTextBuffer((void*) output, formatOffset + 0x145a, (char*) &request + 4);
		break;
	case 0x13:
		io_FormatTextBuffer((void*) output, formatOffset + 0x145f, entityId, (char*) &request + 4);
		break;
	case 0x14:
		io_FormatTextBuffer((void*) output, formatOffset + 0x1464, (char*) &request + 4, entityId);
		break;
	case 0x15:
		io_FormatTextBuffer((void*) output, formatOffset + 0x1469, (char*) &request + 4, entityId);
		break;
	case 0x16:
		io_FormatTextBuffer((void*) output, formatOffset + 0x146e, entityId, (char*) &request + 4);
		break;
	case 0x17:
		io_FormatTextBuffer((void*) output, formatOffset + 0x1473, (char*) &request + 4, entityId);
		break;
	case 0x18:
		switch (main_GetLanguage()) {
		case 0:
		case 1:
			io_FormatTextBuffer((void*) output, formatOffset + 0x1478, (char*) &request + 4, entityId, name);
			break;
		case 2:
			io_FormatTextBuffer((void*) output, formatOffset + 0x1478, (char*) &request + 4, name, entityId);
			break;
		}
		break;
	case 0x19:
		io_FormatTextBuffer((void*) output, formatOffset + 0x147d, entityId, (char*) &request + 4);
		break;
	case 0x1a:
		io_FormatTextBuffer((void*) output, formatOffset + 0x1482, (char*) &request + 4, entityId);
		break;
	case 0x1b:
		io_FormatTextBuffer((void*) output, formatOffset + 0x1487, (char*) &request + 4);
		break;
	case 0x1c:
		io_FormatTextBuffer((void*) output, formatOffset + 0x148c, (char*) &request + 4, entityId);
		break;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004e1750 */
/* ADDRESS: GOLDDE 0x004f3580 */
int gs_FormatStraftatText(int output, S2d_gs_FormatStraftatText rec, int count)
{
	if ((unsigned char) rec.b[0x1c] < 9) {
		return ((int (*)(int, S2d_gs_FormatStraftatText, int)) gs_FormatStraftatTextLow)(output, rec, count);
	}
	if ((unsigned char) rec.b[0x1c] < 0x11) {
		return ((int (*)(int, S2d_gs_FormatStraftatText, int)) gs_FormatStraftatTextMid)(output, rec, count);
	}
	if ((unsigned char) rec.b[0x1c] < 0x1d) {
		return ((int (*)(int, S2d_gs_FormatStraftatText, int)) gs_FormatStraftatTextHigh)(output, rec, count);
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004e17e0 */
/* ADDRESS: GOLDDE 0x004f3610 */
int gs_CollectStraftatenByState(int state, int* out)
{
	int count;
	int i;
	int p;

	count = 0;
	i = 0;
	for (p = (int) &cm_CrimeRecords[0].state; p < (int) &cm_CrimeRecords[0x200].state; p += sizeof(STRAFTAT_RECORD)) {
		if (count >= 0x20) {
			break;
		}
		if (*(int*) p == state) {
			out[count] = i;
			count++;
		}
		i++;
	}
	return count;
}

/* ADDRESS: GOLDDETL 0x004e1810 */
/* ADDRESS: GOLDDE 0x004f3640 */
int gs_AddBeweis(int evidence_key, int owner)
{
	char buf[0x200];
	int slot;

	slot = gs_AllocEvidenceSlot(owner, evidence_key);
	if (slot > -1) {
		((Pair_99f800*) cm_CrimeEvidenceLinks)[slot].owner = owner;
		((Pair_99f800*) cm_CrimeEvidenceLinks)[slot].key = evidence_key;
		sprintf(buf, "gs_AddBeweis(): Executed---- owner = %i, st_id = %i, slot = %i", owner, evidence_key, slot);
		return 1;
	}
	return 0;
}

/* SIZE 0x2d */
/* ADDRESS: GOLD 0x004f36b0 */
/* ADDRESS: GOLDTL 0x004f57e0 */
/* ADDRESS: GOLDDETL 0x004e1880 */
/* ADDRESS: GOLDDE 0x004f36b0 */
int cm_FindFreeCrimeSlot(void)
{
	int slot;
	int i;

	slot = -1;
	for (i = 0; i < 512; i++) {
		if (cm_CrimeRecords[i].state == 0) {
			slot = i;
			i = 512;
		}
	}
	return slot;
}

/* ADDRESS: GOLD 0x004f36e0 */
/* ADDRESS: GOLDTL 0x004f5810 */
/* ADDRESS: GOLDDETL 0x004e18b0 */
/* ADDRESS: GOLDDE 0x004f36e0 */
int FindStraftatIndexById(int a)
{
	int i;
	int p;
	i = 0;
	p = (int) ((Rec2d*) cm_CrimeRecords);
	while (p < (int) ((Rec2d*) cm_CrimeRecords) + 0x5a00) {
		if (*(int*) p == a) {
			return i;
		}
		p += 0x2d;
		i++;
	}
	return -1;
}

/* ADDRESS: GOLD 0x004f3700 */
/* ADDRESS: GOLDTL 0x004f5830 */
/* ADDRESS: GOLDDETL 0x004e18d0 */
/* ADDRESS: GOLDDE 0x004f3700 */
void cm_PruneCompletedStraftaten(void)
{
	int i;
	int handle;
	int count;

	handle = -1;
	count = 0;
	for (i = 0; i < 512; i++) {
		if (cm_CrimeRecords[i].state == 1) {
			handle = cm_SendRemoveStraftat(cm_CrimeRecords[i].id, 0);
			count++;
		}
		else if (cm_CrimeRecords[i].state > 1) {
			if (he_StartHandlungSearch(1, 1, cm_CrimeRecords[i].state) == 0) {
				handle = cm_SendRemoveStraftat(cm_CrimeRecords[i].id, 1);
				count++;
			}
		}
		if (count >= 0x20) {
			if (handle != -1) {
				while (1) {
					if (cm_GetCommandStatus(handle) != 0) {
						break;
					}
					cm_StepCommandQueue();
				}
			}
			handle = -1;
			count = 0;
		}
	}
}

/* The scan is a goto loop tested at the top: a for or while loop gives the
 * same instructions but lays the -1 exit out ahead of the shared epilogue. */
/* ADDRESS: GOLDDETL 0x004e1950 */
/* ADDRESS: GOLDDE 0x004f3780 */
int gs_AllocEvidenceSlot(int owner, int key)
{
	int found;
	int res;
	int i;

	found = 0;
	res = -1;
	i = 0;
loop:
	if (i >= 0x800) {
		goto end;
	}
	if (found == 0 && ((Pair_99f800*) cm_CrimeEvidenceLinks)[i].owner == -1 &&
		((Pair_99f800*) cm_CrimeEvidenceLinks)[i].key == -1) {
		res = i;
		found = 1;
	}
	if (((Pair_99f800*) cm_CrimeEvidenceLinks)[i].owner == owner &&
		((Pair_99f800*) cm_CrimeEvidenceLinks)[i].key == key) {
		return -2;
	}
	i++;
	goto loop;
end:
	if (found == 0) {
		return -1;
	}
	return res;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004f5910 */
int cm_HasStraftatEntry(int owner, int key)
{
	int found;
	int* p;

	found = 0;
	for (p = (int*) ((char*) cm_CrimeEvidenceLinks + 4); (int) p < (int) ((char*) cm_CrimeEvidenceLinks + 0x4004);
		 p += 2) {
		if (p[-1] == owner && p[0] == key) {
			found = 1;
			break;
		}
	}
	return found;
}

#endif
/* ADDRESS: GOLDDETL 0x004e19b0 */
/* ADDRESS: GOLDDE 0x004f37e0 */
int gs_RemoveStraftat(int key, int force)
{
	int idx;
	char* targetEntity;
	int i;

	idx = FindStraftatIndexById(key);
	if (idx == -1) {
		return 3;
	}
	if (cm_CrimeRecords[idx].count > 0) {
		cm_CrimeRecords[idx].count--;
	}
	if (cm_CrimeRecords[idx].count != 0 && force == 0) {
		return 2;
	}
	if (cm_CrimeRecords[idx].state != 1 && (force == 0 || cm_CrimeRecords[idx].state == 0)) {
		return 1;
	}
	targetEntity = gm_LookupEntityRecordById(cm_CrimeRecords[idx].target_id);
	cm_SubtractCrimeGrid(cm_CrimeRecords[idx].location_entity_id, cm_CrimeRecords[idx].kind);
	for (i = 0; i < 2048; i++) {
		if (key == ((Pair_99f800*) cm_CrimeEvidenceLinks)[i].key) {
			if (gm_LocalPlayerSlot != 0xffff &&
				((Pair_99f800*) cm_CrimeEvidenceLinks)[i].owner ==
					(*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id) &&
				targetEntity != 0 && force == 0) {
				he_NotifyStraftatExpired(
					((Obj_gs_RemoveStraftat*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]),
					targetEntity
				);
			}
			((Pair_99f800*) cm_CrimeEvidenceLinks)[i].owner = -1;
			((Pair_99f800*) cm_CrimeEvidenceLinks)[i].key = -1;
		}
	}
	cm_CrimeRecords[idx].state = 0;
	cm_CrimeRecords[idx].target_id = -1;
	cm_CrimeRecords[idx].id = -1;
	return 0;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004f5a70 */
void gm_ClearPersonActionFlags(int mask)
{
	int cursor;

	for (cursor = ((int) gm_EntitySlotTable + 0x1e8); cursor < ((int) &gm_EntitySlotTable + 0x655e8); cursor += 0x21c) {
		if (*(char*) (cursor - 0x1e6) == 6 || *(char*) (cursor - 0x1e6) == 7) {
			*(int*) cursor &= ~mask;
		}
	}
}

void gm_NotifyStraftatWitnesses(int straftatId, int excludedId, int mask)
{
	char buf[0x200];
	ENTITY_SLOT* p;
	int i;
	char* e;

	p = 0;
	for (i = ((int) ((Rec2d_9a3800*) cm_CrimeRecords) + 0x16);
		 i < ((int) (((Rec2d_9a3800*) cm_CrimeRecords) + 512) + 0x16);
		 i += 0x2d) {
		if (*(int*) (i - 0x16) == straftatId) {
			p = gm_LookupEntityRecordById(*(int*) i);
			if (p != 0) {
				io_FormatTextBuffer(buf, 0x1747, p->entity_index.u16);
			}
		}
	}
	if (p == 0) {
		return;
	}
	for (e = gm_EntityIdField; (int) e < (int) (gm_EntityIdField + 0x65400); e += 0x21c) {
		if ((*(e - 2) == 6 || *(e - 2) == 7) && *(int*) e != excludedId && (*(int*) (e + 0x1e4) & mask) == 0) {
			for (i = 0; i < 0x800; i++) {
				if (*(int*) (((int) ((Pair_99f800*) cm_CrimeEvidenceLinks)) + i * 8) == *(int*) e &&
					*(int*) (((int) ((Pair_99f800*) cm_CrimeEvidenceLinks) + 0x4) + i * 8) == straftatId) {
					he_PostEntityMessage(*(int*) e, -1, buf, 0, 0x5ec, str_empty);
					*(int*) (((int) gm_EntitySlotTable + 0x1e8) + i * 540) &= mask;
					break;
				}
			}
		}
	}
}

/* ADDRESS: GOLDTL 0x004f5bb0 */
void gm_ClearPlayerEntityViewMask(int mask)
{
	int cursor;

	for (cursor = ((int) gm_EntitySlotTable + 0x1e8); cursor < ((int) gm_EntitySlotTable + 0x655e8); cursor += 0x21c) {
		if (*(char*) (cursor - 0x1e6) == 6 || *(char*) (cursor - 0x1e6) == 7) {
			*(int*) cursor &= ~mask;
		}
	}
}

/* ADDRESS: GOLDTL 0x004f5bf0 */
int gm_FindStraftatIndex(unsigned int key, int start)
{
	int r;
	int i;

	r = -1;
	if (start < 0 || start >= 0x200) {
		return -2;
	}
	if (key < 2) {
		return -3;
	}
	for (i = start; i < 0x200; i++) {
		if (cm_CrimeRecords[i].state == key) {
			r = i;
			break;
		}
	}
	return r;
}

/* SIZE 0x2d */
int gm_FindStraftatId(unsigned int key, int start, int* out)
{
	int i;

	i = gm_FindStraftatIndex(key, start);
	if (i >= 0) {
		*out = cm_CrimeRecords[i].id;
	}
	return i;
}

int gs_RemoveEntityStraftaten(int key)
{
	int i;
	int v;

	i = gm_FindStraftatId(key, 0, &v);
	while (i >= 0) {
		gs_RemoveStraftat(v, 1);
		i = gm_FindStraftatId(key, i, &v);
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004f5cc0 */
int gm_CheckStraftatCategoryClass(unsigned char a0, int a1)
{
	int r;

	r = 0;
	switch (a1) {
	case 1:
		if ((a0 & 0xf0) < 0x30) {
			r = 1;
		}
		break;
	/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
	case 2:
	case 3:
		break;
	case 4:
	case 5:
		break;
	case 6:
	case 7:
		break;
	default:
		return 0;
	}
	return r;
}

#endif
/* SIZE 0x8 */
/* ADDRESS: GOLD 0x004f3910 */
/* ADDRESS: GOLDTL 0x004f5d00 */
/* ADDRESS: GOLDDETL 0x004e1ae0 */
/* ADDRESS: GOLDDE 0x004f3910 */
int cm_UpdateStraftatState(int a, int b, unsigned int st, int flag)
{
	int cnt;
	int i;
	int j;
	int id;

	cnt = 0;
	if (flag) {
		for (i = 0; i < 0x800; i++) {
			if (((Pair_cm_UpdateStraftatState*) cm_CrimeEvidenceLinks)[i].a == a) {
				id = ((Pair_cm_UpdateStraftatState*) cm_CrimeEvidenceLinks)[i].b;
				for (j = 0; j < 512; j++) {
					if (cm_CrimeRecords[j].id == id) {
						if (cm_CrimeRecords[j].state == 1 && cm_CrimeRecords[j].target_id == b) {
							cm_CrimeRecords[j].state = st;
							cnt++;
						}
						break;
					}
				}
			}
		}
		return cnt;
	}
	for (j = 0; j < 512; j++) {
		if (cm_CrimeRecords[j].state == st) {
			cm_CrimeRecords[j].state = 1;
			cnt++;
		}
	}
	return cnt;
}

/* ADDRESS: GOLD 0x004f39b0 */
/* ADDRESS: GOLDDE 0x004f39b0 */
/* ADDRESS: GOLDTL 0x004f5da0 */
/* ADDRESS: GOLDDETL 0x004e1b80 */
int gm_CountStraftatenForEntity(int a)
{
	int p;
	int n;

	n = 0;
	for (p = ((int) ((Rec2d_9a3800*) cm_CrimeRecords) + 0x25);
		 p < ((int) (((Rec2d_9a3800*) cm_CrimeRecords) + 512) + 0x25);
		 p += 0x2d) {
		if (*(int*) (p - 0xf) == a && *(int*) p == 1) {
			n++;
		}
	}
	return n;
}

#define cm_CrimeRecords (*(Rec2d_9a3800(*)[512]) cm_CrimeRecords)
/* ADDRESS: GOLD 0x004f39e0 */
/* ADDRESS: GOLDTL 0x004f5dd0 */
/* ADDRESS: GOLDDETL 0x004e1bb0 */
/* ADDRESS: GOLDDE 0x004f39e0 */
int gm_SumStraftatSeverity(int entityId)
{
	GM_LAW_ENTRY buf;
	int sum;
	int cursor;

	sum = 0;
	for (cursor = CRIME_STATE_FIELD; cursor < CRIME_STATE_FIELD + 0x5a00; cursor += 0x2d) {
		if (*(int*) (cursor - 0xf) == entityId && *(int*) cursor == 1) {
			gm_GetLawEntry(*(unsigned char*) (cursor - 9), &buf);
			sum += buf.severity;
		}
	}
	return sum;
}
#undef cm_CrimeRecords

/* ADDRESS: GOLDDETL 0x004e1c00 */
/* ADDRESS: GOLDDE 0x004f3a30 */
int gs_ClearTargetStraftaten(int target, int max)
{
	int n;
	char* p;
	int flag[8];
	char* who[8];
	int m;
	int j;
	int k;
	int r;

	n = 0;
	p = gm_LookupEntityRecordById(target);
	m = 0;
	if (p != 0) {
		for (k = 0; k < 768 && m < 8; k++) {
			if ((((Obj*) gm_EntitySlotTable)[k].type == 6 || ((Obj*) gm_EntitySlotTable)[k].type == 7) &&
				((Obj*) gm_EntitySlotTable)[k].owner != target) {
				flag[m] = 0;
				who[m] = (char*) &((Obj*) gm_EntitySlotTable)[k];
				m++;
			}
		}
	}
	for (j = 0; j < 512 && n < max; j++) {
		if (cm_CrimeRecords[j].target_id == target && cm_CrimeRecords[j].state == 1) {
			for (k = 0; k < 2048; k++) {
				for (r = 0; r < m; r++) {
					if (((Pair_99f800*) cm_CrimeEvidenceLinks)[k].owner == *(int*) (who[r] + 4) &&
						((Pair_99f800*) cm_CrimeEvidenceLinks)[k].key == cm_CrimeRecords[j].id) {
						flag[r] = 1;
					}
				}
			}
			cm_SendRemoveStraftat(cm_CrimeRecords[j].id, 1);
			n++;
		}
	}
	for (r = 0; r < m; r++) {
		if (flag[r] != 0) {
			he_NotifyStraftatExpired(who[r], p);
		}
	}
	return n;
}

/* ADDRESS: GOLDDETL 0x004e1d10 */
/* ADDRESS: GOLDDE 0x004f3b40 */
int gs_ClearStraftatenByIds(int target, int count, int* ids)
{
	int n;
	int flag[8];
	char* who[8];
	char* p;
	int m;
	int i;
	int j;
	int k;
	int r;
	int id;
	int found;

	n = 0;
	p = gm_LookupEntityRecordById(target);
	m = 0;
	if (p != 0) {
		for (k = 0; k < 768 && m < 8; k++) {
			if ((((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[k].entity_type == 6 ||
				 ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[k].entity_type == 7) &&
				((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[k].entity_id != target) {
				flag[m] = 0;
				who[m] = (char*) ((Obj*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[k]);
				m++;
			}
		}
	}
	for (i = 0; i < count; i++) {
		id = ids[i];
		found = 0;
		for (j = 0; j < 512; j++) {
			if (((Order*) ((Rec2d_9a3800*) cm_CrimeRecords))[j].id == id) {
				found = 1;
				break;
			}
		}
		if (found) {
			for (k = 0; k < 2048; k++) {
				for (r = 0; r < m; r++) {
					if (((Pair_99f800*) cm_CrimeEvidenceLinks)[k].owner == *(int*) (who[r] + 4) &&
						((Pair_99f800*) cm_CrimeEvidenceLinks)[k].key == id) {
						flag[r] = 1;
					}
				}
			}
			cm_SendRemoveStraftat(id, 1);
			n++;
		}
	}
	for (r = 0; r < m; r++) {
		if (flag[r] != 0) {
			he_NotifyStraftatExpired(who[r], p);
		}
	}
	return n;
}

/* ADDRESS: GOLDTL 0x004f6040 */
/* ADDRESS: GOLDDETL 0x004e1e20 */
/* ADDRESS: GOLDDE 0x004f3c50 */
int gm_CollectFrequentCrimeTargets(int* ids, int* d, unsigned short k)
{
	int list[0x200];
	ENTITY_SLOT* e;

	int n;
	int m;
	int i;
	int j;
	int c;
	int v;
	int s;
	int t;

	n = 0;
	m = 0;
	for (i = 0; i < 0x20; i++) {
		ids[i] = -1;
		d[i] = 0;
	}
	memset(list, 0xff, 0x200 * 4);
	e = ((ENTITY_SLOT*) &((ENTITY_RECORD*) gm_EntitySlotTable)[k]);

	for (i = 0; i < 0x800; i++) {
		if (((Pair*) cm_CrimeEvidenceLinks)[i].owner == e->entity_id.s32) {
			s = FindStraftatIndexById(((Pair*) cm_CrimeEvidenceLinks)[i].key);
			if (s != -1 && ((Rec2d*) cm_CrimeRecords)[s].x25 == 1) {
				list[m] = ((Rec2d*) cm_CrimeRecords)[s].x16;
				m++;
			}
		}
	}
	for (i = 0; i < 0x200; i++) {
		v = list[i];
		if (v != -1) {
			c = 1;
			n++;
			list[i] = -1;
			for (j = i + 1; j < 0x200; j++) {
				if (list[j] == v) {
					c++;
					list[j] = -1;
				}
			}
			if (c > d[0x1f]) {
				d[0x1f] = c;
				ids[0x1f] = v;
			}
			for (j = 0x1f; j > 0; j--) {
				if (d[j] > d[j - 1]) {
					v = d[j];
					t = ids[j - 1];
					s = ids[j];
					ids[j] = t;
					t = d[j - 1];
					d[j] = t;
					ids[j - 1] = s;
					d[j - 1] = v;
				}
			}
		}
	}
	return n <= 0x20 ? n : 0x20;
}

/* ADDRESS: GOLDTL 0x004f61c0 */
/* ADDRESS: GOLDDETL 0x004e1fa0 */
/* ADDRESS: GOLD 0x004f3dd0 */
/* ADDRESS: GOLDDE 0x004f3dd0 */
int gm_CollectEntityCrimesByGroup(int* groupIds, int* flagCounts, int* totals, unsigned int entityIndex)
{
	Rec2d_9a3800* found[0x200];
	int k;
	int i;
	int n;
	int total;
	int cnt;
	int flagcnt;
	int group_id;
	int slot_id;
	int pos;
	int tmp;
	Rec2d_9a3800* other;
	Rec2d_9a3800* rec;
	unsigned char* p;
	int* entity;

	for (i = 0; i < 0x20; i++) {
		groupIds[i] = -1;
	}
	total = 0;
	for (i = 0; i < 0x20; i++) {
		flagCounts[i] = 0;
	}
	for (i = 0; i < 0x20; i++) {
		totals[i] = 0;
	}
	for (i = 0; i < 0x200; i++) {
		found[i] = 0;
	}
	entity = (int*) gm_EntitySlotTable + (entityIndex & 0xffff) * 0x87;
	slot_id = entity[1];
	n = 0;
	for (p = (unsigned char*) ((Pair_99f800*) cm_CrimeEvidenceLinks) + 4;
		 (int) p < (int) ((Pair_99f800*) cm_CrimeEvidenceLinks) + 0x4004;
		 p += 8) {
		if (*(int*) (p - 4) == slot_id) {
			pos = FindStraftatIndexById(*(int*) p);
			if (pos != -1 && ((Rec2d_9a3800*) cm_CrimeRecords)[pos].x25 > 0) {
				found[n] = &((Rec2d_9a3800*) cm_CrimeRecords)[pos];
				n++;
			}
		}
	}
	if (n > 0 && entity != 0) {
		for (k = 0; k < n; k++) {
			rec = found[k];
			flagcnt = 0;
			if (rec != 0) {
				group_id = rec->x16;
				total++;
				cnt = 1;
				if (rec->x25 == 1) {
					flagcnt = 1;
				}
				for (i = k + 1; i < 0x200; i++) {
					other = found[i];
					if (other != 0 && other->x16 == found[k]->x16) {
						cnt++;
						if (other->x25 == 1) {
							flagcnt++;
						}
						found[i] = 0;
					}
				}
				if (cnt > flagCounts[0x1f]) {
					found[k] = 0;
					flagCounts[0x1f] = flagcnt;
					totals[0x1f] = cnt;
					groupIds[0x1f] = group_id;
				}
				else {
					found[k] = 0;
				}
				for (i = 0x1f; i > 0; i--) {
					tmp = totals[i];
					if (tmp > totals[i - 1]) {
						pos = groupIds[i];
						flagcnt = flagCounts[i];
						groupIds[i] = groupIds[i - 1];
						totals[i] = totals[i - 1];
						flagCounts[i] = flagCounts[i - 1];
						groupIds[i - 1] = pos;
						totals[i - 1] = tmp;
						flagCounts[i - 1] = flagcnt;
					}
				}
			}
		}
	}
	if (total > 0x20) {
		return 0x20;
	}
	return total;
}

/* ADDRESS: GOLDDETL 0x004e21b0 */
/* ADDRESS: GOLDDE 0x004f3fe0 */
int gs_CollectEvidenceIndicesForTarget(int targetId, int* outIndices, unsigned short holderSlot)
{
	ENTITY_SLOT* holder;
	int count;
	int i;
	int idx;

	count = 0;
	if (gm_LookupEntityRecordById(targetId) == 0) {
		return 0;
	}
	holder = ((ENTITY_SLOT*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[holderSlot]);
	if (holder == 0) {
		return 0;
	}
	memset(outIndices, 0xff, 0x20 * 4);
	for (i = 0; i < 0x800; i++) {
		if (((Pair_gs_CollectEvidenceIndicesForTarget*) ((Pair_99f800*) cm_CrimeEvidenceLinks))[i].a ==
			holder->entity_id.s32) {
			idx = FindStraftatIndexById(
				((Pair_gs_CollectEvidenceIndicesForTarget*) ((Pair_99f800*) cm_CrimeEvidenceLinks))[i].b
			);
			if (idx != -1 && ((Rec2d_9a3800*) cm_CrimeRecords)[idx].x16 == targetId) {
				outIndices[count] = idx;
				count++;
				if (count > 0x20) {
					break;
				}
			}
		}
	}
	return count;
}

/* ADDRESS: GOLDDETL 0x004e2250 */
/* ADDRESS: GOLDDE 0x004f4080 */
int gs_CollectEvidenceForTarget(int targetId, int* outIds, unsigned short holderSlot)
{
	ENTITY_SLOT* holder;
	int count;
	int i;
	int idx;

	count = 0;
	if (gm_LookupEntityRecordById(targetId) == 0) {
		return 0;
	}
	holder = ((ENTITY_SLOT*) &((ENTITY_RECORD*) gm_EntitySlotTable)[holderSlot]);
	if (holder == 0) {
		return 0;
	}
	memset(outIds, 0xff, 0x20 * 4);
	for (i = 0; i < 0x800; i++) {
		if (((Pair_gs_CollectEvidenceForTarget*) ((Pair_99f800*) cm_CrimeEvidenceLinks))[i].a ==
			holder->entity_id.s32) {
			idx = FindStraftatIndexById(
				((Pair_gs_CollectEvidenceForTarget*) ((Pair_99f800*) cm_CrimeEvidenceLinks))[i].b
			);
			if (idx != -1 && ((Rec2d_9a3800*) cm_CrimeRecords)[idx].x16 == targetId) {
				outIds[count] = ((Rec2d_9a3800*) cm_CrimeRecords)[idx].id;
				count++;
				if (count > 0x20) {
					break;
				}
			}
		}
	}
	return count;
}

/* ADDRESS: GOLDDETL 0x004e2300 */
/* ADDRESS: GOLDDE 0x004f4130 */
int CountMatchingStraftatEntries(int entity_id, int player_slot)
{
	int count;
	int* base;
	int key;
	int* row;
	int r;

	count = 0;
	if (gm_LookupEntityRecordById(entity_id) == 0) {
		return 0;
	}
	base = (int*) (gm_EntitySlotTable + (player_slot & 0xffff) * 540);
	if (base == 0) {
		return 0;
	}
	key = base[1];
	row = (int*) ((char*) cm_CrimeEvidenceLinks + 4);
	do {
		if (*(row - 1) == key) {
			r = FindStraftatIndexById(*row);
			if (r != -1 && *(int*) ((char*) cm_CrimeRecords + 0x16 + r * 0x2d) == entity_id) {
				count++;
				if (count > 0x20) {
					break;
				}
			}
		}
		row += 2;
	} while ((int) row < (int) ((char*) cm_CrimeEvidenceLinks + 0x4004));
	return count;
}

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define cm_CrimeEvidenceLinks (*(Pair_99f800(*)[0x800]) cm_CrimeEvidenceLinks)
#endif
#if defined(REBREW_GOLD)
#define cm_CrimeRecords (*(unsigned char (*)[1]) cm_CrimeRecords)
#endif
#if defined(REBREW_GOLD)
#define gm_LookupEntityRecordById ((unsigned char* (*)(int) ) gm_LookupEntityRecordById)
#endif
#if !defined(REBREW_GOLD)
#define cm_CrimeEvidenceLinks (*(Pair_99f800(*)[0x800]) cm_CrimeEvidenceLinks)
#endif
#if !defined(REBREW_GOLD)
#define gm_LookupEntityRecordById ((unsigned char* (*)(int) ) gm_LookupEntityRecordById)
#endif
/* ADDRESS: GOLD 0x004f41b0 */
/* ADDRESS: GOLDDE 0x004f41b0 */
unsigned short* gm_FindMostWantedCrimeTarget(void* actor, int cap, int* out, int* out_count)
{
	ENTITY_SLOT_gm_FindMostWantedCrimeTarget* a1 = (ENTITY_SLOT_gm_FindMostWantedCrimeTarget*) actor;
	unsigned char* groups[0x300];
	int counts[0x300];
	unsigned char* list[0x200];
	unsigned char* best;
	int group_count;
	int n_saved;
	int best_count;
	int n;
	int group_limit;
	int off;
	int i;
	int k;
	int j;
	unsigned char* ent;
	unsigned char* rec;
	*out_count = 0;
	for (i = 0; i < 0x300; i++) {
		groups[i] = 0;
	}
	for (i = 0; i < 0x300; i++) {
		counts[i] = 0;
	}
	best = 0;
	best_count = 0;
	group_count = 0;
	n = 0;
	group_limit = 1;
	for (off = 0; off < 0x5a00; off += 0x2d) {
		if (*(unsigned int*) ((char*) cm_CrimeRecords + off + 0x25) <= 0) {
			goto next;
		}
		if (*(int*) ((char*) cm_CrimeRecords + off + 0x16) == a1->entity_id.s32) {
			goto next;
		}
		ent = gm_LookupEntityRecordById(*(int*) ((char*) cm_CrimeRecords + off + 0x16));
		if (ent == 0) {
			goto next;
		}
		k = a1->entity_id.s32;
		rec = (unsigned char*) cm_CrimeEvidenceLinks + 4;
		do {
			if (*(int*) (rec - 4) == k && *(int*) rec == *(int*) ((char*) cm_CrimeRecords + off)) {
				goto next;
			}
			rec += 8;
		} while ((int) rec < (int) ((unsigned char*) cm_CrimeEvidenceLinks + sizeof(cm_CrimeEvidenceLinks) + 4));
		list[n++] = (unsigned char*) ((char*) cm_CrimeRecords + off);
		for (k = 0; k < group_limit; k++) {
			if (k >= 0x300) {
				break;
			}
			if (groups[k] == 0) {
				groups[k] = ent;
				counts[k]++;
				group_count = group_limit;
				group_limit++;
				break;
			}
			if (*(int*) (groups[k] + 4) == ((ENTITY_SLOT_gm_FindMostWantedCrimeTarget*) ent)->entity_id.s32) {
				counts[k]++;
				break;
			}
		}
	next:;
	}
	if (n != 0) {
		n_saved = n;
		if (group_count != 0) {
			for (i = 0; i < group_count; i++) {
				if (counts[i] > best_count) {
					best_count = counts[i];
					best = groups[i];
				}
			}
			k = 0;
			for (j = 0; j < n_saved; j++) {
				if (k >= cap) {
					break;
				}
				rec = list[j];
				if (*(int*) (rec + 0x16) == *(int*) (best + 4)) {
					out[k] = *(int*) rec;
					k++;
				}
			}
			*out_count = k;
			return (unsigned short*) best;
		}
	}
	return 0;
}
#if !defined(REBREW_GOLD)
#undef gm_LookupEntityRecordById
#endif
#if !defined(REBREW_GOLD)
#undef cm_CrimeEvidenceLinks
#endif
#if defined(REBREW_GOLD)
#undef gm_LookupEntityRecordById
#endif
#if defined(REBREW_GOLD)
#undef cm_CrimeRecords
#endif
#if defined(REBREW_GOLD)
#undef cm_CrimeEvidenceLinks
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define cm_CrimeEvidenceLinks (*(Pair_99f800(*)[0x800]) cm_CrimeEvidenceLinks)
#endif
#if defined(REBREW_GOLD)
#define cm_CrimeRecords (*(unsigned char (*)[1]) cm_CrimeRecords)
#endif
#if defined(REBREW_GOLD)
#define gm_LookupEntityRecordById ((unsigned char* (*)(int) ) gm_LookupEntityRecordById)
#endif
#if !defined(REBREW_GOLD)
#define cm_CrimeEvidenceLinks (*(Pair_99f800(*)[0x800]) cm_CrimeEvidenceLinks)
#endif
#if !defined(REBREW_GOLD)
#define gm_LookupEntityRecordById ((unsigned char* (*)(int) ) gm_LookupEntityRecordById)
#endif
/* ADDRESS: GOLDTL 0x004f65a0 */
/* ADDRESS: GOLDDETL 0x004e2380 */
void* gm_FindMostWantedCrimeTarget(ENTITY_SLOT_gm_FindMostWantedCrimeTarget* a1, int cap, int* out, int* out_count)
{
	unsigned char* groups[0x300];
	int counts[0x300];
	unsigned char* list[0x200];
	unsigned char* best;
	int group_count;
	int n_saved;
	int best_count;
	int n;
	int group_limit;
	int off;
	int i;
	int k;
	int j;
	unsigned char* ent;
	unsigned char* rec;
	*out_count = 0;
	for (i = 0; i < 0x300; i++) {
		groups[i] = 0;
	}
	for (i = 0; i < 0x300; i++) {
		counts[i] = 0;
	}
	best = 0;
	best_count = 0;
	group_count = 0;
	n = 0;
	group_limit = 1;
	for (off = 0; off < 0x5a00; off += 0x2d) {
		if (((STRAFTAT_RECORD*) ((char*) cm_CrimeRecords + off))->state <= 0) {
			goto next;
		}
		if (((STRAFTAT_RECORD*) ((char*) cm_CrimeRecords + off))->target_id == a1->entity_id.s32) {
			goto next;
		}
		ent = gm_LookupEntityRecordById(((STRAFTAT_RECORD*) ((char*) cm_CrimeRecords + off))->target_id);
		if (ent == 0) {
			goto next;
		}
		k = a1->entity_id.s32;
		rec = (unsigned char*) cm_CrimeEvidenceLinks + 4;
		do {
			if (*(int*) (rec - 4) == k && *(int*) rec == ((STRAFTAT_RECORD*) ((char*) cm_CrimeRecords + off))->id) {
				goto next;
			}
			rec += 8;
		} while ((int) rec < EVIDENCE_END);
		list[n++] = (unsigned char*) ((char*) cm_CrimeRecords + off);
		for (k = 0; k < group_limit; k++) {
			if (k >= 0x300) {
				break;
			}
			if (groups[k] == 0) {
				groups[k] = ent;
				counts[k]++;
				group_count = group_limit;
				group_limit++;
				break;
			}
			if (*(int*) (groups[k] + 4) == ((ENTITY_SLOT_gm_FindMostWantedCrimeTarget*) ent)->entity_id.s32) {
				counts[k]++;
				break;
			}
		}
	next:;
	}
	if (n != 0) {
		n_saved = n;
		if (group_count != 0) {
			for (i = 0; i < group_count; i++) {
				if (counts[i] > best_count) {
					best_count = counts[i];
					best = groups[i];
				}
			}
			k = 0;
			for (j = 0; j < n_saved; j++) {
				if (k >= cap) {
					break;
				}
				rec = list[j];
				if (*(int*) (rec + 0x16) == *(int*) (best + 4)) {
					out[k] = *(int*) rec;
					k++;
				}
			}
			*out_count = k;
			return best;
		}
	}
	return 0;
}
#if !defined(REBREW_GOLD)
#undef gm_LookupEntityRecordById
#endif
#if !defined(REBREW_GOLD)
#undef cm_CrimeEvidenceLinks
#endif
#if defined(REBREW_GOLD)
#undef gm_LookupEntityRecordById
#endif
#if defined(REBREW_GOLD)
#undef cm_CrimeRecords
#endif
#if defined(REBREW_GOLD)
#undef cm_CrimeEvidenceLinks
#endif

#endif
/* ADDRESS: GOLD 0x004f4350 */
/* ADDRESS: GOLDTL 0x004f6740 */
/* ADDRESS: GOLDDETL 0x004e2520 */
/* ADDRESS: GOLDDE 0x004f4350 */
void cm_InitCrimeRecords(void)
{
	int i;

	cm_LastCrimeId = 0;
	for (i = 0; i < 512; i++) {
		cm_CrimeRecords[i].target_id = -1;
		cm_CrimeRecords[i].owner_id = -1;
		cm_CrimeRecords[i].id = -1;
		cm_CrimeRecords[i].state = 0;
	}
	for (i = 0; i < 0x800; i++) {
		cm_CrimeEvidenceLinks[i].owner = -1;
		cm_CrimeEvidenceLinks[i].key = -1;
	}
}

/* SIZE 0x2d */
/* ADDRESS: GOLDDETL 0x004e2560 */
/* ADDRESS: GOLDDE 0x004f4390 */
void d2_SortCrimeRecordsByKind(int n, Rec2d_d2_SortCrimeRecordsByKind* arr)
{
	Rec2d_d2_SortCrimeRecordsByKind tmp;
	int i;
	int j;

	for (i = 0; i < n - 1; i++) {
		for (j = i + 1; j < n; j++) {
			if (arr[i].x1c > arr[j].x1c) {
				tmp = arr[i];
				arr[i] = arr[j];
				arr[j] = tmp;
			}
		}
	}
}

/* ADDRESS: GOLD 0x004f4420 */
/* ADDRESS: GOLDTL 0x004f6810 */
/* ADDRESS: GOLDDETL 0x004e25f0 */
/* ADDRESS: GOLDDE 0x004f4420 */
int gm_ValidateProzessCharge(char* a1, unsigned int kind)
{
	int result;

	result = 0;
	if (a1 == 0) {
		return -1;
	}
	if (kind >= 10) {
		return -3;
	}
	if (kind == 5) {
		if (a1[0x166] == 0) {
			result = -4;
		}
	}
	else if (kind == 7) {
		if (a1[0xd] == 0) {
			result = -4;
		}
	}
	return result;
}

#if !defined(REBREW_GOLD)
#define gm_GameTimeHour (*(int*) &gm_GameTimeHour)
#endif
/* ADDRESS: GOLDTL 0x004f6850 */
/* ADDRESS: GOLDDETL 0x004e2630 */
/* ADDRESS: GOLDDE 0x004f4460 */
void cut_ExecuteProzessPunishment(ENTITY_SLOT* entity, int action)
{
	char level;
	int n;
	char msg[0xf8];
	char b9[0x144];
	int id;
	char* p;
	char* pkt;
	int* list;

	n = gm_CalcPersonWealth(entity->entity_index.u16);

	switch (action) {
	case 0:
		msg[4] = 0x5c;
		msg[0x36] = 1;
		((HE_MESSAGE_HEADER*) msg)->game_time = gm_GameTime.a;
		((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = gm_GameTimeHour;
		((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
		((HE_MESSAGE_HEADER*) msg)->game_time_tail.u16 = gm_GameTimeTailWord;
		gm_AddTime((GAME_TIMESTAMP*) (msg + 0x28), 1, 0, 0);
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = entity->entity_id.s32;
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
		*(int*) (msg + 0x58) = 3;
		*(int*) (msg + 0x5c) = 1;
		cm_SendCopyEntityData(msg);
		return;
	case 1:
		msg[4] = 0x5b;
		msg[0x36] = 1;
		((HE_MESSAGE_HEADER*) msg)->game_time = gm_GameTime.a;
		((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = gm_GameTimeHour;
		((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
		((HE_MESSAGE_HEADER*) msg)->game_time_tail.u16 = gm_GameTimeTailWord;
		gm_AddTime((GAME_TIMESTAMP*) (msg + 0x28), 1, 0, 0);
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = entity->entity_id.s32;
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
		*(int*) (msg + 0x58) = ((float) n * 0.03f);
		*(int*) (msg + 0x5c) = 1;
		cm_SendCopyEntityData(msg);
		return;
	case 2:
		msg[4] = 0x5c;
		msg[0x36] = 1;
		((HE_MESSAGE_HEADER*) msg)->game_time = gm_GameTime.a;
		((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = gm_GameTimeHour;
		((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
		((HE_MESSAGE_HEADER*) msg)->game_time_tail.u16 = gm_GameTimeTailWord;
		gm_AddTime((GAME_TIMESTAMP*) (msg + 0x28), 1, 0, 0);
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = entity->entity_id.s32;
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
		*(int*) (msg + 0x58) = 3;
		*(int*) (msg + 0x5c) = 3;
		cm_SendCopyEntityData(msg);
		return;
	case 3:
		msg[4] = 0x5b;
		msg[0x36] = 1;
		((HE_MESSAGE_HEADER*) msg)->game_time = gm_GameTime.a;
		((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = gm_GameTimeHour;
		((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
		((HE_MESSAGE_HEADER*) msg)->game_time_tail.u16 = gm_GameTimeTailWord;
		gm_AddTime((GAME_TIMESTAMP*) (msg + 0x28), 1, 0, 0);
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = entity->entity_id.s32;
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
		*(int*) (msg + 0x58) = ((float) n * 0.03f);
		*(int*) (msg + 0x5c) = 4;
		cm_SendCopyEntityData(msg);
		return;
	case 4:
		cm_SendBlockCharacter(entity->entity_id.s32, 1, 0);
		return;
	case 5:
		amt_SendOfficeCommand(((char*) entity)[0x166], 0, 0, 4, 0xff);
		return;
	case 6:
		cm_SendBlockCharacter(entity->entity_id.s32, 2, 0);
		return;
	case 7:
		level = (((unsigned char*) entity)[0xd] > 2 ? 2 : 1);
		cm_BeginPacketFieldDelta(entity, entity->entity_id.s32);
		cm_AppendPacketFieldDelta(1, 1, 0xd, &level);
		cm_RequestChangeAttribute();
		return;
	case 8:
		cm_SendBlockCharacter(entity->entity_id.s32, 3, 0);
		return;
	case 9:
		cm_SendBlockCharacter(entity->entity_id.s32, 0xff, 1);
		pkt = b9 + 0x18;
		list = (int*) (pkt + 0x34);
		id = entity->entity_id.s32;
		list[0] = id;
		list[1] = *(int*) (gm_RichterKatholisch + 4);
		list[2] = *(int*) (gm_RichterEvangelisch + 4);
		n = 3;
		for (p = (char*) &gm_SlotTableKindView; n < 0x10 && (int) p < (int) &g_85a0a2; p += 0x21c) {
			if (id != *(int*) (p + 2) && (p[0] == 6 || p[0] == 7 || p[0] == 5)) {
				list[n] = *(int*) (p + 2);
				n++;
			}
		}
		pkt[0x30] = n;
		*(int*) (pkt + 0x0c) = *(int*) (gm_EntityIdField + (unsigned int) gm_LocalPlayerSlot * 0x21c);
		*(int*) (pkt + 0x14) = -1;
		*(int*) (pkt + 0x18) = gm_GameTime.a;
		*(int*) (pkt + 0x1c) = gm_GameTimeHour;
		*(int*) (pkt + 0x20) = gm_GameTimeSliceDword;
		*(unsigned short*) (pkt + 0x24) = gm_GameTimeTailWord;
		gm_AddTime((GAME_TIMESTAMP*) (pkt + 0x18), 0x18, 0, 0);
		/* packed packet fields: 2-byte hour override, then 4 zeroed bytes */
		*(unsigned short*) (pkt + 0x1c) = 10;
		*(int*) (pkt + 0x1e) = 0;
		pkt[0x08] = 5;
		pkt[0x7c] = gm_RandomMod(5);
		pkt[0x7d] = 0;
		pkt[0x26] = 0x22;
		if (((char*) entity)[2] == 6 || ((char*) entity)[2] == 7) {
			pkt[0x26] = 0xa2;
		}
		cm_EnqueueStagedPacket(pkt);
		if (srv_GetEntityOfficeSlot((unsigned char*) entity, b9 + 0x12c, b9) == 0) {
			return;
		}
		amt_SendOfficeCommand(*(int*) b9, 0, 0, 3, 0xff);
		return;
	default:
		return;
	}
}
#if !defined(REBREW_GOLD)
#undef gm_GameTimeHour
#endif

/* ADDRESS: GOLDDETL 0x004e2ac0 */
/* ADDRESS: GOLDDE 0x004f48f0 */
void cut_FormatProzessPunishment(ENTITY_SLOT* entity, int mode, void* output)
{
	int v;
	int n;

	v = gm_CalcPersonWealth(entity->entity_index.u16);
	n = ((float) v * 0.03f);
	switch (mode) {
	case 1:
		io_FormatTextBuffer(output, 0x1538, n);
		break;
	case 3:
		io_FormatTextBuffer(output, 0x153e, 4, n);
		break;
	default:
		io_FormatTextBuffer(output, mode * 3 + 0x1535);
		break;
	}
}

#pragma optimize("y", off)
/* Erhoeht den Diebstahls-Zaehler eines Objekts und schickt je nach
 * Objektart ein Aendern-Paket 0x69 oder die Quickjump-Meldung. */
/* ADDRESS: GOLDTL 0x004f6d60 */
/* ADDRESS: GOLDDETL 0x004e2b40 */
/* ADDRESS: GOLDDE 0x004f4970 */
void gm_AdvanceTitle(unsigned int entityIndex)
{
	char text[0x200];
	char msg[0xf8];
	ENTITY_SLOT* slot;
	char* other;
	BUILDING_RECORD* found;
	OBJECT_INSTANCE* alloc;
	int count;
	int v;
	int limit;

	slot = (ENTITY_SLOT*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entityIndex & 0xffff];
	if (slot->entity_index.u16 == 0xffff) {
		return;
	}
	if (slot->entity_state.u8 >= 0xa) {
		return;
	}
	if (slot->health.c == 0) {
		return;
	}
	if (slot->entity_state.u8 == 0) {
		return;
	}
	v = ((int (*)(int)) gm_CalcPersonWealth)(entityIndex);
	count = slot->is_active.u8;
	limit = count + 1;
	if (limit > 0xa) {
		limit = 0xa;
	}
	if (v > *(int*) ((char*) &gm_TitleWealthThresholds + limit * 4) && count == 1) {
		found = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 5, 0xf);
		if (found == 0) {
			return;
		}
		alloc = (OBJECT_INSTANCE*) gm_QueryEntities(found->object_list_head.u32, 2, 6, 0, 0x110);
		if (alloc == 0) {
			return;
		}
		cm_RequestChangeBits(slot->entity_id.s32, 0x1c8, 4, 0x4000, 0);
		if (slot->entity_state.c == 6 || slot->entity_state.c == 7) {
			io_FormatTextBuffer(text, (char*) 0x161d, slot->entity_index.u16);
			he_MessageBoxQuickjump(
				slot->entity_id.s32,
				-1,
				text,
				0,
				0x5fd,
				found->entity_id.s32,
				alloc->entity_id.s32,
				0,
				"_NACHRICHTEN_HS_25"
			);
		}
		return;
	}
	if (v > *(int*) ((char*) &gm_TitleWealthThresholds + limit * 4) && count < 9) {
		*((unsigned char*) &entityIndex + 3) = count + 1;
		if (slot->entity_state.c != 6 && slot->entity_state.c != 7) {
			cm_BeginPacketFieldDelta((char*) slot, slot->entity_id.s32);
			((void (*)(unsigned char, unsigned char, short, void*))
				 cm_AppendPacketFieldDelta)(1, 1, 0xd, ((unsigned char*) &entityIndex + 3));
			cm_RequestChangeAttribute();
		}
		else {
			{
				char* fill_dst;
				int fill_count;
				fill_dst = msg;
				fill_count = 0xf8;
#ifdef NOASM
				{
					char* fill_dst_ = (char*) (fill_dst);
					int fill_len_ = (int) (fill_count);

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
				 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
				 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because
				 * the original likely used an inline asm fill macro, and no MSVC 6 memset spelling
				 * emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
                mov edi, fill_dst      ; edi = destination
                mov ebx, fill_count    ; ebx = byte count
                xor eax, eax           ; fill value 0
                lea ecx, [edi+edi*2]   ; ecx = 3 * destination
                and ecx, 3             ; low 2 bits: bytes up to the next 4-byte boundary
                sub ebx, ecx           ; bytes left after the head
                jle short L_fill_tail0 ; too short for the aligned path: do it all bytewise
                rep stosb              ; fill one byte at a time
                mov ecx, ebx           ; ecx = bytes after the head
                and ebx, 3             ; ebx = tail bytes
                shr ecx, 2             ; ecx = whole dwords
                rep stosd              ; fill four bytes at a time
            L_fill_tail0:
                add ecx, ebx           ; ecx = remaining bytes
                rep stosb              ; fill one byte at a time
				}
				/* clang-format on */
#endif
			}
			((HE_MESSAGE_HEADER*) msg)->f_4.u8 = 0x69;
			((HE_MESSAGE_HEADER*) msg)->f_8.s32 = slot->entity_id.s32;
			((HE_MESSAGE_HEADER*) msg)->game_time = gm_GameTime.a;
			((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = gm_GameTime.b;
			((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTime.c;
			((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTime.d;
			((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
			((HE_MESSAGE_HEADER*) msg)->f_36.u8 = 9;
			((HE_MESSAGE_HEADER*) msg)->game_time_hour.s16 = 7;
			*(int*) (msg + 0x2e) = 0;
			msg[0x58] = *((unsigned char*) &entityIndex + 3);
			*(int*) (msg + 0x5c) = slot->entity_id.s32;
			cm_SendCopyEntityData(msg);
		}
		if (slot->entity_state.c != 5 && slot->entity_state.c != 6 && slot->entity_state.c != 7) {
			return;
		}
		other = (char*) &gm_SlotTableKindView;
		v = 0;
		do {
			if (v >= gm_PlayerCount) {
				return;
			}
			if ((*other == 6 || *other == 7) && other - 2 != ((char*) slot)) {
				{
					char* fill_dst;
					int fill_count;
					fill_dst = msg;
					fill_count = 0xf8;
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (fill_dst);
						int fill_len_ = (int) (fill_count);

						while (fill_len_-- > 0) {
							*fill_dst_++ = 0;
						}
					}
#else
					/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte
					 * of eax), bytewise up to a 4-byte boundary, then dwords, then the tail.
					 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees
					 * used. Asm because the original likely used an inline asm fill macro, and no
					 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
                mov edi, fill_dst      ; edi = destination
                mov ebx, fill_count    ; ebx = byte count
                xor eax, eax           ; fill value 0
                lea ecx, [edi+edi*2]   ; ecx = 3 * destination
                and ecx, 3             ; low 2 bits: bytes up to the next 4-byte boundary
                sub ebx, ecx           ; bytes left after the head
                jle short L_fill_tail1 ; too short for the aligned path: do it all bytewise
                rep stosb              ; fill one byte at a time
                mov ecx, ebx           ; ecx = bytes after the head
                and ebx, 3             ; ebx = tail bytes
                shr ecx, 2             ; ecx = whole dwords
                rep stosd              ; fill four bytes at a time
            L_fill_tail1:
                add ecx, ebx           ; ecx = remaining bytes
                rep stosb              ; fill one byte at a time
					}
					/* clang-format on */
#endif
				}
				((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (other + 2);
				((HE_MESSAGE_HEADER*) msg)->game_time = gm_GameTime.a;
				((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = gm_GameTime.b;
				((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTime.c;
				((HE_MESSAGE_HEADER*) msg)->f_4.u8 = 0x69;
				((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
				((HE_MESSAGE_HEADER*) msg)->f_36.u8 = 9;
				((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTime.d;
				((HE_MESSAGE_HEADER*) msg)->game_time_hour.s16 = 7;
				*(int*) (msg + 0x2e) = 0;
				if (slot->entity_state.c == 5) {
					gm_AddTime(
						msg + 0x28,
						((unsigned short (*)(int)) gm_RandomMod)(4),
						((unsigned short (*)(int)) gm_RandomMod)(8) * 7,
						0
					);
				}
				msg[0x58] = *((unsigned char*) &entityIndex + 3);
				*(int*) (msg + 0x5c) = slot->entity_id.s32;
				cm_SendCopyEntityData(msg);
				v++;
			}
			other += sizeof(ENTITY_RECORD);
		} while ((int) other < (int) &g_85a0a2);
	}
}
#pragma optimize("", on)

/* ADDRESS: GOLDDETL 0x004e2ee0 */
/* ADDRESS: GOLDDE 0x004f4d10 */
void gm_UpdateAllTitles(void)
{
	int i;
	for (i = 0; i < 0x300; i++) {
		gm_AdvanceTitle(i);
	}
}

#define cm_CrimeRecords (*(Rec2d_9a3800(*)[512]) cm_CrimeRecords)
/* ADDRESS: GOLD 0x004f4d30 */
/* ADDRESS: GOLDTL 0x004f7120 */
/* ADDRESS: GOLDDETL 0x004e2f00 */
/* ADDRESS: GOLDDE 0x004f4d30 */
int gm_GetStraftatEvidenceOffer(int id, short* referenceId, int* a2, short* outEntityId, int* outCode)
{
	int _sr_ret;
	GM_LAW_ENTRY rec;
	int idx;
	ENTITY_SLOT* o;
	int sum;
	int extra;
	float f;

	if (id != -1) {
		idx = FindStraftatIndexById(id);
		if (idx != -1) {
			if (gm_GetLawEntry(*(unsigned char*) (EVIDENCE_KIND_FIELD + idx * 0x2d), &rec) != 0) {
				sum = rec.severity;
				if (sum != 0) {
					o = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) (EVIDENCE_ENTITY_FIELD + idx * 0x2d));
					if (o != 0) {
						*outEntityId = o->entity_index.s16;
						extra = amt_GetEffectiveRoleLevel(o->entity_index.u16, 1);
						f = gm_CalcEntityFavor(o->entity_index.u16, *(unsigned short*) referenceId, 1);
						*a2 = ((f * 0.005f + 0.5f) * (extra + sum) * 1600.0f);
						*outCode = rec.id;
						{
							_sr_ret = (1);
							goto _sr_done;
						}
					}
				}
			}
		}
	}
	{
		_sr_ret = (0);
		goto _sr_done;
	}
_sr_done:
	return _sr_ret;
}
#undef cm_CrimeRecords
