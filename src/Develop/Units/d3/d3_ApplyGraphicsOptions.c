#ifdef REBREW_GOLD
typedef unsigned char Byte;
typedef struct {
	unsigned int height;
	unsigned int angle;
} CameraPair;
typedef struct {
	char pad[0x211];
	Byte flags;
} Visual;
typedef struct {
	char pad1[0x34];
	Visual* visual;
	char pad2[0x50];
	char* universe;
} Object;

extern int d3_GfxDetails;
extern Byte g_6f35c5, g_6f35c6, g_6f35c7;
extern Byte d3_OptFloorMipmapping, d3_OptCameraLimits, d3_OptCharacterDetail;
extern Byte ch_DefaultMirrorFlag;
extern char gm_InWorldHud;
extern Byte g_63373c;
extern unsigned int d3_ShadowTextureSize, d3_ShadowMaxTextureSize, d3_ModelDetailMode;
extern int d3_CurrentContextIndex, d3_FogDensitySetting;
extern unsigned char g_fd7c4c[];
extern int d3_ActiveScene;
extern char *d2_VisitedBuilding, *d2_InteriorBuilding;
extern float d3_FogDistanceScale, d3_CameraPitchFraction;
extern char d3_Universes[];
extern Object* ch_CharacterSlots[768];
extern char d3_CameraPosPresets[], d3_CameraDirPresets[];
extern float d3_CameraMinHeight, d3_CameraMaxHeight;

extern void d3_ClearAuxSlotState(void);
extern void d3_CleanupObjectAuxSlots(void);
extern char d3_TraverseSceneObjects(char*, char*, unsigned int, void (*)(void));
extern void d3_InvalidateSceneRenderCache(Byte);
extern void d3_UpdateSceneDetailLevel(int, int);
extern void d3_SelectSceneContext(int, int);
#include "Develop/Units/d3/client_scene_loader.h"
extern void d3_SetTextureQuality(Byte, int, Byte, Byte, int);
extern void ch_SetLowPolyMode(Byte);
extern void d3_SetCameraHeightFraction(float);
extern void d3_SetFloorTextureMode(Byte);
extern void d3_ReleaseUnusedSceneObjects(void);
extern void d3_SetHighlightMode(Byte);

/* ADDRESS: GOLD 0x005d5d90 */
/* ADDRESS: GOLDDE 0x005d5c40 */
void d3_ApplyGraphicsOptions(void)
{
	Byte shadowOption;
	unsigned int oldSize;
	unsigned int shadowSize;
	unsigned int modelDetail;
	Byte shadows;
	Byte modelOption;
	int context;
	Object** slot;
	Object* object;
	Visual* visual;
	unsigned int cameraIndex;

	shadowOption = g_6f35c7;
	oldSize = d3_ShadowTextureSize;
	modelDetail = 0;
	shadows = 0;
	shadowSize = oldSize;
	if (shadowOption == 0) {
		shadows = g_6f35c7;
		ch_DefaultMirrorFlag = 1;
		shadowSize = 32;
	}
	else if (shadowOption == 1) {
		ch_DefaultMirrorFlag = shadowOption;
		shadowSize = 32;
		shadows = 1;
	}
	else if (shadowOption == 2) {
		ch_DefaultMirrorFlag = 0;
		shadowSize = 64;
		shadows = 1;
	}

	if (shadowSize != d3_ShadowTextureSize) {
		d3_TraverseSceneObjects((char*) d3_ActiveScene, 0, 64, d3_ClearAuxSlotState);
		d3_TraverseSceneObjects((char*) d3_ActiveScene, 0, 64, d3_CleanupObjectAuxSlots);
		d3_ShadowTextureSize = shadowSize;
		if (shadowSize >= d3_ShadowMaxTextureSize) {
			d3_ShadowTextureSize = d3_ShadowMaxTextureSize;
		}
		d3_InvalidateSceneRenderCache(0);
	}

	d3_UpdateSceneDetailLevel(*(int*) g_fd7c4c, 0);
	modelOption = g_6f35c6;
	if (modelOption == 0) {
		modelDetail = 2;
	}
	else if (modelOption == 1) {
		modelDetail = 4;
	}

	if (modelDetail != d3_ModelDetailMode) {
		context = d3_CurrentContextIndex;
		d3_ModelDetailMode = modelDetail;
		d3_SelectSceneContext(0, 0);
		d3_ReloadSceneResources(64, 3, 0);
		d3_SelectSceneContext(context, 0);
	}

	d3_SetTextureQuality(d3_OptFloorMipmapping, 0, (Byte) (2 - g_6f35c5), shadows, 0);

	if (d2_VisitedBuilding == 0 && d2_InteriorBuilding == 0) {
		d3_FogDistanceScale = 1.0 - (float) (d3_FogDensitySetting & 255) * 0.01;
	}

	slot = ch_CharacterSlots;
	do {
		object = *slot;
		if (object != 0 && object->universe == d3_Universes) {
			visual = object->visual;
			visual->flags ^= ((ch_DefaultMirrorFlag << 3) ^ visual->flags) & 8;
		}
		++slot;
	} while ((long) slot < (long) (ch_CharacterSlots + 768));

	ch_SetLowPolyMode(d3_OptCharacterDetail);
	cameraIndex = (unsigned int) d3_OptCameraLimits << 3;
	*(CameraPair*) &d3_CameraMinHeight = *(CameraPair*) ((char*) d3_CameraPosPresets + cameraIndex);
	*(CameraPair*) &d3_CameraMaxHeight = *(CameraPair*) ((char*) d3_CameraDirPresets + cameraIndex);

	if (gm_InWorldHud != 0) {
		d3_SetCameraHeightFraction(d3_CameraPitchFraction);
	}

	if (g_63373c != d3_OptFloorMipmapping) {
		d3_SetFloorTextureMode(d3_OptFloorMipmapping);
	}

	context = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	d3_ReleaseUnusedSceneObjects();
	if ((*(unsigned char*) &d3_GfxDetails) == 0) {
		d3_SetHighlightMode(0);
	}
	else {
		d3_SetHighlightMode(1);
	}
	d3_SelectSceneContext(context, 1);
}
#else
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
extern int rd_SupermapSceneSource;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float d3_FogDistanceScale;
extern char d3_Universes[];
extern float d3_CameraPitchFraction;
extern unsigned int d3_ModelDetailMode;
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
	if (depth != d3_ModelDetailMode) {
		saved = d3_CurrentContextIndex;
		d3_ModelDetailMode = depth;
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
#endif
