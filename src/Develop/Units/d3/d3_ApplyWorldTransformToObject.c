void d3_TransformWorldToParent(int, int, int, void*, void*);
void d3_SetNodePosition(char*, void*);
void d3_SetObjectRotation(char*, void*);

/* ADDRESS: GOLDDETL 0x0043d630 */
/* ADDRESS: GOLDDE 0x00449920 */
void d3_ApplyWorldTransformToObject(int object, int pos, int rotMatrix)
{
	char a[0xc];
	char b[0x10];

	d3_TransformWorldToParent(object, pos, rotMatrix, b, a);
	d3_SetNodePosition((char*) object, b);
	d3_SetObjectRotation((char*) object, a);
}
