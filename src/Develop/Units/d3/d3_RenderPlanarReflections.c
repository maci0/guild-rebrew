/* SIZE 0x40 */
typedef struct {
	float m[4][4];
} Mat;

/* SIZE 0x10 */
typedef struct {
	float a;
	float b;
	float c;
	float d;
} Plane;

/* SIZE 0x2a2 */
typedef struct {
	char p0[0x26c];
	Plane plane;
	char p27c[0x25];
	unsigned char flags;
} Model;

/* SIZE 0x31c */
typedef struct {
	char p0[0x318];
	Model* model;
} Inst;

/* SIZE 0x88 */
typedef struct {
	char p0[8];
	Mat a;
	Mat b;
} Xform;

/* SIZE 0x217 */
typedef struct {
	char p0[0x1cc];
	Inst* inst;
	char p1d0[0x1c];
	Xform* xf;
	char p1f0[0x26];
	unsigned char flags;
} Ent;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
extern float d3_ReflectionMatrix[16];
extern float d3_ReflectionNormalMatrix[16];

extern char d3_ReflectionPassActive;

void d3_UpdateObjectCameraTransform(Ent*, char*, int);
Mat* __stdcall D3DXMatrixInverseDispatch(Mat*, float*, Mat*);
Mat* __stdcall D3DXMatrixTranspose(Mat*, Mat*);
Plane* __stdcall D3DXPlaneTransformDispatch(Plane*, Plane*, Mat*);
Plane* __stdcall D3DXMatrixReflectDispatch(void*, Plane*);
void d3_VisitSceneObjects(int scene, int node, int flags, void (*callback)(void), void* context);

/* ADDRESS: GOLDTL 0x00451df0 */
/* ADDRESS: GOLDDE 0x004476a0 */
void d3_RenderPlanarReflections(Ent* e)
{
	Plane p;
	Mat m;
	Mat big;

	if (e == 0 || e->inst == 0 || e->inst->model == 0 || !(e->inst->model->flags & 4)) {
		return;
	}
	if (!(e->flags & 0x20) || !(e->flags & 0x40)) {
		d3_UpdateObjectCameraTransform(e, d3_ActiveCamera, 0);
	}
	D3DXMatrixInverseDispatch(&m, 0, &e->xf->a);
	D3DXMatrixTranspose(&m, &m);
	D3DXPlaneTransformDispatch(&p, &e->inst->model->plane, &m);
	D3DXMatrixReflectDispatch(&big, &p);
	D3DXMatrixInverseDispatch(&m, 0, &e->xf->b);
	D3DXMatrixTranspose(&m, &m);
	D3DXPlaneTransformDispatch(&p, &e->inst->model->plane, &m);
	D3DXMatrixReflectDispatch((Mat*) d3_ReflectionMatrix, &p);
	D3DXMatrixInverseDispatch((Mat*) d3_ReflectionNormalMatrix, 0, (Mat*) d3_ReflectionMatrix);
	D3DXMatrixTranspose((Mat*) d3_ReflectionNormalMatrix, (Mat*) d3_ReflectionNormalMatrix);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x16, 2);
	d3_ReflectionPassActive = 1;
	d3_VisitSceneObjects(d3_ActiveScene, 0, 0x40, d3_VisitRenderSceneNode, &big);
	d3_ReflectionPassActive = 0;
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x16, 3);
}
