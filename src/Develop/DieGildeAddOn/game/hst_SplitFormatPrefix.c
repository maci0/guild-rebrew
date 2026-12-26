/* clang-format off */
#include <string.h>
/* clang-format on */

typedef int (*HST_HANDLER)();

int hst_HandleBuergermeister(int, int*, int, char*, void*);
int hst_HandleBischof(int, int*, int, char*, void*);
int hst_HandleRndGildenmeister(int, int*, int, char*, void*);
int hst_HandleRndAmtstraegerin(int, int*, int, char*, void*);
int hst_HandleRndAmtstraeger(int, int*, int, char*, void*);
int hst_HandleRndAmtsperson(int, int*, int, char*, void*);
int hst_SelectRichestPerson(int, int*, int, char*, void*);
int hst_HandleBestesWirtshaus(int, int, int, char*, int);
int hst_HandleGeld(int, int, int, char*, int);
int hst_HandleStadtkasse(int, int, int, char*, int);
int hst_HandleRndKirchenberuf(int, int*, int, char*, void*);
int hst_HandleRndReich(int, int*, int, char*, void*);
int hst_HandleRndNpcEinwohner(int, int, int, char*, int);
int hst_HandleRndHandelsherr(int, int*, int, char*, void*);
int hst_HandleRndSpieler(int, int*, int, char*, void*);

int hst_HandleFest(int, int, char*);
int hst_HandleBelagerungStart(void);
int hst_HandleAufstand(void);
int hst_CmdBrand(void);
int hst_HandleWirbelsturm(void);
int hst_CmdStadtkasse(int, int, char*);
int hst_HandleVermoegenSteuer(int, int, char*);
int hst_HandleVermoegen(int*, int, char*);
int hst_HandleAnsehenBeiAmtstraegern(int*, int, char*);
int hst_HandleKillPlayer(char*, int);
int hst_HandleStrafeHinrichtung(int*, int, char*);
int hst_HandleStrafeKerker(int*, int, char*);
int hst_CmdAmtstraegerInventarPlus(int, int, char*);
int hst_HandleGesetz(int, int, char*);
int hst_HandleGesetzRel(int, int, char*);
int hst_HandleFaithChange(int, int, char*);
int hst_HandleAufruhr(void);
int hst_HandleGildensitzeBrach(int, int, char*);
int hst_AdjustMarketCategoryPrices(int, int, char*);
int hst_HandleMercenaryPlunder(void);
int hst_CmdSoeldnerMarodieren(void);
int hst_CmdFernhandelRaubritter(int, int, char*);
int hst_SendPlayerRoundNotice(void);
int gm_SendPlayerMorningEvents(void);
int hst_TriggerDueEvent(void);
int gm_ParsePlagueCommand(int, int, char*);
int hst_CmdInventarPlus(char*, int, char*);

int hst_HistoryTextBase = 0xffffffff;
int hst_HistoryTextSize = -1;
int hst_HistoryTextCursor = -1;
int hst_DueEventStartOffset = -1;
int hst_DueEventEndOffset = -1;
int hst_DueEventReadOffset = -1;

/* ADDRESS: GOLDTL 0x0067fcb8 */
/* ADDRESS: GOLD 0x00601050 */
/* ADDRESS: GOLDDETL 0x0062a308 */
char hst_CommandNames[27][64] = {
	"FEST",
	"BELAGERUNG_START",
	"AUFSTAND",
	"BRAND",
	"WIRBELSTURM",
	"STADTKASSE",
	"VERMOEGEN_STEUER",
	"VERMOEGEN",
	"ANSEHEN_BEI_AMTSTRAEGERN",
	"KILL_PLAYER",
	"STRAFE_HINRICHTUNG",
	"STRAFE_KERKER",
	"AMTSTRAEGER_INVENTAR_PLUS",
	"GESETZ",
	"GESETZ_REL",
	"GLAUBENSWECHSEL",
	"AUFRUHR",
	"GILDENSITZE_BRACH",
	"NACHFRAGE",
	"SOELDNER_PLUENDERN",
	"SOELDNER_MARODIEREN",
	"FERNHANDEL_RAUBRITTER",
	"SPENDE_ANSEHEN",
	"BETEILIGUNG",
	"KOMMENTARE",
	"PEST",
	"INVENTAR_PLUS",
};

/* ADDRESS: GOLDTL 0x00680378 */
/* ADDRESS: GOLD 0x00601710 */
/* ADDRESS: GOLDDETL 0x0062a9c8 */
char hst_ContextNames[15][64] = {
	"BUERGERMEISTER",
	"BISCHOF",
	"RND_GILDENMEISTER",
	"RND_AMTSTRAEGERIN",
	"RND_AMTSTRAEGER",
	"RND_AMTSPERSON",
	"REICHSTER_EINWOHNER",
	"BESTES_WIRTSHAUS",
	"GELD",
	"STADTKASSE",
	"RND_KIRCHENBERUF",
	"RND_REICH",
	"RND_NPC_EINWOHNER",
	"RND_HANDELSHERR",
	"RND_SPIELER",
};

/* ADDRESS: GOLDTL 0x00680738 */
/* ADDRESS: GOLDDETL 0x0062ad88 */
/* ADDRESS: GOLD 0x00601ad0 */
/* ADDRESS: GOLDDE 0x00601af0 */
char hst_ContextSelectors[3][5] = {"_NEW", "_USE", "_REL"};
char hst_ContextModeSelectors[3][5] = {"_SET", "_USE"};

/* In the order of hst_ContextNames. */
/* ADDRESS: GOLDTL 0x00680758 */
/* ADDRESS: GOLDDETL 0x0062ada8 */
/* ADDRESS: GOLD 0x00601af0 */
/* ADDRESS: GOLDDE 0x00601b10 */
HST_HANDLER hst_ContextHandlers[15] = {
	hst_HandleBuergermeister,
	hst_HandleBischof,
	hst_HandleRndGildenmeister,
	hst_HandleRndAmtstraegerin,
	hst_HandleRndAmtstraeger,
	hst_HandleRndAmtsperson,
	hst_SelectRichestPerson,
	hst_HandleBestesWirtshaus,
	hst_HandleGeld,
	hst_HandleStadtkasse,
	hst_HandleRndKirchenberuf,
	hst_HandleRndReich,
	hst_HandleRndNpcEinwohner,
	hst_HandleRndHandelsherr,
	hst_HandleRndSpieler,
};

/* Handlers of the history commands, in the order of hst_CommandNames. */
/* ADDRESS: GOLDTL 0x00680798 */
/* ADDRESS: GOLDDETL 0x0062ade8 */
/* ADDRESS: GOLD 0x00601b30 */
/* ADDRESS: GOLDDE 0x00601b50 */
void* hst_CommandCallbacks[27] = {
	(void*) hst_HandleFest,
	(void*) hst_HandleBelagerungStart,
	(void*) hst_HandleAufstand,
	(void*) hst_CmdBrand,
	(void*) hst_HandleWirbelsturm,
	(void*) hst_CmdStadtkasse,
	(void*) hst_HandleVermoegenSteuer,
	(void*) hst_HandleVermoegen,
	(void*) hst_HandleAnsehenBeiAmtstraegern,
	(void*) hst_HandleKillPlayer,
	(void*) hst_HandleStrafeHinrichtung,
	(void*) hst_HandleStrafeKerker,
	(void*) hst_CmdAmtstraegerInventarPlus,
	(void*) hst_HandleGesetz,
	(void*) hst_HandleGesetzRel,
	(void*) hst_HandleFaithChange,
	(void*) hst_HandleAufruhr,
	(void*) hst_HandleGildensitzeBrach,
	(void*) hst_AdjustMarketCategoryPrices,
	(void*) hst_HandleMercenaryPlunder,
	(void*) hst_CmdSoeldnerMarodieren,
	(void*) hst_CmdFernhandelRaubritter,
	(void*) hst_SendPlayerRoundNotice,
	(void*) gm_SendPlayerMorningEvents,
	(void*) hst_TriggerDueEvent,
	(void*) gm_ParsePlagueCommand,
	(void*) hst_CmdInventarPlus,
};

/* ADDRESS: GOLDDETL 0x0049c3a0 */
/* ADDRESS: GOLDDE 0x004adf40 */
void hst_SplitFormatPrefix(char* src, char* out, int* consumed, int* rest)
{
	int dashes;
	char prev;
	char* p;
	char* dst;

	dst = out;
	dashes = 0;
	prev = ' ';
	p = src;
	while (*p != 0 && dashes < 2) {
		if (*p == '-') {
			dashes++;
		}
		else if (*p == '%') {
			if (prev == ' ') {
				*dst++ = *p;
			}
			else {
				*dst++ = ' ';
				*dst++ = prev = *p;
			}
		}
		else {
			prev = *p;
			*dst++ = *p;
		}
		p++;
	}
	*consumed = p - src;
	*rest = strlen(p);
}

typedef struct {
	int entity_id;
	int context_index;
} HST_GROUP_SLOT_PAIR;

typedef struct {
	int enabled;
	HST_GROUP_SLOT_PAIR e[8];
} HST_GROUP_SLOT_DESC;

extern char hst_HistoryGroups[272];

/* ADDRESS: GOLDTL 0x004ae0f0 */
/* ADDRESS: GOLDDETL 0x0049c410 */
/* ADDRESS: GOLDDE 0x004adfb0 */
/* ADDRESS: GOLD 0x004adfb0 */
int hst_IsCandidateUnlisted(int id)
{
	int j;
	int i;

	for (j = 0; j < 4; j++) {
		for (i = 0; i < 8; i++) {
			if (((HST_GROUP_SLOT_DESC*) hst_HistoryGroups)[j].e[i].entity_id == id) {
				return 0;
			}
		}
	}
	return 1;
}
