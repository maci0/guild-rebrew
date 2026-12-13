#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_object_view_tl.h"
extern const float d3_UnitAxisVectors[3];
extern void d3_TransformPoint(char*, char*, float*);
#include <math.h>
extern void d3_AnimateObjectTransform(int, float*, float*, int, int);

/* Emit one oriented effect for a node.  The anchor offset of the node is
 * resolved by d3_TransformPoint, shifted by 600 units of the anchor span plus the
 * 900 unit height offset, and the heading/pitch pair is derived from the
 * horizontal delta by two arccosines; arguments outside [-1,1] clamp to the
 * domain edge and the sign of the delta selects the branch. */
/* ADDRESS: GOLDTL 0x0052d1f0 */
void d3_EmitOrientedNodeEffect(char* effectNode)
{
	float base[4];
	float level[4];
	float pos[4];
	float dir[4];
	float angles[4];
	float dot;
	float s[3];

	d3_TransformPoint(effectNode, effectNode + 0x4c, base);
	s[0] = (((D3_OBJECT_VIEW_TL*) effectNode)->f_19c + ((D3_OBJECT_VIEW_TL*) effectNode)->f_18c) * *(float*) 0x6628a8 -
		   ((D3_OBJECT_VIEW_TL*) effectNode)->f_1ac * *(float*) 0x6628a0;
	level[0] = 0.0f;
	level[1] = 0.0f;
	level[2] = -1.0f;
	angles[0] = 0.0f;
	angles[1] = 0.0f;
	angles[2] = 0.0f;
	s[1] = (((D3_OBJECT_VIEW_TL*) effectNode)->f_1a0 + ((D3_OBJECT_VIEW_TL*) effectNode)->f_190) * *(float*) 0x6628a8 -
		   ((D3_OBJECT_VIEW_TL*) effectNode)->f_1b0 * *(float*) 0x6628a0;
	dir[1] = 0.0f;
	s[2] = (((D3_OBJECT_VIEW_TL*) effectNode)->f_1a4 + ((D3_OBJECT_VIEW_TL*) effectNode)->f_194) * *(float*) 0x6628a8 -
		   ((D3_OBJECT_VIEW_TL*) effectNode)->f_1b4 * *(float*) 0x6628a0;
	pos[0] = s[0] * *(float*) 0x665e1c;
	pos[1] = s[1] * *(float*) 0x665e1c;
	pos[2] = s[2] * *(float*) 0x665e1c;
	pos[0] += base[0];
	pos[1] += base[1];
	pos[2] += base[2];
	pos[1] = pos[1] + *(float*) 0x665e18;
	dir[0] = base[0] - pos[0];
	dir[2] = base[2] - pos[2];
	d3_NormalizeVector(dir);
	dot = d3_UnitAxisVectors[2] * dir[2] + d3_UnitAxisVectors[1] * dir[1] + d3_UnitAxisVectors[0] * dir[0];
	if (dot < -1.0 || !(dot < 1.0)) {
		angles[1] = acos(dot < -1.0 ? -1.0 : 1.0);
	}
	else {
		angles[1] = acos(dot);
	}
	if (dir[0] > 0.0) {
		angles[1] = -angles[1];
	}
	dir[0] = base[0] - pos[0];
	dir[1] = base[1] - pos[1];
	dir[2] = base[2] - pos[2];
	level[0] = base[0] - pos[0];
	level[1] = 0.0f;
	level[2] = base[2] - pos[2];
	d3_NormalizeVector(dir);
	d3_NormalizeVector(level);
	dot = dir[2] * level[2] + dir[1] * level[1] + dir[0] * level[0];
	if (dot < -1.0 || !(dot < 1.0)) {
		angles[0] = acos(dot < -1.0 ? -1.0 : 1.0);
	}
	else {
		angles[0] = acos(dot);
	}
	if (dir[1] < 0.0) {
		angles[0] = -angles[0];
	}
	pos[1] = pos[1] + *(float*) 0x6652cc;
	d3_AnimateObjectTransform(*(int*) 0x6b8014, pos, angles, *(int*) 0x6a256c, 0x28);
}
