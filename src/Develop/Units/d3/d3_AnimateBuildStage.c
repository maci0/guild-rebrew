extern double dbl_1_47;

typedef struct {
	float x;
	int y;
	int z;
} D3_VEC3_BUILD;
/* SIZE 0xc */

void d3_AnimateObjectTransform(char*, char*, D3_VEC3_BUILD*, int, int);

/* ADDRESS: GOLDDETL 0x00559d10 */
/* ADDRESS: GOLDDE 0x0056b700 */
void d3_AnimateBuildStage(char* obj, char* buildAction)
{
	D3_VEC3_BUILD offset;

	offset.x = *(float*) (obj + 0x84) + dbl_1_47;
	offset.y = *(int*) (obj + 0x88);
	offset.z = *(int*) (obj + 0x8c);
	d3_AnimateObjectTransform(obj, obj + 0x4c, &offset, 0x46, 0x20);
	buildAction[0xd0]--;
}
