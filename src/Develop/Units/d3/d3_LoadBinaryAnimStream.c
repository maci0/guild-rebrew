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
void ReportClientMessage(const char*);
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

/* Chunked binary animation-stream loader.  The returned record is 0x16c
 * bytes; its frame records are 0xc0 bytes each. */
/* ADDRESS: GOLDTL 0x0044e1e0 */
/* ADDRESS: GOLD 0x0044f8b0 */
/* ADDRESS: GOLDDETL 0x00443ed0 */
/* ADDRESS: GOLDDE 0x0044f8c0 */
char* d3_LoadBinaryAnimStream(char* path, char* name, char loop)
{
	char* result;
	int header_or_frame_value;
	int vertex_count;
	int frameCount;
	int attachment_count;
	int vertex_count_override;
	int vertex_count_or_output_offset;
	int mesh_chunk_count;
	int uv_face_count;
	int first_frame_override;
	int last_frame_override;
	int frame_time;
	int mesh_or_vertex_index;
	int uv_face_count_override;
	int saved_stream_handle;
	int frame_or_vertex_byte_offset;
	char stream_header_bytes[4];
	float primary_vector_scratch[8];
	float secondary_vector_scratch[8];
	char has_vertex_chunks;
	char has_uv_face_chunks;
	int token_or_frame_value;
	int frame_or_vertex_address;
	int attachment_or_vertex_index;
	char* stream;
	char* animation;

	last_frame_override = -1;
	first_frame_override = -1;
	vertex_count_override = -1;
	animation = 0;
	frameCount = 0;
	mesh_chunk_count = 1;
	attachment_count = 0;
	has_uv_face_chunks = 0;
	has_vertex_chunks = 1;
	uv_face_count_override = -1;
	stream = vfs_Tfopen(path, ANIM_STR_RB, vfs_RootDir);
	saved_stream_handle = (int) stream;
	if (stream != 0) {
		vfs_ReadData(stream_header_bytes, 4, 1, stream);
		if (vfs_ReadStreamToken(stream) == 0x30) {
			vfs_ReadDwordTL(stream, &header_or_frame_value);
			if (vfs_ReadStreamToken(stream) == 1) {
				vfs_ReadDwordTL(stream, &header_or_frame_value);
				if ((unsigned int) header_or_frame_value > 0xabcd0001) {
					CloseVfsStream(stream);
					{
						result = 0;
						goto done;
					}
				}
			}
			token_or_frame_value = vfs_ReadStreamToken(stream);
			if (token_or_frame_value == 0x23) {
				vfs_ReadDwordTL(stream, &frameCount);
				if (frameCount > 0) {
					animation = m_alloc(0x16c, ANIM_RECORD_ALLOC_TAG);
					strncpy(animation, name, 0x3f);
					header_or_frame_value = frameCount;
					((D3_ANIM*) animation)->frame_count = header_or_frame_value;
					((D3_ANIM*) animation)->loop = loop;
					((D3_ANIM*) animation)->first_frame = 0;
					((D3_ANIM*) animation)->normals_calculated = 0;
					((D3_ANIM*) animation)->last_frame = header_or_frame_value - 1;
					header_or_frame_value = (header_or_frame_value + header_or_frame_value * 2) << 6;
					((D3_ANIM*) animation)->frame_data = m_alloc(header_or_frame_value, ANIM_FRAME_TABLE_ALLOC_TAG);
				}
				token_or_frame_value = vfs_ReadStreamToken(stream);
			}
			if (token_or_frame_value == 0x33) {
				vfs_ReadByte(stream, &has_vertex_chunks);
				token_or_frame_value = vfs_ReadStreamToken(stream);
			}
			if (token_or_frame_value == 0x24) {
				vfs_ReadByte(stream, &has_uv_face_chunks);
				token_or_frame_value = vfs_ReadStreamToken(stream);
			}
			if (token_or_frame_value == 0x37) {
				vfs_ReadDwordTL(stream, &attachment_count);
				if (animation != 0) {
					((D3_ANIM*) animation)->attachment_count = attachment_count;
				}
				token_or_frame_value = vfs_ReadStreamToken(stream);
			}
			if (token_or_frame_value == 0x36) {
				vfs_ReadDwordTL(stream, &mesh_chunk_count);
				token_or_frame_value = vfs_ReadStreamToken(stream);
			}
			if (token_or_frame_value == 0x34) {
				vfs_ReadDwordTL(stream, &vertex_count_override);
				token_or_frame_value = vfs_ReadStreamToken(stream);
			}
			if (token_or_frame_value == 0x35) {
				vfs_ReadDwordTL(stream, &uv_face_count_override);
				token_or_frame_value = vfs_ReadStreamToken(stream);
			}
			if (token_or_frame_value == 0x29) {
				vfs_ReadDwordTL(stream, &first_frame_override);
				if (animation != 0) {
					((D3_ANIM*) animation)->first_frame = first_frame_override;
				}
				token_or_frame_value = vfs_ReadStreamToken(stream);
			}
			if (token_or_frame_value == 0x2a) {
				vfs_ReadDwordTL(stream, &last_frame_override);
				if (animation != 0) {
					((D3_ANIM*) animation)->last_frame = last_frame_override;
				}
				token_or_frame_value = vfs_ReadStreamToken(stream);
			}
			if (animation != 0 && ((D3_ANIM*) animation)->first_frame > ((D3_ANIM*) animation)->last_frame) {
				header_or_frame_value = ((D3_ANIM*) animation)->last_frame;
				((D3_ANIM*) animation)->last_frame = ((D3_ANIM*) animation)->first_frame;
				((D3_ANIM*) animation)->first_frame = header_or_frame_value;
			}
			for (header_or_frame_value = 0; header_or_frame_value < frameCount; header_or_frame_value++) {
				frame_time = -1;
				vertex_count_or_output_offset = 0;
				for (mesh_or_vertex_index = 0; mesh_or_vertex_index < mesh_chunk_count; mesh_or_vertex_index++) {
					if (token_or_frame_value == 0x18) {
						vfs_ReadDwordTL(stream, &frame_time);
						if (animation != 0) {
							*(int*) (header_or_frame_value * 0xc0 + (int) ((D3_ANIM*) animation)->frame_data) =
								frame_time;
						}
						token_or_frame_value = vfs_ReadStreamToken(stream);
					}
					vertex_count = 0;
					if (has_vertex_chunks != 0 && token_or_frame_value == 0x19) {
						vfs_ReadDwordTL(stream, &vertex_count);
						if (animation != 0) {
							if (((D3_ANIM*) animation)->vertex_count == 0) {
								if (vertex_count_override >= 0) {
									((D3_ANIM*) animation)->vertex_count = vertex_count_override;
								}
								else {
									((D3_ANIM*) animation)->vertex_count = vertex_count;
								}
							}
							else if (
								vertex_count_override == -1 && ((D3_ANIM*) animation)->vertex_count != vertex_count
							) {
								ReportClientMessage(ANIM_VERTEX_COUNT_ERROR);
							}
						}
						token_or_frame_value = vfs_ReadStreamToken(stream);
					}
					if (token_or_frame_value == 0x21) {
						if (animation != 0 && vertex_count_or_output_offset == 0) {
							if (vertex_count_override > 0) {
								frame_or_vertex_address =
									(int) m_alloc(vertex_count_override * 0xc, ANIM_VERTEX_DELTAS_ALLOC_TAG);
								*(int*) (header_or_frame_value * 0xc0 + 0xbc +
										 (int) ((D3_ANIM*) animation)->frame_data) = frame_or_vertex_address;
							}
							else {
								frame_or_vertex_address =
									(int) m_alloc((vertex_count + vertex_count * 2) << 2, ANIM_VERTEX_DELTAS_ALLOC_TAG);
								*(int*) (header_or_frame_value * 0xc0 + 0xbc +
										 (int) ((D3_ANIM*) animation)->frame_data) = frame_or_vertex_address;
							}
						}
						token_or_frame_value = 0;
						if (vertex_count > 0) {
							frame_or_vertex_byte_offset = vertex_count_or_output_offset * 0xc;
							do {
								vfs_ReadVec3(stream, primary_vector_scratch);
								if (animation != 0) {
									if (header_or_frame_value == 0) {
										*(float*) (frame_or_vertex_byte_offset +
												   *(int*) ((int) ((D3_ANIM*) animation)->frame_data + 0xbc)) =
											primary_vector_scratch[0];
										*(float*) (*(int*) (header_or_frame_value * 0xc0 + 0xbc +
															(int) ((D3_ANIM*) animation)->frame_data) +
												   4 + frame_or_vertex_byte_offset) = primary_vector_scratch[1];
										*(float*) (*(int*) (header_or_frame_value * 0xc0 + 0xbc +
															(int) ((D3_ANIM*) animation)->frame_data) +
												   8 + frame_or_vertex_byte_offset) = primary_vector_scratch[2];
									}
									else {
										*(float*) (frame_or_vertex_byte_offset +
												   *(int*) (header_or_frame_value * 0xc0 + 0xbc +
															(int) ((D3_ANIM*) animation)->frame_data)) =
											primary_vector_scratch[0] -
											*(float*) (*(int*) ((int) ((D3_ANIM*) animation)->frame_data + 0xbc) +
													   frame_or_vertex_byte_offset);
										*(float*) (*(int*) (header_or_frame_value * 0xc0 + 0xbc +
															(int) ((D3_ANIM*) animation)->frame_data) +
												   4 + frame_or_vertex_byte_offset) =
											primary_vector_scratch[1] -
											*(float*) (*(int*) ((int) ((D3_ANIM*) animation)->frame_data + 0xbc) + 4 +
													   frame_or_vertex_byte_offset);
										*(float*) (*(int*) (header_or_frame_value * 0xc0 + 0xbc +
															(int) ((D3_ANIM*) animation)->frame_data) +
												   8 + frame_or_vertex_byte_offset) =
											primary_vector_scratch[2] -
											*(float*) (*(int*) ((int) ((D3_ANIM*) animation)->frame_data + 0xbc) + 8 +
													   frame_or_vertex_byte_offset);
									}
								}
								token_or_frame_value++;
								frame_or_vertex_byte_offset += 0xc;
							} while (token_or_frame_value < vertex_count);
						}
						vertex_count_or_output_offset += vertex_count;
						token_or_frame_value = vfs_ReadStreamToken(stream);
						if (token_or_frame_value != 0x28) {
							ReportClientMessage(ANIM_VERTEX_END_TOKEN_ERROR);
						}
						else {
							token_or_frame_value = vfs_ReadStreamToken(stream);
						}
					}
					if (has_uv_face_chunks != 0 && token_or_frame_value == 0x1a) {
						vfs_ReadDwordTL(stream, &uv_face_count);
						token_or_frame_value = vfs_ReadStreamToken(stream);
						if (token_or_frame_value == 0x22) {
							token_or_frame_value = 0;
							if (uv_face_count > 0) {
								do {
									vfs_ReadVec3(stream, primary_vector_scratch);
									vfs_ReadVec3(stream, secondary_vector_scratch);
									token_or_frame_value++;
								} while (token_or_frame_value < uv_face_count);
							}
							token_or_frame_value = vfs_ReadStreamToken(stream);
						}
						if (token_or_frame_value != 0x28) {
							ReportClientMessage(ANIM_UV_END_TOKEN_ERROR);
						}
						else {
							token_or_frame_value = vfs_ReadStreamToken(stream);
						}
					}
				}
				if (token_or_frame_value == 0x31) {
					vfs_ReadVec3(stream, primary_vector_scratch);
					vfs_ReadVec3(stream, secondary_vector_scratch);
					if (animation != 0) {
						*(float*) (header_or_frame_value * 0xc0 + 0x20 + (int) ((D3_ANIM*) animation)->frame_data) =
							primary_vector_scratch[0];
						*(float*) (header_or_frame_value * 0xc0 + 0x24 + (int) ((D3_ANIM*) animation)->frame_data) =
							primary_vector_scratch[1];
						*(float*) (header_or_frame_value * 0xc0 + 0x28 + (int) ((D3_ANIM*) animation)->frame_data) =
							primary_vector_scratch[2];
						*(float*) (header_or_frame_value * 0xc0 + 0x2c + (int) ((D3_ANIM*) animation)->frame_data) =
							secondary_vector_scratch[0];
						*(float*) (header_or_frame_value * 0xc0 + 0x30 + (int) ((D3_ANIM*) animation)->frame_data) =
							secondary_vector_scratch[1];
						*(float*) (header_or_frame_value * 0xc0 + 0x34 + (int) ((D3_ANIM*) animation)->frame_data) =
							secondary_vector_scratch[2];
					}
					token_or_frame_value = vfs_ReadStreamToken(stream);
				}
				attachment_or_vertex_index = 0;
				if (attachment_count > 0) {
					vertex_count_or_output_offset = (int) (animation + 0x40);
					do {
						if (token_or_frame_value == 0x38) {
							vfs_ReadCString(stream, (char*) vertex_count_or_output_offset);
							token_or_frame_value = vfs_ReadStreamToken(stream);
						}
						if (token_or_frame_value == 0x39) {
							vfs_ReadVec3(
								stream,
								(void*) ((int) ((D3_ANIM*) animation)->frame_data + 0x54 +
										 (attachment_or_vertex_index + header_or_frame_value * 8) * 0x18)
							);
							token_or_frame_value = vfs_ReadStreamToken(stream);
						}
						if (token_or_frame_value == 0x3a) {
							vfs_ReadVec3(
								stream,
								(void*) ((int) ((D3_ANIM*) animation)->frame_data +
										 (attachment_or_vertex_index + 4 + header_or_frame_value * 8) * 0x18)
							);
							token_or_frame_value = vfs_ReadStreamToken(stream);
						}
						attachment_or_vertex_index++;
						vertex_count_or_output_offset += 0x40;
					} while (attachment_or_vertex_index < attachment_count);
				}
			}
			if (token_or_frame_value == 0x32) {
				vfs_ReadVec3(stream, primary_vector_scratch);
				vfs_ReadVec3(stream, secondary_vector_scratch);
				token_or_frame_value = vfs_ReadStreamToken(stream);
			}
			if (token_or_frame_value != 0x2f) {
				ReportClientMessage(ANIM_CHUNK_END_TOKEN_ERROR);
			}
			if (animation != 0) {
				if (vertex_count_override >= 0) {
					vertex_count = vertex_count_override;
				}
				if (uv_face_count_override >= 0) {
					uv_face_count = uv_face_count_override;
				}
				if (((D3_ANIM*) animation)->first_frame < 0) {
					((D3_ANIM*) animation)->first_frame = 0;
				}
				token_or_frame_value = ((D3_ANIM*) animation)->frame_count;
				if (((D3_ANIM*) animation)->first_frame >= token_or_frame_value) {
					((D3_ANIM*) animation)->first_frame = token_or_frame_value - 1;
				}
				if (((D3_ANIM*) animation)->last_frame < 0) {
					((D3_ANIM*) animation)->last_frame = 0;
				}
				if (((D3_ANIM*) animation)->last_frame >= token_or_frame_value) {
					((D3_ANIM*) animation)->last_frame = token_or_frame_value - 1;
				}
				for (header_or_frame_value = 0; header_or_frame_value < frameCount - 1; header_or_frame_value++) {
					token_or_frame_value = (int) ((D3_ANIM*) animation)->frame_data;
					frame_or_vertex_address = header_or_frame_value * 0xc0 + token_or_frame_value;
					*(int*) (frame_or_vertex_address + 4) =
						*(int*) ((header_or_frame_value * 3 + 3) * 0x40 + token_or_frame_value) -
						*(int*) frame_or_vertex_address;
				}
				token_or_frame_value = frameCount * 0xc0 + (int) ((D3_ANIM*) animation)->frame_data;
				*(int*) (token_or_frame_value - 0xbc) = *(int*) (token_or_frame_value - 0x17c);
				for (header_or_frame_value = 1; header_or_frame_value < frameCount; header_or_frame_value++) {
					frame_or_vertex_address = (int) ((D3_ANIM*) animation)->frame_data;
					{
						float base_x = *(float*) (frame_or_vertex_address + 0x20);
						*(float*) (header_or_frame_value * 0xc0 + 0x20 + frame_or_vertex_address) =
							*(float*) (header_or_frame_value * 0xc0 + 0x20 + frame_or_vertex_address) - base_x;
					}
					frame_or_vertex_address = (int) ((D3_ANIM*) animation)->frame_data;
					*(float*) (header_or_frame_value * 0xc0 + 0x24 + frame_or_vertex_address) =
						*(float*) (header_or_frame_value * 0xc0 + 0x24 + frame_or_vertex_address) -
						*(float*) (frame_or_vertex_address + 0x24);
					frame_or_vertex_address = (int) ((D3_ANIM*) animation)->frame_data;
					*(float*) (header_or_frame_value * 0xc0 + 0x28 + frame_or_vertex_address) =
						*(float*) (header_or_frame_value * 0xc0 + 0x28 + frame_or_vertex_address) -
						*(float*) (frame_or_vertex_address + 0x28);
					frame_or_vertex_address = (int) ((D3_ANIM*) animation)->frame_data;
					*(float*) (header_or_frame_value * 0xc0 + 0x2c + frame_or_vertex_address) =
						*(float*) (header_or_frame_value * 0xc0 + 0x2c + frame_or_vertex_address) -
						*(float*) (frame_or_vertex_address + 0x2c);
					frame_or_vertex_address = (int) ((D3_ANIM*) animation)->frame_data;
					*(float*) (header_or_frame_value * 0xc0 + 0x30 + frame_or_vertex_address) =
						*(float*) (header_or_frame_value * 0xc0 + 0x30 + frame_or_vertex_address) -
						*(float*) (frame_or_vertex_address + 0x30);
					frame_or_vertex_address = (int) ((D3_ANIM*) animation)->frame_data;
					*(float*) (header_or_frame_value * 0xc0 + 0x34 + frame_or_vertex_address) =
						*(float*) (header_or_frame_value * 0xc0 + 0x34 + frame_or_vertex_address) -
						*(float*) (frame_or_vertex_address + 0x34);
				}
				*(int*) ((int) ((D3_ANIM*) animation)->frame_data + 0x20) = 0;
				*(int*) ((int) ((D3_ANIM*) animation)->frame_data + 0x24) = 0;
				*(int*) ((int) ((D3_ANIM*) animation)->frame_data + 0x28) = 0;
				*(int*) ((int) ((D3_ANIM*) animation)->frame_data + 0x2c) = 0;
				*(int*) ((int) ((D3_ANIM*) animation)->frame_data + 0x30) = 0;
				*(int*) ((int) ((D3_ANIM*) animation)->frame_data + 0x34) = 0;
				for (header_or_frame_value = 0; header_or_frame_value < ((D3_ANIM*) animation)->vertex_count;
					 header_or_frame_value++) {
					*(int*) (*(int*) ((int) ((D3_ANIM*) animation)->frame_data + 0xbc) + header_or_frame_value * 0xc) =
						0;
					*(int*) (*(int*) ((int) ((D3_ANIM*) animation)->frame_data + 0xbc) + 4 +
							 header_or_frame_value * 0xc) = 0;
					*(int*) (*(int*) ((int) ((D3_ANIM*) animation)->frame_data + 0xbc) + 8 +
							 header_or_frame_value * 0xc) = 0;
				}
				for (header_or_frame_value = 0; header_or_frame_value < frameCount; header_or_frame_value++) {
					if (((D3_ANIM*) animation)->loop != 0) {
						frame_or_vertex_byte_offset = 0;
						for (attachment_or_vertex_index = 0;
							 attachment_or_vertex_index < ((D3_ANIM*) animation)->vertex_count;
							 attachment_or_vertex_index++) {
							*(float*) (*(int*) ((int) ((D3_ANIM*) animation)->frame_data +
												header_or_frame_value * 0xc0 + 0xbc) +
									   frame_or_vertex_byte_offset) =
								*(float*) (*(int*) ((int) ((D3_ANIM*) animation)->frame_data +
													header_or_frame_value * 0xc0 + 0xbc) +
										   frame_or_vertex_byte_offset) -
								*(float*) (header_or_frame_value * 0xc0 + 0x20 +
										   (int) ((D3_ANIM*) animation)->frame_data);
							*(float*) (*(int*) ((int) ((D3_ANIM*) animation)->frame_data +
												header_or_frame_value * 0xc0 + 0xbc) +
									   4 + frame_or_vertex_byte_offset) =
								*(float*) (*(int*) ((int) ((D3_ANIM*) animation)->frame_data +
													header_or_frame_value * 0xc0 + 0xbc) +
										   4 + frame_or_vertex_byte_offset) -
								*(float*) (header_or_frame_value * 0xc0 + 0x24 +
										   (int) ((D3_ANIM*) animation)->frame_data);
							*(float*) (*(int*) ((int) ((D3_ANIM*) animation)->frame_data +
												header_or_frame_value * 0xc0 + 0xbc) +
									   8 + frame_or_vertex_byte_offset) =
								*(float*) (*(int*) ((int) ((D3_ANIM*) animation)->frame_data +
													header_or_frame_value * 0xc0 + 0xbc) +
										   8 + frame_or_vertex_byte_offset) -
								*(float*) (header_or_frame_value * 0xc0 + 0x28 +
										   (int) ((D3_ANIM*) animation)->frame_data);
							frame_or_vertex_byte_offset += 0xc;
						}
						for (attachment_or_vertex_index = 0; attachment_or_vertex_index < attachment_count;
							 attachment_or_vertex_index++) {
							*(float*) ((int) ((D3_ANIM*) animation)->frame_data + 0x54 +
									   (attachment_or_vertex_index + header_or_frame_value * 8) * 0x18) =
								*(float*) ((int) ((D3_ANIM*) animation)->frame_data + 0x54 +
										   (attachment_or_vertex_index + header_or_frame_value * 8) * 0x18) -
								*(float*) (header_or_frame_value * 0xc0 + 0x20 +
										   (int) ((D3_ANIM*) animation)->frame_data);
							*(float*) ((int) ((D3_ANIM*) animation)->frame_data + 0x58 +
									   (attachment_or_vertex_index + header_or_frame_value * 8) * 0x18) =
								*(float*) ((int) ((D3_ANIM*) animation)->frame_data + 0x58 +
										   (attachment_or_vertex_index + header_or_frame_value * 8) * 0x18) -
								*(float*) (header_or_frame_value * 0xc0 + 0x24 +
										   (int) ((D3_ANIM*) animation)->frame_data);
							*(float*) ((int) ((D3_ANIM*) animation)->frame_data + 0x5c +
									   (attachment_or_vertex_index + header_or_frame_value * 8) * 0x18) =
								*(float*) ((int) ((D3_ANIM*) animation)->frame_data + 0x5c +
										   (attachment_or_vertex_index + header_or_frame_value * 8) * 0x18) -
								*(float*) (header_or_frame_value * 0xc0 + 0x28 +
										   (int) ((D3_ANIM*) animation)->frame_data);
						}
					}
					primary_vector_scratch[4] = 1e+10f;
					primary_vector_scratch[5] = 1e+10f;
					primary_vector_scratch[6] = 1e+10f;
					secondary_vector_scratch[4] = -1e+10f;
					secondary_vector_scratch[5] = -1e+10f;
					secondary_vector_scratch[6] = flt_neg_1e10;
					if (vertex_count > 0) {
						frame_or_vertex_address =
							*(int*) (header_or_frame_value * 0xc0 + 0xbc + (int) ((D3_ANIM*) animation)->frame_data);
						if (vertex_count > 0) {
							attachment_or_vertex_index = vertex_count;
							do {
								if (*(float*) frame_or_vertex_address > primary_vector_scratch[4]) {
									primary_vector_scratch[4] = *(float*) frame_or_vertex_address;
								}
								if (*(float*) (frame_or_vertex_address + 4) > primary_vector_scratch[5]) {
									primary_vector_scratch[5] = *(float*) (frame_or_vertex_address + 4);
								}
								if (*(float*) (frame_or_vertex_address + 8) > primary_vector_scratch[6]) {
									primary_vector_scratch[6] = *(float*) (frame_or_vertex_address + 8);
								}
								if (*(float*) frame_or_vertex_address < secondary_vector_scratch[4]) {
									secondary_vector_scratch[4] = *(float*) frame_or_vertex_address;
								}
								if (*(float*) (frame_or_vertex_address + 4) < secondary_vector_scratch[5]) {
									secondary_vector_scratch[5] = *(float*) (frame_or_vertex_address + 4);
								}
								if (!(*(float*) (frame_or_vertex_address + 8) >= secondary_vector_scratch[6])) {
									secondary_vector_scratch[6] = *(float*) (frame_or_vertex_address + 8);
								}
								frame_or_vertex_address += 0xc;
								attachment_or_vertex_index--;
							} while (attachment_or_vertex_index != 0);
						}
					}
					*(float*) (header_or_frame_value * 0xc0 + 8 + (int) ((D3_ANIM*) animation)->frame_data) =
						primary_vector_scratch[4];
					*(float*) (header_or_frame_value * 0xc0 + 0xc + (int) ((D3_ANIM*) animation)->frame_data) =
						primary_vector_scratch[5];
					*(float*) (header_or_frame_value * 0xc0 + 0x10 + (int) ((D3_ANIM*) animation)->frame_data) =
						primary_vector_scratch[6];
					primary_vector_scratch[0] = secondary_vector_scratch[4] - primary_vector_scratch[4];
					primary_vector_scratch[1] = secondary_vector_scratch[5] - primary_vector_scratch[5];
					primary_vector_scratch[2] = secondary_vector_scratch[6] - primary_vector_scratch[6];
					*(float*) (header_or_frame_value * 0xc0 + 0x14 + (int) ((D3_ANIM*) animation)->frame_data) =
						primary_vector_scratch[0] * 0.00392156886f;
					*(float*) (header_or_frame_value * 0xc0 + 0x18 + (int) ((D3_ANIM*) animation)->frame_data) =
						primary_vector_scratch[1] * 0.00392156886f;
					*(float*) (header_or_frame_value * 0xc0 + 0x1c + (int) ((D3_ANIM*) animation)->frame_data) =
						primary_vector_scratch[2] * 0.00392156886f;
					frame_or_vertex_address =
						header_or_frame_value * 0xc0 + 4 + (int) ((D3_ANIM*) animation)->frame_data;
					*(int*) frame_or_vertex_address = *(int*) frame_or_vertex_address * 3;
					frame_or_vertex_address = (int) m_alloc(vertex_count * 3, ANIM_PACKED_VERTICES_ALLOC_TAG);
					mesh_or_vertex_index = 0;
					*(int*) (header_or_frame_value * 0xc0 + 0xb4 + (int) ((D3_ANIM*) animation)->frame_data) =
						frame_or_vertex_address;
					if (vertex_count > 0) {
						stream = 0;
						vertex_count_or_output_offset = 0;
						do {
							frame_or_vertex_byte_offset = header_or_frame_value * 0xc0;
							secondary_vector_scratch[0] = *(float*) (*(int*) ((int) ((D3_ANIM*) animation)->frame_data +
																			  0xbc + frame_or_vertex_byte_offset) +
																	 (int) stream) -
														  primary_vector_scratch[4];
							secondary_vector_scratch[1] = *(float*) (*(int*) ((int) ((D3_ANIM*) animation)->frame_data +
																			  0xbc + frame_or_vertex_byte_offset) +
																	 4 + (int) stream) -
														  primary_vector_scratch[5];
							secondary_vector_scratch[2] = *(float*) (*(int*) ((int) ((D3_ANIM*) animation)->frame_data +
																			  0xbc + frame_or_vertex_byte_offset) +
																	 8 + (int) stream) -
														  primary_vector_scratch[6];
							*(char*) (vertex_count_or_output_offset +
									  *(int*) ((int) ((D3_ANIM*) animation)->frame_data + 0xb4 +
											   frame_or_vertex_byte_offset)) =
								(int) ((secondary_vector_scratch[0] * flt_255_0) / primary_vector_scratch[0]);
							*(char*) (*(int*) (header_or_frame_value * 0xc0 + 0xb4 +
											   (int) ((D3_ANIM*) animation)->frame_data) +
									  1 + vertex_count_or_output_offset) =
								(int) ((secondary_vector_scratch[1] * flt_255_0) / primary_vector_scratch[1]);
							vertex_count_or_output_offset += 3;
							stream = (char*) ((int) stream + 0xc);
							*(char*) (*(int*) (header_or_frame_value * 0xc0 + 0xb4 +
											   (int) ((D3_ANIM*) animation)->frame_data) +
									  -1 + vertex_count_or_output_offset) =
								(int) ((secondary_vector_scratch[2] * flt_255_0) / primary_vector_scratch[2]);
							mesh_or_vertex_index++;
						} while (mesh_or_vertex_index < vertex_count);
						stream = (char*) saved_stream_handle;
					}
					m_FreeTracked((void*) *(int*) (header_or_frame_value * 0xc0 + 0xbc +
												   (int) ((D3_ANIM*) animation)->frame_data));
					*(int*) (header_or_frame_value * 0xc0 + 0xbc + (int) ((D3_ANIM*) animation)->frame_data) = 0;
				}
			}
		}
		CloseVfsStream(stream);
	}
	{
		result = animation;
		goto done;
	}
done:
	return result;
}
