

void __cdecl d3_TransformPoint(char*, char*, char*);
int __cdecl d3_CreateSceneModelObject(int, char*, char*, int);
#if defined(REBREW_GOLD)
void __cdecl d3_UpdateObjectLighting(int);
#endif

/* ADDRESS: GOLDDE 0x0040d660 */
int __cdecl CreateObjectAtDummy(int* a1, char** dummy)
{
	char pos[0x10];
#if defined(REBREW_GOLD)
	int obj;
#endif

	if (*dummy == 0) {
		return 0;
	}
	d3_TransformPoint(*dummy, *dummy + 0x4c, pos);
#if defined(REBREW_GOLD)
	obj = d3_CreateSceneModelObject(0, pos, *dummy + 0x84, *a1);
	if (obj != 0) {
		d3_UpdateObjectLighting(obj);
	}
	return obj;
#else
	return d3_CreateSceneModelObject(0, pos, *dummy + 0x84, *a1);
#endif
}
