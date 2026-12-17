/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int evt_SoundVarW2;
extern int evt_SoundVarW1;
extern int evt_SoundVarM3;
extern int evt_SoundVarM2;
extern int evt_SoundVarM1;
extern int evt_SoundVarHS;
extern int evt_SoundVarNone;
extern int evt_SoundVarVar;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
int KillSampleBank();
int PlaySampleHandle();
int PlaySample();
/* clang-format off */
#include "Develop/Units/Msx/client_sound.h"
/* clang-format on */
int StopSample();
int GetSampleBankHandle();
/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
/* clang-format on */
void evt_RegisterVariable(const char*, void*, ...);

/* Registers the sound script commands and constants. */
/* ADDRESS: GOLDTL 0x00411130 */
/* ADDRESS: GOLDDETL 0x0040ff30 */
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
