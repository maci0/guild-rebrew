#include "Develop/Units/d3/d3_anim.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
extern void* vfs_RootDir;
extern float flt_neg_1e10;
extern float flt_255_0;
extern char str_Expected_EXP_DONE_in_d3_LoadBinaryAnimStream_Rea[60];
extern char str_Expected_EXP_DONE_in_d3_LoadBinaryAnimStream_Rea_2[61];
extern char str_Expected_EXP_EOCHUNK_in_d3_LoadBinaryAnimStream[66];
extern char str_Inconsistent_number_of_vertices_in_d3_LoadBinary[61];
extern char str_d3_io_b_d3_LoadBinaryAnimation_tp_veranimstream[68];
extern char str_d3_io_b_d3_LoadBinaryAnimation_tp_veranimstream_2[69];
extern char str_d3_io_b_d3_LoadBinaryAnimation_tp_veranimstream_3[60];
extern char str_d3_io_b_d3_LoadBinaryAnimation_tp_veranimstream_4[49];
extern char str_rb[3];

void* vfs_Tfopen(const char*, const char*, void*);
int vfs_ReadData(char*, int, int, void*);
int vfs_ReadStreamToken(void*);
int vfs_ReadDwordTL(void*, void*);
int vfs_ReadByte(void*, void*);
void vfs_ReadCString(void*, char*);
void vfs_ReadVec3(void*, void*);
void ReportMessage(const char*);
void CloseVfsStream(void*);

#if defined(REBREW_GOLDDETL)
#define ANIM_STR_RB str_rb
#define ANIM_RECORD_ALLOC_TAG str_d3_io_b_d3_LoadBinaryAnimation_tp_veranimstream_4
#define ANIM_FRAME_TABLE_ALLOC_TAG str_d3_io_b_d3_LoadBinaryAnimation_tp_veranimstream_3
#define ANIM_VERTEX_COUNT_ERROR str_Inconsistent_number_of_vertices_in_d3_LoadBinary
#define ANIM_VERTEX_DELTAS_ALLOC_TAG str_d3_io_b_d3_LoadBinaryAnimation_tp_veranimstream
#define ANIM_VERTEX_END_TOKEN_ERROR str_Expected_EXP_DONE_in_d3_LoadBinaryAnimStream_Rea_2
#define ANIM_UV_END_TOKEN_ERROR str_Expected_EXP_DONE_in_d3_LoadBinaryAnimStream_Rea
#define ANIM_CHUNK_END_TOKEN_ERROR str_Expected_EXP_EOCHUNK_in_d3_LoadBinaryAnimStream
#define ANIM_PACKED_VERTICES_ALLOC_TAG str_d3_io_b_d3_LoadBinaryAnimation_tp_veranimstream_2
#else
#define ANIM_STR_RB str_rb
#define ANIM_RECORD_ALLOC_TAG ("d3_io_b:d3_LoadBinaryAnimation(tp_veranimstream)")
#define ANIM_FRAME_TABLE_ALLOC_TAG ("d3_io_b:d3_LoadBinaryAnimation(tp_veranimstream->framedata)")
#define ANIM_VERTEX_COUNT_ERROR ("Inconsistent number of vertices in d3_LoadBinaryAnimStream()")
#define ANIM_VERTEX_DELTAS_ALLOC_TAG ("d3_io_b:d3_LoadBinaryAnimation(tp_veranimstream->framedata->points)")
#define ANIM_VERTEX_END_TOKEN_ERROR ("Expected EXP_DONE in d3_LoadBinaryAnimStream(): ReadVertices")
#define ANIM_UV_END_TOKEN_ERROR ("Expected EXP_DONE in d3_LoadBinaryAnimStream(): ReadUVFaces")
#define ANIM_CHUNK_END_TOKEN_ERROR ("Expected EXP_EOCHUNK in d3_LoadBinaryAnimStream(): EndOfFrameLoop")
#define ANIM_PACKED_VERTICES_ALLOC_TAG ("d3_io_b:d3_LoadBinaryAnimation(tp_veranimstream->framedata->wpoints)")
#endif

typedef struct {
	float x;
	float y;
	float z;
} ANIM_VEC3;

typedef struct {
	float x;
	float y;
	float z;
	float w;
} ANIM_VEC4;

typedef struct {
	char x;
	char y;
	char z;
} ANIM_PACKED_POINT;

typedef struct {
	ANIM_VEC3 position; /* +0x00 */
	ANIM_VEC3 rotation; /* +0x0c */
} ANIM_ATTACHMENT;

/* SIZE 0xc0 */
typedef struct {
	int time;                       /* +0x00 */
	int duration;                   /* +0x04 */
	ANIM_VEC3 origin;               /* +0x08 */
	ANIM_VEC3 scale;                /* +0x14 */
	ANIM_VEC3 position;             /* +0x20 */
	ANIM_VEC3 rotation;             /* +0x2c */
	char pad_38[0x1c];              /* +0x38 */
	ANIM_ATTACHMENT attachments[4]; /* +0x54 */
	ANIM_PACKED_POINT* wpoints;     /* +0xb4 */
	int field_b8;                   /* +0xb8 */
	ANIM_VEC3* points;              /* +0xbc */
} ANIM_STREAM_FRAME;

#define ANIM_FRAMES(anim) (*(ANIM_STREAM_FRAME**) &(anim)->frame_data)
#define ANIM_MIN(a, b) ((a) > (b) ? (b) : (a))
#define ANIM_MAX(a, b) ((b) > (a) ? (b) : (a))

/* Chunked binary animation-stream loader.  The returned record is 0x16c
 * bytes; its frame records are 0xc0 bytes each. */

/* ADDRESS: GOLDTL 0x0044e1e0 */
/* ADDRESS: GOLD 0x0044f8b0 */
/* ADDRESS: GOLDDETL 0x00443ed0 */
/* ADDRESS: GOLDDE 0x0044f8c0 */
char* d3_LoadBinaryAnimStream(char* path, char* name, char loop)
{
	int i;
	int vertex_count;
	int frameCount;
	int attachment_count;
	int vertex_count_override;
	int vertex_base;
	int mesh_chunk_count;
	int uv_face_count;
	int first_frame_override;
	int last_frame_override;
	int frame_time;
	int mesh;
	int uv_face_count_override;
	char stream_header_bytes[4];
	ANIM_VEC4 vec;
	ANIM_VEC4 low;
	ANIM_VEC4 vec2;
	ANIM_VEC4 high;
	char has_vertex_chunks;
	char has_uv_face_chunks;
	int token;
	int j;
	void* stream;
	D3_ANIM* animation;

	first_frame_override = -1;
	last_frame_override = -1;
	vertex_count_override = -1;
	animation = 0;
	uv_face_count_override = -1;
	frameCount = 0;
	mesh_chunk_count = 1;
	attachment_count = 0;
	has_uv_face_chunks = 0;
	has_vertex_chunks = 1;
	stream = vfs_Tfopen(path, ANIM_STR_RB, vfs_RootDir);
	if (stream != 0) {
		vfs_ReadData(stream_header_bytes, 4, 1, stream);
		token = vfs_ReadStreamToken(stream);
		if (token == 0x30) {
			vfs_ReadDwordTL(stream, &i);
			if (vfs_ReadStreamToken(stream) == 1) {
				vfs_ReadDwordTL(stream, &i);
				if ((unsigned int) i > 0xabcd0001) {
					CloseVfsStream(stream);
					return 0;
				}
			}
			token = vfs_ReadStreamToken(stream);
			if (token == 0x23) {
				vfs_ReadDwordTL(stream, &frameCount);
				if (frameCount > 0) {
					animation = m_alloc(0x16c, ANIM_RECORD_ALLOC_TAG);
					strncpy((char*) animation, name, 0x3f);
					animation->frame_count = frameCount;
					animation->first_frame = 0;
					animation->last_frame = animation->frame_count - 1;
					animation->normals_calculated = 0;
					animation->loop = loop;
					animation->frame_data =
						m_alloc(animation->frame_count * sizeof(ANIM_STREAM_FRAME), ANIM_FRAME_TABLE_ALLOC_TAG);
				}
				token = vfs_ReadStreamToken(stream);
			}
			if (token == 0x33) {
				vfs_ReadByte(stream, &has_vertex_chunks);
				token = vfs_ReadStreamToken(stream);
			}
			if (token == 0x24) {
				vfs_ReadByte(stream, &has_uv_face_chunks);
				token = vfs_ReadStreamToken(stream);
			}
			if (token == 0x37) {
				vfs_ReadDwordTL(stream, &attachment_count);
				if (animation != 0) {
					animation->attachment_count = attachment_count;
				}
				token = vfs_ReadStreamToken(stream);
			}
			if (token == 0x36) {
				vfs_ReadDwordTL(stream, &mesh_chunk_count);
				token = vfs_ReadStreamToken(stream);
			}
			if (token == 0x34) {
				vfs_ReadDwordTL(stream, &vertex_count_override);
				token = vfs_ReadStreamToken(stream);
			}
			if (token == 0x35) {
				vfs_ReadDwordTL(stream, &uv_face_count_override);
				token = vfs_ReadStreamToken(stream);
			}
			if (token == 0x29) {
				vfs_ReadDwordTL(stream, &first_frame_override);
				if (animation != 0) {
					animation->first_frame = first_frame_override;
				}
				token = vfs_ReadStreamToken(stream);
			}
			if (token == 0x2a) {
				vfs_ReadDwordTL(stream, &last_frame_override);
				if (animation != 0) {
					animation->last_frame = last_frame_override;
				}
				token = vfs_ReadStreamToken(stream);
			}
			if (animation != 0 && animation->first_frame > animation->last_frame) {
				i = animation->last_frame;
				animation->last_frame = animation->first_frame;
				animation->first_frame = i;
			}
			for (i = 0; i < frameCount; i++) {
				frame_time = -1;
				vertex_base = 0;
				for (mesh = 0; mesh < mesh_chunk_count; mesh++) {
					if (token == 0x18) {
						vfs_ReadDwordTL(stream, &frame_time);
						if (animation != 0) {
							ANIM_FRAMES(animation)[i].time = frame_time;
						}
						token = vfs_ReadStreamToken(stream);
					}
					vertex_count = 0;
					if (has_vertex_chunks != 0 && token == 0x19) {
						vfs_ReadDwordTL(stream, &vertex_count);
						if (animation != 0) {
							if (animation->vertex_count == 0) {
								if (vertex_count_override >= 0) {
									animation->vertex_count = vertex_count_override;
								}
								else {
									animation->vertex_count = vertex_count;
								}
							}
							else if (vertex_count_override == -1 && animation->vertex_count != vertex_count) {
								ReportMessage(ANIM_VERTEX_COUNT_ERROR);
							}
						}
						token = vfs_ReadStreamToken(stream);
					}
					if (token == 0x21) {
						if (animation != 0 && vertex_base == 0) {
							if (vertex_count_override > 0) {
								j = (int) (ANIM_FRAMES(animation)[i].points = m_alloc(
											   vertex_count_override * sizeof(ANIM_VEC3),
											   ANIM_VERTEX_DELTAS_ALLOC_TAG
										   ));
							}
							else {
								ANIM_FRAMES(animation)
								[i].points = m_alloc(
									(vertex_base + vertex_count) * sizeof(ANIM_VEC3),
									ANIM_VERTEX_DELTAS_ALLOC_TAG
								);
							}
						}
						for (j = 0; j < vertex_count; j++) {
							vfs_ReadVec3(stream, &vec);
							if (animation != 0) {
								if (i == 0) {
									ANIM_FRAMES(animation)[i].points[vertex_base + j].x = vec.x;
									ANIM_FRAMES(animation)[i].points[vertex_base + j].y = vec.y;
									ANIM_FRAMES(animation)[i].points[vertex_base + j].z = vec.z;
								}
								else {
									ANIM_FRAMES(animation)
									[i].points[vertex_base + j].x =
										vec.x - ANIM_FRAMES(animation)[0].points[vertex_base + j].x;
									ANIM_FRAMES(animation)
									[i].points[vertex_base + j].y =
										vec.y - ANIM_FRAMES(animation)[0].points[vertex_base + j].y;
									ANIM_FRAMES(animation)
									[i].points[vertex_base + j].z =
										vec.z - ANIM_FRAMES(animation)[0].points[vertex_base + j].z;
								}
							}
						}
						vertex_base += vertex_count;
						token = vfs_ReadStreamToken(stream);
						if (token != 0x28) {
							ReportMessage(ANIM_VERTEX_END_TOKEN_ERROR);
						}
						else {
							token = vfs_ReadStreamToken(stream);
						}
					}
					if (has_uv_face_chunks != 0 && token == 0x1a) {
						vfs_ReadDwordTL(stream, &uv_face_count);
						token = vfs_ReadStreamToken(stream);
						if (token == 0x22) {
							for (j = 0; j < uv_face_count; j++) {
								vfs_ReadVec3(stream, &vec);
								vfs_ReadVec3(stream, &vec2);
							}
							token = vfs_ReadStreamToken(stream);
						}
						if (token != 0x28) {
							ReportMessage(ANIM_UV_END_TOKEN_ERROR);
						}
						else {
							token = vfs_ReadStreamToken(stream);
						}
					}
				}
				if (token == 0x31) {
					vfs_ReadVec3(stream, &vec);
					vfs_ReadVec3(stream, &vec2);
					if (animation != 0) {
						ANIM_FRAMES(animation)[i].position.x = vec.x;
						ANIM_FRAMES(animation)[i].position.y = vec.y;
						ANIM_FRAMES(animation)[i].position.z = vec.z;
						ANIM_FRAMES(animation)[i].rotation.x = vec2.x;
						ANIM_FRAMES(animation)[i].rotation.y = vec2.y;
						ANIM_FRAMES(animation)[i].rotation.z = vec2.z;
					}
					token = vfs_ReadStreamToken(stream);
				}
				for (j = 0; j < attachment_count; j++) {
					if (token == 0x38) {
						vfs_ReadCString(stream, (char*) animation + 0x40 + j * 0x40);
						token = vfs_ReadStreamToken(stream);
					}
					if (token == 0x39) {
						vfs_ReadVec3(stream, &ANIM_FRAMES(animation)[i].attachments[j].position);
						token = vfs_ReadStreamToken(stream);
					}
					if (token == 0x3a) {
						vfs_ReadVec3(stream, &ANIM_FRAMES(animation)[i].attachments[j].rotation);
						token = vfs_ReadStreamToken(stream);
					}
				}
			}
			if (token == 0x32) {
				vfs_ReadVec3(stream, &vec);
				vfs_ReadVec3(stream, &vec2);
				token = vfs_ReadStreamToken(stream);
			}
			if (token != 0x2f) {
				ReportMessage(ANIM_CHUNK_END_TOKEN_ERROR);
			}
			if (animation != 0) {
				if (vertex_count_override >= 0) {
					vertex_count = vertex_count_override;
				}
				if (uv_face_count_override >= 0) {
					uv_face_count = uv_face_count_override;
				}
				if (animation->first_frame < 0) {
					animation->first_frame = 0;
				}
				if (animation->first_frame >= animation->frame_count) {
					animation->first_frame = animation->frame_count - 1;
				}
				if (animation->last_frame < 0) {
					animation->last_frame = 0;
				}
				if (animation->last_frame >= animation->frame_count) {
					animation->last_frame = animation->frame_count - 1;
				}
				for (i = 0; i < frameCount - 1; i++) {
					ANIM_FRAMES(animation)
					[i].duration = ANIM_FRAMES(animation)[i + 1].time - ANIM_FRAMES(animation)[i].time;
				}
				ANIM_FRAMES(animation)[frameCount - 1].duration = ANIM_FRAMES(animation)[frameCount - 2].duration;
				for (i = 1; i < frameCount; i++) {
					ANIM_FRAMES(animation)[i].position.x -= ANIM_FRAMES(animation)[0].position.x;
					ANIM_FRAMES(animation)[i].position.y -= ANIM_FRAMES(animation)[0].position.y;
					ANIM_FRAMES(animation)[i].position.z -= ANIM_FRAMES(animation)[0].position.z;
					ANIM_FRAMES(animation)[i].rotation.x -= ANIM_FRAMES(animation)[0].rotation.x;
					ANIM_FRAMES(animation)[i].rotation.y -= ANIM_FRAMES(animation)[0].rotation.y;
					ANIM_FRAMES(animation)[i].rotation.z -= ANIM_FRAMES(animation)[0].rotation.z;
				}
				ANIM_FRAMES(animation)[0].position.x = 0;
				ANIM_FRAMES(animation)[0].position.y = 0;
				ANIM_FRAMES(animation)[0].position.z = 0;
				ANIM_FRAMES(animation)[0].rotation.x = 0;
				ANIM_FRAMES(animation)[0].rotation.y = 0;
				ANIM_FRAMES(animation)[0].rotation.z = 0;
				for (i = 0; i < animation->vertex_count; i++) {
					ANIM_FRAMES(animation)[0].points[i].x = 0;
					ANIM_FRAMES(animation)[0].points[i].y = 0;
					ANIM_FRAMES(animation)[0].points[i].z = 0;
				}
				for (i = 0; i < frameCount; i++) {
					if (animation->loop != 0) {
						for (j = 0; j < animation->vertex_count; j++) {
							ANIM_FRAMES(animation)[i].points[j].x -= ANIM_FRAMES(animation)[i].position.x;
							ANIM_FRAMES(animation)[i].points[j].y -= ANIM_FRAMES(animation)[i].position.y;
							ANIM_FRAMES(animation)[i].points[j].z -= ANIM_FRAMES(animation)[i].position.z;
						}
						for (j = 0; j < attachment_count; j++) {
							ANIM_FRAMES(animation)[i].attachments[j].position.x -= ANIM_FRAMES(animation)[i].position.x;
							ANIM_FRAMES(animation)[i].attachments[j].position.y -= ANIM_FRAMES(animation)[i].position.y;
							ANIM_FRAMES(animation)[i].attachments[j].position.z -= ANIM_FRAMES(animation)[i].position.z;
						}
					}
					low.x = 1e+10f;
					low.y = 1e+10f;
					low.z = 1e+10f;
					high.x = -1e+10f;
					high.y = -1e+10f;
					high.z = -1e+10f;
					for (j = 0; j < vertex_count; j++) {
						low.x = ANIM_MIN(ANIM_FRAMES(animation)[i].points[j].x, low.x);
						low.y = ANIM_MIN(ANIM_FRAMES(animation)[i].points[j].y, low.y);
						low.z = ANIM_MIN(ANIM_FRAMES(animation)[i].points[j].z, low.z);
						high.x = ANIM_MAX(ANIM_FRAMES(animation)[i].points[j].x, high.x);
						high.y = ANIM_MAX(ANIM_FRAMES(animation)[i].points[j].y, high.y);
						high.z = ANIM_MAX(ANIM_FRAMES(animation)[i].points[j].z, high.z);
					}
					ANIM_FRAMES(animation)[i].origin.x = low.x;
					ANIM_FRAMES(animation)[i].origin.y = low.y;
					ANIM_FRAMES(animation)[i].origin.z = low.z;
					vec.x = high.x - low.x;
					vec.y = high.y - low.y;
					vec.z = high.z - low.z;
					ANIM_FRAMES(animation)[i].scale.x = vec.x * 0.00392156886f;
					ANIM_FRAMES(animation)[i].scale.y = vec.y * 0.00392156886f;
					ANIM_FRAMES(animation)[i].scale.z = vec.z * 0.00392156886f;
					ANIM_FRAMES(animation)[i].duration *= 3;
					ANIM_FRAMES(animation)
					[i].wpoints = m_alloc(vertex_count * sizeof(ANIM_PACKED_POINT), ANIM_PACKED_VERTICES_ALLOC_TAG);
					for (j = 0; j < vertex_count; j++) {
						vec2.x = ANIM_FRAMES(animation)[i].points[j].x - low.x;
						vec2.y = ANIM_FRAMES(animation)[i].points[j].y - low.y;
						vec2.z = ANIM_FRAMES(animation)[i].points[j].z - low.z;
						ANIM_FRAMES(animation)[i].wpoints[j].x = (char) ((double) (vec2.x * 255.0f) / vec.x);
						ANIM_FRAMES(animation)[i].wpoints[j].y = (char) ((double) (vec2.y * 255.0f) / vec.y);
						ANIM_FRAMES(animation)[i].wpoints[j].z = (char) ((double) (vec2.z * 255.0f) / vec.z);
					}
					m_FreeTracked(ANIM_FRAMES(animation)[i].points);
					ANIM_FRAMES(animation)[i].points = 0;
				}
			}
		}
		CloseVfsStream(stream);
	}
	return (char*) animation;
}
