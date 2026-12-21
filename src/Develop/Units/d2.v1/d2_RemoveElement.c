#ifdef REBREW_GOLD
void d2_DestroyGuiElement(int slot);
#else
void d2_DestroyElement(int slot);
#endif

/* ADDRESS: GOLD 0x0046c9d0 */
/* ADDRESS: GOLDTL 0x00469880 */
/* ADDRESS: GOLDDETL 0x0045d1a0 */
/* ADDRESS: GOLDDE 0x0046c9e0 */
void d2_RemoveElement(int slot)
{
#ifdef REBREW_GOLD
	d2_DestroyGuiElement(slot);
#else
	d2_DestroyElement(slot);
#endif
}
