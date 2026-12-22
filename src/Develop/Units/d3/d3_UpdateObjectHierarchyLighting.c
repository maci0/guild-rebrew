void d3_UpdateObjectLighting(void);

/* d3_UpdateObjectHierarchyLighting -- if(a) d3_TraverseSceneObjects([a+0x208], a, 0x240, 0x453270). */

int d3_TraverseSceneObjects(int, int, int, int);

/* ADDRESS: GOLDDE 0x00453580 */
void d3_UpdateObjectHierarchyLighting(char* a)
{
	if (a != 0) {
		d3_TraverseSceneObjects(*(int*) (a + 0x208), (int) a, 0x240, (int) d3_UpdateObjectLighting);
	}
}
