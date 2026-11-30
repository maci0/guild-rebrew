extern int g_677188;
extern int g_67718c;
extern int g_677190;
extern int g_677194;
extern int g_677198;
extern int g_67719c;
extern int g_6771a0;
extern int g_6771a4;

#include "Develop/DieGildeAddOn/game/spiel.h"
int __cdecl KillSampleBank();
int __cdecl PlaySampleHandle();
int __cdecl PlaySample();
#include "Develop/Units/Msx/client_sound.h"
int __cdecl StopSample();
int __cdecl GetSampleBankHandle();
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
int __cdecl WaitForSample();
int __cdecl evt_ImportCommand(const char*, void*, int, int, ...);
void __cdecl evt_RegisterVariable(const char*, void*, ...);


/* Registers the sound script commands and constants. */
/* ADDRESS: GOLDTL 0x00411130 */
/* ADDRESS: GOLDDE 0x0040ff30 */
void __cdecl evt_RegisterSoundCommands(void)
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
	evt_RegisterVariable("SND_W2", &g_677188, 1);
	evt_RegisterVariable("SND_W1", &g_67718c, 1);
	evt_RegisterVariable("SND_M1", &g_677198, 1);
	evt_RegisterVariable("SND_M2", &g_677194, 1);
	evt_RegisterVariable("SND_M3", &g_677190, 1);
	evt_RegisterVariable("SND_HS", &g_67719c, 1);
	evt_RegisterVariable("SND_NONE", &g_6771a0, 1);
	evt_RegisterVariable("SND_VAR", &g_6771a4, 1);
}
