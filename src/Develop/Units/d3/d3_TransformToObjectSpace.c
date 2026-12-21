#include "Develop/Units/d3/client_scene_transform.h"

struct Node;
void d3_TransformPoint(struct Node*, float*, float*);

/* ADDRESS: GOLDDETL 0x0044adf0 */
/* ADDRESS: GOLDDE 0x00458c10 */
void d3_TransformToObjectSpace(char* o, float* v, float* out)
{
	float t[4];
	float a;
	float b;
	float c;

	a = v[0] + *(float*) (o + 0x6c);
	b = v[1] + *(float*) (o + 0x70);
	c = v[2] + *(float*) (o + 0x74);
	t[0] = a * *(float*) (o + 0x18c) + b * *(float*) (o + 0x19c) + c * *(float*) (o + 0x1ac);
	t[1] = a * *(float*) (o + 0x190) + b * *(float*) (o + 0x1a0) + c * *(float*) (o + 0x1b0);
	t[2] = a * *(float*) (o + 0x194) + b * *(float*) (o + 0x1a4) + c * *(float*) (o + 0x1b4);
	t[0] -= *(float*) (o + 0x6c);
	t[1] -= *(float*) (o + 0x70);
	t[2] -= *(float*) (o + 0x74);
	t[0] += *(float*) (o + 0x4c);
	t[1] += *(float*) (o + 0x50);
	t[2] += *(float*) (o + 0x54);
	d3_TransformPoint((struct Node*) o, t, out);
}
