#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/d3_d3d_device.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_object_view_tl.h"
#include "Develop/Units/vfs/vfs.h"

#include <math.h>

typedef struct {
	char pad_000[0x1fc];
	void* kinder;
} ITEM_448a00;
typedef unsigned char u8;
typedef struct STEP_VEC4 {
	float x;
	float y;
	float z;
	float w;
} STEP_VEC4;

extern unsigned char d3_NoTextures;
extern char d3_DebugHotkeyLastScancode;
extern unsigned char io_KeyDownTable[256];
extern char io_ShiftKeyDown;
extern char io_LeftControlKeyDown;
extern char io_TabKeyDown;
extern int d3_TopViewCamera;
extern int d3_FrontViewCamera;
extern int d3_SideViewCamera;
extern int d3_MegaCamera;
extern const float d3_UnitAxisVectors[3];

struct VFS_DIR;

void vfs_WriteInt(int, int);
void ReportMessage(const char*);
void d3_AttachSceneNode(ITEM_448a00*, ITEM_448a00*);
void d3_UnlinkObject(ITEM_448a00*);

#define FreeCamScaleStep 30.0f
#define FreeCamScaleMax 3.0f
#define DebugScaleBias 1.0f
#define DebugScaleMax 3.0f
#define DebugScaleStep 30.0f

void d3_SetZEnableMode(char on);
void d3_TraverseSceneObjects(int list, char* p, int mask, void (*fn)(char*));
void d3_InvalidateSceneRenderCache(unsigned char a);
void io_SetMouseCursorPos(int x, int y);
char d3_StepObjectBasisTransform(void* selfArg, float* dir, float* pos, void* view, float* outA, float* outB);
void d3_SetNodePosition(int h, void* p);
void d3_SetObjectRotation(int h, void* p);
void UpdateSceneLighting(int a);
int d3_SelectDebugLightAxis(int a);
char d3_HandleDebugCameraHotkeys(void);

int CompareVector3WithinTolerance(float*, float*, float);
void d3_ComposeObserverMatrix(void*, void*, int, float*);
float* __stdcall D3DXMatrixTranspose(float*, const float*);
void d3_BuildEulerRotationMatrix(float*, float*);
float* __stdcall D3DXMatrixMultiply(float*, const float*, const float*);
void d3_MatrixToEulerAngles(float*, float*);

/* ADDRESS: GOLDTL 0x00448a00 */
void SaveGroup(void* name, int count, ITEM_448a00** list)
{
	void* cont;
	ITEM_448a00* p;
	int i;
	char found;
	void* kinder;

	if (count <= 0) {
		return;
	}
	found = 0;
	for (i = 0; i < count; i++) {
		p = list[i];
		if (found != 0) {
			if (kinder != p->kinder) {
				ReportMessage("SaveGroup is not possible, because root-objects have different parents!");
				return;
			}
		}
		else {
			kinder = p->kinder;
			found = 1;
		}
	}
	if (kinder == 0) {
		cont = vfs_Tfopen(name, "wb", vfs_RootDir);
		vfs_WriteInt((int) cont, 0x3a6c00bb);
		vfs_WriteInt((int) cont, count);
		for (i = 0; i < count; i++) {
			d3_WriteSceneNodeTree((int) cont, (struct Node*) list[i]);
		}
		CloseVfsStream(cont);
		return;
	}
	for (i = 0; i < count; i++) {
		d3_UnlinkObject(list[i]);
		d3_AttachSceneNode(kinder, list[i]);
	}
	cont = vfs_Tfopen(name, "wb", vfs_RootDir);
	vfs_WriteInt((int) cont, 0x3a6c00bb);
	vfs_WriteInt((int) cont, 1);
	d3_WriteSceneNodeTree((int) cont, (struct Node*) list[0]);
	CloseVfsStream(cont);
}

/* --- d3_HandleDebugCameraHotkeys.c --- */
/* ADDRESS: GOLDTL 0x00448b10 */
char d3_HandleDebugCameraHotkeys(void)
{
	unsigned char flags[8];
	char* node;
	void* dst;
	int count;
	int redraw;

	if (io_LastKeyScancode != d3_DebugHotkeyLastScancode) {
		count = 8;
		dst = flags;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (dst);
			const char* copy_src_ = (const char*) (&d3_RenderQualityFlags);
			int copy_len_ = (int) (count);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
			mov edi, dst                          ; edi = destination
			mov esi, offset d3_RenderQualityFlags ; esi = source
			mov ebx, count                        ; ebx = byte count
			lea ecx, [edi+edi*2]                  ; ecx = 3 * destination
			and ecx, 3                            ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx                          ; bytes left after the head
			jle short L_copy_tail                 ; too short for the aligned path: do it all bytewise
			rep movsb                             ; copy one byte at a time
			mov ecx, ebx                          ; ecx = bytes after the head
			and ebx, 3                            ; ebx = tail bytes
			shr ecx, 2                            ; ecx = whole dwords
			rep movsd                             ; copy four bytes at a time
		L_copy_tail:
			add ecx, ebx                          ; ecx = remaining bytes
			rep movsb                             ; copy one byte at a time
		}
		/* clang-format on */
#endif
		d3_DebugHotkeyLastScancode = io_LastKeyScancode;
		redraw = 0;
		switch ((unsigned char) io_LastKeyScancode) {
		case 0x30:
			flags[0] ^= ((unsigned char) (~(flags[0] >> 1) << 1) ^ flags[0]) & 2;
			redraw = 1;
			break;
		case 0x2e:
			node = d3_ActiveCamera;
			if (d3_DebugSelectedNode == (int) node) {
				for (node = d3_ObjectListHead; *(int*) (node + 0x218) != 4; node = d3_GetNextSceneNode(node)) {
					if (node == d3_SceneRootSentinel) {
						return 0;
					}
				}
				if (node == d3_SceneRootSentinel) {
					return 0;
				}
			}
			d3_DebugSelectedNode = (int) node;
			return 0;
		case 0x1f:
			if (flags[0] & 0x1c) {
				if (d3_ShadowRenderEnabled) {
					flags[0] &= 0xe3;
				}
				else {
					d3_ShadowRenderEnabled = 1;
				}
			}
			else {
				d3_ShadowRenderEnabled = 0;
				flags[0] = (flags[0] & 0xe7) | 4;
			}
			d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x1ff, d3_ClearAuxSlotState);
			redraw = 1;
			break;
		case 0x14:
			d3_NoTextures = !d3_NoTextures;
			break;
		case 0x15:
			d3_SetZEnableMode(!d3_WBufferEnabled);
			break;
		}
		if (redraw) {
			d3_InvalidateSceneRenderCache(0);
			d3_ResetRenderStates(flags);
		}
	}
	return 0;
}

/* Project one entity point through the active camera basis. The view matrix is built from the
 * entity's own view object (or the pass-through view when it has none), the direction vector is
 * rotated into that basis and both out-points receive the tracker and the position marker. */
/* ADDRESS: GOLDTL 0x00448cc0 */
char d3_StepObjectBasisTransform(void* selfArg, float* dir, float* pos, void* view, float* outA, float* outB)
{
	D3_OBJECT_VIEW_TL* self = (D3_OBJECT_VIEW_TL*) selfArg;
	STEP_VEC4 t;
	STEP_VEC4 v;
	float m[4][4];
	float p[16];
	float q[16];
	float r[16];
	float x;
	float y;
	float z;
	float len;
	float s;
	float c;
	float ang;
	unsigned char same;
	unsigned char valid;
	unsigned char written;
	unsigned char flag;

	v.x = 0.0f;
	v.y = 0.0f;
	v.z = 0.0f;
	v.w = 0.0f;
	same = (CompareVector3WithinTolerance(dir, &v.x, 0.001f) == 0);
	written = 0;
	valid = (CompareVector3WithinTolerance(pos, &v.x, 0.001f) == 0 && self->flags2.s32 != 0);
	flag = 0;
	if (self->eltern.s32 != 0) {
		d3_ComposeObserverMatrix(self->eltern.vp, ((self->flags0.u8 & 0x20) ? 0 : view), 1, p);
		D3DXMatrixTranspose(m[0], p);
	}
	else {
		D3DXMatrixTranspose(m[0], (float*) ((unsigned char*) view + 0x18c));
	}
	if (self->flags2.s32 == 3) {
		if (valid) {
			outB[0] = self->rotationX.f32 + pos[0];
			outB[1] = self->rotationY.f32 + pos[1];
			outB[2] = self->rotationZ.f32 + pos[2];
			flag = 1;
		}
		if (same) {
			if (((unsigned char*) self) == *(unsigned char**) &d3_MegaCamera && d3_QuadViewEnabled == 0) {
				t.x =
					m[0][0] * d3_UnitAxisVectors[0] + m[1][0] * d3_UnitAxisVectors[1] + m[2][0] * d3_UnitAxisVectors[2];
				z = m[2][2];
				t.z = m[0][2] * d3_UnitAxisVectors[0] + m[1][2] * d3_UnitAxisVectors[1] + z * d3_UnitAxisVectors[2];
				t.y = 0.0f;
				len = sqrt(t.x * t.x + t.z * t.z);
				if (len < 0.1f) {
					y = dir[1];
					t.x = dir[0];
					t.y = y;
					x = t.x * m[0][0] + t.y * m[1][0] + 0.0f * m[2][0];
					c = t.x;
					z = t.y * m[1][2];
					z += c * m[0][2];
					z += 0.0f * m[2][2];
				}
				else {
					ang = -d3_WrapYawDelta((int) d3_UnitAxisVectors, (int) &t.x);
					y = dir[1];
					t.x = dir[0];
					t.z = y;
					s = (float) sin(ang);
					c = (float) cos(ang);
					x = c * t.x;
					x += s * t.z;
					z = c * t.z - s * t.x;
				}
				outA[0] = x + self->positionX.f32;
				outA[1] = self->positionY.f32;
				outA[2] = z + self->positionZ.f32;
				t.x = 0.0f;
				t.y = dir[2];
				t.z = 0.0f;
				outA[0] = t.x + outA[0];
				outA[1] = t.y + outA[1];
				outA[2] = t.z + outA[2];
			}
			else {
				x = m[2][0] * dir[2];
				x += m[0][0] * dir[0];
				x += m[1][0] * dir[1];
				t.x = x;
				y = m[2][1] * dir[2];
				y += m[0][1] * dir[0];
				y += m[1][1] * dir[1];
				t.y = y;
				z = m[2][2] * dir[2];
				z += m[0][2] * dir[0];
				z += m[1][2] * dir[1];
				t.z = z;
				outA[0] = t.x + self->positionX.f32;
				outA[1] = t.y + self->positionY.f32;
				outA[2] = t.z + self->positionZ.f32;
			}
			written = 1;
		}
	}
	else {
		if (same) {
			x = m[2][0] * dir[2];
			x += m[0][0] * dir[0];
			x += m[1][0] * dir[1];
			t.x = x;
			y = m[2][1] * dir[2];
			y += m[0][1] * dir[0];
			y += m[1][1] * dir[1];
			t.y = y;
			z = m[2][2] * dir[2];
			z += m[0][2] * dir[0];
			z += m[1][2] * dir[1];
			t.z = z;
			written = 1;
			outA[0] = t.x + self->positionX.f32;
			outA[1] = t.y + self->positionY.f32;
			outA[2] = t.z + self->positionZ.f32;
		}
		if (valid) {
			d3_ComposeObserverMatrix(self, ((self->flags0.u8 & 0x20) ? 0 : view), 1, p);
			d3_BuildEulerRotationMatrix(pos, r);
			D3DXMatrixMultiply(q, p, r);
			if (!(self->flags0.u8 & 0x20)) {
				D3DXMatrixMultiply(p, q, m[0]);
				d3_MatrixToEulerAngles(p, outB);
			}
			else {
				d3_MatrixToEulerAngles(q, outB);
			}
			flag = 1;
		}
	}
	return (flag << 1) | written;
}

/* --- d3_GetDefaultCameraInputResult.c --- */
/* ADDRESS: GOLDTL 0x00449120 */
char d3_GetDefaultCameraInputResult(void)
{
	return 0;
}

/* --- d3_UpdateFreeCameraInput.c --- */
/* ADDRESS: GOLDTL 0x00449130 */
char d3_UpdateFreeCameraInput(void)
{
	char position_or_input_changed;
	char rotation_changed;
	char alternate_axis_modifier;
	char shift_down;
	int mouse_delta_y;
	int mouse_delta_x;
	float horizontal_drag_delta;
	float vertical_orbit_delta;
	float vertical_drag_delta;
	float horizontal_orbit_delta;
	float horizontal_ratio;
	float vertical_ratio;
	float horizontal_drag_scale;
	float vertical_drag_scale;
	float motion[3];
	char new_rotation[12];
	float rotate[4];
	char new_position[16];

	position_or_input_changed = 0;
	rotation_changed = 0;
	if (d3_DebugSelectedNode == 0) {
		return 0;
	}
	shift_down = io_ShiftKeyDown;
	motion[0] = 0.0f;
	motion[1] = 0.0f;
	motion[2] = 0.0f;
	rotate[0] = 0.0f;
	rotate[1] = 0.0f;
	rotate[2] = 0.0f;
	alternate_axis_modifier = io_LeftControlKeyDown;
	vertical_drag_delta = 0.0f;
	horizontal_drag_delta = 0.0f;
	vertical_orbit_delta = 0.0f;
	horizontal_orbit_delta = 0.0f;
	if (io_LeftButtonPressed != 0) {
		d3_FreeCamLastMouseX = io_ActiveCursorX;
		d3_FreeCamLastMouseY = io_ActiveCursorY;
	}
	else if (
		io_LeftButtonHeld != 0 && *(int*) (d3_DebugSelectedNode + 0x218) != 0 &&
		*(int*) (d3_DebugSelectedNode + 0x218) < 5 && d3_DebugSelectedNode != d3_TopViewCamera &&
		d3_DebugSelectedNode != d3_FrontViewCamera && d3_DebugSelectedNode != d3_SideViewCamera
	) {
		if (CursorOsBypass != 0) {
			CursorOsBypass = 0;
			d2_ToggleMouseClipBounds(0);
		}
		if (d3_DebugMouseAxisXEnabled != 0) {
			rotation_changed = 1;
			mouse_delta_x = (int) ((short*) io_PolledCursorState)[0] - d3_FreeCamLastMouseX;
		}
		else {
			mouse_delta_x = 0;
		}
		if (d3_DebugMouseAxisYEnabled != 0) {
			rotation_changed = 1;
			mouse_delta_y = (int) ((short*) io_PolledCursorState)[1] - d3_FreeCamLastMouseY;
		}
		else {
			mouse_delta_y = 0;
		}
		d3_FreeCamLastMouseX = ((short*) io_PolledCursorState)[0];
		d3_FreeCamLastMouseY = ((short*) io_PolledCursorState)[1];
		horizontal_orbit_delta = (float) mouse_delta_x / (unsigned int) d3_ScreenWidth * 3.1415927f;
		vertical_orbit_delta = (float) mouse_delta_y / (unsigned int) d3_ScreenHeight * 3.1415927f;
	}
	if (io_RightButtonPressed != 0) {
		d3_FreeCamLastMouseX = ((short*) io_PolledCursorState)[0];
		d3_FreeCamLastMouseY = ((short*) io_PolledCursorState)[1];
	}
	else if (io_RightButtonHeld != 0) {
		if (CursorOsBypass != 0) {
			CursorOsBypass = 0;
			d2_ToggleMouseClipBounds(0);
		}
		if (d3_DebugMouseAxisXEnabled != 0) {
			position_or_input_changed = 1;
			mouse_delta_x = (int) ((short*) io_PolledCursorState)[0] - d3_FreeCamLastMouseX;
		}
		else {
			mouse_delta_x = 0;
		}
		if (d3_DebugMouseAxisYEnabled != 0) {
			position_or_input_changed = 1;
			mouse_delta_y = (int) ((short*) io_PolledCursorState)[1] - d3_FreeCamLastMouseY;
		}
		else {
			mouse_delta_y = 0;
		}
		d3_FreeCamLastMouseX = ((short*) io_PolledCursorState)[0];
		d3_FreeCamLastMouseY = ((short*) io_PolledCursorState)[1];
		horizontal_ratio = (float) mouse_delta_x / (float) (unsigned int) d3_ScreenWidth;
		vertical_ratio = (float) mouse_delta_y / (float) (unsigned int) d3_ScreenHeight;
		horizontal_drag_scale =
			(((FreeCamScaleMax) <
			  ((float) (fabs((double) mouse_delta_x) + 1.0) * FreeCamScaleStep / (float) (unsigned int) d3_ScreenWidth))
				 ? (FreeCamScaleMax)
				 : ((float) (fabs((double) mouse_delta_x) + 1.0) * FreeCamScaleStep /
					(float) (unsigned int) d3_ScreenWidth));
		vertical_drag_scale =
			(((FreeCamScaleMax) < ((float) (fabs((double) mouse_delta_y) + 1.0) * FreeCamScaleStep /
								   (float) (unsigned int) d3_ScreenHeight))
				 ? (FreeCamScaleMax)
				 : ((float) (fabs((double) mouse_delta_y) + 1.0) * FreeCamScaleStep /
					(float) (unsigned int) d3_ScreenHeight));
		horizontal_drag_delta = horizontal_drag_scale * horizontal_ratio * 256.0f;
		vertical_drag_delta = vertical_drag_scale * vertical_ratio * -256.0f;
	}
	if (io_RightButtonHeld == 0 && io_LeftButtonHeld == 0 && CursorOsBypass == 0) {
		CursorOsBypass = 1;
		d2_ToggleMouseClipBounds(1);
		io_SetMouseCursorPos(io_ActiveCursorX, io_ActiveCursorY);
	}
	if (io_MouseWheelDown != 0) {
		rotate[2] = rotate[2] + 100.0f;
		position_or_input_changed = 1;
	}
	else if (io_MouseWheelUp != 0) {
		rotate[2] = rotate[2] - 100.0f;
		position_or_input_changed = 1;
	}
	if (io_TabKeyDown != 0) {
		position_or_input_changed = 1;
	}
	else if (position_or_input_changed == 0 && rotation_changed == 0) {
		goto check_lighting_and_hotkeys;
	}
	if (shift_down != 0 || alternate_axis_modifier != 0) {
		motion[2] = horizontal_orbit_delta;
	}
	else {
		motion[0] = vertical_orbit_delta;
		motion[1] = horizontal_orbit_delta;
	}
	if (shift_down != 0 || alternate_axis_modifier != 0) {
		rotate[2] = vertical_drag_delta;
	}
	else {
		rotate[0] = horizontal_drag_delta;
		rotate[1] = (float) ((unsigned char) io_TabKeyDown * 0x28) + vertical_drag_delta;
	}
	if (position_or_input_changed != 0 || rotation_changed != 0) {
		char transform_change_flags = d3_StepObjectBasisTransform(
			(void*) d3_DebugSelectedNode,
			rotate,
			motion,
			d3_ActiveCamera,
			(float*) new_position,
			(float*) new_rotation
		);
		rotation_changed = ((unsigned char) transform_change_flags >> 1);
		position_or_input_changed = transform_change_flags & 1;
		if (position_or_input_changed != 0) {
			d3_SetNodePosition(d3_DebugSelectedNode, new_position);
		}
		if (rotation_changed != 0) {
			d3_SetObjectRotation(d3_DebugSelectedNode, new_rotation);
		}
	}
check_lighting_and_hotkeys:
	if (io_LeftButtonClicked != 0) {
		UpdateSceneLighting(0);
		position_or_input_changed = 1;
	}
	if (io_RightButtonReleased != 0) {
		UpdateSceneLighting(0);
		position_or_input_changed = 1;
	}
	return (d3_HandleDebugCameraHotkeys() | position_or_input_changed) || rotation_changed;
}

/* --- d3_debug_object_input.c --- */
/* ADDRESS: GOLDTL 0x00449600 */
int d3_SelectDebugLightAxis(int axis_mode)
{
	switch (axis_mode) {
	case 1:
		return d3_TopViewCamera;
	case 2:
		return d3_FrontViewCamera;
	case 3:
		return d3_SideViewCamera;
	}
	return d3_MegaCamera;
}

/* ADDRESS: GOLDTL 0x00449630 */
char d3_HandleDebugObjectInput(void)
{
	char dirty;
	char changed;
	int handle;
	int dy;
	int dx;
	float r;
	float f10;
	float f04;
	float f14;
	float fx;
	float fy;
	float scale_x;
	float scale_y;
	short mx;
	short my;
	unsigned int w;
	unsigned int ht;
	float p28[3];
	float rotation[3];
	float p34[4];
	float p44[4];

	dirty = 0;
	changed = 0;
	if (d3_DebugSelectedNode == 0) {
		return 0;
	}
	handle = d3_SelectDebugLightAxis(d3_DebugLightAxisMode);
	my = io_ActiveCursorY;
	mx = io_ActiveCursorX;
	ht = d3_ScreenHeight;
	w = d3_ScreenWidth;
	p28[0] = 0.0f;
	p28[1] = 0.0f;
	p28[2] = 0.0f;
	p34[0] = 0.0f;
	p34[1] = 0.0f;
	p34[2] = 0.0f;
	f04 = 0.0f;
	r = 0.0f;
	f10 = 0.0f;
	f14 = 0.0f;
	if (io_LeftButtonHeld != 0) {
		if (d3_DebugObjLeftDragActive == 0) {
			d3_DebugObjLeftDragActive = 1;
			d3_DebugObjLastMouseX = io_ActiveCursorX;
			d3_DebugObjLastMouseY = io_ActiveCursorY;
		}
		else if (
			*(int*) (d3_DebugSelectedNode + 0x218) != 0 && d3_DebugSelectedNode != d3_TopViewCamera &&
			d3_DebugSelectedNode != d3_FrontViewCamera && d3_DebugSelectedNode != d3_SideViewCamera
		) {
			if (d3_DebugMouseAxisXEnabled != 0) {
				changed = 1;
				dx = (int) io_ActiveCursorX - d3_DebugObjLastMouseX;
			}
			else {
				dx = 0;
			}
			if (d3_DebugMouseAxisYEnabled != 0) {
				changed = 1;
				dy = (int) io_ActiveCursorY - d3_DebugObjLastMouseY;
			}
			else {
				dy = 0;
			}
			d3_DebugObjLastMouseX = io_ActiveCursorX;
			d3_DebugObjLastMouseY = io_ActiveCursorY;
			f14 = (float) dx / (unsigned int) d3_ScreenWidth * 3.1415927f;
			f10 = (float) dy / (unsigned int) d3_ScreenHeight * 3.1415927f;
		}
	}
	if (io_RightButtonHeld != 0) {
		if (d3_DebugObjRightDragActive == 0) {
			d3_DebugObjRightDragActive = 1;
			d3_DebugObjLastMouseX = io_ActiveCursorX;
			d3_DebugObjLastMouseY = io_ActiveCursorY;
		}
		else {
			if (d3_DebugMouseAxisXEnabled != 0) {
				dx = (int) io_ActiveCursorX - d3_DebugObjLastMouseX;
				dirty = 1;
			}
			else {
				dx = 0;
			}
			if (d3_DebugMouseAxisYEnabled != 0) {
				dy = (int) io_ActiveCursorY - d3_DebugObjLastMouseY;
				dirty = 1;
			}
			else {
				dy = 0;
			}
			d3_DebugObjLastMouseX = io_ActiveCursorX;
			d3_DebugObjLastMouseY = io_ActiveCursorY; /* R */
			fx = (float) dx / (float) (unsigned int) d3_ScreenWidth;
			fy = (float) dy / (float) (unsigned int) d3_ScreenHeight;
			scale_x =
				(((DebugScaleMax) <
				  (((float) fabs(dx) + DebugScaleBias) * DebugScaleStep / (float) (unsigned int) d3_ScreenWidth))
					 ? (DebugScaleMax)
					 : (((float) fabs(dx) + DebugScaleBias) * DebugScaleStep / (float) (unsigned int) d3_ScreenWidth));
			scale_y =
				(((DebugScaleMax) <
				  (((float) fabs(dy) + DebugScaleBias) * DebugScaleStep / (float) (unsigned int) d3_ScreenHeight))
					 ? (DebugScaleMax)
					 : (((float) fabs(dy) + DebugScaleBias) * DebugScaleStep / (float) (unsigned int) d3_ScreenHeight));
			r = scale_x * fx * 256.0f;
			f04 = scale_y * fy * -256.0f;
		}
	}
	if (dirty != 0 || changed != 0) {
		if (d3_DebugSelectedNode == d3_MegaCamera) {
			if (io_ShiftKeyDown == 0 && io_LeftControlKeyDown == 0) { /* M1 */
				p28[0] = f10;
				p28[1] = f14;
				goto both;
			}
			p28[2] = f14;
			if (io_ShiftKeyDown != 0 || io_KeyDownTable[0x1d] != 0) {
				p34[2] = f04;
			}
			else {
			both:
				p34[0] = r;
				p34[1] = f04;
			}
		}
		/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
		else if (d3_QuadViewEnabled != 0) {
			if (io_ShiftKeyDown != 0) {
				p28[1] = f14;
			}
			else if (io_LeftControlKeyDown != 0) {
				p28[0] = f14;
			}
			else {
				p28[2] = f14;
			}
			if (io_ShiftKeyDown != 0 || io_LeftControlKeyDown != 0) { /* Q */
				p34[2] = f04;
			}
			else {
				p34[0] = r;
				p34[1] = f04;
			}
		}
		else {
			if (io_ShiftKeyDown != 0) {
				p28[1] = f14;
			}
			else if (io_LeftControlKeyDown != 0) {
				p28[0] = f14;
			}
			else {
				p28[2] = f14;
			}
			if (io_ShiftKeyDown != 0 || io_LeftControlKeyDown != 0) { /* N */
				p34[2] = f04;
			}
			else {
				p34[0] = r;
				p34[1] = f04;
			}
		}
		dirty = d3_StepObjectBasisTransform((void*) d3_DebugSelectedNode, p34, p28, (void*) handle, p44, rotation);
		changed = (u8) dirty >> 1;
		dirty &= 1;
		if (dirty != 0) {
			d3_SetNodePosition(d3_DebugSelectedNode, p44);
		}
		if (changed != 0 && d3_DebugSelectedNode != d3_TopViewCamera && d3_DebugSelectedNode != d3_FrontViewCamera &&
			d3_DebugSelectedNode != d3_SideViewCamera) {
			d3_SetObjectRotation(d3_DebugSelectedNode, rotation);
		}
	}
	if (d3_DebugObjLeftDragActive != 0 && io_LeftButtonClicked != 0) {
		d3_DebugObjLeftDragActive = 0;
		UpdateSceneLighting(1);
		dirty = 1;
	}
	if (d3_DebugObjRightDragActive != 0 && io_RightButtonReleased != 0) {
		d3_DebugObjRightDragActive = 0;
		UpdateSceneLighting(1);
		dirty = 1;
	}
	return (u8) (d3_HandleDebugCameraHotkeys() | dirty) || changed;
}
