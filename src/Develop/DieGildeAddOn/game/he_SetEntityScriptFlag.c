


char* __cdecl gm_FindBuildingOwner(int);
int __cdecl evt_FindScriptById(int);
void __cdecl evt_RequestScriptExit(int);

/* ADDRESS: GOLDDE 0x00576160 */
void __cdecl he_SetEntityScriptFlag(char* obj, unsigned int flag)
{
	int id;
	int h;

#if !defined(REBREW_GOLDDE)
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
