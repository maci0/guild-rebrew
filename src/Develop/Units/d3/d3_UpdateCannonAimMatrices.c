extern const float d3_UnitAxisVectors[8];
extern const float d3_BasisUpX;

void d3_TransformDirection(int, void*, void*);

/* ADDRESS: GOLDDETL 0x0056dc00 */
/* ADDRESS: GOLDDE 0x0057f5d0 */
void d3_UpdateCannonAimMatrices(char* obj)
{
	d3_TransformDirection(*(int*) (obj + 0x8c), d3_UnitAxisVectors, obj + 0x24);
	d3_TransformDirection(*(int*) (obj + 0x8c), &d3_BasisUpX, obj + 0x44);
	d3_TransformDirection(*(int*) (obj + 0x8c), (d3_UnitAxisVectors + 4), obj + 0x34);
}
