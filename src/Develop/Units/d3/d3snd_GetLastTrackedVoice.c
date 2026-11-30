#if defined(REBREW_GOLDDE)
#define TRACKED_VOICES 0x71c054
#else
#define TRACKED_VOICES 0x772d34
#endif

/* ADDRESS: GOLDTL 0x004c0a60 */
/* ADDRESS: GOLDDE 0x004ae590 */
void* __cdecl d3snd_GetLastTrackedVoice(void)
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
