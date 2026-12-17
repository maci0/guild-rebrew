extern float d3_DefaultMaterialDiffuseR;

/* SIZE 0x44 */
typedef struct {
	float diffuse[4];
	float ambient[4];
	float specular[4];
	float emissive[4];
	float power;
} Material;

/* clang-format off */
#include "Develop/Units/d8_vesa/d3d_device_view.h"
/* clang-format on */
typedef int(__stdcall* Material450b20Fn)(D3D_DEVICE_VIEW*, Material*);

extern float d3_DefaultMaterialDiffuseG;
extern float d3_DefaultMaterialDiffuseB;

/* ADDRESS: GOLDTL 0x00450b20 */
/* ADDRESS: GOLDDETL 0x00446740 */
void d3_SetScaledMaterial(float scale, float* v, unsigned int color, char tint)
{
	Material m;

	m.diffuse[0] = d3_DefaultMaterialDiffuseR;
	m.diffuse[1] = d3_DefaultMaterialDiffuseG;
	m.diffuse[2] = d3_DefaultMaterialDiffuseB;
	m.diffuse[3] = scale;
	m.ambient[0] = scale * v[0] * (1.0f / 255.0f);
	m.ambient[1] = scale * v[1] * (1.0f / 255.0f);
	m.ambient[2] = scale * v[2] * (1.0f / 255.0f);
	if (tint) {
		m.diffuse[0] *= scale;
		m.diffuse[1] *= scale;
		m.diffuse[2] *= scale;
	}
	m.ambient[3] = 1.0f;
	m.emissive[0] = (float) ((color >> 16) & 0xff) * scale * (1.0f / 255.0f);
	m.emissive[1] = (float) ((color >> 8) & 0xff) * scale * (1.0f / 255.0f);
	m.emissive[2] = (float) (color & 0xff) * scale * (1.0f / 255.0f);
	m.emissive[3] = 0.0f;
	m.specular[3] = 0.0f;
	m.specular[2] = 0.0f;
	m.specular[1] = 0.0f;
	m.specular[0] = 0.0f;
	m.power = 0.0f;
	((Material450b20Fn) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->before_render_state[4])(
		(d3_Direct3DDevice8),
		&m
	);
}
