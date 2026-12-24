extern int main_NextVideoId;
extern short main_MovieWindowClassAtom;
__declspec(dllimport) long __stdcall CoInitialize(void*);

/* ADDRESS: GOLD 0x00422d60 */
/* ADDRESS: GOLDDE 0x00422d60 */
/* ADDRESS: GOLDTL 0x0041e620 */
/* ADDRESS: GOLDDETL 0x0041c050 */
int main_InitComMovieState(void)
{
	CoInitialize(0);
	main_NextVideoId = 0x29a;
	main_MovieWindowClassAtom = 0;
	return 1;
}
