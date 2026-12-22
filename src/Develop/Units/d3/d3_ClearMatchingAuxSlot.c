#if defined(REBREW_GOLD)
void d3_ReleaseMeshSlotTextures(int* holder);
/* ADDRESS: GOLD 0x0045cd50 */
/* ADDRESS: GOLDDE 0x0045cd60 */
char d3_ClearMatchingAuxSlot(char* this, int id)
{
	int i;

	if ((*(unsigned char*) (this + 0x211) & 4) != 0 && *(int*) (this + 0x1ec) != 0) {
		for (i = 0; i < 0x200; i += 0x80) {
			if (*(int*) (*(int*) (this + 0x1ec) + i + 0x754) != 0 &&
				*(int*) (*(int*) (this + 0x1ec) + i + 0x758) == id) {
				d3_ReleaseMeshSlotTextures((int*) (*(int*) (this + 0x1ec) + i + 0x754));
				*(int*) (*(int*) (this + 0x1ec) + i + 0x758) = 0;
				*(int*) (*(int*) (this + 0x1ec) + i + 0x76c) = 0;
				*(int*) (*(int*) (this + 0x1ec) + i + 0x770) = 0;
				*(int*) (*(int*) (this + 0x1ec) + i + 0x774) = 0;
			}
		}
	}
	return 1;
}
#else
void d3_ReleaseMeshSlotTextures(void* entry);

/* ADDRESS: GOLDTL 0x00456d50 */
/* ADDRESS: GOLDDETL 0x0044c510 */
char d3_ClearMatchingAuxSlot(char* this, int id)
{
	int i;

	if ((*(unsigned char*) (this + 0x215) & 1) != 0 && *(int*) (this + 0x1ec) != 0) {
		for (i = 0; i < 0x270; i += 0x9c) {
			if (*(int*) (*(int*) (this + 0x1ec) + i + 0x1384) != 0 &&
				*(int*) (*(int*) (this + 0x1ec) + i + 0x138c) == id) {
				d3_ReleaseMeshSlotTextures((void*) (*(int*) (this + 0x1ec) + i + 0x1384));
				*(int*) (*(int*) (this + 0x1ec) + i + 0x138c) = 0;
				*(int*) (*(int*) (this + 0x1ec) + i + 0x13a0) = 0;
				*(int*) (*(int*) (this + 0x1ec) + i + 0x13a4) = 0;
				*(int*) (*(int*) (this + 0x1ec) + i + 0x13a8) = 0;
			}
		}
	}
	return 1;
}
#endif
