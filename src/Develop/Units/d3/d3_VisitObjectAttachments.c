char __cdecl d3_SetObjectColorCallback(char* a, int* v);
extern char d3_ActiveScene[];

int __cdecl d3_VisitSceneObjectsUntilStopped(int, int, int, int, int);
void __cdecl d3_VisitSceneObjects(int, int, int, int, int);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0043d690 */
void __cdecl d3_VisitObjectAttachments(int a, int b)
{
	if (a != 0) {
		d3_VisitSceneObjectsUntilStopped(*(int*) d3_ActiveScene, a, 0x240, (int) d3_SetObjectColorCallback, b);
	}
}
#else
/* ADDRESS: GOLDTL 0x0043a5a0 */
/* ADDRESS: GOLDDE 0x004334b0 */
void __cdecl d3_VisitObjectAttachments(int a1, int a2)
{
	if (a1 == 0) {
		return;
	}
	d3_VisitSceneObjects(*(int*) &d3_ActiveScene, a1, 0x240, (int) d3_SetObjectColorCallback, a2);
}
#endif
