/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/Msx/client_sound.h"
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
/* clang-format on */

void sb_LoadSampleBank(int, int);
int sb_ReleaseSampleBank(int);
int sb_PrepareVoice(int a, int b);
int sb_StartVoice(int o, int a, int b);
int sb_StopVoice(int, int);
int* d3snd_QueueSound(int, int, int, int, int);
int sb_CheckVoicePlaying(int);
int KillSampleBank();
int PlaySampleHandle();
int StopSample();
int GetSampleBankHandle();
void evt_RegisterVariable(const char*, void*, ...);

int evt_SoundVarW2 = -1;
int evt_SoundVarW1 = -2;
int evt_SoundVarM3 = -3;
int evt_SoundVarM2 = -4;
int evt_SoundVarM1 = -5;
int evt_SoundVarHS = -6;
int evt_SoundVarNone = -7;
int evt_SoundVarVar = -8;

/* ADDRESS: GOLDDETL 0x0040fcd0 */
/* ADDRESS: GOLDDE 0x0040ffc0 */
void LoadSampleBank(int* p)
{
	sb_LoadSampleBank(*p, 1);
}

/* ADDRESS: GOLDTL 0x00410ef0 */
/* ADDRESS: GOLDDETL 0x0040fcf0 */
/* ADDRESS: GOLD 0x0040ffe0 */
/* ADDRESS: GOLDDE 0x0040ffe0 */
int KillSampleBank(int* bank_handle)
{
	sb_ReleaseSampleBank(*bank_handle);
	return 0;
}

/* ADDRESS: GOLDDETL 0x0040fd10 */
/* ADDRESS: GOLD 0x00410000 */
/* ADDRESS: GOLDTL 0x00410f10 */
/* ADDRESS: GOLDDE 0x00410000 */
int PlaySampleHandle(int* bank_address, int* sample_name_address)
{
	int voice_handle;

	if (*(int*) (evt_CurrentScript + 0x104) != evt_ActiveContextId) {
		return 0;
	}
	voice_handle = sb_PrepareVoice(*bank_address, *sample_name_address);
	if (voice_handle == 0) {
		return voice_handle;
	}
	return sb_StartVoice(voice_handle, 0, 0);
}

/* ADDRESS: GOLDTL 0x00410f50 */
/* ADDRESS: GOLDDETL 0x0040fd50 */
/* ADDRESS: GOLDDE 0x00410040 */
/* ADDRESS: GOLD 0x00410040 */
void* PlaySample(int* sampleId, int* playbackControl)
{
	void* h;

	if (*(int*) (evt_CurrentScript + 0x104) != evt_ActiveContextId) {
		return 0;
	}
	h = sb_PrepareVoice(0, *sampleId);
	if (h != 0) {
		sb_SetVoiceLoopCount(h, *playbackControl);
		sb_StartVoice(h, 0, 0);
	}
	else {
		sb_PrepareVoice(0, *sampleId);
	}
	return h;
}

/* ADDRESS: GOLDDETL 0x0040fdc0 */
/* ADDRESS: GOLDDE 0x004100b0 */
int PlaySample3D(int* a, int* b, int* c, int* d)
{
	int o;

	if (*(int*) (evt_CurrentScript + 0x104) != evt_ActiveContextId) {
		return 0;
	}
	o = sb_PrepareVoice(0, *c);
	if (o != 0) {
		if (*d == 1) {
			d3snd_PlayObjectSound((char*) o, (void*) *a, 0x3c, *b);
		}
		else {
			sb_SetVoiceLoopCount(o, *d);
			sb_StartVoice(o, 0, 0);
		}
	}
	return o;
}

/* ADDRESS: GOLDDETL 0x0040fe40 */
/* ADDRESS: GOLD 0x00410130 */
/* ADDRESS: GOLDTL 0x00411040 */
/* ADDRESS: GOLDDE 0x00410130 */
int StopSample(int* voice_handle)
{
	sb_StopVoice(*voice_handle, 0);
	return 0;
}

/* ADDRESS: GOLDDETL 0x0040fe60 */
/* ADDRESS: GOLD 0x00410150 */
/* ADDRESS: GOLDTL 0x00411060 */
/* ADDRESS: GOLDDE 0x00410150 */
int GetSampleBankHandle(int* bank_name_address)
{
	return (int) sb_FindBankByName(*bank_name_address);
}

/* ADDRESS: GOLDTL 0x00411070 */
/* ADDRESS: GOLDDETL 0x0040fe70 */
/* ADDRESS: GOLDDE 0x00410160 */
/* ADDRESS: GOLD 0x00410160 */
int GetSampleHandle(int* bank_address, int* sample_name_address)
{
	return sb_PrepareVoice(*bank_address, *sample_name_address);
}

/* ADDRESS: GOLDTL 0x00411090 */
/* ADDRESS: GOLDDETL 0x0040fe90 */
/* ADDRESS: GOLDDE 0x00410180 */
/* ADDRESS: GOLD 0x00410180 */
int* SpeechQueued(int* code, int* bank, int* sample_name, int* variation, int* delay)
{
	if (*(int*) (*(int*) &evt_CurrentScript + 0x104) != *&evt_ActiveContextId) {
		return 0;
	}
	return d3snd_QueueSound(*code, *bank, *sample_name, *variation, *delay);
}

/* ADDRESS: GOLDTL 0x004110e0 */
/* ADDRESS: GOLDDETL 0x0040fee0 */
/* ADDRESS: GOLDDE 0x004101d0 */
/* ADDRESS: GOLD 0x004101d0 */
void WaitForSample(int* sample)
{
	int handle;

	handle = *sample;
	if (((int*) evt_WaitingScriptTask) != 0 &&
		*(int*) ((char*) ((int*) evt_WaitingScriptTask) + 0x44) == (int) WaitForSample) {
		if (sb_CheckVoicePlaying(handle) != 0) {
			*(int*) ((char*) ((int*) evt_CurrentScript) + 0xc60) = (int) WaitForSample;
		}
	}
	else if (*(int*) ((char*) ((int*) evt_CurrentScript) + 0xc84) == 1) {
		*(int*) ((char*) ((int*) evt_CurrentScript) + 0xc60) = (int) WaitForSample;
	}
}

/* Registers the sound script commands and constants. */
/* ADDRESS: GOLDTL 0x00411130 */
/* ADDRESS: GOLDDETL 0x0040ff30 */
/* ADDRESS: GOLDDE 0x00410220 */
void evt_RegisterSoundCommands(void)
{
	evt_ImportCommand("LoadSampleBank", LoadSampleBank, 1, 1, 6);
	evt_ImportCommand("KillSampleBank", KillSampleBank, 1, 1, 1);
	evt_ImportCommand("PlaySampleHandle", PlaySampleHandle, 1, 2, 1, 6);
	evt_ImportCommand("PlaySample", PlaySample, 1, 2, 6, 1);
	evt_ImportCommand("PlaySample3D", PlaySample3D, 1, 4, 1, 1, 6, 1);
	evt_ImportCommand("StopSample", StopSample, 1, 1, 1);
	evt_ImportCommand("GetSampleBankHandle", GetSampleBankHandle, 1, 1, 6);
	evt_ImportCommand("GetSampleHandle", GetSampleHandle, 1, 2, 1, 6);
	evt_ImportCommand("SpeechQueued", SpeechQueued, 1, 5, 1, 1, 6, 1, 1);
	evt_ImportCommand("WaitForSample", WaitForSample, 5, 1, 1);
	evt_RegisterVariable("SND_W2", &evt_SoundVarW2, 1);
	evt_RegisterVariable("SND_W1", &evt_SoundVarW1, 1);
	evt_RegisterVariable("SND_M1", &evt_SoundVarM1, 1);
	evt_RegisterVariable("SND_M2", &evt_SoundVarM2, 1);
	evt_RegisterVariable("SND_M3", &evt_SoundVarM3, 1);
	evt_RegisterVariable("SND_HS", &evt_SoundVarHS, 1);
	evt_RegisterVariable("SND_NONE", &evt_SoundVarNone, 1);
	evt_RegisterVariable("SND_VAR", &evt_SoundVarVar, 1);
}
