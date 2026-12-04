extern float d3_DefaultMaterialDiffuseR;
extern float d3_DefaultMaterialDiffuseG;
extern float d3_DefaultMaterialDiffuseB;
extern float d3_LightAtten0Base;
extern float d3_LightAtten1Base;
extern float d3_LightAtten2Base;
extern float d3_LightAtten0Scale;
extern float d3_LightAtten1Scale;
extern float d3_LightAtten2Scale;
extern float d3_DirLightPowerScale;
extern float d3_PointLightPowerScale;


/* ADDRESS: GOLDTL 0x00516b70 */
/* ADDRESS: GOLDDE 0x005015e0 */
void __cdecl d3_SetInteriorLightingDefaults(void)
{
	d3_DefaultMaterialDiffuseR = 1.0f;
	d3_DefaultMaterialDiffuseG = 0.9f;
	d3_DefaultMaterialDiffuseB = 1.0f;
	d3_LightAtten0Base = 0.0f;
	d3_LightAtten1Base = 0.001f;
	d3_LightAtten2Base = 1.0f;
	d3_LightAtten0Scale = 0.001f;
	d3_LightAtten1Scale = 0.001f;
	d3_LightAtten2Scale = 1.0f;
	d3_DirLightPowerScale = 1.2e-05f;
	d3_PointLightPowerScale = 0.064963f;
}
