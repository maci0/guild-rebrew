__declspec(dllimport) long __stdcall CoInitialize(void*);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00422d60 */
/* ADDRESS: GOLDDE 0x00422d60 */
int main_InitComMovieState(void)
{
	CoInitialize(0);
	*(int*) 0x14613fc = 0x29a;
	*(short*) 0x14613f8 = 0;
	return 1;
}
#else
#if defined(REBREW_GOLDDETL)
#define COINITIALIZE_SLOT 0x6153b4
#define MOVIE_STATE 0x14714bc
#define MOVIE_FLAGS 0x14714b8
#else
#define COINITIALIZE_SLOT 0x662470
#define MOVIE_STATE 0x14cc5bc
#define MOVIE_FLAGS 0x14cc5b8
#endif

/* ADDRESS: GOLDTL 0x0041e620 */
/* ADDRESS: GOLDDETL 0x0041c050 */
int main_InitComMovieState(void)
{
	((void*(__stdcall*) (int) ) * (void**) COINITIALIZE_SLOT)(0);
	*(int*) MOVIE_STATE = 0x29a;
	*(short*) MOVIE_FLAGS = 0;
	return 1;
}
#endif
