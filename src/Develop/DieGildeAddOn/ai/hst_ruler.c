/* clang-format off */
#include "Develop/DieGildeAddOn/game/bard_event.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/hst_historical_entry.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <stdlib.h>
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include <string.h>
#include <windows.h>
#include "Develop/Units/vfs/vfs.h"
#include "Develop/DieGildeAddOn/game/game_matrices.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/aemter.h"
/* clang-format on */

#define MAXV(a, b) ((a) < (b) ? (b) : (a))
#define MINV(a, b) ((b) < (a) ? (b) : (a))
#define HISTORICAL_MAGIC 0x68466153
#define VA_664E10 ((int) gm_SpecialOfficeIds)
#define VA_7728D0 ((int) &amt_SelectedSpecialOfficeIdx)

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
#define SPECIAL_OFFICE_HOLDER ((int) &amt_SelectedSpecialOfficeIdx)
#define SPECIAL_OFFICE_IDS ((int) gm_SpecialOfficeIds)
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define SPECIAL_OFFICE_HOLDER VA_7728D0
#define SPECIAL_OFFICE_IDS VA_664E10
#endif

#if !defined(REBREW_GOLD)
/* 0x006f0720 */
#define SPECIAL_OFFICE_INDEX ((int) &amt_SelectedSpecialOfficeIdx)
#endif
#define ADDR_664E18 ((int) gm_SpecialOfficeIds + 0x8)
#define ADDR_664E0C ((int) gm_SpecialOfficeIds - 0x4)
#define ADDR_664E24 ((int) gm_OfficeCandidateIncludeMasks + 0x8)

#if defined(REBREW_GOLD)
#define OFFICE_TIME gm_CurrentYear
#endif
#define OFFICE_ENTITY_BASE ((int) gm_EntitySlotTable)

#if !defined(REBREW_GOLD)
#define OFFICE_TIME gm_GameTime.a
#endif

#if defined(REBREW_GOLD)
#define gm_GameTimeHour g_770ae4
#define gm_GameTimeSliceDword g_770ae8
#define gm_GameTimeTailWord g_770aec
#endif

typedef struct HMT_HIST_REC {
	int id;
	int begin;
	int end;
	char nname[16];
	char vname[16];
} HMT_HIST_REC;

/* SIZE 0x2c */
typedef struct HMT_HIST_PAIR {
	int n0;
	int n1;
	HMT_HIST_REC* r0;
	HMT_HIST_REC* r1;
} HMT_HIST_PAIR;

struct rec_4ac9c0 {
	int id;
	int begin;
	int end;
	char nname[16];
	char vname[16];
};

/* SIZE 0x2c */
struct hist_4ac9c0 {
	int n0;
	int n1;
	struct rec_4ac9c0* r0;
	struct rec_4ac9c0* r1;
};

/* SIZE 0x2c */
typedef struct Rec {
	int id;
	int begin;
	int end;
	char nname[0x10];
	char vname[0x10];
} Rec;

/* SIZE 0x10 */
typedef struct Table {
	int n_first;
	int n_second;
	Rec* first;
	Rec* second;
} Table;

struct HISTORICAL_OFFICE_SLOT {
	int kind;
	int id;
	int pad[4];
};

typedef struct OfficeCandidateHit {
	ENTITY_RECORD* p;
	float f;
} OfficeCandidateHit;

typedef struct Hit4ad6a0 {
	char* p;
	float f;
} Hit4ad6a0;

/* Message record handed to the guild request buffer (0xf8 bytes); only the fields written below are evidenced. */
typedef struct Msg4ad6a0 {
	char pad0[4];
	unsigned char type; /* +0x04 */
	char pad5[3];
	int id;                 /* +0x08 */
	int unk_c;              /* +0x0c */
	double unk_10;          /* +0x10 */
	int unk_18;             /* +0x18 */
	int unk_1c;             /* +0x1c */
	int unk_20;             /* +0x20 */
	int unk_24;             /* +0x24 */
	pos14_7f4c00 timestamp; /* +0x28 */
	unsigned char flag;     /* +0x36 */
	char pad37[0x31];       /* +0x37 */
	int unk_68;             /* +0x68 */
	int unk_6c;             /* +0x6c */
	char pad70[0x88];       /* +0x70 */
} Msg4ad6a0;

/* SIZE 0x1d0 */
typedef struct {
	unsigned short id;
	unsigned char state;
	char pad3;
	int handle;
	char pad8[2];
	unsigned short owner;
	unsigned char bc;
	unsigned char bd;
	char pade[2];
	float f10;
	float f14;
	float f18;
	float f1c;
	float f20;
	char pad24[0x0c];
	char name[0x10];
	char title[0x10];
	unsigned short w50;
	char pad52[6];
	unsigned char b58;
	char pad59[3];
	int f5c[8];
	int f7c;
	unsigned char b80[5];
	char pad85[0x16c - 0x85];
	int f16c;
	int f170;
	char pad174[0x18c - 0x174];
	int f18c;
	char pad190[0x1cc - 0x190];
	int flags;
} RULER_ENTITY;

/* gm_PickRandomGedicht: repeat gm_RandomMod(0x33) until its low 16 bits differ from prev_id. */
int gm_RandomMod(int);
int gm_AccumulateTyped2(unsigned short* e);
void cm_RequestMoveCredits(int, int, unsigned char, int);
void cm_RequestChangeBits(int, int, int, int, int);
void cm_AppendPacketFieldValue(int, int, short, char*);
void cm_RequestChangeAttribute(void);
void cm_RequestCopyEntityData(int, int, int, int);
extern char str_empty[];
extern HST_HISTORICAL_ENTRY* hst_HistoricalOfficeEntries;
extern HST_HISTORICAL_ENTRY* hst_HistoricalRulerEntries;
unsigned int vfs_ReadData(char* buf, int size, int count, char* stream);
int amt_FindOfficeSlotByType(int, void*);
unsigned short* gm_LookupEntityRecordById(int);
void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, char*);
char* gm_LookupHistoricalEntry(int, int*);
void cm_RequestAllocSpieler(int, int, int, char*, int, int, int, int);
void cm_RequestSysMessage(char, char*);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
float amt_GetOfficeAffinityScore(unsigned char*, int);
extern unsigned char g_entity_base[];

#if defined(REBREW_GOLD)
extern int g_6f0720;
extern int g_770ae0;
extern int g_770ae4;
extern int g_770ae8;
extern short g_770aec;
#endif
void cm_SendCopyEntityData(char* msg);

#if defined(REBREW_GOLD)
extern unsigned char g_770b80[];
#endif
int __ftol(void);
int gm_GetRangeStatId(int, int);
void cm_StepCommandQueue(void);
float gm_RandomFloat01(void);
char* cm_GetCommandResult(int);
void cm_AppendPacketFieldDelta(int, int, int, int*);
void gm_AddObjekt(int parent_entity_id, int object_type, int amount);
int gm_GetBardEventEntry(int a);
int hmt_WriteHistoricalDfn(struct hist_4ac9c0* h);
int ai_LoadHistoricalDfn(Table* t);

int hst_HistoricalEntryCount = -1;
int hst_HistoricalRulerEntryCount = -1;
HST_HISTORICAL_ENTRY* hst_HistoricalOfficeEntries = 0;
HST_HISTORICAL_ENTRY* hst_HistoricalRulerEntries = 0;
const BARD_EVENT gm_BardEventEntries[51] = {
	{0, 1, {0}, 1, 7776, "HANDWERKSKUNST"},
	{0, 2, {0}, 0, 7779, "NACHTUNDNEBEL"},
	{0, 3, {0}, 1, 7782, "KAMPF_1"},
	{0, 3, {0}, 0, 7785, "KAMPF_2"},
	{0, 3, {0}, 0, 7788, "KAMPF_3"},
	{0, 3, {0}, 0, 7791, "KAMPF_4"},
	{0, 4, {0}, 0, 7794, "RHETORIK"},
	{1, 1, {0}, 0, 7797, "SCHMIED_1"},
	{1, 1, {0}, 0, 7800, "SCHMIED_2"},
	{1, 1, {0}, 0, 7917, "SCHMIED_3"},
	{1, 2, {0}, 1, 7803, "STEINMETZ"},
	{1, 3, {0}, 1, 7806, "TISCHLER"},
	{1, 4, {0}, 1, 7809, "WIRT"},
	{1, 5, {0}, 0, 7812, "PARFUMEUR_1"},
	{1, 5, {0}, 0, 7815, "PARFUMEUR_2"},
	{1, 6, {0}, 0, 7818, "KRAEUTERHAENDLER_1"},
	{1, 6, {0}, 0, 7821, "KRAEUTERHAENDLER_2"},
	{1, 7, {0}, 0, 7824, "PRIESTER_1"},
	{1, 7, {0}, 0, 7827, "PRIESTER_2"},
	{1, 8, {0}, 1, 7830, "FERNHAENDLER"},
	{1, 9, {0}, 0, 7833, "BANKIER"},
	{1, 10, {0}, 0, 7836, "GARDIST"},
	{1, 11, {0}, 1, 7839, "DIEB_1"},
	{1, 11, {0}, 0, 7842, "DIEB_2"},
	{1, 12, {0}, 1, 7845, "RAEUBER_1"},
	{1, 12, {0}, 1, 7848, "RAEUBER_2"},
	{1, 12, {0}, 0, 7851, "RAEUBER_3"},
	{1, 12, {0}, 0, 7854, "RAEUBER_4"},
	{2, 0, {0}, 0, 7857, "BUERGERMEISTER"},
	{2, 0, {0}, 0, 7860, "RICHTER"},
	{2, 0, {0}, 0, 7863, "KAEMMERER"},
	{2, 0, {0}, 0, 7866, "SCHILFLIEDER"},
	{2, 0, {0}, 1, 7869, "EDELSTEINE"},
	{2, 0, {0}, 1, 7872, "NOVEMBERLAND"},
	{2, 0, {0}, 0, 7875, "BUERGER_FRIEDBERT"},
	{2, 0, {0}, 0, 7878, "DIE_LETZTE_WACHT"},
	{2, 0, {0}, 0, 7881, "DIE_GUTEN_ALTEN_ZEITEN"},
	{2, 0, {0}, 0, 7884, "NEBELKRAEHE"},
	{2, 0, {0}, 0, 7887, "PEST"},
	{2, 0, {0}, 0, 7890, "HERBSTBESUCH"},
	{2, 0, {0}, 0, 7893, "SONNENUNTERGANG"},
	{2, 0, {0}, 0, 7896, "HUHNS_END"},
	{2, 0, {0}, 0, 7899, "SPION"},
	{2, 0, {0}, 0, 7902, "DON_IM_GRAS"},
	{2, 0, {0}, 0, 7905, "UEBERFALL"},
	{2, 0, {0}, 0, 7908, "GOPPOCKS_GESCHICHT"},
	{2, 0, {0}, 0, 7911, "BOKTORUS"},
	{2, 0, {0}, 0, 7914, "ABLASSBRIEF"},
	{2, 0, {0}, 0, 7920, "DIE_LETZTE_KERZE"},
	{2, 0, {0}, 0, 7923, "GRAF_ADALBERT"},
	{2, 0, {0}, 0, 7926, "LEBENSLAUF"},
};
const int gm_SpecialOfficeIds[3] = {35, 36, 37};
const int gm_OfficeCandidateIncludeMasks[3] = {64, 128, 256};
const int gm_OfficeCandidateExcludeMasks[3] = {15872, 15872, 15872};
const int amt_SpecialOfficeFlagMasks[3] = {16384, 32768, 0x10000};
int gm_CurrentHistoricalOfficeId = 0;
int gm_NextHistoricalOfficeId = 0;
int gm_CurrentHistoricalRulerId = 0;
int gm_NextHistoricalRulerId = 0;
int amt_SelectedSpecialOfficeIdx = 0;

/* ADDRESS: GOLDTL 0x004ac260 */
/* ADDRESS: GOLDDETL 0x0049a5a0 */
/* ADDRESS: GOLD 0x004ac140 */
/* ADDRESS: GOLDDE 0x004ac140 */
short gm_GetGedichtCount(void)
{
	return 0x33;
}

/* ADDRESS: GOLDDETL 0x0049a5b0 */
/* ADDRESS: GOLDDE 0x004ac150 */
void gm_PickRandomGedicht(unsigned short prev_id)
{
	int r;
	do {
		r = gm_RandomMod(0x33) & 0xffff;
	} while ((unsigned short) r == prev_id);
}

/* ADDRESS: GOLD 0x004ac170 */
/* ADDRESS: GOLDTL 0x004ac290 */
/* ADDRESS: GOLDDETL 0x0049a5d0 */
/* ADDRESS: GOLDDE 0x004ac170 */
unsigned short gm_PickRandomGedichtVariant(int id)
{
	unsigned short variantId;
	BARD_EVENT* p;

	variantId = 0x1e2b;
	p = gm_GetBardEventEntry(id);
	if (p != 0) {
		/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
		if (p->f_8 == 0) {
			variantId = ((unsigned short (*)(int)) gm_RandomMod)(10);
		}
		else {
			variantId = ((unsigned short (*)(int)) gm_RandomMod)(10);
		}
	}
	return variantId;
}

/* ADDRESS: GOLDTL 0x004ac2c0 */
/* ADDRESS: GOLDDETL 0x0049a600 */
/* ADDRESS: GOLDDE 0x004ac1a0 */
unsigned short d2_GetBardPoemTextId(unsigned short bardEventId, unsigned short poemVariant)
{
	unsigned short poemVariantIndex;
	BARD_EVENT* bardEvent;
	poemVariantIndex = poemVariant >= 9 ? 9 : poemVariant;
	bardEvent = ((BARD_EVENT * (*)(unsigned short) ) gm_GetBardEventEntry)(bardEventId);
	if (bardEvent != 0) {
		if (bardEvent->f_8 == 0) {
			return poemVariantIndex + 0x1e2b;
		}
		return poemVariantIndex + 0x1e35;
	}
	return *(volatile unsigned short*) &poemVariant;
}

/* Return the selected bard-event record, or zero for an invalid index. */
/* ADDRESS: GOLD 0x004ac1e0 */
/* ADDRESS: GOLDTL 0x004ac300 */
/* ADDRESS: GOLDDETL 0x0049a640 */
/* ADDRESS: GOLDDE 0x004ac1e0 */
int gm_GetBardEventEntry(int a)
{
	unsigned short i;
	i = a;
	if (i >= 0x33) {
		return 0;
	}
	return (int) gm_BardEventEntries + (int) i * 0x30;
}

/* ADDRESS: GOLD 0x004ac200 */
/* ADDRESS: GOLDTL 0x004ac320 */
/* ADDRESS: GOLDDETL 0x0049a660 */
/* ADDRESS: GOLDDE 0x004ac200 */
int gm_CalcBardPoemCost(unsigned short* e)
{
	short s;
	int n;
	int r;
	int x;

	gm_FindRichestEntity(&s, &n);
	r = gm_AccumulateTyped2(e);
	x = (int) MINV(MAXV(gm_CalcPersonWealth(*e) * 500.0f / n, 1600.0f), 16000.0f);
	return r > x ? x : 0;
}

/* ADDRESS: GOLD 0x004ac2f0 */
/* ADDRESS: GOLDTL 0x004ac410 */
/* ADDRESS: GOLDDETL 0x0049a750 */
/* ADDRESS: GOLDDE 0x004ac2f0 */
void gm_ApplyBardPoemEffect(unsigned char* entity, int a2, int a3)
{
	BARD_EVENT* p;
	char c;
	int i;
	ENTITY_SLOT* rec;

	cm_RequestMoveCredits(-1, ((ENTITY_SLOT*) entity)->entity_id.s32, gm_ActiveTownIndex, a2);
	cm_RequestChangeBits(((ENTITY_SLOT*) entity)->entity_id.s32, 0x1c8, 4, 0x20000, 0);
	p = gm_GetBardEventEntry(a3);
	if (p == 0) {
		return;
	}
	if (p->f_0 == 0 && p->f_4 <= 4) {
		c = ((unsigned short (*)(unsigned short)) gm_RandomMod)(8) + 8;
		c = (c < 252.0f - entity[p->f_4 + 0x80] ? c : 252.0f - entity[p->f_4 + 0x80]);
		cm_BeginPacketFieldDelta((char*) entity, ((ENTITY_SLOT*) entity)->entity_id.s32);
		cm_AppendPacketFieldValue(1, 1, p->f_4 + 0x80, &c);
		cm_RequestChangeAttribute();
		return;
	}
	if (p->f_0 == 1) {
		for (i = 0; i < 768; i++) {
			rec = ((ENTITY_SLOT*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]);
			if (rec->entity_id.s32 != ((ENTITY_SLOT*) entity)->entity_id.s32 &&
				gm_MapEntityStatRange(rec->occupation_code.u8) == p->f_4) {
				cm_RequestCopyEntityData(
					((ENTITY_SLOT*) entity)->entity_id.s32,
					rec->entity_id.s32,
					((unsigned short (*)(unsigned short)) gm_RandomMod)(4) + 3,
					0
				);
			}
		}
	}
}

/* ADDRESS: GOLD 0x004ac440 */
/* ADDRESS: GOLDTL 0x004ac560 */
/* ADDRESS: GOLDDETL 0x0049a8a0 */
/* ADDRESS: GOLDDE 0x004ac440 */
unsigned int hmt_CreateBinaryFile(void)
{
	char path[0x104];
	char buf[0x100];
	char key[0x20];

	int i;
	int id;
	char* p;
	HMT_HIST_PAIR hist;

	memset(&hist, 0, sizeof(hist));

	GetModuleFileNameA((HMODULE) main_Instance, path, 0x104);
	p = strrchr(path, '\\');
	p[1] = 0;
	strcat(path, "historical.ini");
	GetPrivateProfileStringA("main", "kcnt", str_empty, buf, 0x100, path);
	hist.n1 = atoi(buf);
	if (hist.n1 <= 0) {
		return 0xffffffff;
	}
	GetPrivateProfileStringA("main", "pcnt", str_empty, buf, 0x100, path);
	hist.n0 = atoi(buf);
	if (hist.n0 <= 0) {
		return 0xffffffff;
	}
	hist.r1 = m_alloc((unsigned int) hist.n1 * sizeof(HMT_HIST_REC), "hmt_CreateBinaryFile");
	if (hist.r1 == 0) {
		goto err;
	}
	hist.r0 = m_alloc((unsigned int) hist.n0 * sizeof(HMT_HIST_REC), "hmt_CreateBinaryFile");
	if (hist.r0 == 0) {
		goto err;
	}
	memset(hist.r1, 0, (unsigned int) hist.n1 * sizeof(HMT_HIST_REC));
	memset(hist.r0, 0, (unsigned int) hist.n0 * sizeof(HMT_HIST_REC));
	id = 0;
	for (i = 0; i < hist.n1; i++) {
		hist.r1[i].id = id;
		id++;
		sprintf(key, "k_%i", i);
		GetPrivateProfileStringA(key, "begin", "-1", buf, 0x100, path);
		hist.r1[i].begin = atoi(buf);
		GetPrivateProfileStringA(key, "vname", str_empty, buf, 0x100, path);
		strncpy(hist.r1[i].nname, buf, 0xf);
		GetPrivateProfileStringA(key, "nname", str_empty, buf, 0x100, path);
		strncpy(hist.r1[i].vname, buf, 0xf);
		GetPrivateProfileStringA(key, "end", "-1", buf, 0x100, path);
		hist.r1[i].end = atoi(buf);
	}
	for (i = 0; i < hist.n0; i++) {
		hist.r0[i].id = id;
		id++;
		sprintf(key, "p_%i", i);
		GetPrivateProfileStringA(key, "begin", "-1", buf, 0x100, path);
		hist.r0[i].begin = atoi(buf);
		GetPrivateProfileStringA(key, "vname", str_empty, buf, 0x100, path);
		strncpy(hist.r0[i].nname, buf, 0xf);
		GetPrivateProfileStringA(key, "nname", str_empty, buf, 0x100, path);
		strncpy(hist.r0[i].vname, buf, 0xf);
		GetPrivateProfileStringA(key, "end", "-1", buf, 0x100, path);
		hist.r0[i].end = atoi(buf);
	}
	if (hmt_WriteHistoricalDfn(&hist) != 0) {
		goto err;
	}
	m_FreeTracked(hist.r1);
	hist.r1 = 0;
	m_FreeTracked(hist.r0);
	return 0;
err:
	if (hist.r1 != 0) {
		m_FreeTracked(hist.r1);
		hist.r1 = 0;
	}
	if (hist.r0 != 0) {
		m_FreeTracked(hist.r0);
	}
	return 0xffffffff;
}

/* SIZE 0x10 */
/* ADDRESS: GOLD 0x004ac8a0 */
/* ADDRESS: GOLDTL 0x004ac9c0 */
/* ADDRESS: GOLDDETL 0x0049ad00 */
/* ADDRESS: GOLDDE 0x004ac8a0 */
int hmt_WriteHistoricalDfn(struct hist_4ac9c0* h)
{
	int magic;
	void* f;
	int i;

	magic = 0x68466153;
	f = vfs_Tfopen("/gamedata/ai/historical.dfn", "wb", vfs_RootDir);
	if (f == 0) {
		goto out;
	}
	if (vfs_fwrite(&magic, 4, 1, f) <= 0) {
		goto fail;
	}
	if (vfs_fwrite(&h->n0, 4, 1, f) <= 0) {
		goto fail;
	}
	if (vfs_fwrite(&h->n1, 4, 1, f) <= 0) {
		goto fail;
	}
	for (i = 0; i < h->n0; i++) {
		if (vfs_fwrite(&h->r0[i].id, 4, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(&h->r0[i].begin, 4, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(&h->r0[i].end, 4, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(h->r0[i].nname, 0x10, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(h->r0[i].vname, 0x10, 1, f) <= 0) {
			goto fail;
		}
	}
	for (i = 0; i < h->n1; i++) {
		if (vfs_fwrite(&h->r1[i].id, 4, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(&h->r1[i].begin, 4, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(&h->r1[i].end, 4, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(h->r1[i].nname, 0x10, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(h->r1[i].vname, 0x10, 1, f) <= 0) {
			goto fail;
		}
	}
	CloseVfsStream(f);
	return 0;
fail:
	CloseVfsStream(f);
out:
	return -1;
}

/* ADDRESS: GOLDTL 0x004acbb0 */
/* ADDRESS: GOLDDETL 0x0049aef0 */
/* ADDRESS: GOLDDE 0x004aca90 */
int gm_LoadHistoricalTable(void)
{
	int r;

	gm_CurrentHistoricalOfficeId = -1;
	gm_CurrentHistoricalRulerId = -1;
	gm_NextHistoricalOfficeId = -1;
	gm_NextHistoricalRulerId = -1;
	amt_SelectedSpecialOfficeIdx = -1;
	r = ai_LoadHistoricalDfn(&hst_HistoricalEntryCount);
	if (r == 0) {
		gm_NextHistoricalOfficeId = hst_HistoricalOfficeEntries->key;
		gm_NextHistoricalRulerId = hst_HistoricalRulerEntries->key;
	}
	return r;
}

/* Loads /gamedata/ai/historical.dfn into the two record tables; on any
 * failure both tables are freed and emptied and -1 is returned. */
/* ADDRESS: GOLDDETL 0x0049af40 */
/* ADDRESS: GOLD 0x004acae0 */
/* ADDRESS: GOLDDE 0x004acae0 */
int ai_LoadHistoricalDfn(Table* t)
{
	int magic;
	void* f;
	int i;

	magic = HISTORICAL_MAGIC;
	f = vfs_Tfopen("/gamedata/ai/historical.dfn", "rb", vfs_RootDir);
	if (f == 0) {
		goto fail;
	}
	if (vfs_ReadData((char*) &magic, 4, 1, f) <= 0 || magic != HISTORICAL_MAGIC) {
		goto fail_close;
	}
	if (vfs_ReadData((char*) &t->n_first, 4, 1, f) <= 0) {
		goto fail_close;
	}
	if (vfs_ReadData((char*) &t->n_second, 4, 1, f) <= 0) {
		goto fail_close;
	}
	if (t->n_first <= 0 || t->n_second <= 0) {
		goto fail_close;
	}
	if (t->second != 0) {
		m_FreeTracked(t->second);
		t->second = 0;
	}
	if (t->first != 0) {
		m_FreeTracked(t->first);
		t->first = 0;
	}
	t->second = m_alloc(t->n_second * sizeof(Rec), "hmt_CreateBinaryFile");
	if (t->second == 0) {
		goto fail_close;
	}
	t->first = m_alloc(t->n_first * sizeof(Rec), "hmt_CreateBinaryFile");
	if (t->first == 0) {
		goto fail_close;
	}
	memset(t->second, 0, t->n_second * sizeof(Rec));
	memset(t->first, 0, t->n_first * sizeof(Rec));
	for (i = 0; i < t->n_first; i++) {
		if (vfs_ReadData((char*) &t->first[i].id, 4, 1, f) <= 0 ||
			vfs_ReadData((char*) &t->first[i].begin, 4, 1, f) <= 0 ||
			vfs_ReadData((char*) &t->first[i].end, 4, 1, f) <= 0 || vfs_ReadData(t->first[i].nname, 0x10, 1, f) <= 0 ||
			vfs_ReadData(t->first[i].vname, 0x10, 1, f) <= 0) {
			goto fail_close;
		}
	}
	for (i = 0; i < t->n_second; i++) {
		if (vfs_ReadData((char*) &t->second[i].id, 4, 1, f) <= 0 ||
			vfs_ReadData((char*) &t->second[i].begin, 4, 1, f) <= 0 ||
			vfs_ReadData((char*) &t->second[i].end, 4, 1, f) <= 0 ||
			vfs_ReadData(t->second[i].nname, 0x10, 1, f) <= 0 || vfs_ReadData(t->second[i].vname, 0x10, 1, f) <= 0) {
			goto fail_close;
		}
	}
	CloseVfsStream(f);
	return 0;
fail_close:
	CloseVfsStream(f);
fail:
	if (t->second != 0) {
		m_FreeTracked(t->second);
		t->second = 0;
	}
	if (t->first != 0) {
		m_FreeTracked(t->first);
		t->first = 0;
	}
	t->n_first = 0;
	t->n_second = 0;
	return -1;
}

/* ADDRESS: GOLD 0x004acdc0 */
/* ADDRESS: GOLDTL 0x004acee0 */
/* ADDRESS: GOLDDETL 0x0049b220 */
/* ADDRESS: GOLDDE 0x004acdc0 */
void gm_ResetHistoricalCursors(void)
{
	gm_NextHistoricalOfficeId = hst_HistoricalOfficeEntries->key;
	gm_NextHistoricalRulerId = hst_HistoricalRulerEntries->key;
}

/* ADDRESS: GOLD 0x004acde0 */
/* ADDRESS: GOLDTL 0x004acf00 */
/* ADDRESS: GOLDDETL 0x0049b240 */
/* ADDRESS: GOLDDE 0x004acde0 */
int gm_FreeHistoricalTable(void)
{
	if (hst_HistoricalRulerEntries != 0) {
		m_FreeTracked(hst_HistoricalRulerEntries);
		hst_HistoricalRulerEntries = 0;
	}
	if (hst_HistoricalOfficeEntries != 0) {
		m_FreeTracked(hst_HistoricalOfficeEntries);
		hst_HistoricalOfficeEntries = 0;
	}
	hst_HistoricalEntryCount = 0;
	hst_HistoricalRulerEntryCount = 0;
	gm_CurrentHistoricalOfficeId = -1;
	gm_CurrentHistoricalRulerId = -1;
	gm_NextHistoricalOfficeId = -1;
	gm_NextHistoricalRulerId = -1;
	amt_SelectedSpecialOfficeIdx = -1;
	return 0;
}

/* SIZE 0x18 */
/* ADDRESS: GOLD 0x004ace40 */
/* ADDRESS: GOLDTL 0x004acf60 */
/* ADDRESS: GOLDDETL 0x0049b2a0 */
/* ADDRESS: GOLDDE 0x004ace40 */
void amt_RetireExpiredRulers(void)
{
	int out;
	struct HISTORICAL_OFFICE_SLOT a;
	struct HISTORICAL_OFFICE_SLOT b;
	char buf[0x100];
	unsigned short* e1;
	unsigned short* e2;
	int* r;
	int lim;
	int i;

	lim = (*(int*) &gm_GameTime) + 0x578;
	if (amt_FindOfficeSlotByType(0x26, &a) == 0) {
		return;
	}
	if (amt_FindOfficeSlotByType(0x27, &b) == 0) {
		return;
	}
	e1 = gm_LookupEntityRecordById(a.id);
	e2 = gm_LookupEntityRecordById(b.id);
	if (a.id != -1 && gm_CurrentHistoricalRulerId != -1) {
		r = gm_LookupHistoricalEntry(gm_CurrentHistoricalRulerId, &out);
		if (r != 0 && r[2] <= lim) {
			amt_SendOfficeCommand(a.kind, 0, 0, 1, 0xff);
			cm_RequestKillSpieler(a.id, 1);
			if (e1 != 0) {
				io_FormatTextBuffer(buf, 0x42b2, *e1);
				for (i = 0; i < 768; i++) {
					if (gm_EntitySlotTable[i * 540 + 2] == 6 || gm_EntitySlotTable[i * 540 + 2] == 7) {
						he_PostEntityMessage(
							*(int*) (gm_EntitySlotTable + i * 540 + 4),
							-1,
							buf,
							0,
							0x602,
							"_NACHRICHTEN_NEU_00"
						);
					}
				}
			}
		}
	}
	if (b.id != -1 && gm_CurrentHistoricalOfficeId != -1) {
		r = gm_LookupHistoricalEntry(gm_CurrentHistoricalOfficeId, &out);
		if (r != 0 && r[2] <= lim) {
			amt_SendOfficeCommand(b.kind, 0, 0, 1, 0xff);
			cm_RequestKillSpieler(b.id, 1);
			if (e2 != 0) {
				io_FormatTextBuffer(buf, 0x42b4, *e2);
				for (i = 0; i < 768; i++) {
					if (gm_EntitySlotTable[i * 540 + 2] == 6 || gm_EntitySlotTable[i * 540 + 2] == 7) {
						he_PostEntityMessage(
							*(int*) (gm_EntitySlotTable + i * 540 + 4),
							-1,
							buf,
							0,
							0x602,
							"_NACHRICHTEN_NEU_02"
						);
					}
				}
			}
		}
	}
}

/* ADDRESS: GOLD 0x004ad010 */
/* ADDRESS: GOLDTL 0x004ad130 */
/* ADDRESS: GOLDDETL 0x0049b470 */
/* ADDRESS: GOLDDE 0x004ad010 */
char* gm_LookupHistoricalEntry(int id, int* kind)
{
	int i;

	for (i = 0; i < hst_HistoricalEntryCount; i++) {
		if (*(int*) ((char*) hst_HistoricalOfficeEntries + i * 0x2c) == id) {
			if (kind != 0) {
				*kind = 0x27;
			}
			return (char*) hst_HistoricalOfficeEntries + i * 0x2c;
		}
	}
	for (i = 0; i < hst_HistoricalRulerEntryCount; i++) {
		if (*(int*) ((char*) hst_HistoricalRulerEntries + i * 0x2c) == id) {
			if (kind != 0) {
				*kind = 0x26;
			}
			return (char*) hst_HistoricalRulerEntries + i * 0x2c;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0049b500 */
/* ADDRESS: GOLDDE 0x004ad0a0 */
void amt_SpawnHistoricalOfficeHolders(void)
{
	int kind;
	int a[6];
	int b[6];
	int limit;
	char* p;

	limit = (*(int*) &gm_GameTime) + 0x578;
	if (amt_FindOfficeSlotByType(0x26, a) == 0) {
		return;
	}
	if (amt_FindOfficeSlotByType(0x27, b) == 0) {
		return;
	}
	if (a[1] == -1 && gm_NextHistoricalRulerId != -1) {
		p = gm_LookupHistoricalEntry(gm_NextHistoricalRulerId, &kind);
		if (p != 0 && *(int*) (p + 4) <= limit) {
			cm_RequestAllocSpieler(0x15, gm_NextHistoricalRulerId, -1, ((char*) gm_RandomMod(8)) + 0x19, -1, 0, 0, 0);
		}
	}
	if (b[1] == -1 && gm_NextHistoricalOfficeId != -1) {
		p = gm_LookupHistoricalEntry(gm_NextHistoricalOfficeId, &kind);
		if (p != 0 && *(int*) (p + 4) <= limit) {
			cm_RequestAllocSpieler(0x16, gm_NextHistoricalOfficeId, -1, ((char*) gm_RandomMod(8)) + 0x19, -1, 0, 0, 0);
		}
	}
}

/* amt_GetSpecialOfficeId: if((unsigned)[VA_7728D0]<3) return [VA_664E10 + h*4]; return 0. */
/* ADDRESS: GOLD 0x004ad190 */
/* ADDRESS: GOLDTL 0x004ad2b0 */
/* ADDRESS: GOLDDETL 0x0049b5f0 */
/* ADDRESS: GOLDDE 0x004ad190 */
int amt_GetSpecialOfficeId(void)
{
	unsigned int h;
	h = *(unsigned int*) SPECIAL_OFFICE_HOLDER;
	if (h >= 3) {
		return 0;
	}
	return *(int*) (SPECIAL_OFFICE_IDS + h * 4);
}

#if defined(REBREW_GOLD)
/* 0x006f0720 */
/* ADDRESS: GOLD 0x004ad1b0 */
/* ADDRESS: GOLDDE 0x004ad1b0 */
void amt_SetSpecialOfficeIndex(int value)
{
	amt_SelectedSpecialOfficeIdx = value;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004ad2d0 */
/* ADDRESS: GOLDDETL 0x0049b610 */
void amt_SetSpecialOfficeIndex(int index)
{
	*(int*) SPECIAL_OFFICE_INDEX = index;
}

#endif
/* ADDRESS: GOLDTL 0x004ad2e0 */
/* ADDRESS: GOLDDETL 0x0049b620 */
/* ADDRESS: GOLDDE 0x004ad1c0 */
void amt_NominateSpecialOfficeCandidates(void)
{
	OfficeCandidateHit hits[4];
	char text[0x100];
	int idx;
	int requiredMask;
	int office_id;
	int excludedMask;
	int nomination_flag_mask;
	int count;
	int i;
	int pos;
	int j;
	char* obj;
	char* p;
	ENTITY_RECORD* rec;
	float f;

	if (OFFICE_TIME < 4) {
		return;
	}
	idx = OFFICE_TIME % 4;
	if (idx == 0) {
		return;
	}
	requiredMask = *(int*) (idx * 4 + ADDR_664E18);
	office_id = *(int*) (idx * 4 + ADDR_664E0C);
	excludedMask = *(int*) (idx * 4 + ADDR_664E24);
	idx--;
	nomination_flag_mask = amt_SpecialOfficeFlagMasks[idx];
	amt_SendSpecialOfficeSlot(idx);
	obj = amt_GetOfficeOverlord(office_id);
	if (obj == 0) {
		return;
	}
	memset(hits, 0, sizeof(hits));
	count = 0;
	p = (char*) OFFICE_ENTITY_BASE + 2;
	do {
		rec = (ENTITY_RECORD*) (p - 2);
		if (!(excludedMask & *(int*) (p + 0x1ca)) && (requiredMask & *(int*) (p + 0x1ca)) &&
			*(unsigned char*) (p + 0xb) >= 7 && (*p == 6 || *p == 7 || *p == 5 || *p == 4 || *p == 3 || *p == 2)) {
			f = amt_ScoreOfficeCandidate((unsigned char*) rec, (unsigned short*) obj, office_id, 0);
			for (pos = 4; pos != 0; pos--) {
				if (!(f > hits[pos - 1].f)) {
					break;
				}
			}
			if (pos < 4) {
				for (i = pos + 1, j = 3; i < 4; i++, j--) {
					hits[j] = hits[j - 1];
				}
				hits[pos].f = f;
				hits[pos].p = rec;
				count++;
			}
		}
		p += 0x21c;
	} while ((int) p < ((int) gm_EntitySlotTable + 0x65402));
	if (count >= 4) {
		count = 4;
	}
	for (i = 0; i < count; i++) {
		if (hits[i].p == 0) {
			return;
		}
		cm_RequestChangeBits(hits[i].p->entity_id, 0x1cc, 4, nomination_flag_mask, 0);
		if ((char) hits[i].p->entity_state == 6 || (char) hits[i].p->entity_state == 7) {
			io_FormatTextBuffer(text, 0x42b1, (hits[i].p->gender != 0 ? 0x27b : 0x253) + office_id);
			((int (*)(int, int, char*, unsigned char, int, char*))
				 he_PostEntityMessage)(hits[i].p->entity_id, -1, text, 0, 0x5fd, "_NACHRICHTEN_NEU_14");
		}
	}
}

/* ADDRESS: GOLDDETL 0x0049b810 */
/* ADDRESS: GOLDDE 0x004ad3b0 */
void amt_SendSpecialOfficeSlot(int slot)
{
	char buf[0x7c];

	*(int*) buf = slot;
	cm_RequestSysMessage(0x14, buf);
}

/* ADDRESS: GOLDTL 0x004ad500 */
/* ADDRESS: GOLDDETL 0x0049b840 */
/* ADDRESS: GOLDDE 0x004ad3e0 */
float amt_ScoreOfficeCandidate(
	unsigned char* subjectEntity,
	unsigned short* otherEntity,
	int unusedOfficeId,
	int doubleFavor
)
{
	float d;
	float w;
	float r1;
	float r2;
	float s1;
	float s2;

	d = gm_CalcEntityFavor(*(unsigned short*) subjectEntity, *otherEntity, 1) * 0.01f;
	if (doubleFavor != 0) {
		d = d + d;
	}
	w = (subjectEntity[0xd] + 1) * 0.1f;
	w = w + w;
	r1 = (float) amt_GetRoleLevel(subjectEntity[0x166]) / amt_GetRoleLevel(0x1b);
	r2 = (float) amt_GetRoleLevel(subjectEntity[0x167]) / amt_GetRoleLevel(0x1b);
	s1 = 0.0f;
	if (subjectEntity[0x166] != 0) {
		s1 = amt_GetOfficeAffinityScore(subjectEntity, amt_GetOfficeGroup(subjectEntity[0x166]));
	}
	s2 = 0.0f;
	if (subjectEntity[0x167] != 0) {
		s2 = amt_GetOfficeAffinityScore(subjectEntity, amt_GetOfficeGroup(subjectEntity[0x167]));
	}
	return s1 * r1 + s2 * r2 + w + d;
}

/* ADDRESS: GOLDDETL 0x0049b970 */
/* ADDRESS: GOLDDE 0x004ad510 */
void amt_VacateSpecialOffice(void)
{
	int info[6];
	int n;

	n = (*(int*) &gm_GameTime);
	if (n >= 4) {
		n = n % 4;
		if (n != 0) {
			n = gm_SpecialOfficeIds[n - 1];
			if (amt_FindOfficeSlotByType(n, info) != 0) {
				if (gm_LookupEntityRecordById(info[1]) != 0) {
					amt_SendOfficeCommand(info[0], 0, 0, 1, 0xff);
				}
			}
		}
	}
}

#if defined(REBREW_GOLD)
#define amt_SelectedSpecialOfficeIdx g_6f0720
#endif
#if defined(REBREW_GOLD)
#define gm_EntitySlotTable ((char*) g_770b80)
#endif
#if defined(REBREW_GOLD)
#define gm_GameTime g_770ae0
#endif
#if !defined(REBREW_GOLD)
#define gm_GameTime (*(int*) &gm_GameTime)
#endif
#if !defined(REBREW_GOLD)
#define gm_GameTimeHour (*(int*) &gm_GameTimeHour)
#endif
/* ADDRESS: GOLDTL 0x004ad6a0 */
/* ADDRESS: GOLDDETL 0x0049b9e0 */
/* ADDRESS: GOLD 0x004ad580 */
/* ADDRESS: GOLDDE 0x004ad580 */
void amt_AssignSpecialOffices(void)
{
	Hit4ad6a0 hits[4];
	int info[6];
	Msg4ad6a0 msg;
	char* obj;
	char* best;
	char* rec;
	int id;
	int mask;
	int count;
	int i;
	int selectedOwnerId;
	float highestScore;

	if ((unsigned int) amt_SelectedSpecialOfficeIdx >= 3) {
		return;
	}
	id = gm_SpecialOfficeIds[amt_SelectedSpecialOfficeIdx];
	mask = amt_SpecialOfficeFlagMasks[amt_SelectedSpecialOfficeIdx];
	if (amt_FindOfficeSlotByType(id, info) == 0) {
		return;
	}
	memset(hits, 0, sizeof(hits));
	count = 0;
	rec = gm_EntitySlotTable;
	do {
		if (count >= 4) {
			break;
		}
		if (*(int*) (rec + 0x1cc) & mask) {
			hits[count].p = rec;
			count++;
		}
		rec += 0x21c;
	} while ((int) rec < (int) g_entity_base);
	obj = amt_GetOfficeOverlord(id);
	if (obj == 0) {
		for (i = 0; i < count; i++) {
			if (hits[i].p == 0) {
				goto end;
			}
			cm_RequestChangeBits(*(int*) (hits[i].p + 4), 0x1cc, 4, 0, mask);
		}
		amt_SendSpecialOfficeSlot(-1);
		return;
	}
	best = 0;
	highestScore = -1.0;
	for (i = 0; i < count; i++) {
		hits[i].f = amt_ScoreOfficeCandidate((unsigned char*) hits[i].p, (unsigned short*) obj, id, 1);
	}
	for (i = 0; i < count; i++) {
		if (hits[i].f > highestScore) {
			highestScore = hits[i].f;
			best = hits[i].p;
		}
	}
	if (best != 0) {
		amt_SendOfficeCommand(info[0], best, 0, 1, 0xff);
		if (best[2] == 6 || best[2] == 7 || best[2] == 5) {
			struct {
				int year, hour, owner;
			} selected;
			selected.year = gm_GameTime;
			selected.hour = gm_GameTimeHour;
			selected.owner = ((ENTITY_SLOT*) best)->entity_id.s32;
			msg.timestamp.a = selected.year;
			msg.timestamp.b = selected.hour;
			selectedOwnerId = selected.owner;
			msg.timestamp.c = gm_GameTimeSliceDword;
			msg.timestamp.d = gm_GameTimeTailWord;
			msg.type = 0xa5;
			msg.id = selectedOwnerId;
			msg.unk_c = -1;
			msg.flag = 1;
			msg.unk_6c = id;
			msg.unk_68 = selectedOwnerId;
			cm_SendCopyEntityData((char*) &msg);
			for (rec = gm_EntitySlotTable + 2; (int) rec < (int) gm_EntitySlotTable + 0x65402; rec += 0x21c) {
				if (*(unsigned short*) (rec - 2) != 0xffff && rec - 2 != best && (*rec == 6 || *rec == 7)) {
					msg.id = *(int*) (rec + 2);
					cm_SendCopyEntityData((char*) &msg);
				}
			}
		}
	}
end:
	amt_SendSpecialOfficeSlot(-1);
}
#if !defined(REBREW_GOLD)
#undef gm_GameTimeHour
#endif
#if !defined(REBREW_GOLD)
#undef gm_GameTime
#endif
#if defined(REBREW_GOLD)
#undef gm_GameTime
#endif
#if defined(REBREW_GOLD)
#undef gm_EntitySlotTable
#endif
#if defined(REBREW_GOLD)
#undef amt_SelectedSpecialOfficeIdx
#endif

/* ADDRESS: GOLD 0x4ad7a0 */
/* ADDRESS: GOLDDETL 0x0049bc00 */
/* ADDRESS: GOLD 0x004ad7a0 */
/* ADDRESS: GOLDDE 0x004ad7a0 */
void gm_ReplenishOfficeCandidates(void)
{
	int cnt;
	int seven;
	int kind;
	float score[3];
	int owner[3];
	int kinds[3];
	int ids[15];
	int i;
	int j;
	int k;
	int h;
	int x;
	int v;
	int mask;
	char* candidate;
	ENTITY_RECORD* p;

	ids[0] = 1;
	ids[1] = 2;
	ids[2] = 3;
	ids[3] = 4;
	ids[4] = 5;
	ids[5] = 6;
	ids[6] = 7;
	ids[7] = 8;
	ids[8] = 9;
	ids[9] = 10;
	ids[10] = 11;
	ids[11] = 12;
	ids[12] = 13;
	ids[13] = 14;
	ids[14] = 15;
	score[0] = 0.0f;
	score[1] = 0.0f;
	score[2] = 0.0f;
	owner[0] = -1;
	owner[1] = -1;
	owner[2] = -1;
	kinds[0] = 15;
	kinds[1] = 21;
	kinds[2] = 27;
	for (i = 0; i < 768; i++) {
		p = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]);
		if (p->mode >= 7 && (p->entity_state == 6 || p->entity_state == 7 || p->entity_state == 5 ||
							 p->entity_state == 4 || p->entity_state == 3 || p->entity_state == 2)) {
			k = 3;
			do {
				j = k - 1;
				if ((p->entity_flags & gm_OfficeCandidateExcludeMasks[j]) == 0 &&
					(p->entity_flags & gm_OfficeCandidateIncludeMasks[j]) != 0) {
					if (p->entity_id != owner[(j + 1) % 3] && p->entity_id != owner[(j + 2) % 3]) {
						score[j] += 0.67f;
						owner[j] = p->entity_id;
					}
					score[j] += 0.33f;
				}
			} while (--k != 0);
		}
	}
	gm_RandomizeIntArray(15, ids);
	for (j = 0, k = 0; j < 3; j++) {
		for (cnt = score[j]; cnt < 2; cnt++) {
			x = gm_GetRangeStatId(ids[k++], (unsigned short) gm_RandomMod(3) + 4);
			h = ((int (*)(int, int, int, int, int, int, int, int))
					 cm_RequestAllocSpieler)(3, -1, -1, gm_RandomMod(8) + 0x19, -1, x, 0, gm_IsInRange(x));
			if (h != -1) {
				do {
					if (cm_GetCommandStatus(h) != 0) {
						break;
					}
					cm_StepCommandQueue();
				} while (1);
			}
			if (cm_GetCommandStatus(h) != 1) {
				return;
			}
			seven = 7;
			v = (gm_TitleWealthThresholds[7] * ((gm_RandomFloat01() + 1.0f) * 0.5f));
			kind = kinds[j];
			candidate = cm_GetCommandResult(h);
			cm_RequestMoveCredits(*(int*) (candidate + 4), -1, gm_ActiveTownIndex, v);
			cm_BeginPacketFieldDelta(candidate, *(int*) (candidate + 4));
			cm_AppendPacketFieldDelta(1, 1, 0xd, &seven);
			cm_AppendPacketFieldDelta(1, 1, 0x167, &kind);
			cm_RequestChangeAttribute();
			mask = gm_OfficeCandidateIncludeMasks[j];
			if (j == 2) {
				mask |= gm_OfficeCandidateIncludeMasks[(unsigned short) gm_RandomMod(j)];
			}
			cm_RequestChangeBits(*(int*) (candidate + 4), 0x1cc, 4, mask, 0);
		}
	}
}

/* ADDRESS: GOLD 0x004ada80 */
/* ADDRESS: GOLDTL 0x004adba0 */
/* ADDRESS: GOLDDETL 0x0049bee0 */
/* ADDRESS: GOLDDE 0x004ada80 */
int ls_LoadHighOfficeTargets(void* saveStream, int version)
{
	(void) version;
	if (!ls_ReadVfsDataChecked(&gm_CurrentHistoricalOfficeId, 4, 1, saveStream)) {
		amt_SelectedSpecialOfficeIdx = gm_NextHistoricalRulerId = gm_NextHistoricalOfficeId =
			gm_CurrentHistoricalRulerId = gm_CurrentHistoricalOfficeId = -1;
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&gm_NextHistoricalOfficeId, 4, 1, saveStream)) {
		amt_SelectedSpecialOfficeIdx = gm_NextHistoricalRulerId = gm_NextHistoricalOfficeId =
			gm_CurrentHistoricalRulerId = gm_CurrentHistoricalOfficeId = -1;
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&gm_CurrentHistoricalRulerId, 4, 1, saveStream)) {
		amt_SelectedSpecialOfficeIdx = gm_NextHistoricalRulerId = gm_NextHistoricalOfficeId =
			gm_CurrentHistoricalRulerId = gm_CurrentHistoricalOfficeId = -1;
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&gm_NextHistoricalRulerId, 4, 1, saveStream)) {
		amt_SelectedSpecialOfficeIdx = gm_NextHistoricalRulerId = gm_NextHistoricalOfficeId =
			gm_CurrentHistoricalRulerId = gm_CurrentHistoricalOfficeId = -1;
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&amt_SelectedSpecialOfficeIdx, 4, 1, saveStream)) {
		amt_SelectedSpecialOfficeIdx = gm_NextHistoricalRulerId = gm_NextHistoricalOfficeId =
			gm_CurrentHistoricalRulerId = gm_CurrentHistoricalOfficeId = -1;
		return 0;
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x0049bf80 */
/* ADDRESS: GOLDDE 0x004adb20 */
int ls_SaveHighOfficeTargets(void* stream)
{
	if (!(vfs_fwrite(&gm_CurrentHistoricalOfficeId, 4, 1, stream) > 0)) {
		return 0;
	}
	if (!(vfs_fwrite(&gm_NextHistoricalOfficeId, 4, 1, stream) > 0)) {
		return 0;
	}
	if (!(vfs_fwrite(&gm_CurrentHistoricalRulerId, 4, 1, stream) > 0)) {
		return 0;
	}
	if (!(vfs_fwrite(&gm_NextHistoricalRulerId, 4, 1, stream) > 0)) {
		return 0;
	}
	return vfs_fwrite(&amt_SelectedSpecialOfficeIdx, 4, 1, stream) > 0;
}

#if defined(REBREW_GOLD)
#define gm_PickRandomType26HeadPortrait gm_PickRandomHeadPortrait
#endif
#if defined(REBREW_GOLDDETL)
#define gm_PickRandomHeadPortrait gm_PickRandomType26HeadPortrait
#endif
/* ADDRESS: GOLDDETL 0x0049c010 */
/* ADDRESS: GOLD 0x004adbb0 */
/* ADDRESS: GOLDDE 0x004adbb0 */
void amt_InitRulerEntity(int mode, int unused, unsigned short owner, RULER_ENTITY* g)
{
	char buf[0x100];
	char* p;
	unsigned short k;
	int i;
	int j;

	if (mode == 0x15) {
		g->flags |= 0x1000;
		amt_SetType26OfficeHolder(g->handle);
	}
	else {
		g->flags |= 0x2000;
		amt_SetOfficeType0x27Handle(g->handle);
	}
	g->owner = owner;
	g->bc = 0;
	for (i = 0; i < 0x300; i++) {
		for (j = 0; j < 0x300; j++) {
			gm_EntityRelationMatrix[i][j] = ((unsigned short (*)(int)) gm_RandomMod)(0x40) - 0x20;
			gm_RelationDeltaMatrix[i][j] = 0;
		}
	}
	g->w50 = 0x7fff;
	g->f7c = 0;
	g->b58 = 0;
	for (i = 0; i < 8; i++) {
		g->f5c[i] = -1;
	}
	g->f170 = 0;
	g->f16c = 0;
	g->f1c = 1000.0f;
	g->f14 = 1.0f;
	g->f20 = 12.0f;
	g->f10 = 330.0f;
	g->f18 = 1000.0f;
	for (i = 0; i < 5; i++) {
		g->b80[i] = (((unsigned short (*)(int)) gm_RandomMod)(0x2a) + 210.0f);
	}
	g->bd = 9;
	gm_AddObjekt(g->handle, *(unsigned short*) (gm_TownRegionTable + gm_ActiveTownIndex * 0x2f4), 16000000);
	k = 0xffff;
	for (i = 0; i < 768 && k == 0xffff; i++) {
		if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_state == 6) {
			k = i;
		}
	}
	{
		int tmp;

		if (mode == 0x15) {
			p = gm_LookupHistoricalEntry(gm_NextHistoricalRulerId, &tmp);
		}
		else {
			p = gm_LookupHistoricalEntry(gm_NextHistoricalOfficeId, &tmp);
		}
	}
	strcpy(g->name, p + 0xc);
	strcpy(g->title, p + 0x1c);
	if (mode == 0x15) {
		if ((*(int*) &gm_GameTime) > 0 && k != 0xffff) {
			io_FormatTextBuffer(buf, 0x42b3, g->id);
			he_PostEntityMessage(
				((ENTITY_RECORD*) gm_EntitySlotTable)[k].entity_id,
				-1,
				buf,
				0,
				0x602,
				"_NACHRICHTEN_NEU_01"
			);
		}
		g->f18c = gm_PickRandomType26HeadPortrait();
		gm_AdvanceRulerHistoricalEntry();
	}
	else {
		if ((*(int*) &gm_GameTime) > 0 && k != 0xffff) {
			io_FormatTextBuffer(buf, 0x42b5, g->id);
			he_PostEntityMessage(
				((ENTITY_RECORD*) gm_EntitySlotTable)[k].entity_id,
				-1,
				buf,
				0,
				0x602,
				"_NACHRICHTEN_NEU_03"
			);
		}
		g->f18c = gm_PickRandomHeadPortrait();
		gm_AdvanceHistoricalEntry();
	}
	g->state = 3;
}
#if defined(REBREW_GOLDDETL)
#undef gm_PickRandomHeadPortrait
#endif
#if defined(REBREW_GOLD)
#undef gm_PickRandomType26HeadPortrait
#endif

/* ADDRESS: GOLDTL 0x004adf80 */
/* ADDRESS: GOLDDETL 0x0049c2c0 */
/* ADDRESS: GOLD 0x004ade60 */
/* ADDRESS: GOLDDE 0x004ade60 */
void gm_AdvanceRulerHistoricalEntry(void)
{
	int i;

	for (i = 0; i < hst_HistoricalRulerEntryCount; i++) {
		if (hst_HistoricalRulerEntries[i].key == gm_NextHistoricalRulerId) {
			gm_CurrentHistoricalRulerId = gm_NextHistoricalRulerId;
			if (i < hst_HistoricalRulerEntryCount - 1) {
				gm_NextHistoricalRulerId = hst_HistoricalRulerEntries[i + 1].key;
			}
			else {
				gm_NextHistoricalRulerId = -1;
			}
			return;
		}
	}
}

/* ADDRESS: GOLDTL 0x004adfe0 */
/* ADDRESS: GOLDDETL 0x0049c320 */
/* ADDRESS: GOLD 0x004adec0 */
/* ADDRESS: GOLDDE 0x004adec0 */
void gm_AdvanceHistoricalEntry(void)
{
	int i;

	for (i = 0; i < hst_HistoricalEntryCount; i++) {
		if (hst_HistoricalOfficeEntries[i].key == gm_NextHistoricalOfficeId) {
			gm_CurrentHistoricalOfficeId = gm_NextHistoricalOfficeId;
			if (i < hst_HistoricalEntryCount - 1) {
				gm_NextHistoricalOfficeId = hst_HistoricalOfficeEntries[i + 1].key;
			}
			else {
				gm_NextHistoricalOfficeId = -1;
			}
			return;
		}
	}
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x0049c380 */
int gm_PickRandomType26HeadPortrait(void)
{
	return (gm_RandomMod(2) & 0xffff) + 0x639;
}

#endif

#if !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLD 0x004adf20 */
/* ADDRESS: GOLDTL 0x004ae060 */
/* ADDRESS: GOLDDE 0x004adf20 */
int gm_PickRandomHeadPortrait(void)
{
	return (gm_RandomMod(2) & 0xffff) + 0x639;
}

#endif
