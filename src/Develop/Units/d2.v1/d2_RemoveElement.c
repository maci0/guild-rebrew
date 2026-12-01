#ifdef REBREW_GOLD
void __cdecl d2_DestroyGuiElement(int slot);
#else
void __cdecl d2_DestroyElement(int slot);
#endif

/* ADDRESS: GOLD 0x0046c9d0 */
/* ADDRESS: GOLDTL 0x00469880 */
/* ADDRESS: GOLDDE 0x0045d1a0 */
void __cdecl d2_RemoveElement(int slot)
{
#ifdef REBREW_GOLD
	d2_DestroyGuiElement(slot);
#else
	d2_DestroyElement(slot);
#endif
}
