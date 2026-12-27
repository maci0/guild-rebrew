/* clang-format off */
#include <stdlib.h>
#include "DieGildeAddOn/windows/windows_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/sound.h"
#include "Develop/Units/vfs/vfs.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/hourly_weather.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/Units/Msx/client_sound.h"
#include "Develop/Units/Msx/id_group.h"
#include "Develop/client_types.h"
#include <stdio.h>
#include <string.h>
#include "Develop/DieGildeAddOn/game/game_player.h"
/* clang-format on */

#define dbl_2600 2600.0f
#define flt_889 88.9f
#define flt_64 (64.0f)

typedef struct D3SND_VOICE_NODE D3SND_VOICE_NODE;

struct D3SND_VOICE_NODE {
	char** voice;
	unsigned int delay;
	int started;
	D3SND_VOICE_NODE* next;
};

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
typedef struct ACTIVE_VOICE_NODE ACTIVE_VOICE_NODE;

struct ACTIVE_VOICE_NODE {
	int* voiceKey;
	int f4;
	int f8;
	ACTIVE_VOICE_NODE* next;
};

#endif
typedef struct D3SND_VOICE_NODE_d3snd_UpdateVoiceQueue D3SND_VOICE_NODE_d3snd_UpdateVoiceQueue;

struct D3SND_VOICE_NODE_d3snd_UpdateVoiceQueue {
	char** voice;
	unsigned int delay;
	int started;
	struct D3SND_VOICE_NODE_d3snd_UpdateVoiceQueue* next;
};

/* SIZE 0xc */
typedef struct {
	float probability;
	float volume;
	int interval;
} D3SND_WIND_SEASON;

/* An animal call: chance per check, volume, number of samples, pause and last start in ticks. SIZE 0x14 */
typedef struct {
	float probability;
	float volume;
	int sample_count;
	int interval;
	int last_tick;
} AMBIENT_CALL;

typedef struct {
	unsigned char kind;
	unsigned char unknown01[0x24c];
} BUILDING_ROW;

/* entry of the 0x21c-stride table at 0x7f4ca0 */
typedef struct {
	int slot_header_word;
	unsigned int entity_id;
	char health;
	char gender;
	char remaining_slot_fields[0x21c - 10];
} VOICE_ENTITY_RECORD;

int sb_StartVoice(char**, int, int);
int sb_CheckVoicePlaying(char**);

#define gm_GameTimeHour (*(int*) &(*(unsigned short*) ((char*) &gm_ClockTimestampNow + 0x4)))
int gm_GetSeason(int* p);
int* sb_PlayVoice(char* bank, char* name, int loop, int pan, int vol, int a, int b);
int sb_SetVoiceVolume(int* voice, int vol);
void sb_StopVoice(int* voice, int fade);
int _ftol(void);
int ch_CountCharactersNear(int a, int b, char* buf, int d);
void d3_TransformPoint(int a, int b, char* buf);
void d3snd_SetSourceVolume(int a, int b);
unsigned short* gm_StartFilteredEntitySearch(int, ...);
unsigned short gm_RandomMod(int);
int sb_PreparePrioritizedVoice(int bank, char* sample_name, int priority);
int sb_PrepareVoice(int bank, char* sample_name);
int d3snd_PrepareVoiceSample(int code, int bank, char* text, int variation);
int d3snd_TrackQueuedVoice(char* voice, int queue_delay);
int sb_LoadSampleBank(char*, int);
double gm_RandomFloat01(void);
float gm_CalcEntityFavor(unsigned int entity_id, unsigned int target_id, unsigned int flags);
int gm_CollectBuildingStock(void*, void*, int);
int gm_CollectStockEntries(void*, void*, int);
void d3snd_PlaySource(int, int, int, int);

float d3snd_VoiceVolumeScale = 1.0f;
/* Wind gust sample names: three 50-byte slots directly before the wind
 * probability/volume/interval rows (GoldTL 0x681758, GOLDDETL 0x62bda8, Gold 0x602af0). */
char d3snd_WindNames[3][50] = {"Boehe_Leicht_s", "Boehe_Mittel_s", "Boehe_Stark_s"};
D3SND_WIND_SEASON d3snd_WindSeasons[4] = {
	{0.7f, 0.5f, 16000},
	{0.3f, 0.2f, 27000},
	{0.9f, 0.6f, 12000},
	{0.5f, 0.4f, 20000},
};
/* Five calls for each season; the first is the birds', the second the crickets'. */
AMBIENT_CALL gm_AmbientCalls[4][5] = {
	{
		{0.9f, 0.7f, 2, 4000, 0},
		{0.45f, 0.3f, 2, 7000, 0},
		{0.4f, 0.5f, 2, 30000, 0},
		{0.5f, 0.6f, 0, 27000, 0},
		{0.6f, 0.6f, 0, 20000, 0},
	},
	{
		{0.7f, 0.7f, 2, 5000, 0},
		{0.9f, 0.7f, 4, 5000, 0},
		{0.7f, 0.5f, 2, 20000, 0},
		{0.6f, 0.6f, 0, 25000, 0},
		{0.9f, 0.6f, 0, 17000, 0},
	},
	{
		{0.3f, 0.25f, 1, 17000, 0},
		{0.2f, 0.2f, 1, 18000, 0},
		{0.8f, 0.5f, 2, 12000, 0},
		{0.3f, 0.6f, 0, 20000, 0},
		{0.6f, 0.6f, 0, 20000, 0},
	},
	{
		{0.15f, 0.2f, 1, 30000, 0},
		{0.0f, 0.0f, 1, 500000, 0},
		{0.2f, 0.4f, 2, 23000, 0},
		{0.2f, 0.5f, 0, 22000, 0},
		{0.4f, 0.5f, 0, 20000, 0},
	},
};
float msx_MusicFrequency = 0.5f;
/* ADDRESS: GOLDTL 0x006819b8 */
/* ADDRESS: GOLD 0x00602d50 */
/* ADDRESS: GOLDDETL 0x0062c008 */
MSX_LOCATION_TRACK_MAP msx_LocationTrackTable[45] = {
	{7, 0, -1, {"cd1\\LichtUndGnade.mp3", "cd1\\Moenchsgesang.mp3", "cd1\\Sakral.mp3", "cd2\\AmKuehlenGrabe.mp3"}},
	{2, 23, -1, {"cd1\\AufDemBall.mp3"}},
	{2, 20, -1, {"cd1\\FinsterePlaene.mp3", "cd1\\RuestetEuch.mp3", "cd1\\FinstererPriester.mp3"}},
	{2, 19, -1, {"cd1\\Rittersleut.mp3", "cd1\\Burgfraeulein.mp3"}},
	{2, 21, -1, {"cd2\\DerSeuchenzug.mp3", "cd1\\ImDunklenTann.mp3"}},
	{2, 24, -1, {"cd1\\AufDemBall.mp3"}},
	{2, 22, -1, {"cd1\\finsterePlaene.mp3"}},
	{22, 0, -1, {"cd1\\AufspielZumTanz.mp3", "cd1\\ZurSommerzeit.mp3", "cd2\\KraeuterUndPhiolen.mp3"}},
	{19, 0, -1, {"cd1\\RuestetEuch.mp3", "cd1\\ImDunklenTann.mp3", "cd1\\Flucht.mp3", "cd1\\Rittersleut.mp3"}},
	{4, 0, -1, {"cd1\\FinsterePlaene.mp3", "cd1\\Flucht.mp3", "cd2\\ImKerker.mp3", "cd1\\Hungerlohn.mp3"}},
	{16, 0, -1, {"cd1\\FinsterePlaene.mp3", "cd1\\flucht.mp3", "cd1\\Hungerlohn.mp3", "cd1\\ImDunklenTann.mp3"}},
	{11, 0, -1, {"cd1\\BeiDerQuelle.mp3", "cd1\\ImDunklenTann.mp3"}},
	{13, 0, 2, {"cd1\\Immerkalt.mp3"}},
	{13, 0, 3, {"cd1\\Immerkalt.mp3"}},
	{13, 0, -1, {"cd1\\Hungerlohn.mp3"}},
	{12, 0, 2, {"cd1\\Immerkalt.mp3"}},
	{12, 0, 3, {"cd1\\Immerkalt.mp3"}},
	{12, 0, -1, {"cd1\\Hungerlohn.mp3"}},
	{28, 0, -1, {""}},
	{14, 0, -1, {"cd2\\DasParfuem.mp3", "cd2\\DerFernhaendler.mp3", "cd2\\KraeuterUndPhiolen.mp3"}},
	{8, 0, -1, {"cd2\\KraeuterUndPhiolen.mp3", "cd2\\DasParfuem.mp3", "cd2\\DerFernhaendler.mp3"}},
	{6, 0, -1, {"cd2\\ArmerDelinquent.mp3", "cd2\\ImKerker.mp3"}},
	{18, 0, -1, {"cd1\\DieTaeglichMueh.mp3", "cd1\\Hungerlohn.mp3", "cd2\\AufDemMarkt.mp3"}},
	{18, 0, 2, {"cd1\\ImmerKalt.mp3", "cd1\\DieTaeglichMueh.mp3", "cd1\\Hungerlohn.mp3", "cd2\\AufDemMarkt.mp3"}},
	{18, 0, 3, {"cd1\\ImmerKalt.mp3", "cd1\\DieTaeglichMueh.mp3", "cd1\\Hungerlohn.mp3", "cd2\\AufDemMarkt.mp3"}},
	{20, 0, -1, {"cd1\\DieTaeglichMueh.mp3", "cd1\\Hungerlohn.mp3", "cd2\\AufDemMarkt.mp3"}},
	{20, 0, 2, {"cd1\\ImmerKalt.mp3", "cd1\\DieTaeglichMueh.mp3", "cd1\\Hungerlohn.mp3", "cd2\\AufDemMarkt.mp3"}},
	{20, 0, 3, {"cd1\\ImmerKalt.mp3", "cd1\\DieTaeglichMueh.mp3", "cd1\\Hungerlohn.mp3", "cd2\\AufDemMarkt.mp3"}},
	{21, 0, -1, {"cd1\\DieTaeglichMueh.mp3", "cd1\\Hungerlohn.mp3", "cd2\\AufDemMarkt.mp3"}},
	{21, 0, 2, {"cd1\\ImmerKalt.mp3", "cd1\\DieTaeglichMueh.mp3", "cd1\\Hungerlohn.mp3", "cd2\\AufDemMarkt.mp3"}},
	{21, 0, 3, {"cd1\\ImmerKalt.mp3", "cd1\\DieTaeglichMueh.mp3", "cd1\\Hungerlohn.mp3", "cd2\\AufDemMarkt.mp3"}},
	{5, 0, -1, {"cd2\\DerFernhaendler.mp3", "cd2\\ZumGutenEnd.mp3", "cd1\\mauerundtor.mp3"}},
	{9, 0, -1, {"cd2\\DerFernhaendler.mp3", "cd2\\ZumGutenEnd.mp3", "cd1\\mauerundtor.mp3"}},
	{15, 0, -1, {"cd1\\AufDemBall.mp3", "cd2\\Hochzeit.mp3", "cd1\\mauerundtor.mp3"}},
	{23, 0, -1, {"cd1\\AufDemBall.mp3", "cd2\\Hochzeit.mp3"}},
	{24, 0, -1, {"cd1\\AufDemBall.mp3", "cd2\\Hochzeit.mp3"}},
	{25, 0, -1, {"cd1\\AufDemBall.mp3", "cd2\\Hochzeit.mp3"}},
	{26, 0, -1, {"cd1\\AufDemBall.mp3", "cd2\\Hochzeit.mp3"}},
	{29,
	 0,
	 -1,
	 {"CD3\\DuestresGemaeuer.mp3",
	  "CD3\\DunkleMondesnacht.mp3",
	  "CD2\\AmKuehlenGrabe.mp3",
	  "CD1\\FinstrerPriester.mp3",
	  "CD3\\Grabesklang.mp3",
	  "CD2\\DerSeuchenzug.mp3"}},
	{31,
	 0,
	 -1,
	 {"CD3\\DerStolzenTraum.mp3",
	  "CD3\\Vagabundentanz.mp3",
	  "CD3\\SchmerzlichErinnerung.mp3",
	  "CD1\\ImDunklenTann.mp3",
	  "CD1\\BeiDerQuelle.mp3",
	  "CD1\\AufspielZumTanz.mp3"}},
	{32,
	 0,
	 -1,
	 {"CD3\\MitFlinkemStich.mp3",
	  "CD3\\Medley.mp3",
	  "CD2\\DasParfum.mp3",
	  "CD2\\DerFernhaendler.mp3",
	  "CD2\\Hochzeit.mp3",
	  "CD1\\AufDemBall.mp3"}},
	{30,
	 587,
	 -1,
	 {"CD2\\ZumGutenEnd.mp3", "cd2\\DasParfuem.mp3", "cd2\\KraeuterUndPhiolen.mp3", "CD2\\DerFernhaendler.mp3"}},
	{30,
	 598,
	 -1,
	 {"CD3\\BurgUndFeste.mp3",
	  "CD3\\Heldenglanz.mp3",
	  "CD2\\Krieg.mp3",
	  "CD2\\Satisfaktion.mp3",
	  "CD1\\AufDenStrassen.mp3",
	  "CD1\\FinsterePlaene.mp3"}},
	{30,
	 614,
	 -1,
	 {"CD2\\ArmerDelinquent.mp3",
	  "CD2\\DerSeuchenzug.mp3",
	  "CD1\\FinstererPriester.mp3",
	  "CD1\\FinsterePlaene.mp3",
	  "CD1\\AufDemBall.mp3",
	  "CD3\\Heldenglanz.mp3"}},
	{0, 0, -1, {""}},
};
/* ADDRESS: GOLDTL 0x00688118 */
/* ADDRESS: GOLD 0x006094b0 */
/* ADDRESS: GOLDDETL 0x00632768 */
IdGroup msx_LocationTrackGroups[26] = {
	{{7, 0, 0, 0}, "", -20, 0, 0},    {{2, 0, 0, 0}, "", -20, 0, 0},  {{22, 0, 0, 0}, "", -20, 0, 0},
	{{19, 0, 0, 0}, "", -20, 0, 0},   {{4, 0, 0, 0}, "", -20, 0, 0},  {{16, 0, 0, 0}, "", -20, 0, 0},
	{{11, 0, 0, 0}, "", -20, 0, 0},   {{13, 0, 0, 0}, "", -20, 0, 0}, {{12, 0, 0, 0}, "", -20, 0, 0},
	{{28, 0, 0, 0}, "", -20, 0, 0},   {{14, 8, 0, 0}, "", -20, 0, 0}, {{6, 0, 0, 0}, "", -20, 0, 0},
	{{18, 20, 21, 0}, "", -20, 0, 0}, {{5, 0, 0, 0}, "", -20, 0, 0},  {{9, 0, 0, 0}, "", -20, 0, 0},
	{{15, 0, 0, 0}, "", -20, 0, 0},   {{23, 0, 0, 0}, "", -20, 0, 0}, {{24, 0, 0, 0}, "", -20, 0, 0},
	{{25, 0, 0, 0}, "", -20, 0, 0},   {{26, 0, 0, 0}, "", -20, 0, 0}, {{29, 0, 0, 0}, "", -20, 0, 0},
	{{31, 0, 0, 0}, "", -20, 0, 0},   {{32, 0, 0, 0}, "", -20, 0, 0}, {{30, 0, 0, 0}, "", -20, 0, 0},
	{{9876, 0, 0, 0}, "", -20, 0, 0}, {{0, 0, 0, 0}, "", 0, 0, 0},
};
int msx_PauseStartTime = 1;
char msx_OutdoorTrackLogBuf[256] = {0};
char msx_SeasonTrackLogBuf[256] = {0};
char gm_AmbientLogBuf[256] = {0};
char msx_LocationTrackLogBuf[256] = {0};
unsigned char d3snd_AmbientEnabled = 0;
int msx_SavedTrackState = 0;
int d3snd_VoiceQueuePaused = 0;
Chan_14cc460* tp_msx_CurrentTrack = 0;
Chan_14cc460* tp_msx_BackgroundTrack = 0;
Chan_14cc460* tp_msx_MusicTrack = 0;
int msx_MusicOverrideActive = 0;
int d3snd_FanfareActive = 0;
void* snd_MarketAmbientVoice = 0;
char* d3snd_TrackedVoiceListHead = 0;
unsigned int d3snd_VoiceQueueLastTick = 0;
int d3snd_RainLastSeason = 0;
int d3snd_WindGustLastTick = 0;
int* gm_AmbientSecondaryVoice = 0;
int* gm_AmbientPrimaryVoice = 0;
int gm_AmbientLastSeason = 0;
int msx_ActiveAmbientTrackIdx = 0;
char msx_LastOutdoorTrackName[256] = {0};
char* msx_LastVisitedBuilding = 0;
char* msx_LastSelectedBuilding = 0;
int msx_PauseLengthMs = 0;
int msx_LastMusicSeason = 0;
int msx_LastLocationCheckTick = 0;
int d3snd_WorkerOrderSampleBank = 0;
int d3snd_ObjectClickSampleBank = 0;
int d3snd_WorkerClickNoiseBank = 0;
/* No code names these 4 bytes of .bss in any client. */
int d3snd_UnusedSampleBank = 0;
int d3snd_ShopGreetingSampleBank = 0;
typedef struct D3SND_RAIN_STATE {
	int time;
	int hour;
	int slice;
	short tail;
	char pad_0e[6];
	int* drip_voice;
	int pad_18;
	int* light_near_voice;
	int pad_20;
	int* medium_near_voice;
	int pad_28;
	int* heavy_near_voice;
	int pad_30;
	int* light_far_voice;
	int pad_38;
	int* medium_far_voice;
	int pad_40;
	int* heavy_far_voice;
	int pad_48;
} D3SND_RAIN_STATE;
typedef char check_d3snd_RainLastUpdateTime_size[sizeof(D3SND_RAIN_STATE) == 76 ? 1 : -1];
D3SND_RAIN_STATE d3snd_RainLastUpdateTime;

/* ADDRESS: GOLD 0x004c01b0 */
/* ADDRESS: GOLDTL 0x004c09b0 */
/* ADDRESS: GOLDDETL 0x004ae530 */
/* ADDRESS: GOLDDE 0x004c01b0 */
void d3snd_StopTrackedVoices(void)
{
	D3SND_VOICE_NODE* next;

	if (d3snd_FanfareActive != 0) {
		d3snd_FanfareActive = 0;
		msx_FadeMasterVolumeIfTrackActive(1.0f, 2000);
	}
	while ((*(D3SND_VOICE_NODE**) &d3snd_TrackedVoiceListHead) != 0) {
		next = (*(D3SND_VOICE_NODE**) &d3snd_TrackedVoiceListHead)->next;
		d3snd_SetVoiceFlag0x10((int*) (*(D3SND_VOICE_NODE**) &d3snd_TrackedVoiceListHead)->voice, 0);
		m_FreeTracked((*(D3SND_VOICE_NODE**) &d3snd_TrackedVoiceListHead));
		(*(D3SND_VOICE_NODE**) &d3snd_TrackedVoiceListHead) = next;
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004c0a10 */
void d3snd_RemoveActiveVoice(int* voiceKey)
{
	ACTIVE_VOICE_NODE* previousVoice;
	ACTIVE_VOICE_NODE* currentVoice;

	previousVoice = 0;
	for (currentVoice = (*(ACTIVE_VOICE_NODE**) &d3snd_TrackedVoiceListHead); currentVoice != 0;
		 currentVoice = currentVoice->next) {
		if (currentVoice->voiceKey == voiceKey) {
			if (previousVoice != 0) {
				previousVoice->next = currentVoice->next;
			}
			else {
				(*(ACTIVE_VOICE_NODE**) &d3snd_TrackedVoiceListHead) = currentVoice->next;
			}
			d3snd_SetVoiceFlag0x10(currentVoice->voiceKey, 0);
			m_FreeTracked(currentVoice);
			return;
		}
		previousVoice = currentVoice;
	}
}

#endif
/* ADDRESS: GOLD 0x004c0210 */
/* ADDRESS: GOLDTL 0x004c0a60 */
/* ADDRESS: GOLDDETL 0x004ae590 */
/* ADDRESS: GOLDDE 0x004c0210 */
void* d3snd_GetLastTrackedVoice(void)
{
	void* result;

	result = *(void**) ((int) &d3snd_TrackedVoiceListHead);
	if (result != 0) {
		while (*(void**) ((char*) result + 0xc) != 0) {
			result = *(void**) ((char*) result + 0xc);
		}
		return result;
	}
	return 0;
}

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x004c0a80 */
/* ADDRESS: GOLD 0x004c0230 */
/* ADDRESS: GOLDDETL 0x004ae5b0 */
/* ADDRESS: GOLDDE 0x004c0230 */
int d3snd_TrackQueuedVoice(char* voice, int queue_delay)
{
	char* queued_voice_node;
	void* last_queued_voice_node;
	int clear_size_bytes;
	int fill_byte;

	if (voice != 0) {
		queued_voice_node = m_alloc(0x10, "f3snd: snd_AddToQueue");
		if (queued_voice_node != 0) {
			clear_size_bytes = 0x10;
			fill_byte = 0;
			/* Reviewed native fill core at 0x004c0aba-0x004c0ae7. */
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (queued_voice_node);
				int fill_len_ = (int) (clear_size_bytes);

				while (fill_len_-- > 0) {
					*fill_dst_++ = (char) (fill_byte);
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
			 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
			 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because the
			 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
			mov edi, queued_voice_node ; edi = destination
			mov eax, fill_byte         ; eax = fill value
			mov ebx, clear_size_bytes  ; ebx = byte count
			mov ah, al                 ; replicate the fill byte into ah
			shl eax, 16
			mov ecx, eax               ; copy them
			shr ecx, 16
			add eax, ecx               ; eax = fill byte in all four bytes
			lea ecx, [edi+edi*2]       ; ecx = 3 * destination
			and ecx, 3                 ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx               ; bytes left after the head
			jle short L1               ; too short for the aligned path: do it all bytewise
			rep stosb                  ; fill one byte at a time
			mov ecx, ebx               ; ecx = bytes after the head
			and ebx, 3                 ; ebx = tail bytes
			shr ecx, 2                 ; ecx = whole dwords
			rep stosd                  ; fill four bytes at a time
		L1:
			add ecx, ebx               ; ecx = remaining bytes
			rep stosb                  ; fill one byte at a time
			}
			/* clang-format on */
#endif
			d3snd_SetVoiceFlag0x10((int*) voice, 1);
			*(char**) queued_voice_node = voice;
			*(int*) (queued_voice_node + 4) = queue_delay;
			last_queued_voice_node = d3snd_GetLastTrackedVoice();
			if (last_queued_voice_node != 0) {
				*(void**) ((char*) last_queued_voice_node + 0xc) = queued_voice_node;
				return 1;
			}
			d3snd_TrackedVoiceListHead = queued_voice_node;
			return 1;
		}
	}
	return 0;
}
#pragma optimize("", on)

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004c0b30 */
void d3snd_SetVoiceQueuePaused(int value)
{
	d3snd_VoiceQueuePaused = value;
}

#endif
/* ADDRESS: GOLD 0x004c02e0 */
/* ADDRESS: GOLDTL 0x004c0b40 */
/* ADDRESS: GOLDDETL 0x004ae660 */
/* ADDRESS: GOLDDE 0x004c02e0 */
void d3snd_UpdateVoiceQueue(void)
{
	struct D3SND_VOICE_NODE_d3snd_UpdateVoiceQueue* current_voice_node;
	struct D3SND_VOICE_NODE_d3snd_UpdateVoiceQueue* next_voice_node;
	unsigned int queue_clock_tick;
	int started_flag;

	if (d3snd_VoiceQueuePaused != 0) {
		return;
	}
	queue_clock_tick = gm_GameTicks + (gm_GameTicks + gm_GameTicks * 2) * 4;
	current_voice_node = (*(struct D3SND_VOICE_NODE_d3snd_UpdateVoiceQueue**) &d3snd_TrackedVoiceListHead);
	if (current_voice_node == 0) {
		return;
	}
	if (current_voice_node->started == 0) {
		if (current_voice_node->delay < queue_clock_tick - d3snd_VoiceQueueLastTick) {
			if (current_voice_node->voice != 0 && current_voice_node->voice[1] != 0) {
				started_flag = 1;
				if (strstr(current_voice_node->voice[1] + 4, "Fanfare") != 0 && d3snd_FanfareActive == 0) {
					msx_FadeMasterVolumeIfTrackActive(0.0f, 0x7d0);
					d3snd_FanfareActive = started_flag;
				}
				sb_StartVoice(
					(*(struct D3SND_VOICE_NODE_d3snd_UpdateVoiceQueue**) &d3snd_TrackedVoiceListHead)->voice,
					0,
					0
				);
				(*(struct D3SND_VOICE_NODE_d3snd_UpdateVoiceQueue**) &d3snd_TrackedVoiceListHead)->started =
					started_flag;
				d3snd_VoiceQueueLastTick = queue_clock_tick;
				return;
			}
			current_voice_node->started = 1;
			d3snd_VoiceQueueLastTick = queue_clock_tick;
			return;
		}
	}
	if (current_voice_node->started == 0) {
		return;
	}
	if (sb_CheckVoicePlaying(current_voice_node->voice) != 0) {
		return;
	}
	next_voice_node = (*(struct D3SND_VOICE_NODE_d3snd_UpdateVoiceQueue**) &d3snd_TrackedVoiceListHead)->next;
	d3snd_SetVoiceFlag0x10(
		(int*) (*(struct D3SND_VOICE_NODE_d3snd_UpdateVoiceQueue**) &d3snd_TrackedVoiceListHead)->voice,
		0
	);
	m_FreeTracked((*(struct D3SND_VOICE_NODE_d3snd_UpdateVoiceQueue**) &d3snd_TrackedVoiceListHead));
	(*(struct D3SND_VOICE_NODE_d3snd_UpdateVoiceQueue**) &d3snd_TrackedVoiceListHead) = next_voice_node;
	d3snd_VoiceQueueLastTick = queue_clock_tick;
	if (next_voice_node != 0 && next_voice_node->voice != 0 && next_voice_node->voice[1] != 0 &&
		d3snd_FanfareActive != 0 && strstr(next_voice_node->voice[1] + 4, "MausclickLinks") != 0) {
		next_voice_node = (*(struct D3SND_VOICE_NODE_d3snd_UpdateVoiceQueue**) &d3snd_TrackedVoiceListHead)->next;
		d3snd_SetVoiceFlag0x10(
			(int*) (*(struct D3SND_VOICE_NODE_d3snd_UpdateVoiceQueue**) &d3snd_TrackedVoiceListHead)->voice,
			0
		);
		m_FreeTracked((*(struct D3SND_VOICE_NODE_d3snd_UpdateVoiceQueue**) &d3snd_TrackedVoiceListHead));
		(*(struct D3SND_VOICE_NODE_d3snd_UpdateVoiceQueue**) &d3snd_TrackedVoiceListHead) = next_voice_node;
		msx_FadeMasterVolumeIfTrackActive(1.0f, 0x7d0);
		d3snd_FanfareActive = 0;
	}
}

/* ADDRESS: GOLDDETL 0x004ae7f0 */
/* ADDRESS: GOLDTL 0x004c0cd0 */
/* ADDRESS: GOLDDE 0x004c0470 */
void d3snd_UpdateRainSoundTier(void)
{
	float camera_height_above_terrain;
	float tier_rain_intensity;
	int rain_effect_count;
	float next_lower_tier_intensity;
	int scaled_rain_effect_count;
	int rain_voice_volume;
	int wind_name_index;

	if (d3_CurrentFloor != 0 && (*(char*) &d3snd_AmbientEnabled) != 0 &&
		d3snd_RainLastSeason == gm_GetSeason(((int*) &gm_ClockTimestampNow))) {
		scaled_rain_effect_count = 0;
		camera_height_above_terrain =
			*(float*) (d3_ActiveCamera + 0x50) - d3_SampleAverageTerrainHeight((float*) (d3_ActiveCamera + 0x4c));
		d3snd_RainLastUpdateTime.time = (*(int*) &gm_ClockTimestampNow);
		d3snd_RainLastUpdateTime.hour = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
		d3snd_RainLastUpdateTime.slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
		d3snd_RainLastUpdateTime.tail = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
		if ((*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4)).rain_effect != 0 &&
			(rain_effect_count =
				 *(int*) (*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4)).rain_effect) !=
				0) {
			scaled_rain_effect_count = rain_effect_count * 8;
			if (rain_effect_count >= 999) {
				if (d3snd_RainLastUpdateTime.heavy_near_voice == 0) {
					rain_voice_volume = (int) (((dbl_2600 - camera_height_above_terrain) * flt_889) / 2600.0f);
					d3snd_RainLastUpdateTime.heavy_near_voice =
						sb_PlayVoice((char*) d3snd_RainSampleBank, "StarkNah_l_01", 0, 0x3f, rain_voice_volume, 0, 0);
				}
				else {
					rain_voice_volume = (int) (((dbl_2600 - camera_height_above_terrain) * flt_889) / 2600.0f);
					sb_SetVoiceVolume(d3snd_RainLastUpdateTime.heavy_near_voice, rain_voice_volume);
				}
				if (d3snd_RainLastUpdateTime.heavy_far_voice == 0) {
					d3snd_RainLastUpdateTime.heavy_far_voice = sb_PlayVoice(
						(char*) d3snd_RainSampleBank,
						"StarkFern_l_01",
						0,
						0x3f,
						(int) ((camera_height_above_terrain * flt_889) / 2600.0f),
						0,
						0
					);
				}
				else {
					sb_SetVoiceVolume(
						d3snd_RainLastUpdateTime.heavy_far_voice,
						(int) ((camera_height_above_terrain * flt_889) / 2600.0f)
					);
				}
				if (d3snd_RainLastUpdateTime.drip_voice == 0) {
					d3snd_RainLastUpdateTime.drip_voice =
						sb_PlayVoice((char*) d3snd_RainSampleBank, "Tropfen_s", 0, 0x3f, rain_voice_volume, 0, 0x3e8);
				}
				else {
					sb_SetVoiceVolume(d3snd_RainLastUpdateTime.drip_voice, rain_voice_volume);
				}
				if (d3snd_RainLastUpdateTime.medium_near_voice != 0) {
					sb_StopVoice(d3snd_RainLastUpdateTime.medium_near_voice, 0);
					d3snd_RainLastUpdateTime.medium_near_voice = 0;
				}
				if (d3snd_RainLastUpdateTime.light_near_voice != 0) {
					sb_StopVoice(d3snd_RainLastUpdateTime.light_near_voice, 0);
					d3snd_RainLastUpdateTime.light_near_voice = 0;
				}
				if (d3snd_RainLastUpdateTime.medium_far_voice != 0) {
					sb_StopVoice(d3snd_RainLastUpdateTime.medium_far_voice, 0);
					d3snd_RainLastUpdateTime.medium_far_voice = 0;
				}
				if (d3snd_RainLastUpdateTime.light_far_voice != 0) {
					sb_StopVoice(d3snd_RainLastUpdateTime.light_far_voice, 0);
					d3snd_RainLastUpdateTime.light_far_voice = 0;
				}
			}
			else if (rain_effect_count >= 499) {
				tier_rain_intensity = (float) (rain_effect_count - 0x1f3);
				if (d3snd_RainLastUpdateTime.heavy_near_voice == 0) {
					rain_voice_volume =
						(int) ((((dbl_2600 - camera_height_above_terrain) * tier_rain_intensity) * flt_889) /
							   1300000.0f);
					d3snd_RainLastUpdateTime.heavy_near_voice =
						sb_PlayVoice((char*) d3snd_RainSampleBank, "StarkNah_l_01", 0, 0x3f, rain_voice_volume, 0, 0);
				}
				else {
					rain_voice_volume =
						(int) ((((dbl_2600 - camera_height_above_terrain) * tier_rain_intensity) * flt_889) /
							   1300000.0f);
					sb_SetVoiceVolume(d3snd_RainLastUpdateTime.heavy_near_voice, rain_voice_volume);
				}
				if (d3snd_RainLastUpdateTime.heavy_far_voice == 0) {
					d3snd_RainLastUpdateTime.heavy_far_voice = sb_PlayVoice(
						(char*) d3snd_RainSampleBank,
						"StarkFern_l_01",
						0,
						0x3f,
						(int) (((tier_rain_intensity * camera_height_above_terrain) * flt_889) * (1.0f / 1300000.0f)),
						0,
						0
					);
				}
				else {
					sb_SetVoiceVolume(
						d3snd_RainLastUpdateTime.heavy_far_voice,
						(int) (((tier_rain_intensity * camera_height_above_terrain) * flt_889) * (1.0f / 1300000.0f))
					);
				}
				next_lower_tier_intensity = 500.0f - tier_rain_intensity;
				if (d3snd_RainLastUpdateTime.medium_near_voice == 0) {
					d3snd_RainLastUpdateTime.medium_near_voice = sb_PlayVoice(
						(char*) d3snd_RainSampleBank,
						"MittelNah_l_01",
						0,
						0x3f,
						(int) ((((dbl_2600 - camera_height_above_terrain) * next_lower_tier_intensity) * flt_889) /
							   1300000.0f),
						0,
						0
					);
				}
				else {
					sb_SetVoiceVolume(
						d3snd_RainLastUpdateTime.medium_near_voice,
						(int) ((((dbl_2600 - camera_height_above_terrain) * next_lower_tier_intensity) * flt_889) /
							   1300000.0f)
					);
				}
				if (d3snd_RainLastUpdateTime.medium_far_voice == 0) {
					d3snd_RainLastUpdateTime.medium_far_voice = sb_PlayVoice(
						(char*) d3snd_RainSampleBank,
						"MittelFern_l_01",
						0,
						0x3f,
						(int) (((next_lower_tier_intensity * camera_height_above_terrain) * flt_889) / 1300000.0f),
						0,
						0
					);
				}
				else {
					sb_SetVoiceVolume(
						d3snd_RainLastUpdateTime.medium_far_voice,
						(int) (((next_lower_tier_intensity * camera_height_above_terrain) * flt_889) / 1300000.0f)
					);
				}
				if (d3snd_RainLastUpdateTime.drip_voice == 0) {
					d3snd_RainLastUpdateTime.drip_voice =
						sb_PlayVoice((char*) d3snd_RainSampleBank, "Tropfen_s", 0, 0x3f, rain_voice_volume, 0, 0xa28);
				}
				else {
					*(int*) ((char*) d3snd_RainLastUpdateTime.drip_voice + 0x18) = 0x7d0;
					sb_SetVoiceVolume(d3snd_RainLastUpdateTime.drip_voice, rain_voice_volume);
				}
				if (d3snd_RainLastUpdateTime.light_far_voice != 0) {
					sb_StopVoice(d3snd_RainLastUpdateTime.light_far_voice, 0);
					d3snd_RainLastUpdateTime.light_far_voice = 0;
				}
				if (d3snd_RainLastUpdateTime.light_near_voice != 0) {
					sb_StopVoice(d3snd_RainLastUpdateTime.light_near_voice, 0);
					d3snd_RainLastUpdateTime.light_near_voice = 0;
				}
			}
			else if (rain_effect_count >= 0x95) {
				tier_rain_intensity = (float) (rain_effect_count - 0x95);
				if (d3snd_RainLastUpdateTime.medium_near_voice == 0) {
					rain_voice_volume =
						(int) ((((dbl_2600 - camera_height_above_terrain) * tier_rain_intensity) * flt_889) /
							   910000.0f);
					d3snd_RainLastUpdateTime.medium_near_voice =
						sb_PlayVoice((char*) d3snd_RainSampleBank, "MittelNah_l_01", 0, 0x3f, rain_voice_volume, 0, 0);
				}
				else {
					rain_voice_volume =
						(int) ((((dbl_2600 - camera_height_above_terrain) * tier_rain_intensity) * flt_889) /
							   910000.0f);
					sb_SetVoiceVolume(d3snd_RainLastUpdateTime.medium_near_voice, rain_voice_volume);
				}
				if (d3snd_RainLastUpdateTime.medium_far_voice == 0) {
					d3snd_RainLastUpdateTime.medium_far_voice = sb_PlayVoice(
						(char*) d3snd_RainSampleBank,
						"MittelFern_l_01",
						0,
						0x3f,
						(int) (((tier_rain_intensity * camera_height_above_terrain) * flt_889) / 910000.0f),
						0,
						0
					);
				}
				else {
					sb_SetVoiceVolume(
						d3snd_RainLastUpdateTime.medium_far_voice,
						(int) (((tier_rain_intensity * camera_height_above_terrain) * flt_889) / 910000.0f)
					);
				}
				next_lower_tier_intensity = 350.0f - tier_rain_intensity;
				if (d3snd_RainLastUpdateTime.light_near_voice == 0) {
					d3snd_RainLastUpdateTime.light_near_voice = sb_PlayVoice(
						(char*) d3snd_RainSampleBank,
						"LeichtNah_l_01",
						0,
						0x3f,
						(int) ((((dbl_2600 - camera_height_above_terrain) * next_lower_tier_intensity) * flt_889) /
							   910000.0f),
						0,
						0
					);
				}
				else {
					sb_SetVoiceVolume(
						d3snd_RainLastUpdateTime.light_near_voice,
						(int) ((((dbl_2600 - camera_height_above_terrain) * next_lower_tier_intensity) * flt_889) /
							   910000.0f)
					);
				}
				if (d3snd_RainLastUpdateTime.light_far_voice == 0) {
					d3snd_RainLastUpdateTime.light_far_voice = sb_PlayVoice(
						(char*) d3snd_RainSampleBank,
						"LeichtFern_l_01",
						0,
						0x3f,
						(int) (((next_lower_tier_intensity * camera_height_above_terrain) * flt_889) / 910000.0f),
						0,
						0
					);
				}
				else {
					sb_SetVoiceVolume(
						d3snd_RainLastUpdateTime.light_far_voice,
						(int) (((next_lower_tier_intensity * camera_height_above_terrain) * flt_889) / 910000.0f)
					);
				}
				if (d3snd_RainLastUpdateTime.drip_voice == 0) {
					d3snd_RainLastUpdateTime.drip_voice = sb_PlayVoice(
						(char*) d3snd_RainSampleBank,
						"Tropfen_s",
						1,
						0x3f,
						(int) (((dbl_2600 - camera_height_above_terrain) * flt_889) / 2600.0f),
						0,
						0xbb8
					);
				}
				else {
					*(int*) ((char*) d3snd_RainLastUpdateTime.drip_voice + 0x18) = 0xbb8;
					sb_SetVoiceVolume(d3snd_RainLastUpdateTime.drip_voice, rain_voice_volume);
				}
				if (d3snd_RainLastUpdateTime.heavy_far_voice != 0) {
					sb_StopVoice(d3snd_RainLastUpdateTime.heavy_far_voice, 0);
					d3snd_RainLastUpdateTime.heavy_far_voice = 0;
				}
				if (d3snd_RainLastUpdateTime.heavy_near_voice != 0) {
					sb_StopVoice(d3snd_RainLastUpdateTime.heavy_near_voice, 0);
					d3snd_RainLastUpdateTime.heavy_near_voice = 0;
				}
			}
			else {
				tier_rain_intensity = (float) rain_effect_count;
				if (d3snd_RainLastUpdateTime.light_near_voice == 0) {
					rain_voice_volume =
						(int) ((((dbl_2600 - camera_height_above_terrain) * tier_rain_intensity) * flt_889) /
							   387400.0f);
					d3snd_RainLastUpdateTime.light_near_voice =
						sb_PlayVoice((char*) d3snd_RainSampleBank, "LeichtNah_l_01", 0, 0x3f, rain_voice_volume, 0, 0);
				}
				else {
					rain_voice_volume =
						(int) ((((dbl_2600 - camera_height_above_terrain) * tier_rain_intensity) * flt_889) /
							   387400.0f);
					sb_SetVoiceVolume(d3snd_RainLastUpdateTime.light_near_voice, rain_voice_volume);
				}
				if (d3snd_RainLastUpdateTime.light_far_voice == 0) {
					d3snd_RainLastUpdateTime.light_far_voice = sb_PlayVoice(
						(char*) d3snd_RainSampleBank,
						"LeichtFern_l_01",
						0,
						0x3f,
						(int) (((tier_rain_intensity * camera_height_above_terrain) * flt_889) / 387400.0f),
						0,
						0
					);
				}
				else {
					sb_SetVoiceVolume(
						d3snd_RainLastUpdateTime.light_far_voice,
						(int) (((tier_rain_intensity * camera_height_above_terrain) * flt_889) / 387400.0f)
					);
				}
				if (d3snd_RainLastUpdateTime.drip_voice == 0) {
					d3snd_RainLastUpdateTime.drip_voice =
						sb_PlayVoice((char*) d3snd_RainSampleBank, "Tropfen_s", 0, 0x3f, rain_voice_volume, 0, 0xfa0);
				}
				else {
					*(int*) ((char*) d3snd_RainLastUpdateTime.drip_voice + 0x18) = 0xfa0;
					sb_SetVoiceVolume(d3snd_RainLastUpdateTime.drip_voice, rain_voice_volume);
				}
				if (d3snd_RainLastUpdateTime.heavy_far_voice != 0) {
					sb_StopVoice(d3snd_RainLastUpdateTime.heavy_far_voice, 0);
					d3snd_RainLastUpdateTime.heavy_far_voice = 0;
				}
				if (d3snd_RainLastUpdateTime.heavy_near_voice != 0) {
					sb_StopVoice(d3snd_RainLastUpdateTime.heavy_near_voice, 0);
					d3snd_RainLastUpdateTime.heavy_near_voice = 0;
				}
				if (d3snd_RainLastUpdateTime.medium_far_voice != 0) {
					sb_StopVoice(d3snd_RainLastUpdateTime.medium_far_voice, 0);
					d3snd_RainLastUpdateTime.medium_far_voice = 0;
				}
				if (d3snd_RainLastUpdateTime.medium_near_voice != 0) {
					sb_StopVoice(d3snd_RainLastUpdateTime.medium_near_voice, 0);
					d3snd_RainLastUpdateTime.medium_near_voice = 0;
				}
			}
		}
		else {
			if (d3snd_RainLastUpdateTime.heavy_far_voice != 0) {
				sb_StopVoice(d3snd_RainLastUpdateTime.heavy_far_voice, 0);
				d3snd_RainLastUpdateTime.heavy_far_voice = 0;
			}
			if (d3snd_RainLastUpdateTime.heavy_near_voice != 0) {
				sb_StopVoice(d3snd_RainLastUpdateTime.heavy_near_voice, 0);
				d3snd_RainLastUpdateTime.heavy_near_voice = 0;
			}
			if (d3snd_RainLastUpdateTime.medium_far_voice != 0) {
				sb_StopVoice(d3snd_RainLastUpdateTime.medium_far_voice, 0);
				d3snd_RainLastUpdateTime.medium_far_voice = 0;
			}
			if (d3snd_RainLastUpdateTime.medium_near_voice != 0) {
				sb_StopVoice(d3snd_RainLastUpdateTime.medium_near_voice, 0);
				d3snd_RainLastUpdateTime.medium_near_voice = 0;
			}
			if (d3snd_RainLastUpdateTime.light_far_voice != 0) {
				sb_StopVoice(d3snd_RainLastUpdateTime.light_far_voice, 0);
				d3snd_RainLastUpdateTime.light_far_voice = 0;
			}
			if (d3snd_RainLastUpdateTime.light_near_voice != 0) {
				sb_StopVoice(d3snd_RainLastUpdateTime.light_near_voice, 0);
				d3snd_RainLastUpdateTime.light_near_voice = 0;
			}
			if (d3snd_RainLastUpdateTime.drip_voice != 0) {
				sb_StopVoice(d3snd_RainLastUpdateTime.drip_voice, 0);
				d3snd_RainLastUpdateTime.drip_voice = 0;
			}
		}
		if (d3_CurrentFloor != 0 && (*(char*) &d3snd_AmbientEnabled) != 0 &&
			(unsigned int) ((gm_GameTicks + gm_GameTicks * 2) * 4 - d3snd_WindGustLastTick + scaled_rain_effect_count +
							gm_GameTicks) >=
				(unsigned int) (&d3snd_WindSeasons[0].interval)[d3snd_RainLastSeason * 3]) {
			d3snd_WindGustLastTick = (gm_GameTicks + gm_GameTicks * 2) * 4 + gm_GameTicks;
			if ((&d3snd_WindSeasons[0].probability)[d3snd_RainLastSeason * 3] + (float) rand() * (1.0f / 32767.0f) >
				1.0f) {
				wind_name_index = 0;
				if (scaled_rain_effect_count > 0x28a) {
					wind_name_index = rand() % 3;
				}
				else if (scaled_rain_effect_count > 0xfa) {
					wind_name_index = rand() % 2;
				}
				sb_PlayVoice(
					0,
					d3snd_WindNames[wind_name_index],
					1,
					0x3f,
					((&d3snd_WindSeasons[0].volume)[d3snd_RainLastSeason * 3] * 127.0f),
					0,
					0
				);
			}
		}
	}
	else {
		d3snd_RainLastSeason = gm_GetSeason(((int*) &gm_ClockTimestampNow));
		if (d3snd_RainLastUpdateTime.heavy_far_voice != 0) {
			sb_StopVoice(d3snd_RainLastUpdateTime.heavy_far_voice, 0);
			d3snd_RainLastUpdateTime.heavy_far_voice = 0;
		}
		if (d3snd_RainLastUpdateTime.heavy_near_voice != 0) {
			sb_StopVoice(d3snd_RainLastUpdateTime.heavy_near_voice, 0);
			d3snd_RainLastUpdateTime.heavy_near_voice = 0;
		}
		if (d3snd_RainLastUpdateTime.medium_far_voice != 0) {
			sb_StopVoice(d3snd_RainLastUpdateTime.medium_far_voice, 0);
			d3snd_RainLastUpdateTime.medium_far_voice = 0;
		}
		if (d3snd_RainLastUpdateTime.medium_near_voice != 0) {
			sb_StopVoice(d3snd_RainLastUpdateTime.medium_near_voice, 0);
			d3snd_RainLastUpdateTime.medium_near_voice = 0;
		}
		if (d3snd_RainLastUpdateTime.light_far_voice != 0) {
			sb_StopVoice(d3snd_RainLastUpdateTime.light_far_voice, 0);
			d3snd_RainLastUpdateTime.light_far_voice = 0;
		}
		if (d3snd_RainLastUpdateTime.light_near_voice != 0) {
			sb_StopVoice(d3snd_RainLastUpdateTime.light_near_voice, 0);
			d3snd_RainLastUpdateTime.light_near_voice = 0;
		}
		if (d3snd_RainLastUpdateTime.drip_voice != 0) {
			sb_StopVoice(d3snd_RainLastUpdateTime.drip_voice, 0);
			d3snd_RainLastUpdateTime.drip_voice = 0;
		}
	}
}

/* ADDRESS: GOLDTL 0x004c16c0 */
/* ADDRESS: GOLDDETL 0x004af1e0 */
/* ADDRESS: GOLDDE 0x004c0e60 */
void gm_UpdateAmbientAudio(void)
{
	char buf[16];
	int tickOrOffset;
	int metric;
	int offset;
	int i;
	float f;
	float fv;
	unsigned char* p;

	if (((char*) d3_CurrentFloor) != 0 && d3snd_AmbientEnabled != 0) {
		metric = 0;
		tickOrOffset = (gm_GameTicks + gm_GameTicks * 2) * 4 + gm_GameTicks;
		if (gm_AmbientLastSeason != gm_GetSeason(((int*) &gm_ClockTimestampNow))) {
			gm_AmbientLastSeason = gm_GetSeason(((int*) &gm_ClockTimestampNow));
			if (gm_AmbientPrimaryVoice != 0) {
				sb_StopVoice(gm_AmbientPrimaryVoice, 0);
				*(int*) ((char*) gm_AmbientPrimaryVoice + 0x18) = 0;
				gm_AmbientPrimaryVoice = 0;
			}
			if (gm_AmbientSecondaryVoice != 0) {
				sb_StopVoice(gm_AmbientSecondaryVoice, 0);
				*(int*) ((char*) gm_AmbientSecondaryVoice + 0x18) = 0;
				gm_AmbientSecondaryVoice = 0;
			}
		}
		f = (2000.0f - *(float*) (d3_ActiveCamera + 0x50) -
			 d3_SampleAverageTerrainHeight((float*) (d3_ActiveCamera + 0x4c))) *
			(0.0005f);
		if ((*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4)).rain_effect != 0) {
			metric = *(int*) (*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4)).rain_effect;
		}
		offset = gm_AmbientLastSeason * 100;
		if ((unsigned) (tickOrOffset - *(int*) ((char*) gm_AmbientCalls + 0x10 + offset)) >
			(unsigned) (rand() % 2000 + *(int*) ((char*) gm_AmbientCalls + 0xc + offset))) {
			if (metric < 0x15e) {
				*(int*) ((char*) gm_AmbientCalls + 0x10 + offset) = tickOrOffset;
				offset = gm_AmbientLastSeason * 100;
				if (1.0f < (float) rand() * 3.0518509447574615e-05f + *(float*) ((char*) gm_AmbientCalls + offset)) {
					sb_PlayVoice(
						0,
						"Voegel_s",
						rand() % *(int*) ((char*) gm_AmbientCalls + 0x8 + gm_AmbientLastSeason * 100) + 1,
						0x3f,
						((*(float*) ((char*) gm_AmbientCalls + 0x4 + offset)) * 127.0f),
						0,
						0
					);
				}
				if (rand() % 10 > 6) {
					sb_PlayVoice(
						0,
						"Voegel_s",
						rand() % *(int*) ((char*) gm_AmbientCalls + 0x8 + gm_AmbientLastSeason * 100) + 1,
						0x3f,
						(*(float*) ((char*) gm_AmbientCalls + 0x4 + gm_AmbientLastSeason * 100) * 127.0f),
						0,
						0
					);
				}
			}
		}
		offset = gm_AmbientLastSeason * 100;
		if ((unsigned) (tickOrOffset - *(int*) ((char*) gm_AmbientCalls + 0x24 + offset)) <=
				(unsigned) (rand() % 2000 + *(int*) ((char*) gm_AmbientCalls + 0x20 + offset)) ||
			metric >= 100) {
			if (metric > 0x64 || gm_AmbientLastSeason == 3) {
				if (gm_AmbientSecondaryVoice != 0) {
					sprintf(
						gm_AmbientLogBuf,
						"hpLocustsPerm stopped, reason: numDropsModifier > 100 || s_season == GM_WINTER ! Handlevalue "
						"is %x",
						gm_AmbientSecondaryVoice
					);
					sb_StopVoice(gm_AmbientSecondaryVoice, 0);
					*(int*) ((char*) gm_AmbientSecondaryVoice + 0x18) = 0;
					gm_AmbientSecondaryVoice = 0;
				}
				if (gm_AmbientPrimaryVoice != 0) {
					sprintf(
						gm_AmbientLogBuf,
						"hpLocusts stopped, reason: numDropsModifier > 100 || s_season == GM_WINTER ! Handlevalue is "
						"%x",
						gm_AmbientPrimaryVoice
					);
					sb_StopVoice(gm_AmbientPrimaryVoice, 0);
					*(int*) ((char*) gm_AmbientPrimaryVoice + 0x18) = 0;
					gm_AmbientPrimaryVoice = 0;
				}
			}
			else {
				sprintf(
					gm_AmbientLogBuf,
					"Adjusting Volume for hpLocusts (%x) and hpLocustsPerm (%x) !",
					gm_AmbientPrimaryVoice,
					gm_AmbientSecondaryVoice
				);
				if (gm_AmbientSecondaryVoice != 0) {
					sb_SetVoiceVolume(
						gm_AmbientSecondaryVoice,
						(int) (f * *(float*) ((char*) gm_AmbientCalls + 0x18 + gm_AmbientLastSeason * 100) * 127.0f) >>
							1
					);
				}
				if (gm_AmbientPrimaryVoice != 0) {
					sb_SetVoiceVolume(
						gm_AmbientPrimaryVoice,
						(int) (f * *(float*) ((char*) gm_AmbientCalls + 0x18 + gm_AmbientLastSeason * 100) * 127.0f) >>
							1
					);
				}
			}
		}
		else {
			*(int*) ((char*) gm_AmbientCalls + 0x24 + offset) = tickOrOffset;
			if (1.0f < (float) rand() * 3.0518509447574615e-05f +
						   *(float*) ((char*) gm_AmbientCalls + 0x14 + gm_AmbientLastSeason * 100)) {
				if (gm_AmbientPrimaryVoice != 0) {
					i = *(int*) ((char*) gm_AmbientPrimaryVoice + 0xc);
					if (i > 2) {
						goto join;
					}
				}
				else {
					i = 0;
				}
				sprintf(
					gm_AmbientLogBuf,
					"About to trigger hpLocusts ! Handlevalue before triggering is %x, loopCount is %d.",
					gm_AmbientPrimaryVoice,
					i
				);
				gm_AmbientPrimaryVoice = sb_PlayVoice(
					0,
					"Grillen_l",
					rand() % *(int*) ((char*) gm_AmbientCalls + 0x1c + gm_AmbientLastSeason * 100) + 2,
					0x3f,
					(f * *(float*) ((char*) gm_AmbientCalls + 0x18 + gm_AmbientLastSeason * 100) * 127.0f),
					0,
					0
				);
				sprintf(gm_AmbientLogBuf, "hpLocusts triggered ! Handlevalue is %x", gm_AmbientPrimaryVoice);
			}
		join:
			if (gm_AmbientLastSeason == 1) {
				if (gm_AmbientSecondaryVoice == 0) {
					gm_AmbientSecondaryVoice = sb_PlayVoice(
						0,
						"Grillen_l",
						0,
						0x3f,
						(int) (f * *(float*) ((char*) gm_AmbientCalls + 0x18 + gm_AmbientLastSeason * 100) * 127.0f) >>
							1,
						0,
						0
					);
					sprintf(gm_AmbientLogBuf, "hpLocustsPerm triggered ! Handlevalue is %x", gm_AmbientSecondaryVoice);
				}
				else {
					sb_SetVoiceVolume(
						gm_AmbientSecondaryVoice,
						(int) (f * *(float*) ((char*) gm_AmbientCalls + 0x18 + gm_AmbientLastSeason * 100) * 127.0f) >>
							1
					);
					sprintf(
						gm_AmbientLogBuf,
						"hpLocustsPerm volume adjusted ! Handlevalue is %x",
						gm_AmbientSecondaryVoice
					);
				}
			}
			else if (gm_AmbientSecondaryVoice != 0) {
				sprintf(
					gm_AmbientLogBuf,
					"hpLocustsPerm stopped, reason: s_season != GM_SUMMER ! Handlevalue is %x",
					gm_AmbientSecondaryVoice
				);
				sb_StopVoice(gm_AmbientSecondaryVoice, 0);
				gm_AmbientSecondaryVoice = 0;
				*(int*) ((char*) gm_AmbientSecondaryVoice + 0x18) =
					0; /* stores through the just-cleared pointer, as in the original */
			}
		}
		offset = gm_AmbientLastSeason * 100;
		if ((unsigned) (tickOrOffset - *(int*) ((char*) gm_AmbientCalls + 0x60 + offset)) >
			(unsigned) (rand() % 2000 + *(int*) ((char*) gm_AmbientCalls + 0x5c + offset))) {
			*(int*) ((char*) gm_AmbientCalls + 0x60 + offset) = tickOrOffset;
			offset = gm_AmbientLastSeason * 100;
			if (1.0f < (float) rand() * 3.0518509447574615e-05f + *(float*) ((char*) gm_AmbientCalls + offset)) {
				sb_PlayVoice(
					0,
					"Bellt_s",
					1,
					0x3f,
					(f * *(float*) ((char*) gm_AmbientCalls + 0x54 + offset) * 127.0f),
					0,
					0
				);
			}
		}
		offset = gm_AmbientLastSeason * 100;
		if ((unsigned) (tickOrOffset - *(int*) ((char*) gm_AmbientCalls + 0x4c + offset)) >
			(unsigned) (rand() % 2000 + *(int*) ((char*) gm_AmbientCalls + 0x48 + offset))) {
			*(int*) ((char*) gm_AmbientCalls + 0x4c + offset) = tickOrOffset;
			if (1.0f < (float) rand() * 3.0518509447574615e-05f +
						   *(float*) ((char*) gm_AmbientCalls + 0x3c + gm_AmbientLastSeason * 100)) {
				p = rand() % 10 < 5 ? "Wiehern_s" : "Schnauben_s";
				sb_PlayVoice(
					0,
					p,
					1,
					0x3f,
					(f * *(float*) ((char*) gm_AmbientCalls + 0x40 + gm_AmbientLastSeason * 100) * 127.0f),
					0,
					0
				);
			}
		}
		offset = gm_AmbientLastSeason * 100;
		if ((unsigned) (tickOrOffset - *(int*) ((char*) gm_AmbientCalls + 0x38 + offset)) >
			(unsigned) (rand() % 2000 + *(int*) ((char*) gm_AmbientCalls + 0x34 + offset))) {
			*(int*) ((char*) gm_AmbientCalls + 0x38 + offset) = tickOrOffset;
			offset = gm_AmbientLastSeason * 100;
			if (1.0f < (float) rand() * 3.0518509447574615e-05f + *(float*) ((char*) gm_AmbientCalls + 0x28 + offset)) {
				sb_PlayVoice(
					0,
					"Gackern_s",
					rand() % *(int*) ((char*) gm_AmbientCalls + 0x30 + gm_AmbientLastSeason * 100) + 1,
					0x3f,
					(f * *(float*) ((char*) gm_AmbientCalls + 0x2c + offset) * 127.0f),
					0,
					0
				);
			}
		}
		if (((int) snd_MarketAmbientVoice) != 0 && ((int*) gm_MarketEntity) != 0) {
			i = *(int*) ((char*) ((int*) gm_MarketEntity) + 0x61);
			d3_TransformPoint(i, i + 0x4c, buf);
			i = ch_CountCharactersNear(0, 0, buf, 0x44610000) * 0x14;
			if (i >= 0x7f) {
				i = 0x7f;
			}
			d3snd_SetSourceVolume(((int) snd_MarketAmbientVoice), i);
		}
	}
	else {
		metric = (gm_GameTicks + gm_GameTicks * 2) * 4 + gm_GameTicks;
		if (gm_AmbientLastSeason != gm_GetSeason(((int*) &gm_ClockTimestampNow))) {
			gm_AmbientLastSeason = gm_GetSeason(((int*) &gm_ClockTimestampNow));
		}
		if (gm_AmbientSecondaryVoice != 0) {
			sprintf(
				gm_AmbientLogBuf,
				"hpLocustsPerm stopped, reason: !(boden && snd_AmbientActive) ! Handlevalue is %x",
				gm_AmbientSecondaryVoice
			);
			sb_StopVoice(gm_AmbientSecondaryVoice, 0);
			*(int*) ((char*) gm_AmbientSecondaryVoice + 0x18) = 0;
			gm_AmbientSecondaryVoice = 0;
		}
		if (gm_AmbientPrimaryVoice != 0) {
			sprintf(
				gm_AmbientLogBuf,
				"hpLocusts stopped, reason: !(boden && snd_AmbientActive) ! Handlevalue is %x",
				gm_AmbientPrimaryVoice
			);
			sb_StopVoice(gm_AmbientPrimaryVoice, 0);
			*(int*) ((char*) gm_AmbientPrimaryVoice + 0x18) = 0;
			gm_AmbientPrimaryVoice = 0;
		}
		tickOrOffset = gm_AmbientLastSeason * 100;
		*(int*) ((char*) gm_AmbientCalls + 0x10 + tickOrOffset) = metric;
		*(int*) ((char*) gm_AmbientCalls + 0x24 + tickOrOffset) = metric;
		*(int*) ((char*) gm_AmbientCalls + 0x4c + tickOrOffset) = metric;
		*(int*) ((char*) gm_AmbientCalls + 0x38 + tickOrOffset) = metric;
		*(int*) ((char*) gm_AmbientCalls + 0x60 + tickOrOffset) = metric;
	}
	if (((unsigned char*) d2_VisitedBuilding) != 0 && d3snd_AmbientEnabled != 0) {
#define CAT (*(unsigned char*) offset)
		offset = (int) &(
			(BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT
		)[(unsigned) *((unsigned char*) d2_VisitedBuilding)];
		p = (unsigned char*) ((short*) sv_SelectedBuilding);
		if (CAT == 0x16 && p != 0 && *(short*) p == 0x120) {
			if (msx_ActiveAmbientTrackIdx == 0) {
				msx_ActiveAmbientTrackIdx = (int) msx_StartAmbientTrack("Athmos\\Athmo_Witshaus.mp3", 5);
				return;
			}
			fv = (float) (ch_CountCharacters(d3_CurrentContextIndex, 0) * 9);
			fv = flt_64 < fv ? flt_64 : fv;
			msx_SetTrackVolume((Chan_14cc460*) msx_ActiveAmbientTrackIdx, fv);
			return;
		}
		if (CAT != 0x12 && CAT != 0x14 && CAT != 8 && CAT != 0x15 && CAT != 0x0e) {
			if (CAT != 7 || p == 0 || *(short*) p != 0xf7) {
				goto label;
			}
			fv = (float) (ch_CountCharacters(d3_CurrentContextIndex, 0) * 6);
			fv = flt_64 < fv ? flt_64 : fv;
			if (msx_ActiveAmbientTrackIdx == 0) {
				msx_ActiveAmbientTrackIdx = (int) msx_StartAmbientTrack("Athmos\\Athmo_Schreibstube.mp3", fv);
				return;
			}
			msx_SetTrackVolume((Chan_14cc460*) msx_ActiveAmbientTrackIdx, fv);
			return;
		}
		fv = (float) (ch_CountCharacters(d3_CurrentContextIndex, 0) * 6);
		fv = flt_64 < fv ? flt_64 : fv;
		if (msx_ActiveAmbientTrackIdx == 0) {
			if (*(int*) ((char*) d2_VisitedBuilding + 0x95) == -1) {
				return;
			}
			msx_ActiveAmbientTrackIdx = (int) msx_StartAmbientTrack("Athmos\\Athmo_Handwerk.mp3", fv);
			return;
		}
		if (*(int*) ((char*) d2_VisitedBuilding + 0x95) == -1) {
			msx_StopAmbientTrack((Chan_14cc460*) msx_ActiveAmbientTrackIdx);
			msx_ActiveAmbientTrackIdx = 0;
			return;
		}
		msx_SetTrackVolume((Chan_14cc460*) msx_ActiveAmbientTrackIdx, fv);
		return;
	}
label:
	if (msx_ActiveAmbientTrackIdx == 0) {
		return;
	}
	msx_StopAmbientTrack((Chan_14cc460*) msx_ActiveAmbientTrackIdx);
	msx_ActiveAmbientTrackIdx = 0;
}
#undef CAT

/* ADDRESS: GOLDTL 0x004c2100 */
/* ADDRESS: GOLDDETL 0x004afc20 */
/* ADDRESS: GOLD 0x004c18a0 */
/* ADDRESS: GOLDDE 0x004c18a0 */
void msx_StartLocationTrack(void)
{
	unsigned char* selected_building;
	int building_category;
	int current_season;
	int previous_group_index;
	int group_index;
	int group_id_index;
	int track_variant_count;
	char* selected_track_name;
	char* group_track_name;
	MSX_LOCATION_TRACK_MAP* track_map_entry;
	int map_index;
	Chan_14cc460* track;

	selected_building = (unsigned char*) d2_VisitedBuilding;
	if (selected_building == 0) {
		selected_building = d2_InteriorBuilding;
		if (selected_building == 0) {
			return;
		}
	}
	group_id_index = 0;
	building_category = ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*selected_building].category;
	current_season = gm_GetSeason((int*) &gm_ClockTimestampNow);
	previous_group_index = msx_FindActiveGroup();
	if (previous_group_index >= 0) {
		msx_LocationTrackGroups[previous_group_index].active = group_id_index;
		if (msx_LocationTrackGroups[previous_group_index].ids[0] != 0x2694) {
			for (; msx_LocationTrackGroups[previous_group_index].ids[group_id_index] != 0; group_id_index++) {
				if (gm_StartFilteredEntitySearch(
						2,
						4,
						gm_LocalPlayerSlot,
						5,
						msx_LocationTrackGroups[previous_group_index].ids[group_id_index]
					) != 0) {
					msx_LocationTrackGroups[previous_group_index].score -= 0x1e;
					break;
				}
			}
			if (msx_LocationTrackGroups[previous_group_index].ids[group_id_index] == 0) {
				msx_LocationTrackGroups[previous_group_index].score -= 0x14;
			}
		}
		else {
			msx_LocationTrackGroups[previous_group_index].score -= 0x1e;
		}
	}
	group_index = msx_FindGroupByKey(building_category);
	if (group_index < 0) {
		return;
	}
	group_track_name = msx_LocationTrackGroups[group_index].name;
	if (strlen(group_track_name) != 0) {
		msx_LocationTrackGroups[group_index].active = 1;
		for (group_id_index = 0; msx_LocationTrackGroups[group_index].ids[group_id_index] != 0; group_id_index++) {
			if (gm_StartFilteredEntitySearch(
					2,
					4,
					gm_LocalPlayerSlot,
					5,
					msx_LocationTrackGroups[group_index].ids[group_id_index]
				) != 0) {
				msx_LocationTrackGroups[group_index].score += 0x1e;
				break;
			}
		}
		if (msx_LocationTrackGroups[group_index].ids[group_id_index] == 0) {
			msx_LocationTrackGroups[group_index].score += 0x14;
		}
		track = msx_StartTrack(group_track_name, 0);
		tp_msx_CurrentTrack = tp_msx_BackgroundTrack = track;
		sprintf(msx_LocationTrackLogBuf, "Resuming location-track %s", group_track_name);
		return;
	}
	if (msx_LocationTrackTable[0].kind == 0) {
		return;
	}
	for (map_index = 0; msx_LocationTrackTable[map_index].kind != 0; map_index++) {
		track_map_entry = &msx_LocationTrackTable[map_index];
		if (track_map_entry->kind == building_category &&
			(track_map_entry->owner == 0 || track_map_entry->owner == *(unsigned short*) sv_SelectedBuilding) &&
			(current_season == track_map_entry->season || track_map_entry->season == -1)) {
			for (track_variant_count = 0; track_variant_count < 6; track_variant_count++) {
				if (track_map_entry->names[track_variant_count][0] == 0) {
					break;
				}
			}
			selected_track_name = track_map_entry->names[gm_RandomMod(track_variant_count)];
			if (strlen(selected_track_name) == 0) {
				return;
			}
			strcpy(group_track_name, selected_track_name);
			msx_LocationTrackGroups[group_index].active = 1;
			for (group_id_index = 0; msx_LocationTrackGroups[group_index].ids[group_id_index] != 0; group_id_index++) {
				if (gm_StartFilteredEntitySearch(
						2,
						4,
						gm_LocalPlayerSlot,
						5,
						msx_LocationTrackGroups[group_index].ids[group_id_index]
					) != 0) {
					msx_LocationTrackGroups[group_index].score += 0x1e;
					break;
				}
			}
			if (msx_LocationTrackGroups[group_index].ids[group_id_index] == 0) {
				msx_LocationTrackGroups[group_index].score += 0x14;
			}
			track = msx_StartTrack(group_track_name, 0);
			tp_msx_CurrentTrack = tp_msx_BackgroundTrack = track;
			sprintf(msx_LocationTrackLogBuf, "Starting location-track %s", group_track_name);
			return;
		}
	}
}

/* ADDRESS: GOLDTL 0x004c2430 */
/* ADDRESS: GOLDDETL 0x004aff50 */
/* ADDRESS: GOLD 0x004c1bd0 */
/* ADDRESS: GOLDDE 0x004c1bd0 */
void msx_SelectOutdoorTrack(void)
{
	char* dst;
	int season;
	int slot;
	int roll;

	season = gm_GetSeason((int*) &gm_ClockTimestampNow);
	slot = msx_FindActiveGroup();
	if (slot >= 0) {
		msx_LocationTrackGroups[slot].score -= 0x1e;
		msx_LocationTrackGroups[slot].active = 0;
	}
	slot = msx_FindGroupByKey(0x2694);
	if (slot < 0) {
		return;
	}
	dst = msx_LocationTrackGroups[slot].name;
	if (strlen(dst) != 0) {
		sprintf((char*) &msx_OutdoorTrackLogBuf, "Resuming Outdoor-Track %s !", dst);
		msx_LocationTrackGroups[slot].score += 0x1e;
		msx_LocationTrackGroups[slot].active = 1;
		tp_msx_CurrentTrack = tp_msx_BackgroundTrack = msx_StartTrack(dst, 0);
		return;
	}
	do {
		roll = gm_RandomMod(0x75) % 4;
		switch (season) {
		case 0:
			if (gm_RandomMod(0xb) < 4) {
				strcpy(dst, "CD2\\KraeuterUndPhiolen.mp3");
			}
			else {
				if (roll == 0) {
					strcpy(dst, "cd1\\Burgfraeulein.mp3");
				}
				else if (roll == 1) {
					strcpy(dst, "cd1\\ImFruehling.mp3");
				}
				else {
					memcpy(dst, "CD3\\Crescendo.mp3", 18);
				}
			}
			sprintf((char*) &msx_OutdoorTrackLogBuf, "Outdoor-Track for GM_SPRING selected: %s.", dst);
			break;
		case 1:
			if (gm_RandomMod(0xb) < 3) {
				strcpy(dst, "CD3\\Heldenglanz.mp3");
			}
			else {
				if (roll == 0) {
					strcpy(dst, "cd1\\Burgfraeulein.mp3");
				}
				else if (roll == 1) {
					strcpy(dst, "cd1\\ZurSommerzeit.mp3");
				}
				else {
					strcpy(dst, "CD3\\MitFlinkemStich.mp3");
				}
			}
			sprintf((char*) &msx_OutdoorTrackLogBuf, "Outdoor-Track for GM_SUMMER selected: %s.", dst);
			break;
		case 2:
			if (gm_RandomMod(0xb) < 3) {
				strcpy(dst, "CD3\\DerStolzenTraum.mp3");
			}
			else {
				if (roll == 0) {
					strcpy(dst, "cd1\\AufDenStrassen.mp3");
				}
				else if (roll == 1) {
					strcpy(dst, "cd1\\ImHerbst.mp3");
				}
				else {
					strcpy(dst, "CD3\\BurgUndFeste.mp3");
				}
			}
			sprintf((char*) &msx_OutdoorTrackLogBuf, "Outdoor-Track for GM_AUTUMN selected: %s.", dst);
			break;
		case 3:
			if (gm_RandomMod(0xb) < 4) {
				strcpy(dst, "CD3\\SchmerzlichErinnerung.mp3");
			}
			else {
				if (roll == 0) {
					strcpy(dst, "cd1\\AufDenStrassen.mp3");
				}
				else if (roll == 1) {
					strcpy(dst, "cd1\\InkalterNovembernacht.mp3");
				}
				else {
					strcpy(dst, "cd1\\ImmerKalt.mp3");
				}
			}
			sprintf((char*) &msx_OutdoorTrackLogBuf, "Outdoor-Track for GM_WINTER selected: %s.", dst);
			break;
		default:
			break;
		}
		if (strlen(msx_LastOutdoorTrackName) == 0) {
			break;
		}
	} while (strcmp(msx_LastOutdoorTrackName, dst) == 0);
	msx_LocationTrackGroups[slot].score += 0x1e;
	msx_LastOutdoorTrackName[0] = 0;
	msx_LocationTrackGroups[slot].active = 1;
	tp_msx_CurrentTrack = tp_msx_BackgroundTrack = msx_StartTrack(dst, 0);
	return;
}

/* ADDRESS: GOLD 0x004c1f90 */
/* ADDRESS: GOLDTL 0x004c27f0 */
/* ADDRESS: GOLDDETL 0x004b0310 */
/* ADDRESS: GOLDDE 0x004c1f90 */
int msx_FindActiveGroup(void)
{
	int group_index;
	int first_group_id;
	char* group_record;

	group_index = 0;
	group_record = (char*) msx_LocationTrackGroups;
	do {
		if (group_record[0x112] != 0) {
			return group_index;
		}
		first_group_id = *(int*) group_record;
		group_index++;
		group_record += 0x114;
	} while (first_group_id != 0);
	return -1;
}

/* ADDRESS: GOLD 0x004c1fc0 */
/* ADDRESS: GOLDTL 0x004c2820 */
/* ADDRESS: GOLDDETL 0x004b0340 */
/* ADDRESS: GOLDDE 0x004c1fc0 */
int msx_FindGroupByKey(int key)
{
	int i;
	int j;

	i = 0;
	do {
		for (j = 0; msx_LocationTrackGroups[i].ids[j] != 0; j++) {
			if (msx_LocationTrackGroups[i].ids[j] == key) {
				return i;
			}
		}
	} while (msx_LocationTrackGroups[i++].ids[0] != 0);
	return -1;
}

/* Season/outdoor-track pump: retires the playing track when the season or running channel changed,
 * otherwise decides at random whether to interrupt it and pick a new one. */
/* Format strings are verified data rows on all three client targets. */
/* ADDRESS: GOLDTL 0x004c2860 */
/* ADDRESS: GOLDDETL 0x004b0380 */
/* ADDRESS: GOLD 0x004c2000 */
/* ADDRESS: GOLDDE 0x004c2000 */
void msx_StopOutdoorTrackOnSeason(void)
{
	int now_ms;
	unsigned short interrupt_roll;
	int group_index;
	int id_index;
	int location_id;
	int interrupt_threshold;
	char* selected_building;
	char* visited_building;
	char* interior_building;
	Chan_14cc460* current_track;
	BUILDING_PROTOTYPE* building_prototype;

	now_ms = (gm_GameTicks + gm_GameTicks * 2) * 4 + gm_GameTicks;
	if (gm_InWorldHud == 0) {
		return;
	}
	if (!(msx_MusicFrequency > 0.0f)) {
		return;
	}
	if (msx_LastMusicSeason != gm_GetSeason((int*) &gm_ClockTimestampNow)) {
		if (msx_LastMusicSeason != 0) {
			group_index = msx_FindGroupByKey(0x2694);
			msx_LastMusicSeason = gm_GetSeason((int*) &gm_ClockTimestampNow);
			if (group_index < 0) {
				return;
			}
			if (msx_LocationTrackGroups[group_index].active != 0) {
				sprintf(
					msx_SeasonTrackLogBuf,
					"Outdoortrack %s stopped because of seasonchange !",
					msx_LocationTrackGroups[group_index].name
				);
				current_track = tp_msx_CurrentTrack;
				msx_LocationTrackGroups[group_index].score -= 0x1e;
				msx_LocationTrackGroups[group_index].active = 0;
				if (current_track != 0) {
					msx_StopTrack((Chan_14cc460*) current_track, 1);
					strcpy(msx_LastOutdoorTrackName, (char*) tp_msx_CurrentTrack);
					current_track = 0;
					msx_PauseStartTime = 1;
					tp_msx_CurrentTrack = current_track;
				}
			}
			else {
				current_track = tp_msx_CurrentTrack;
			}
			msx_LocationTrackGroups[group_index].name[0] = 0;
			if (current_track != 0) {
				sprintf(msx_SeasonTrackLogBuf, "Track still running after seasonchange is %s", (char*) current_track);
			}
			return;
		}
		msx_LastMusicSeason = gm_GetSeason((int*) &gm_ClockTimestampNow);
		return;
	}
	current_track = tp_msx_CurrentTrack;
	if (current_track != 0) {
		if (current_track->active != 0 || current_track->queued != 0) {
			goto check;
		}
		group_index = msx_FindActiveGroup();
		if (group_index >= 0) {
			msx_LocationTrackGroups[group_index].active = 0;
			if (current_track->length_ms - current_track->position_ms < 0x4e20) {
				msx_LocationTrackGroups[group_index].name[0] = 0;
			}
			sprintf(msx_SeasonTrackLogBuf, "track %s has reached its end!", msx_LocationTrackGroups[group_index].name);
			current_track = tp_msx_CurrentTrack;
		}
		strcpy(msx_LastOutdoorTrackName, (char*) current_track);
		tp_msx_CurrentTrack = 0;
		msx_PauseStartTime = now_ms;
		msx_PauseLengthMs = (int) ((1.0f - msx_MusicFrequency) * 240000.0f);
		sprintf(msx_SeasonTrackLogBuf, "Pause starting at %d, pauseLength is %d ", now_ms, msx_PauseLengthMs);
		return;
	}
	goto noptr;
check:
	interior_building = d2_InteriorBuilding;
	selected_building = sv_SelectedBuilding;
	if ((unsigned int) (now_ms - msx_LastLocationCheckTick) > 0x9c40 && tp_msx_CurrentTrack != tp_msx_MusicTrack) {
		visited_building = d2_VisitedBuilding;
		if (visited_building != 0 && msx_LastVisitedBuilding != visited_building) {
			goto restart;
		}
		if (interior_building != 0 && msx_LastVisitedBuilding != interior_building) {
			goto restart;
		}
		if (visited_building == 0 && interior_building == 0 && msx_LastVisitedBuilding != 0) {
			goto restart;
		}
	}
	visited_building = d2_VisitedBuilding;
	if (msx_LastSelectedBuilding == selected_building) {
		return;
	}
	if (msx_LastVisitedBuilding == 0) {
		return;
	}
	building_prototype =
		&((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[(unsigned char) *msx_LastVisitedBuilding];
	if (building_prototype->category != 2) {
		return;
	}
restart:
	group_index = msx_FindActiveGroup();
	msx_LastVisitedBuilding = visited_building;
	if (visited_building == 0) {
		msx_LastVisitedBuilding = interior_building;
	}
	msx_LastSelectedBuilding = selected_building;
	interrupt_threshold = msx_LocationTrackGroups[group_index].score;
	interrupt_roll = gm_RandomMod(0x80);
	if ((int) interrupt_roll < interrupt_threshold) {
		id_index = 0;
		location_id =
			msx_LastVisitedBuilding != 0
				? ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[(unsigned char) *msx_LastVisitedBuilding]
					  .category
				: 0x2694;
		for (; msx_LocationTrackGroups[group_index].ids[id_index] != 0; id_index++) {
			if (msx_LocationTrackGroups[group_index].ids[id_index] == location_id) {
				break;
			}
		}
		if (msx_LocationTrackGroups[group_index].ids[id_index] == 0) {
			sprintf(
				msx_SeasonTrackLogBuf,
				"Random decision: interrupt running track %s, propability was %d.",
				msx_LocationTrackGroups[group_index].name,
				interrupt_threshold
			);
			msx_LastLocationCheckTick = now_ms;
			visited_building = msx_LastVisitedBuilding;
			goto play;
		}
		return;
	}
	msx_LastLocationCheckTick = now_ms - 0x3a98;
	return;
noptr:
	if (msx_PauseStartTime != 0 && (unsigned int) (msx_PauseLengthMs + msx_PauseStartTime) >= (unsigned int) now_ms) {
		return;
	}
	visited_building = d2_VisitedBuilding;
	msx_PauseStartTime = 0;
	if (visited_building == 0) {
		visited_building = d2_InteriorBuilding;
	}
	msx_LastVisitedBuilding = visited_building;
	msx_LastLocationCheckTick = now_ms;
play:
	if (visited_building != 0) {
		msx_StartLocationTrack();
	}
	else {
		msx_SelectOutdoorTrack();
	}
}

/* ADDRESS: GOLDDETL 0x004b0770 */
/* ADDRESS: GOLD 0x004c23f0 */
/* ADDRESS: GOLDTL 0x004c2c50 */
/* ADDRESS: GOLDDE 0x004c23f0 */
void msx_OverrideMusicTrack(char* snd)
{
	if (msx_MusicOverrideActive == 0) {
		msx_SavedTrackState = *(int*) &d3snd_AmbientEnabled & 0xff;
		*(char*) &d3snd_AmbientEnabled = 0;
		msx_MusicOverrideActive = 1;
	}
	if (msx_MusicEnabled != 0 && msx_MusicFrequency != 0.0f) {
		if (snd != 0) {
			if (tp_msx_CurrentTrack != 0) {
				msx_StopTrack(tp_msx_CurrentTrack, 1);
			}
			tp_msx_CurrentTrack = tp_msx_MusicTrack = msx_StartTrack(snd, 0);
		}
		else {
			msx_FadeMasterVolumeIfTrackActive(0.4f, 2000);
		}
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004c2ce0 */
void msx_PlayOrFadeTrack(char* snd)
{
	if (msx_MusicEnabled != 0 && msx_MusicFrequency != 0.0f) {
		if (snd != 0) {
			if (tp_msx_CurrentTrack != 0) {
				msx_StopTrack(tp_msx_CurrentTrack, 1);
			}
			tp_msx_CurrentTrack = tp_msx_MusicTrack = msx_StartTrack(snd, 0);
		}
		else {
			msx_FadeMasterVolumeIfTrackActive(0.4f, 2000);
		}
	}
}

#endif
/* ADDRESS: GOLDTL 0x004c2d50 */
/* ADDRESS: GOLDDETL 0x004b0800 */
/* ADDRESS: GOLD 0x004c2480 */
/* ADDRESS: GOLDDE 0x004c2480 */
void msx_RestoreMusicVolume(void)
{
	msx_MusicOverrideActive = 0;
	d3snd_AmbientEnabled = (unsigned char) msx_SavedTrackState;
	if (msx_MusicEnabled != 0 && tp_msx_CurrentTrack != tp_msx_MusicTrack) {
		msx_FadeMasterVolumeIfTrackActive(1.0f, 3000);
	}
}

/* ADDRESS: GOLD 0x004c24c0 */
/* ADDRESS: GOLDDETL 0x004b0840 */
/* ADDRESS: GOLDTL 0x004c2d90 */
/* ADDRESS: GOLDDE 0x004c24c0 */
void msx_FadeMasterVolumeIfTrackActive(float volume, int duration)
{
	if (tp_msx_CurrentTrack != 0) {
		FadeMasterVolume(volume, duration);
	}
}

/* ADDRESS: GOLDTL 0x004c2db0 */
/* ADDRESS: GOLDDETL 0x004b0860 */
/* ADDRESS: GOLDDE 0x004c24e0 */
int d3snd_SelectVoiceCode(unsigned value, int mode)
{
	if (mode == 1) {
		return (value & 1) - 2;
	}
	return (int) (value % 3) - 5;
}

/* ADDRESS: GOLDTL 0x004c2de0 */
/* ADDRESS: GOLD 0x004c2510 */
/* ADDRESS: GOLDDETL 0x004b0890 */
/* ADDRESS: GOLDDE 0x004c2510 */
int d3snd_PrepareVoiceSample(int speaker_code, int bank, char* sample_name, int variation)
{
	int result;
	int speaker_code_local = speaker_code;
	if (d3snd_SoundEnabled == 0) {
		return 0;
	}
	{
		char voice_suffix[0x10];
		char variation_digits[0x10];
		char sample_name_buffer[0x104];
		char* base_sample_name;
		int sample_type_or_voice;

		if (speaker_code != -7) {
			if (speaker_code >= 0x300 || speaker_code < 0) {
				if (speaker_code == -2) {
					memcpy(voice_suffix, "_W1", 4);
				}
				else if (speaker_code == -1) {
					memcpy(voice_suffix, "_W2", 4);
				}
				else if (speaker_code == -5) {
					memcpy(voice_suffix, "_M1", 4);
				}
				else if (speaker_code == -4) {
					memcpy(voice_suffix, "_M2", 4);
				}
				else if (speaker_code == -3) {
					memcpy(voice_suffix, "_M3", 4);
				}
				else if (speaker_code == -6) {
					memcpy(voice_suffix, "_HS", 4);
				}
				else if (speaker_code == -8) {
					voice_suffix[0] = ""[0];
				}
			}
			else {
				VOICE_ENTITY_RECORD* speaker_slot;

				speaker_slot = &((VOICE_ENTITY_RECORD*) spiel_ActorSlots.gm_EntitySlotTable)[speaker_code];
				if (speaker_slot->gender == 1) {
					sprintf(voice_suffix, "_W%i", (speaker_slot->entity_id & 1) + 1);
				}
				else if (speaker_slot->gender == 0) {
					sprintf(voice_suffix, "_M%i", speaker_slot->entity_id % 3 + 1);
				}
			}
			base_sample_name = sample_name;
			sprintf(sample_name_buffer, "%s%s", base_sample_name, voice_suffix);
			sample_type_or_voice = sb_IsSampleType2(bank, (int) sample_name_buffer);
			if (variation >= 0 && sample_type_or_voice == 0) {
				sprintf(variation_digits, "%02i", variation);
				strcat(voice_suffix, variation_digits);
			}
			sprintf(sample_name_buffer, "%s%s", base_sample_name, voice_suffix);
			if (sample_type_or_voice != 0 && variation >= 0) {
				if (sample_type_or_voice == 0) {
					sprintf(
						sample_name_buffer,
						"Voicesample not found in variation:\n%s %i",
						base_sample_name,
						variation
					);
				}
			}
		}
		else {
			sprintf(sample_name_buffer, sample_name);
			base_sample_name = sample_name;
		}
		if (speaker_code_local != -7 && (unsigned) sample_type_or_voice != 0 && variation >= 0) {
			sample_type_or_voice = sb_PreparePrioritizedVoice(bank, sample_name_buffer, variation);
			if (sample_type_or_voice == 0) {
				sprintf(sample_name_buffer, "Voicesample not found in variation:\n%s %i", base_sample_name, variation);
			}
			{
				result = sample_type_or_voice;
				goto done;
			}
		}
		sample_type_or_voice = sb_PrepareVoice(bank, sample_name_buffer);
		if (sample_type_or_voice == 0) {
			sprintf(sample_name_buffer, "Voicesample not found:\n%s", base_sample_name);
		}
		{
			result = sample_type_or_voice;
			goto done;
		}
	}
done:
	return result;
}

/* ADDRESS: GOLDDETL 0x004b0ae0 */
/* ADDRESS: GOLDDE 0x004c2760 */
int d3snd_PlaySoundEffect(int sound_code, int sample_bank, int sample_text, int variation)
{
	int voice_handle;

	if (d3snd_SoundEnabled == 0) {
		return 0;
	}
	if (d3snd_TrackedVoiceListHead != 0 && *(int*) (d3snd_TrackedVoiceListHead + 8) != 0) {
		return 0;
	}
	voice_handle = d3snd_PrepareVoiceSample(sound_code, sample_bank, (char*) sample_text, variation);
	if (voice_handle != 0) {
		sb_StartVoice((char**) voice_handle, 0, 0);
		sb_SetVoiceVolume((int*) voice_handle, (127.0f * d3snd_VoiceVolumeScale));
	}
	return voice_handle;
}

/* ADDRESS: GOLDTL 0x004c30a0 */
/* ADDRESS: GOLDDETL 0x004b0b50 */
/* ADDRESS: GOLDDE 0x004c27d0 */
int* d3snd_QueueSound(int code, int bank, int sample_name, int variation, int delay)
{
	int* voice;

	if (d3snd_SoundEnabled == 0) {
		return 0;
	}
	voice = (int*) d3snd_PrepareVoiceSample(code, bank, (char*) sample_name, variation);
	if (voice != 0) {
		sb_SetVoiceVolume(voice, (d3snd_VoiceVolumeScale * 127.0f));
		d3snd_TrackQueuedVoice((char*) voice, delay);
	}
	return voice;
}

/* ADDRESS: GOLDDETL 0x004b0bb0 */
/* ADDRESS: GOLD 0x004c2830 */
/* ADDRESS: GOLDTL 0x004c3100 */
/* ADDRESS: GOLDDE 0x004c2830 */
int sb_LoadLocalizedSampleBank(char* name, int flags)
{
	char localized_path[0x104];
	int bank_handle;

	sprintf(localized_path, "sprache_%s\\%s", main_IniLanguage, name);
	bank_handle = sb_LoadSampleBank(localized_path, flags);
	if (bank_handle == 0) {
		sprintf(localized_path, "sprache\\%s", name);
		bank_handle = sb_LoadSampleBank(localized_path, flags);
	}
	return bank_handle;
}

/* Loads the worker comment and greeting sound banks for the building type
 * of the given building. */
/* ADDRESS: GOLDTL 0x004c3170 */
/* ADDRESS: GOLDDETL 0x004b0c20 */
/* ADDRESS: GOLD 0x004c28a0 */
/* ADDRESS: GOLDDE 0x004c28a0 */
void sb_LoadBuildingVoiceBanks(unsigned char* b)
{
	char greet[256] = "";
	char cmd[256];
	char click[256];
	unsigned char* t;

	t = (unsigned char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*b];
	if ((((BUILDING_PROTOTYPE*) t)->category) == 4) {
		strcpy(cmd, "ARBEITER_KOMMENTARE_BEFEHL_DIEBE.sbf");
		strcpy(click, "ARBEITER_KOMMENTARE_KLICK_DIEBE.sbf");
	}
	else if ((((BUILDING_PROTOTYPE*) t)->category) == 0x10) {
		strcpy(cmd, "ARBEITER_KOMMENTARE_BEFEHL_RAEUBER.sbf");
		strcpy(click, "ARBEITER_KOMMENTARE_KLICK_RAEUBER.sbf");
	}
	else if ((((BUILDING_PROTOTYPE*) t)->category) == 0x13) {
		strcpy(cmd, "ARBEITER_KOMMENTARE_BEFEHL_SOELDNER.sbf");
		strcpy(click, "ARBEITER_KOMMENTARE_KLICK_SOELDNER.sbf");
	}
	else if ((((BUILDING_PROTOTYPE*) t)->category) == 0x1d) {
		strcpy(cmd, "ADDON\\ARBEITERKOMMENTARE_BEFEHL_GEHILFEN.sbf");
		strcpy(click, "ADDON\\ARBEITERKOMMENTARE_KLICK_GEHILFEN.sbf");
		strcpy(greet, "ADDON\\BEGRUESSUNG_FRIEDHOF.sbf");
	}
	else if ((((BUILDING_PROTOTYPE*) t)->category) == 0x20) {
		strcpy(cmd, "ADDON\\ARBEITERKOMMENTARE_BEFEHL_SCHNEIDER.sbf");
		strcpy(click, "ADDON\\ARBEITERKOMMENTARE_KLICK_SCHNEIDER.sbf");
		strcpy(greet, "ADDON\\BEGRUESSUNG_SCHNEIDER.sbf");
	}
	else if ((((BUILDING_PROTOTYPE*) t)->category) == 0x1f) {
		strcpy(cmd, "ADDON\\ARBEITERKOMMENTARE_BEFEHL_ZIGEUNER.sbf");
		strcpy(click, "ADDON\\ARBEITERKOMMENTARE_KLICK_ZIGEUNER.sbf");
		strcpy(greet, "ADDON\\BEGRUESSUNG_ZIGEUNER.sbf");
	}
	else if ((((BUILDING_PROTOTYPE*) t)->category) == 0x1e) {
		strcpy(cmd, "ADDON\\ARBEITER_KOMMENTARE_BEFEHL_ALCHIMIST.sbf");
		click[0] = 0;
		greet[0] = 0;
	}
	else {
		strcpy(cmd, "ARBEITER_KOMMENTARE_BEFEHL_HANDWERK.sbf");
		strcpy(click, "ARBEITER_KOMMENTARE_KLICK_HANDWERK.sbf");
		if ((((BUILDING_PROTOTYPE*) t)->category) == 7) {
			strcpy(greet, "BEGRUESSUNG_KIRCHE.sbf");
		}
		else if ((((BUILDING_PROTOTYPE*) t)->category) == 5) {
			strcpy(greet, "BEGRUESSUNG_GELDLEIHE.sbf");
		}
		else if ((((BUILDING_PROTOTYPE*) t)->category) == 8 || (((BUILDING_PROTOTYPE*) t)->category) == 0xe) {
			strcpy(greet, "BEGRUESSUNG_KRAEUTERLADEN_PARFUEMERIE.sbf");
		}
		else if ((((BUILDING_PROTOTYPE*) t)->category) == 9) {
			strcpy(greet, "BEGRUESSUNG_LAGERHAUS.sbf");
		}
		else if (
			(((BUILDING_PROTOTYPE*) t)->category) == 0x15 || (((BUILDING_PROTOTYPE*) t)->category) == 0x14 ||
			(((BUILDING_PROTOTYPE*) t)->category) == 0x12
		) {
			strcpy(greet, "BEGRUESSUNG_SCHMIEDE_STEIMETZ_TISCHLER.sbf");
		}
		else if (
			(((BUILDING_PROTOTYPE*) t)->category) == 0xb || (((BUILDING_PROTOTYPE*) t)->category) == 0xc ||
			(((BUILDING_PROTOTYPE*) t)->category) == 0xd
		) {
			strcpy(greet, "BEGRUESSUNG_WALDSTUECK_STEINBRUCH_MINE.sbf");
		}
		else if ((((BUILDING_PROTOTYPE*) t)->category) == 0x16) {
			strcpy(greet, "BEGRUESSUNG_WIRTSHAUS.sbf");
		}
		else if ((((BUILDING_PROTOTYPE*) t)->category) == 0x1e) {
			strcpy(greet, "ADDON\\BEGRUESSUNG_DOMIZIL.sbf");
		}
	}
	if (cmd[0] != 0) {
		d3snd_WorkerOrderSampleBank = sb_LoadLocalizedSampleBank(cmd, 0);
	}
	if (click[0] != 0) {
		d3snd_ObjectClickSampleBank = sb_LoadLocalizedSampleBank(click, 0);
	}
	if ((((BUILDING_PROTOTYPE*) t)->category) != 0x1d && (((BUILDING_PROTOTYPE*) t)->category) != 0x1e) {
		d3snd_WorkerClickNoiseBank = sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_GERAEUSCHE.sbf", 0);
	}
	else {
		d3snd_WorkerClickNoiseBank = 0;
	}
	if (greet[0] != 0) {
		d3snd_ShopGreetingSampleBank = sb_LoadLocalizedSampleBank(greet, 0);
	}
}

/* ADDRESS: GOLDDETL 0x004b0f80 */
/* ADDRESS: GOLDDE 0x004c2c00 */
void d3snd_FreeObjectSoundBanks(void)
{
	if (d3snd_WorkerOrderSampleBank != 0) {
		sb_ReleaseSampleBank((char*) d3snd_WorkerOrderSampleBank);
		d3snd_WorkerOrderSampleBank = 0;
	}
	if (d3snd_ObjectClickSampleBank != 0) {
		sb_ReleaseSampleBank((char*) d3snd_ObjectClickSampleBank);
		d3snd_ObjectClickSampleBank = 0;
	}
	if (d3snd_WorkerClickNoiseBank != 0) {
		sb_ReleaseSampleBank((char*) d3snd_WorkerClickNoiseBank);
		d3snd_WorkerClickNoiseBank = 0;
	}
	if (d3snd_ShopGreetingSampleBank != 0) {
		sb_ReleaseSampleBank((char*) d3snd_ShopGreetingSampleBank);
		d3snd_ShopGreetingSampleBank = 0;
	}
}

/* ADDRESS: GOLDDETL 0x004b0ff0 */
/* ADDRESS: GOLDDE 0x004c2c70 */
void d3snd_PlayObjectClickSound(unsigned short* e)
{
	int r;

	r = gm_RandomMod(2);
	if (*((char*) e + 2) == 0x14) {
		r = 0;
	}
	if (d3snd_ObjectClickSampleBank != 0 && r == 0) {
		d3snd_PlaySoundEffect(*e, d3snd_ObjectClickSampleBank, (int) "_ARBEITER_KOMMENTARE_KLICK", -1);
		return;
	}
	if (d3snd_WorkerClickNoiseBank != 0 && r == 1) {
		d3snd_PlaySoundEffect(*e, d3snd_WorkerClickNoiseBank, (int) "_ARBEITER_KOMMENTARE_KLICK", -1);
	}
}

/* ADDRESS: GOLD 0x004c2ce0 */
/* ADDRESS: GOLDTL 0x004c35b0 */
/* ADDRESS: GOLDDETL 0x004b1060 */
/* ADDRESS: GOLDDE 0x004c2ce0 */
void d3snd_PlaySelectedObjectClickSound(void)
{
	int i;

	for (i = 0; i < 768; i++) {
		if (((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[i].selected != 0) {
			d3snd_PlayObjectClickSound(
				(unsigned short*) ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[i])
			);
			return;
		}
	}
}

/* ADDRESS: GOLDTL 0x004c35f0 */
/* ADDRESS: GOLD 0x004c2d20 */
/* ADDRESS: GOLDDE 0x004c2d20 */
/* ADDRESS: GOLDDETL 0x004b10a0 */
void d3snd_PlayWorkerOrderVoice(void)
{
	int* context_character_slot;
	int favor_sum_or_tier;
	int male_count;
	int female_count;
	register int male_speaker_id;
	register int female_speaker_id;

	female_count = 0;
	male_count = 0;
	female_speaker_id = 0xffff;
	male_speaker_id = 0xffff;
	favor_sum_or_tier = 0;

	if (gm_RandomFloat01() > 0.4) {
		return;
	}
	if (*(volatile int*) &d3snd_WorkerOrderSampleBank == 0) {
		d3snd_WorkerOrderSampleBank = sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_BEFEHL_HANDWERK.sbf", 0);
	}
	for (context_character_slot = (int*) hud_State.ch_ContextCharacters;
		 (int) context_character_slot < (int) &hud_State.d3_DaylightCloudFactor;
		 context_character_slot++) {
		if (*context_character_slot == 0) {
			continue;
		}
		if (*(char*) (*context_character_slot + 0x188) == 0) {
			continue;
		}
		if (*(char*) (*context_character_slot + 9) == 0) {
			male_count++;
			male_speaker_id = *(unsigned short*) *context_character_slot;
			favor_sum_or_tier = (gm_CalcEntityFavor(gm_LocalPlayerSlot, male_speaker_id, 1) + favor_sum_or_tier);
		}
		else {
			female_count++;
			female_speaker_id = *(unsigned short*) *context_character_slot;
			favor_sum_or_tier = (gm_CalcEntityFavor(gm_LocalPlayerSlot, female_speaker_id, 1) + favor_sum_or_tier);
		}
	}
	if (male_count + female_count != 0) {
		favor_sum_or_tier /= male_count + female_count;
	}
	if (favor_sum_or_tier < 0x32) {
		favor_sum_or_tier = 0;
	}
	else if (favor_sum_or_tier < 0x4b) {
		favor_sum_or_tier = 1;
	}
	else if (favor_sum_or_tier > 0x4b) {
		favor_sum_or_tier = 2;
	}
	if (male_count < female_count) {
		if (female_speaker_id == 0xffff) {
			if (male_speaker_id == female_speaker_id) {
				goto no_representative;
			}
			return;
		}
		if (favor_sum_or_tier == 0) {
			d3snd_PlaySoundEffect(
				female_speaker_id,
				*(volatile int*) &d3snd_WorkerOrderSampleBank,
				(int) "SCHLECHTE_GUNST",
				-1
			);
			return;
		}
		if (favor_sum_or_tier == 1) {
			d3snd_PlaySoundEffect(
				female_speaker_id,
				*(volatile int*) &d3snd_WorkerOrderSampleBank,
				(int) "MITTLERE_GUNST",
				-1
			);
			return;
		}
		if (favor_sum_or_tier >= 2) {
			d3snd_PlaySoundEffect(
				female_speaker_id,
				*(volatile int*) &d3snd_WorkerOrderSampleBank,
				(int) "GUTE_GUNST",
				-1
			);
		}
	}
	else {
		if (male_speaker_id == 0xffff) {
		no_representative:
			male_speaker_id = -5;
			favor_sum_or_tier = 1;
		}
		if (favor_sum_or_tier == 0) {
			d3snd_PlaySoundEffect(
				male_speaker_id,
				*(volatile int*) &d3snd_WorkerOrderSampleBank,
				(int) "SCHLECHTE_GUNST",
				-1
			);
			return;
		}
		if (favor_sum_or_tier == 1) {
			d3snd_PlaySoundEffect(
				male_speaker_id,
				*(volatile int*) &d3snd_WorkerOrderSampleBank,
				(int) "MITTLERE_GUNST",
				-1
			);
			return;
		}
		if (favor_sum_or_tier >= 2) {
			d3snd_PlaySoundEffect(
				male_speaker_id,
				*(volatile int*) &d3snd_WorkerOrderSampleBank,
				(int) "GUTE_GUNST",
				-1
			);
		}
	}
	return;
}

/* ADDRESS: GOLDTL 0x004c3800 */
/* ADDRESS: GOLD 0x004c2f30 */
/* ADDRESS: GOLDDE 0x004c2f30 */
/* ADDRESS: GOLDDETL 0x004b12b0 */
void d3snd_PlayShopFavorGreeting(void* arg)
{
	volatile int stock_has_no_entries; /* native rereads flag from its stack slot before each test */
	unsigned char stock[0xb8];
	int stock_found;
	void* obj;
	unsigned char* shop_entity;
	int favor_tier;
	int greeting_variant;

	stock_has_no_entries = 0;
	greeting_variant = gm_RandomMod(3);
#ifdef REBREW_GOLD
	obj = *(void**) (*(int*) ((char*) arg + 0x34) + 0x200);
#else
	obj = *(void**) (*(int*) ((char*) arg + 0x34) + 0x204);
#endif
	if (obj != 0) {
		shop_entity = *(unsigned char**) ((char*) obj + 0x16c);
		favor_tier = (int) gm_CalcEntityFavor(gm_LocalPlayerSlot, *(unsigned short*) (shop_entity + 0x27), 1) / 33;
		if (*shop_entity == 0x20 || *shop_entity == 0x1f || *shop_entity == 0x1e) {
			if (gm_CollectStockEntries(shop_entity, stock, 0) != 0 && *(int*) (stock + 4) == 0) {
				stock_has_no_entries = 1;
			}
		}
		else {
			if (gm_CollectBuildingStock(shop_entity, stock, 0) != 0 && *(int*) (stock + 4) == 0) {
				stock_has_no_entries = 1;
			}
		}

		if (favor_tier == 0) {
			if (stock_has_no_entries) {
				d3snd_PlaySoundEffect(
					*(unsigned short*) obj,
					d3snd_ShopGreetingSampleBank,
					(int) "_SCHLECHTE_GUNST",
					3
				);
			}
			else {
				d3snd_PlaySoundEffect(
					*(unsigned short*) obj,
					d3snd_ShopGreetingSampleBank,
					(int) "_SCHLECHTE_GUNST",
					greeting_variant
				);
			}
		}
		else if (favor_tier == 1) {
			if (stock_has_no_entries) {
				d3snd_PlaySoundEffect(*(unsigned short*) obj, d3snd_ShopGreetingSampleBank, (int) "_MITTLERE_GUNST", 3);
			}
			else {
				d3snd_PlaySoundEffect(
					*(unsigned short*) obj,
					d3snd_ShopGreetingSampleBank,
					(int) "_MITTLERE_GUNST",
					greeting_variant
				);
			}
		}
		else if (favor_tier >= 2) {
			if (stock_has_no_entries) {
				d3snd_PlaySoundEffect(*(unsigned short*) obj, d3snd_ShopGreetingSampleBank, (int) "_GUTE_GUNST", 3);
			}
			else {
				d3snd_PlaySoundEffect(
					*(unsigned short*) obj,
					d3snd_ShopGreetingSampleBank,
					(int) "_GUTE_GUNST",
					greeting_variant
				);
			}
		}
	}
}

/* ADDRESS: GOLD 0x004c30e0 */
/* ADDRESS: GOLDTL 0x004c39b0 */
/* ADDRESS: GOLDDETL 0x004b1460 */
/* ADDRESS: GOLDDE 0x004c30e0 */
void snd_PlayMarketAmbient(void)
{
	int h;
	int t;

	if (snd_MarketAmbientVoice == 0) {
		h = *(int*) (gm_MarketEntity + 0x61);
		if (h != 0) {
			t = sb_PrepareVoice(0, "Athmo_Marktplatz_Mono_4Bit");
			snd_MarketAmbientVoice = (void*) d3snd_AttachSoundSource((char*) t, (char*) h, 0x7f, 2200.0f);
			if (snd_MarketAmbientVoice != 0) {
				SetSoundControlValue((int) snd_MarketAmbientVoice, 1);
				d3snd_PlaySource((int) snd_MarketAmbientVoice, 0, 0, 0);
			}
		}
	}
}

/* ADDRESS: GOLD 0x004c3140 */
/* ADDRESS: GOLDTL 0x004c3a10 */
/* ADDRESS: GOLDDETL 0x004b14c0 */
/* ADDRESS: GOLDDE 0x004c3140 */
void snd_StopMarketAmbient(void)
{
	if (snd_MarketAmbientVoice != 0) {
		SetSoundControlValue((int) snd_MarketAmbientVoice, 0);
		/* The native call passes a second argument that the callee does not read. */
		((void (*)(void*, int)) d3snd_StopObjectVoice)(snd_MarketAmbientVoice, 1);
		d3snd_StopSourceVoice((SOUND_SOURCE*) snd_MarketAmbientVoice);
		snd_MarketAmbientVoice = 0;
	}
}
