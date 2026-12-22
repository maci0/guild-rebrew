#include "Develop/Units/d2.v1/d2_gui.h"

#include <stdarg.h>
#include <string.h>

/* SIZE 0x58 */
typedef struct {
	int type;
	float pos[3];
	float f10;
	float rot[3];
	char pad20[0x38];
} Ent4cf450;

/* SIZE 0xc */
typedef struct {
	unsigned char b0;
	unsigned char r0 : 2;
	unsigned char a : 1;
	unsigned char c : 1;
	unsigned char b : 1;
	unsigned char r1 : 3;
	unsigned char pad2[6];
	unsigned char r2 : 1;
	unsigned char e : 1;
	unsigned char r3 : 6;
	unsigned char pad9[3];
} Flags4cf450;

int d3_CameraAnimating = 0;
extern char* d3_ActiveCamera;

int d3_FindSceneObject(int rootObj, int flags, int matchPtr, char* name);
int d3_CreateObjectAnimation(char* obj, Flags4cf450 fl, int n, void* ents);

/* The waypoint object's flag that marks a camera marker. */
#if defined(REBREW_GOLD)
#define WAYPOINT_MARKER(o) (*(unsigned char*) ((o) + 0x211) & 0x01)
#else
#define WAYPOINT_MARKER(o) (*(unsigned char*) ((o) + 0x214) & 0x40)
#endif

/* ADDRESS: GOLDTL 0x00414d20 */
/* ADDRESS: GOLDDETL 0x004132d0 */
/* ADDRESS: GOLD 0x004136d0 */
/* ADDRESS: GOLDDE 0x004136d0 */
int d3_StartCameraFlight(int duration, int count, ...)
{
	Ent4cf450 keyframes[64];
	char waypoint_name[0x60];
	char* waypoint_objects[16];
	Flags4cf450 animation_flags;
	int resolved_waypoint_count;
	int waypoint_index;
	int keyframe_index;
	int i;
	char* script_waypoint_name;
	char* found_object;
	char* waypoint_object;
	float* active_camera;
	va_list waypoint_args;

	for (i = 12; i < 16; i++) {
		waypoint_objects[i] = 0;
	}
	resolved_waypoint_count = 0;
	waypoint_objects[0] = 0;
	waypoint_objects[1] = 0;
	waypoint_objects[2] = 0;
	waypoint_objects[3] = 0;
	waypoint_objects[4] = 0;
	waypoint_objects[5] = 0;
	waypoint_objects[6] = 0;
	waypoint_objects[7] = 0;
	waypoint_objects[8] = 0;
	waypoint_objects[9] = 0;
	waypoint_objects[10] = 0;
	waypoint_objects[11] = 0;
	if (d3_CameraAnimating != 0) {
		return 0;
	}
	{
		int dst;
		int len;

		len = sizeof(keyframes);
		dst = (int) keyframes;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (dst);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, dst         ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	{
		int len;
		int dst;

		len = sizeof(animation_flags);
		dst = (int) &animation_flags;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (dst);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, dst         ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L2         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L2:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	animation_flags.a = 1;
	animation_flags.b = 1;
	animation_flags.e = 1;
	animation_flags.c = 1;

	va_start(waypoint_args, count);
	for (waypoint_index = 0; waypoint_index < count; waypoint_index++) {
		script_waypoint_name = va_arg(waypoint_args, char*);
		strcpy(waypoint_name, script_waypoint_name);
		if (waypoint_name[0] != 0) {
			found_object = (char*) d3_FindSceneObject(0, 0x160, 0, waypoint_name);
			waypoint_objects[resolved_waypoint_count] = found_object;
			if (found_object == 0) {
				return 0;
			}
			resolved_waypoint_count++;
		}
	}
	va_end(waypoint_args);

	count = duration / resolved_waypoint_count;
	active_camera = (float*) d3_ActiveCamera;
	keyframes[0].rot[0] = 0.0f;
	keyframes[0].rot[1] = 0.0f;
	keyframes[0].rot[2] = 0.0f;
	keyframes[0].pos[0] = 0.0f;
	keyframes[0].pos[1] = 0.0f;
	keyframes[0].pos[2] = 0.0f;
	keyframe_index = 1;
	keyframes[0].type = count;
	for (waypoint_index = 0; waypoint_index < resolved_waypoint_count; waypoint_index++) {
		waypoint_object = waypoint_objects[waypoint_index];
		if (waypoint_object == 0) {
			continue;
		}
		if (WAYPOINT_MARKER(waypoint_object) != 0) {
			keyframes[keyframe_index].pos[0] = *(float*) (waypoint_object + 0x5c);
			keyframes[keyframe_index].pos[1] = *(float*) (waypoint_object + 0x60);
			keyframes[keyframe_index].pos[2] = *(float*) (waypoint_object + 0x64);
			keyframes[keyframe_index].rot[0] = *(float*) (waypoint_object + 0x90);
			keyframes[keyframe_index].rot[1] = *(float*) (waypoint_object + 0x94);
			keyframes[keyframe_index].rot[2] = *(float*) (waypoint_object + 0x98);
			keyframes[keyframe_index].pos[0] -= active_camera[0x13];
			keyframes[keyframe_index].pos[1] -= active_camera[0x14];
			keyframes[keyframe_index].pos[2] -= active_camera[0x15];
			keyframes[keyframe_index].rot[0] -= active_camera[0x21];
			keyframes[keyframe_index].rot[1] -= active_camera[0x22];
			keyframes[keyframe_index].rot[2] -= active_camera[0x23];
		}
		keyframes[keyframe_index - 1].type = count;
		keyframe_index++;
	}
	keyframes[keyframe_index].type = 0;
	d3_ActiveCameraAnimation =
		d3_CreateObjectAnimation((char*) active_camera, animation_flags, resolved_waypoint_count + 1, keyframes);
	d3_CameraAnimating = 1;
	return 1;
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#pragma data_seg(".text")
