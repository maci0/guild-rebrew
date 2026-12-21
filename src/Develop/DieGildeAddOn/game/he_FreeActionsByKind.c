/* he_FreeActionsByKind -- drain the entries selected by the record's first word. */

void* he_StartHandlungSearch(int, int, int);
void he_CancelInvalidBuildingAction(void*);
void* he_fn_Handlung(void);

/* ADDRESS: GOLDTL 0x00546ce0 */
/* ADDRESS: GOLDDETL 0x0052d360 */
/* ADDRESS: GOLDDE 0x0053ed40 */
void he_FreeActionsByKind(unsigned short* record)
{
	void* entry;

	entry = he_StartHandlungSearch(1, 2, *record);
	while (entry != 0) {
		he_CancelInvalidBuildingAction(entry);
		entry = he_fn_Handlung();
	}
}
