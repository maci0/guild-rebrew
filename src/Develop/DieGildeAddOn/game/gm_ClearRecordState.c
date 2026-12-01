typedef struct {
	char c0;
	int d4;
	int d8;
} GM_RESET_RECORD;

/* ADDRESS: GOLDTL 0x0050b700 */
void __cdecl gm_ClearRecordState(GM_RESET_RECORD* p)
{
	p->c0 = 0;
	p->d4 = 0;
	p->d8 = 0;
}
