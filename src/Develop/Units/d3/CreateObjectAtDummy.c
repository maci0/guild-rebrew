void d3_TransformPoint(char*, char*, char*);
int d3_CreateSceneModelObject(int, char*, char*, int);
#if defined(REBREW_GOLD)
void d3_UpdateObjectLighting(int);
#endif

/* ADDRESS: GOLDDETL 0x0040d660 */
/* ADDRESS: GOLDDE 0x0040d940 */
int CreateObjectAtDummy(int* a1, char** dummy)
{
	char transformedPosition[0x10];
#if defined(REBREW_GOLD)
	int createdObject;
#endif

	if (*dummy == 0) {
		return 0;
	}
	d3_TransformPoint(*dummy, *dummy + 0x4c, transformedPosition);
#if defined(REBREW_GOLD)
	createdObject = d3_CreateSceneModelObject(0, transformedPosition, *dummy + 0x84, *a1);
	if (createdObject != 0) {
		d3_UpdateObjectLighting(createdObject);
	}
	return createdObject;
#else
	return d3_CreateSceneModelObject(0, transformedPosition, *dummy + 0x84, *a1);
#endif
}
