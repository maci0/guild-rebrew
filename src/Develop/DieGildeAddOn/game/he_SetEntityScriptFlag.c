char* gm_FindBuildingOwner(int);
int evt_FindScriptById(int);
void evt_RequestScriptExit(int);

/* ADDRESS: GOLDDETL 0x00576160 */
/* ADDRESS: GOLDDE 0x00587c40 */
void he_SetEntityScriptFlag(char* obj, unsigned int flag)
{
	int id;
	int h;

#if !defined(REBREW_GOLDDETL) && !defined(REBREW_GOLDDE)
	/* The German build has no owner check. */
	if (*(int*) (obj + 0x16c) != 0 && obj == gm_FindBuildingOwner(*(int*) (obj + 0x16c))) {
		return;
	}
#endif
	id = *(int*) (*(char**) (obj + 0x184) + 0x28);
	if (id != -1) {
		h = evt_FindScriptById(id);
		if (h != 0) {
			evt_RequestScriptExit(h);
		}
	}
	*(unsigned int*) (obj + 0x1b4) ^= (*(unsigned int*) (obj + 0x1b4) ^ flag) & 1;
}
