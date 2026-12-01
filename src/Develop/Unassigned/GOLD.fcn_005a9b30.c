extern char io_MessageFormatBuf[];

int __cdecl gm_RandomMod(int);
void __cdecl fcn_0051af00(void*, int, int);
void __cdecl fcn_00545d40(int, int, void*, int, int, void*);

/* ADDRESS: GOLD 0x005a9b30 */
void __cdecl fcn_005a9b30(void* a1)
{
	fcn_0051af00(io_MessageFormatBuf, 0x40ac, (gm_RandomMod(3) & 0xffff) + 0x40a9);
	fcn_00545d40(*(int*) ((char*) a1 + 4), -1, io_MessageFormatBuf, 1, 0x5fb,
	    "_NACHRICHTEN_FRIEDHOF_13");
}
