extern char* d3snd_TrackedVoiceListHead;
#ifdef REBREW_GOLD
#define VA_772D34 ((int) &d3snd_TrackedVoiceListHead)
#else
#define VA_772D34 ((int) &d3snd_TrackedVoiceListHead)
#endif

#if defined(REBREW_GOLDDETL)
#define TRACKED_VOICES ((int) &d3snd_TrackedVoiceListHead)
#else
#define TRACKED_VOICES VA_772D34
#endif

/* ADDRESS: GOLD 0x004c0210 */
/* ADDRESS: GOLDTL 0x004c0a60 */
/* ADDRESS: GOLDDETL 0x004ae590 */
/* ADDRESS: GOLDDE 0x004c0210 */
void* d3snd_GetLastTrackedVoice(void)
{
	void* result;

	result = *(void**) TRACKED_VOICES;
	if (result != 0) {
		while (*(void**) ((char*) result + 0xc) != 0) {
			result = *(void**) ((char*) result + 0xc);
		}
		return result;
	}
	return 0;
}
