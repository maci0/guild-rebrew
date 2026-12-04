#include "Develop/Units/d3/d3_camera.h"
extern int d3_FrameFaceCount;
extern int d3_FrameVertexCount;
extern int g_67bc4c;
extern int g_6b8718;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern unsigned int g_6b8710;
extern unsigned int g_6b8714;
#include "Develop/Units/d8_vesa/d3d_device_view.h"
extern volatile unsigned int gm_GameTicks; void __cdecl d3_FreeMeshObject(void*);
int __cdecl d3_FindTextureVariant(int, char);
void __cdecl d3_ComposeObserverMatrix(char*, char*, int, float*);
void __cdecl d3_SetRenderMaterialState(unsigned char, unsigned char, int, unsigned char, unsigned char);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00455a80 */
int __cdecl d3_UpdateAndRenderEffect(void)
{
	/* Stub: provider restored; native behavior and full C contract unrecovered. */
	return 0;
}

#else
/* ADDRESS: GOLDTL 0x00452740 */
/* ADDRESS: GOLDDE 0x00447ff0 */
void __cdecl d3_UpdateAndRenderEffect(void *arg)
{
	unsigned char *obj;
	int n;
	int i;
	int cnt;
	int p;
	int v;
	int item;
	int first;
	int k;
	float matrix[16];


	int emitted;


	obj = arg;
	if (*(void **) (obj + 0x310) == 0 ||
	    ((char (__cdecl *) (void *, unsigned int)) *(void **) (obj + 0x310))(obj, gm_GameTicks) == 0) {
		d3_FreeMeshObject(obj);
		return;
	}
	d3_FrameFaceCount += *(int *) (obj + 0xd8) * 2;
	d3_FrameVertexCount += *(int *) (obj + 0xd8) * 4;
	n = *(int *) (obj + 0xd8);
	cnt = 0;
	if (n > 0) {
		for (i = 0; i < *(int*) (obj + 0xd8); i++) {
			p = *(int *) (obj + 0x28) + i * 0x54;
			if ((*(unsigned char *) (p + 0x51) & 1) != 0 && *(unsigned char *) (p + 0x4f) > 0) {
				if (*(unsigned char *) (p + 0x50) > 0)
					v = d3_FindTextureVariant(*(int *) (obj + 0xe0), *(char*) (p + 0x50));
				else
					v = *(int *) (obj + 0xdc);
				cnt++;
				*(int *) (*(int *) (obj + 0x2c) - 4 + cnt * 4) = v;
				*(int *) (*(int *) (obj + 0x30) - 4 + cnt * 4) = p;
			}
		}
	}
	d3_ComposeObserverMatrix((char*) obj + 0xe8,
				 (char*) (~-((obj[0x2fc] & 0x20) != 0) & (unsigned int) d3_ActiveCamera), 0, matrix);
	first = (int) ((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl;
	(*(int (__stdcall **) (int, int, float*)) (first + 0x94))((int) d3_Direct3DDevice8, 0x100, matrix);
	if (cnt > 0) {
		for (k = 0; k < cnt; k++) {
			item = *(int *) (*(int *) (obj + 0x2c) + k * 4);
			if (item != 0) {
				int color;
				int vidx;
				int vobj;


				vidx = (int) ((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl;
				(*(int (__stdcall **) (int, int, int)) (vidx + 0xf4))((int) d3_Direct3DDevice8, 0, *(int*) (item + 0x50));
				color = (*(unsigned char *) (item + 0x5a) >> 1) & 1;
				d3_SetRenderMaterialState(*(unsigned char*) (item + 0x58),
							 *(unsigned char*) (item + 0x5a) & 1,
							 *(int *) (item + 0x6c), color, 1);
				if (g_67bc4c - g_6b8718 < cnt - k)
					g_6b8718 = 0;

				emitted = 0;
				if (((unsigned char) g_6b8710 & 0x20) != 0) { int vert;
					v = (-(g_6b8718 != 0) & 0xfffff000) + 0x2000;
					(*(int (__stdcall **) (int, int, int, int *, int))
					 (*(int *) tp_d3_RenderVertexBuffer + 0x2c))((int) tp_d3_RenderVertexBuffer,
												   g_6b8714 * g_6b8718,
												   (cnt - k) * g_6b8714,
												   &vert, v);
					for (i = k; i < cnt; i++) {
						if (*(int *) (*(int *) (obj + 0x2c) + i * 4)
							== *(int*) (*(int*) (obj + 0x2c) + k * 4)) {
							vobj = *(int *) (*(int *) (obj + 0x30) + i * 4);
							*(int *) vert = *(int *) (vobj + 0x38);
							*(int *) (vert + 4) = *(int *) (vobj + 0x3c);
							*(int *) (vert + 8) = *(int *) (vobj + 0x40);
							*(int *) (vert + 0xc) = *(int *) (vobj + 0x48);
							if ((*(unsigned char *) (item + 0x5a) & 1) != 0) {
								int a;

								a = *(unsigned char *) (vobj + 0x4f);
								*(int *) (vert + 0x10) =
									((((*(unsigned char *) (vobj + 0x4e) * a) >> 8 | (a << 8)) << 8
									  | ((*(unsigned char *) (vobj + 0x4d) * a) >> 8))
									 << 8) | ((*(unsigned char *) (vobj + 0x4c) * a) >> 8);
							} else {
								*(int *) (vert + 0x10) = *(int *) (vobj + 0x4c);
							}
							vert += 0x14; emitted++;
							if (i > k) *(int*) (*(int*) (obj + 0x2c) + i * 4) = 0;
						}
					}
				} else { int vert; float sum; sum = 0.0f;
					v = (-(g_6b8718 != 0) & 0xfffff000) + 0x2000;
					(*(int (__stdcall **) (int, int, int, int *, int))
					 (*(int *) tp_d3_RenderVertexBuffer + 0x2c))((int) tp_d3_RenderVertexBuffer,
												   g_6b8714 * g_6b8718,
												   (cnt - k) * g_6b8714,
												   &vert, v);
					for (i = k; i < cnt; i++) {
						if (*(int *) (*(int *) (obj + 0x2c) + i * 4)
							== *(int*) (*(int*) (obj + 0x2c) + k * 4)) {
							vobj = *(int *) (*(int *) (obj + 0x30) + i * 4);
							*(int *) vert = *(int *) (vobj + 0x38);
							*(int *) (vert + 4) = *(int *) (vobj + 0x3c);
							*(int *) (vert + 8) = *(int *) (vobj + 0x40);
							sum += *(float *) (vobj + 0x48);
							if ((*(unsigned char *) (item + 0x5a) & 1) != 0) {
								int a;

								a = *(unsigned char *) (vobj + 0x4f);
								*(int *) (vert + 0xc) =
									((((*(unsigned char *) (vobj + 0x4e) * a) >> 8 | (a << 8)) << 8
									  | ((*(unsigned char *) (vobj + 0x4d) * a) >> 8))
									 << 8) | ((*(unsigned char *) (vobj + 0x4c) * a) >> 8);
							} else {
								*(int *) (vert + 0xc) = *(int *) (vobj + 0x4c);
							}
							vert += 0x10;
							emitted++;
							if (i > k) *(int*) (*(int*) (obj + 0x2c) + i * 4) = 0;
						}
					}
					sum /= emitted;
					(*(int (__stdcall **) (int, int, int)) ((int) ((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl + 0xc8))(
						(int) d3_Direct3DDevice8, 0x9a, *(int*) &sum);
				}
				(*(int (__stdcall **) (int)) (*(int *) tp_d3_RenderVertexBuffer + 0x30))((int) tp_d3_RenderVertexBuffer);
				(*(int (__stdcall **) (int, int, int, int)) ((int) ((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl + 0x118))(
					(int) d3_Direct3DDevice8, 1, g_6b8718, emitted);
				g_6b8718 += cnt;
				*(int *) (*(int *) (obj + 0x2c) + k * 4) = 0;
			}
		}
	}
	d3_RenderedVertexCount += cnt;
	d3_RenderedFaceCount += cnt;
}

#endif
