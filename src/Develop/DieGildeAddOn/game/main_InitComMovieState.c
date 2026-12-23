extern int main_NextVideoId;
extern short main_MovieWindowClassAtom;
__declspec(dllimport) long __stdcall CoInitialize(void*);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00422d60 */
/* ADDRESS: GOLDDE 0x00422d60 */
int main_InitComMovieState(void)
{
	CoInitialize(0);
	main_NextVideoId = 0x29a;
	main_MovieWindowClassAtom = 0;
	return 1;
}
#else
#if defined(REBREW_GOLDDETL)
#define COINITIALIZE_SLOT 0x6153b4
#define MOVIE_STATE ((int) &main_NextVideoId)
#define MOVIE_FLAGS ((int) &main_MovieWindowClassAtom)
#else
#define COINITIALIZE_SLOT 0x662470
#define MOVIE_STATE ((int) &main_NextVideoId)
#define MOVIE_FLAGS ((int) &main_MovieWindowClassAtom)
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
