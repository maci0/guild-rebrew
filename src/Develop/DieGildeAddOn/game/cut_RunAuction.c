#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
/* Auction house dialog. Opens the "Versteigerung" cutscene set, builds the
 * auctioneer and bidder actors, runs the bidding rounds and cleans the
 * scene up again. arg is the auction record: player at +0x30 (bidder
 * count), bidder ids at +0x34, +0x7c and +0x80 the auctioneer data. */

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern float flt_0_9;
extern char str_empty[];
extern int cut_SkipMode;
extern char* gm_CityEntity;
typedef struct {
	unsigned char kind;
	unsigned char unknown01[0x24c];
} Building4e33a0;
/* Bid block cut_RunTurnRound hands to cut_RunAuctionBidDialog as one int array. */
typedef struct {
	int states[8];  /* +0x00: bid per bidder, -1 when out */
	int price;      /* +0x20: minimum bid */
	int ids[8];     /* +0x24: bidder entity ids */
	int auctioneer; /* +0x44: event +0x7c */
	int count;      /* +0x48: bidder count */
	int countdown;  /* +0x4c: rounds left */
} AUCTION_BIDS;
/* Bid part of one participant slot (stride 0x35c), seen from cut_TrialVerdicts. */
typedef struct {
	int bid;    /* +0x00 */
	int active; /* +0x04 */
	unsigned char unknown08[0x354];
} AUCTION_SLOT;
extern char cut_TrialVerdicts[];
extern char str_fmt_s[];
extern float flt_0_1;

void* gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int filter_argument);
int sprintf(char* buf, char* fmt, ...);
int cut_RandMod(int a);
void msx_StartMusicIfAllowed(int a);
int gm_LookupEntityRecordById(int id);
void* sb_LoadLocalizedSampleBankIfAllowed(char* name, int a);
void SelectTextureSet(int a, int b, int c, int d);
void d3_TransformPoint(int a, int b, float* c);
void* cut_CreateCharacterAtPosition(char* name, float* b);
void ch_SetToDummy(int a, int b);
char* gm_SelectEntityHeadSet(int);
void* evt_StartGfxScript(char* name, int a);
void d3snd_QueueSoundIfAllowed(int id, int bank, char* label, int a, int b);
void d2_SetFormVisibility(int dlg, int a);
void d2_CenterForm(int dlg, int a);
void cut_WaitForScript(int a);
void cut_RunTurnRound(unsigned char* cutscene, int id);
void cut_WaitTicks(int a);
int gm_GetGuildHall(int a);
int gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2, int filter_word_3);
void cm_SendSetGebBesitzer(int a, int b, int c);
void cut_FadeToBlack(void);
void evt_StopScriptIfActive(int a);
void cut_DestroyActiveCharacter(int a);
void cut_CleanupCutscene(void);
void cut_UnloadSampleBank(int a);

extern char str_dummy_RP_02i[14];
extern char str_VERSTEIGERUNG_INTRO_s_00[27];
extern char str_VERSTEIGERUNG_INTRO_s[24];
#if defined(REBREW_GOLD)
#define AUCTION_ADDR(tl, gold, de) (gold)
#elif defined(REBREW_GOLDDETL)
#define AUCTION_ADDR(tl, gold, de) (de)
#else
#define AUCTION_ADDR(tl, gold, de) (tl)
#endif

/* ADDRESS: GOLDTL 0x004e33a0 */
/* ADDRESS: GOLDDETL 0x004cfdb0 */
/* ADDRESS: GOLDDE 0x004e1a80 */
void cut_RunAuction(int* arg)
{
	int i;
	int best;
	int bidCount;
	Building4e33a0* proto;
	int other;
	int found;
	int foundName;
	int variant;
	int script;
	int npc;
	int who;
	int* bidPtr;
	void* npc2;
	char temp[0x200];
	char line[0x40];
	char name[0x40];
	int objs[8];
	int bidders[8];
	AUCTION_BIDS bids;
	int escBehavior;
	float bid[4];
	int auctioneer;
	int bank_comments;
	int bank_intro;
	int dlg;
	int start;
	int done;
	int besti;
	int building;
	char label[3];
	int bank_bids;
	int round;
	int result;

	building = (int) gm_StartFilteredEntitySearch(1, 1, arg[0x7c / 4]);
	besti = -1;
	bid[0] = 0.0f;
	bid[1] = 0.0f;
	bid[2] = 0.0f;
	bid[3] = 0.0f;
	result = cut_RandMod(3);
	msx_StartMusicIfAllowed(0);
	if (building == 0) {
		return;
	}
	proto = &((Building4e33a0*) lpGebaeudePROT)[*(unsigned char*) building];
	if (proto->kind == 0x0b) {
		sprintf(name, str_fmt_s, "WALDSTUECK");
	}
	else if (proto->kind == 0x0d) {
		sprintf(name, str_fmt_s, "MINE");
	}
	else if (proto->kind == 0x0c) {
		sprintf(name, str_fmt_s, "STEINBRUCH");
	}
	else {
		return;
	}
	bids.price = arg[0x80 / 4];
	bids.auctioneer = arg[0x7c / 4];
	bids.count = *(unsigned char*) (((char*) arg) + 0x30);
	for (i = 0; i < *(unsigned char*) (((char*) arg) + 0x30); i++) {
		bids.states[i] = 0;
		bidders[i] = gm_LookupEntityRecordById(arg[0x34 / 4 + i]);
		bids.states[i] = bidders[i] != 0 ? 0 : -1;
		bids.ids[i] = arg[0x34 / 4 + i];
	}
	for (; i < 8; i++) {
		bids.states[i] = 0;
		bids.ids[i] = -1;
		bidders[i] = 0;
	}
	bank_intro = (int) sb_LoadLocalizedSampleBankIfAllowed("VERSTEIGERUNG_INTRO.sbf", 0);
	bank_bids = (int) sb_LoadLocalizedSampleBankIfAllowed("VERSTEIGERUNG_GEBOTE.sbf", 0);
	bank_comments = (int) sb_LoadLocalizedSampleBankIfAllowed("VERSTEIGERUNG_KOMMENTARE.sbf", 0);
	cut_StartSceneCutscene("Versteigerung.ed3");
	npc = (int) d3_FindSceneObject(0, 0x40, 0, "ub_STAFELEI");
	if (npc != 0) {
		if (proto->kind == 0x0b) {
			SelectTextureSet(npc, *(int*) ((char*) npc + 0x1cc), 0, 1);
		}
		else if (proto->kind == 0x0c) {
			SelectTextureSet(npc, *(int*) ((char*) npc + 0x1cc), 1, 1);
		}
		else if (proto->kind == 0x0d) {
			SelectTextureSet(npc, *(int*) ((char*) npc + 0x1cc), 2, 1);
		}
	}
	if (result == 0) {
		result = -5;
		sprintf(line, str_fmt_s, "buerger3_DICKER");
		sprintf(label, str_fmt_s, "M1");
	}
	else if (result == 1) {
		result = -4;
		sprintf(line, str_fmt_s, "wirt2_DICKER");
		sprintf(label, str_fmt_s, "M2");
	}
	else {
		result = -2;
		sprintf(line, str_fmt_s, "buergerin2_FRAU");
		sprintf(label, str_fmt_s, "W1");
	}
	npc = (int) d3_FindSceneObject(0, 0x100, 0, "dummy_AUKTIONATOR");
	if (npc != 0) {
		d3_TransformPoint(npc, npc + 0x4c, bid);
	}
	auctioneer = (int) cut_CreateCharacterAtPosition(line, bid);
	if (auctioneer != 0) {
		ch_SetToDummy(auctioneer, npc);
		strcpy((char*) auctioneer + 8, "Auktionator");
		strcpy(*(char**) ((char*) auctioneer + 0x34), "Auktionator");
	}
	for (i = 0; i < *(unsigned char*) (((char*) arg) + 0x30); i++) {
		sprintf(temp, str_dummy_RP_02i, i);
		npc2 = d3_FindSceneObject(0, 0x100, 0, temp);
		if (npc2 != 0) {
			d3_TransformPoint((int) npc2, (int) npc2 + 0x4c, bid);
		}
		who = bidders[i];
		if (who != 0 && (foundName = (int) gm_SelectEntityHeadSet(*(unsigned short*) who)) != 0) {
			sprintf(temp, str_fmt_s, (char*) (foundName + 4));
		}
		else {
			foundName = cut_RandMod(3);
			if (foundName == 1) {
				strcpy(temp, "buerger_MANN");
			}
			else if (foundName == 2) {
				strcpy(temp, "buerger2_MANN");
			}
			else {
				strcpy(temp, "handwerker3_MANN");
			}
		}
		if (who != 0) {
			objs[i] = (int) cut_CreateCharacterAtPosition(temp, bid);
			ch_SetToDummy(objs[i], (int) npc2);
		}
		else {
			objs[i] = 0;
		}
	}
	escBehavior = (int) evt_StartGfxScript("cutscenes\\auktion\\behavior_auktionator.esc", (int) str_empty);
	script = (int) evt_StartGfxScript("cutscenes\\auktion\\Enterfly_auktion.esc", (int) str_empty);
	sprintf(temp, str_VERSTEIGERUNG_INTRO_s_00, label);
	d3snd_QueueSoundIfAllowed(-7, bank_intro, temp, -1, 0);
	sprintf(temp, str_VERSTEIGERUNG_INTRO_s, name);
	variant = cut_RandMod(3);
	d3snd_QueueSoundIfAllowed(result, bank_intro, temp, variant, 500);
	dlg = (int) d2_LoadForm(0, 0, "cutscenes\\pacht_main");
	if (cut_SkipMode != 0) {
		d2_SetFormVisibility(dlg, 0);
	}
	d2_CenterForm(dlg, 3);
	d2_SetForm(dlg, 0);
	io_AppendText((void*) 0x1aa2, (void*) building, (void*) bids.price);
	cut_WaitForScript(script);
	for (round = 0, done = 0; round < 5; round++) {
		if (done != 0) {
			break;
		}
		start = 10 - round;
		best = 0;
		bidCount = 0;
		bids.countdown = start;
		cut_RunTurnRound((int) arg, bids.states);
		if (start > 6 && cut_RandMod(3) != 0) {
			d3snd_QueueSoundIfAllowed(
				cut_RandMod(4) != 0 ? -4 : -2,
				bank_comments,
				"_VERSTEIGERUNG_KOMMENTARE",
				cut_RandMod(6),
				cut_RandMod(0x200) + 0x32
			);
		}
		for (i = 0; i < *(unsigned char*) (((char*) arg) + 0x30); i++) {
			if (((AUCTION_SLOT*) cut_TrialVerdicts)[i].active != 0 && bidders[i] != 0) {
				bids.states[i] = ((AUCTION_SLOT*) cut_TrialVerdicts)[i].bid;
				if (best < bids.states[i]) {
					best = bids.states[i];
					besti = i;
					bids.price = bids.states[besti];
				}
				bidCount++;
			}
			else {
				bids.states[i] = -1;
			}
		}
		if (bidCount < 2) {
			done = 1;
		}
		else if (start > 6) {
			if (bidCount < *(unsigned char*) (((char*) arg) + 0x30) >> 1) {
				d3snd_QueueSoundIfAllowed(result, bank_bids, "_VERSTEIGERUNG_GEBOTE", cut_RandMod(4) + 2, 250);
			}
			else {
				d3snd_QueueSoundIfAllowed(result, bank_bids, "_VERSTEIGERUNG_GEBOTE", cut_RandMod(2), 250);
			}
			bids.price += 0x20;
			d2_SetForm(dlg, 0);
			io_AppendText(
				(void*) 0x1aa3,
				(void*) building,
				(void*) (round + 2),
				(void*) 5,
				(void*) bidCount,
				(void*) bids.states[besti]
			);
		}
		cut_WaitTicks(5);
	}
	if (besti > -1) {
		int price;
		int time;

		bidPtr = &bids.states[besti];
		price = *bidPtr;
		time = gm_GameTime.a;
		d3snd_QueueSoundIfAllowed(result, bank_bids, "_VERSTEIGERUNG_GEBOTE", 6, 200);
		d2_SetForm(dlg, 0);
		who = bidders[besti];
		io_AppendText((void*) 0x1aa4, (void*) (*(unsigned short*) who), (void*) bids.price);
		if (arg[3] == ((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id) {
			found = 0;
			for (i = 0; i < 0x300; i++) {
				if (*((char*) gm_EntitySlotTable + i * 0x21c + 0x166) == 0x0b) {
					found = (int) ((char*) gm_EntitySlotTable + i * 0x21c);
					break;
				}
			}
			cm_BeginPacketFieldDelta((char*) building, *(int*) ((char*) building + 1));
			cm_AppendPacketFieldDelta(4, 1, 0x69, &price);
			cm_AppendPacketFieldDelta(4, 1, 0x6d, &time);
			cm_RequestChangeAttribute();
			cm_SendSetGebBesitzer(
				*(int*) ((char*) building + 1),
				*(int*) (gm_CityEntity + 4),
				*(int*) ((char*) who + 4)
			);
			other = gm_GetGuildHall(1);
			other = gm_QueryEntities(*(int*) ((char*) other + 0x5d), 2, 6, 0, 0x115);
			if (who == found) {
				cm_RequestTransferCurrencyNoKill(
					*(int*) ((char*) other + 2),
					*(int*) ((char*) who + 4),
					0,
					(*bidPtr **(float*) &flt_0_9)
				);
			}
			else if (found != 0) {
				cm_RequestTransferCurrencyNoKill(
					*(int*) ((char*) other + 2),
					*(int*) ((char*) who + 4),
					0,
					(*bidPtr **(float*) &flt_0_9)
				);
				cm_RequestTransferCurrencyNoKill(
					((ENTITY_SLOT*) found)->entity_id.s32,
					*(int*) ((char*) who + 4),
					0,
					(*bidPtr *flt_0_1)
				);
			}
			else {
				cm_RequestTransferCurrencyNoKill(
					*(int*) ((char*) other + 2),
					*(int*) ((char*) who + 4),
					0,
					*bidPtr
				);
			}
		}
	}
	else {
		d3snd_QueueSoundIfAllowed(result, bank_bids, "_VERSTEIGERUNG_GEBOTE", 7, 200);
		d2_SetForm(dlg, 0);
		io_AppendText((void*) 0x1aa5, (void*) building);
		if (arg[3] == ((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id) {
			cm_SendSetGebBesitzer(
				*(int*) ((char*) building + 1),
				*(int*) (gm_CityEntity + 4),
				*(int*) (gm_CityEntity + 4)
			);
		}
	}
	d3snd_QueueSoundIfAllowed(result, bank_bids, "_VERSTEIGERUNG_GEBOTE", 8, 500);
	cut_WaitForScript((int) evt_StartGfxScript("cutscenes\\auktion\\Auktion_Outro.esc", (int) str_empty));
	d2_DestroyForm(dlg);
	cut_FadeToBlack();
	evt_StopScriptIfActive(escBehavior);
	cut_WaitForScript(escBehavior);
	for (i = 0; i < *(unsigned char*) ((char*) arg + 0x30); i++) {
		if (objs[i] != 0) {
			cut_DestroyActiveCharacter(objs[i]);
		}
	}
	if (auctioneer != 0) {
		cut_DestroyActiveCharacter(auctioneer);
	}
	cut_CleanupCutscene();
	d3snd_StopTrackedVoices();
	cut_UnloadSampleBank(bank_intro);
	cut_UnloadSampleBank(bank_bids);
	cut_UnloadSampleBank(bank_comments);
	msx_RestoreMusicIfAllowed();
}
