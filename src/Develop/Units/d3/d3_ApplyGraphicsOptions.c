#include "../../DieGildeAddOn/game/client_game_tables.h"

typedef struct Flags215 {
	char pad0[0x215];
	unsigned char lit : 1;
	unsigned char mirror : 1;
} Flags215;
/* SIZE 0x216 */

typedef struct Node {
	char pad0[0x34];
	Flags215* flags;
	char pad38[0x88 - 0x38];
	void* owner;
} Node;
/* SIZE 0x8c */

extern int d3_GfxDetails;
extern unsigned char d3_OptTextureScale;
extern unsigned char d3_OptLodHandling;
extern unsigned char d3_OptShadowDetail;
extern unsigned char d3_OptFloorMipmapping;
extern unsigned char d3_OptCameraLimits;
extern unsigned char d3_OptCharacterDetail;
extern int d3_FogDensitySetting;
extern float io_OptGfxOffsetChannels[3];
extern float io_OptGfxOffsetMaster;
extern float io_OptGfxScaleChannels[3];
extern float io_OptGfxScaleMaster;
extern float io_OptGfxGammaChannels[3];
extern float io_OptGfxGammaMaster;
extern unsigned char ch_DefaultMirrorFlag;
extern int rd_SupermapSceneSource;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float d3_FogDistanceScale;
extern char d3_Universes[];
extern float d3_CameraPitchFraction;
extern unsigned char d3_FloorMipmapEnabled;

void d3_UpdateSceneDetailLevel(int, int);
void d3_SelectSceneContext(int, int);
#include "Develop/Units/d3/client_scene_loader.h"
void ch_SetLowPolyMode(unsigned char);
void d3_SetCameraHeightFraction(int);
void d3_SetFloorMipmapping(unsigned char);
void d3_ReleaseUnusedSceneObjects(void);
void d3_SetGammaParams(float*, float*, float*);

/* ADDRESS: GOLDDETL 0x005c3800 */
void d3_ApplyGraphicsOptions(void)
{
	unsigned char hi;
	float c[3];
	float b[3];
	float a[3];
	int depth;
	int width;
	int saved;
	int i;
	float s;

	depth = 0;
	width = (*(int*) &d3_ShadowTextureSize);
	hi = 0;
	if (d3_OptShadowDetail == 0) {
		hi = d3_OptShadowDetail;
		ch_DefaultMirrorFlag = 1;
		width = 0x20;
	}
	else if (d3_OptShadowDetail == 1) {
		ch_DefaultMirrorFlag = d3_OptShadowDetail;
		width = 0x20;
		hi = 1;
	}
	else if (d3_OptShadowDetail == 2) {
		ch_DefaultMirrorFlag = 0;
		width = 0x40;
		hi = 1;
	}
	d3_UpdateSceneDetailLevel(rd_SupermapSceneSource, 0);
	if (d3_OptLodHandling == 0) {
		depth = 2;
	}
	else if (d3_OptLodHandling == 1) {
		depth = 4;
	}
	if (depth != d3_LODMode) {
		saved = d3_CurrentContextIndex;
		d3_LODMode = depth;
		d3_SelectSceneContext(0, 0);
		d3_ReloadSceneResources(0x40, 3, 0);
		d3_SelectSceneContext(saved, 0);
	}
	d3_ConfigureSceneRenderQuality(d3_OptFloorMipmapping, 0, 2 - d3_OptTextureScale, hi * width, 0);
	if ((*(int*) &d2_VisitedBuilding) == 0 && (*(int*) &d2_InteriorBuilding) == 0) {
		d3_FogDistanceScale = (1.0 - (d3_FogDensitySetting & 0xff) * 0.01);
	}
	for (i = 0; i < 768; i++) {
		if (((Node**) ch_CharacterSlots)[i] != 0 && ((Node**) ch_CharacterSlots)[i]->owner == &(*d3_Universes)) {
			((Node**) ch_CharacterSlots)[i]->flags->mirror = ch_DefaultMirrorFlag;
		}
	}
	ch_SetLowPolyMode(d3_OptCharacterDetail);
	(*(CameraPreset*) &d3_CameraMinHeight) = d3_CameraPosPresets[d3_OptCameraLimits];
	(*(CameraPreset*) &d3_CameraMaxHeight) = d3_CameraDirPresets[d3_OptCameraLimits];
	if ((*(unsigned char*) &gm_InWorldHud)) {
		d3_SetCameraHeightFraction((*(int*) &d3_CameraPitchFraction));
	}
	if (d3_FloorMipmapEnabled != d3_OptFloorMipmapping) {
		d3_SetFloorMipmapping(d3_OptFloorMipmapping);
	}
	saved = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	d3_ReleaseUnusedSceneObjects();
	if ((*(unsigned char*) &d3_GfxDetails) == 0) {
		d3_SetHighlightMode(0);
	}
	else {
		d3_SetHighlightMode(1);
	}
	d3_SelectSceneContext(saved, 1);
	s = (io_OptGfxOffsetMaster + 0.5f) * 0.5f;
	for (i = 0; i < 3; i++) {
		a[i] = s + io_OptGfxOffsetChannels[i] - 0.5f;
		b[i] = io_OptGfxScaleMaster * io_OptGfxScaleChannels[i];
		c[i] = io_OptGfxGammaMaster * io_OptGfxGammaChannels[i];
	}
	d3_SetGammaParams(a, b, c);
}
