#include "Develop/Units/m_alloc/m_alloc.h"
#include <string.h>

#include "Develop/Units/d3/d3_anim.h"
extern void* vfs_RootDir; extern float flt_neg_1e10; extern float flt_255_0;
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


#if defined(REBREW_GOLDDE)
#define ANIM_STR_RB str_rb
#define ANIM_STR_ALLOC1 str_d3_io_b_d3_LoadBinaryAnimation_tp_veranimstream_4
#define ANIM_STR_ALLOC2 str_d3_io_b_d3_LoadBinaryAnimation_tp_veranimstream_3
#define ANIM_STR_MSG1 str_Inconsistent_number_of_vertices_in_d3_LoadBinary
#define ANIM_STR_ALLOC3 str_d3_io_b_d3_LoadBinaryAnimation_tp_veranimstream
#define ANIM_STR_MSG2 str_Expected_EXP_DONE_in_d3_LoadBinaryAnimStream_Rea_2
#define ANIM_STR_MSG3 str_Expected_EXP_DONE_in_d3_LoadBinaryAnimStream_Rea
#define ANIM_STR_MSG4 str_Expected_EXP_EOCHUNK_in_d3_LoadBinaryAnimStream
#define ANIM_STR_ALLOC4 str_d3_io_b_d3_LoadBinaryAnimation_tp_veranimstream_2
#else
#define ANIM_STR_RB str_rb
#define ANIM_STR_ALLOC1 ((char*) 0x67ba68)
#define ANIM_STR_ALLOC2 ((char*) 0x67ba2c)
#define ANIM_STR_MSG1   ((char*) 0x67b9ec)
#define ANIM_STR_ALLOC3 ((char*) 0x67b9a8)
#define ANIM_STR_MSG2   ((char*) 0x67b968)
#define ANIM_STR_MSG3   ((char*) 0x67b92c)
#define ANIM_STR_MSG4   ((char*) 0x67b8e8)
#define ANIM_STR_ALLOC4 ((char*) 0x67b8a0)
#endif

/* Chunked binary animation-stream loader.  The returned record is 0x16c
 * bytes; its frame table is v12 entries of 0xc0 bytes. */
/* ADDRESS: GOLDTL 0x0044e1e0 */
/* ADDRESS: GOLD 0x0044f8b0 */
/* ADDRESS: GOLDDE 0x00443ed0 */
char* d3_LoadBinaryAnimStream(char* path, char* name, char a2)
{
	int v11;
	int v22;
	int frameCount;
	int v15;
	int v17;
	int v29;
	int v16;
	int v24;
	int v19;
	int v20;
	int v21;
	int v30;
	int v18;
	int v31;
	int v27;
	char v10[4];
	float v23[8];
	float v34;
	float v35;
	float v36;
	float vpad2;
	float v25[8];
	float v39;
	float v40;
	float v28;
	char v13;
	char v14;
	int v3;
	int v4;
	int v9;
	char* stream;
	char* animation;

	v19 = -1;
	v20 = -1;
	v17 = -1;
	v18 = -1;
	frameCount = 0;
	v16 = 1;
	v15 = 0;
	v14 = 0;
	v13 = 1;
	animation = 0;
	stream = vfs_Tfopen(path, ANIM_STR_RB, vfs_RootDir);
	v31 = (int) stream;
	if (stream != 0) {
		vfs_ReadData(v10, 4, 1, stream);
		if (vfs_ReadStreamToken(stream) == 0x30) {
			vfs_ReadDwordTL(stream, &v11);
			if (vfs_ReadStreamToken(stream) == 1) {
				vfs_ReadDwordTL(stream, &v11);
				if ((unsigned int) v11 > 0xabcd0001) {
					CloseVfsStream(stream);
					return 0;
				}
			}
			v3 = vfs_ReadStreamToken(stream);
			if (v3 == 0x23) {
				vfs_ReadDwordTL(stream, &frameCount);
				if (frameCount > 0) {
					animation = m_alloc(0x16c, ANIM_STR_ALLOC1);
					strncpy(animation, name, 0x3f);
					v11 = frameCount;
					((D3_ANIM*) animation)->f_148 = v11;
					animation[0x169] = a2;
					((D3_ANIM*) animation)->f_150 = 0;
					animation[0x168] = 0;
					((D3_ANIM*) animation)->f_154 = v11 - 1;
					v11 = (v11 + v11 * 2) << 6;
					((D3_ANIM*) animation)->f_15c = m_alloc(v11, ANIM_STR_ALLOC2);
				}
				v3 = vfs_ReadStreamToken(stream);
			}
			if (v3 == 0x33) {
				vfs_ReadByte(stream, &v13);
				v3 = vfs_ReadStreamToken(stream);
			}
			if (v3 == 0x24) {
				vfs_ReadByte(stream, &v14);
				v3 = vfs_ReadStreamToken(stream);
			}
			if (v3 == 0x37) {
				vfs_ReadDwordTL(stream, &v15);
				if (animation != 0) {
					((D3_ANIM*) animation)->f_144 = v15;
				}
				v3 = vfs_ReadStreamToken(stream);
			}
			if (v3 == 0x36) {
				vfs_ReadDwordTL(stream, &v16);
				v3 = vfs_ReadStreamToken(stream);
			}
			if (v3 == 0x34) {
				vfs_ReadDwordTL(stream, &v17);
				v3 = vfs_ReadStreamToken(stream);
			}
			if (v3 == 0x35) {
				vfs_ReadDwordTL(stream, &v18);
				v3 = vfs_ReadStreamToken(stream);
			}
			if (v3 == 0x29) {
				vfs_ReadDwordTL(stream, &v19);
				if (animation != 0) {
					((D3_ANIM*) animation)->f_150 = v19;
				}
				v3 = vfs_ReadStreamToken(stream);
			}
			if (v3 == 0x2a) {
				vfs_ReadDwordTL(stream, &v20);
				if (animation != 0) {
					((D3_ANIM*) animation)->f_154 = v20;
				}
				v3 = vfs_ReadStreamToken(stream);
			}
			if (animation != 0 && ((D3_ANIM*) animation)->f_150 > ((D3_ANIM*) animation)->f_154) {
				v11 = ((D3_ANIM*) animation)->f_154;
				((D3_ANIM*) animation)->f_154 = ((D3_ANIM*) animation)->f_150;
				((D3_ANIM*) animation)->f_150 = v11;
			}
			for (v11 = 0; v11 < frameCount; v11++) {
				v21 = -1;
				v29 = 0;
				for (v30 = 0; v30 < v16; v30++) {
					if (v3 == 0x18) {
						vfs_ReadDwordTL(stream, &v21);
						if (animation != 0) {
							*(int*) (v11 * 0xc0 + (int) ((D3_ANIM*) animation)->f_15c) = v21;
						}
						v3 = vfs_ReadStreamToken(stream);
					}
					v22 = 0;
					if (v13 != 0 && v3 == 0x19) {
						vfs_ReadDwordTL(stream, &v22);
						if (animation != 0) {
							if (((D3_ANIM*) animation)->f_140 == 0) {
								if (v17 >= 0) {
									((D3_ANIM*) animation)->f_140 = v17;
								}
								else {
									((D3_ANIM*) animation)->f_140 = v22;
								}
							}
							else if (v17 == -1 && ((D3_ANIM*) animation)->f_140 != v22) {
								ReportClientMessage(ANIM_STR_MSG1);
							}
						}
						v3 = vfs_ReadStreamToken(stream);
					}
					if (v3 == 0x21) {
						if (animation != 0 && v29 == 0) {
							if (v17 > 0) {
								v4 = (int) m_alloc(v17 * 0xc, ANIM_STR_ALLOC3);
								*(int*) (v11 * 0xc0 + 0xbc + (int) ((D3_ANIM*) animation)->f_15c) = v4;
							}
							else {
								v4 = (int) m_alloc((v22 + v22 * 2) << 2, ANIM_STR_ALLOC3);
								*(int*) (v11 * 0xc0 + 0xbc + (int) ((D3_ANIM*) animation)->f_15c) = v4;
							}
						}
						v3 = 0;
						if (v22 > 0) {
							v27 = v29 * 0xc;
							do {
								vfs_ReadVec3(stream, v23);
								if (animation != 0) {
									if (v11 == 0) {
										*(float*) (v27 + *(int*) ((int) ((D3_ANIM*) animation)->f_15c + 0xbc)) = v23[0];
										*(float*) (*(int*) (v11 * 0xc0 + 0xbc + (int) ((D3_ANIM*) animation)->f_15c) +
												   4 + v27) = v23[1];
										*(float*) (*(int*) (v11 * 0xc0 + 0xbc + (int) ((D3_ANIM*) animation)->f_15c) +
												   8 + v27) = v23[2];
									}
									else {
										*(float*) (v27 +
												   *(int*) (v11 * 0xc0 + 0xbc + (int) ((D3_ANIM*) animation)->f_15c)) =
											v23[0] -
											*(float*) (*(int*) ((int) ((D3_ANIM*) animation)->f_15c + 0xbc) + v27);
										*(float*) (*(int*) (v11 * 0xc0 + 0xbc + (int) ((D3_ANIM*) animation)->f_15c) +
												   4 + v27) =
											v23[1] -
											*(float*) (*(int*) ((int) ((D3_ANIM*) animation)->f_15c + 0xbc) + 4 + v27);
										*(float*) (*(int*) (v11 * 0xc0 + 0xbc + (int) ((D3_ANIM*) animation)->f_15c) +
												   8 + v27) =
											v23[2] -
											*(float*) (*(int*) ((int) ((D3_ANIM*) animation)->f_15c + 0xbc) + 8 + v27);
									}
								}
								v3++;
								v27 += 0xc;
							} while (v3 < v22);
						}
						v29 += v22;
						v3 = vfs_ReadStreamToken(stream);
						if (v3 != 0x28) {
							ReportClientMessage(ANIM_STR_MSG2);
						}
						else {
							v3 = vfs_ReadStreamToken(stream);
						}
					}
					if (v14 != 0 && v3 == 0x1a) {
						vfs_ReadDwordTL(stream, &v24);
						v3 = vfs_ReadStreamToken(stream);
						if (v3 == 0x22) {
							v3 = 0;
							if (v24 > 0) {
								do {
									vfs_ReadVec3(stream, v23);
									vfs_ReadVec3(stream, v25);
									v3++;
								} while (v3 < v24);
							}
							v3 = vfs_ReadStreamToken(stream);
						}
						if (v3 != 0x28) {
							ReportClientMessage(ANIM_STR_MSG3);
						}
						else {
							v3 = vfs_ReadStreamToken(stream);
						}
					}
				}
				if (v3 == 0x31) {
					vfs_ReadVec3(stream, v23);
					vfs_ReadVec3(stream, v25);
					if (animation != 0) {
						*(float*) (v11 * 0xc0 + 0x20 + (int) ((D3_ANIM*) animation)->f_15c) = v23[0];
						*(float*) (v11 * 0xc0 + 0x24 + (int) ((D3_ANIM*) animation)->f_15c) = v23[1];
						*(float*) (v11 * 0xc0 + 0x28 + (int) ((D3_ANIM*) animation)->f_15c) = v23[2];
						*(float*) (v11 * 0xc0 + 0x2c + (int) ((D3_ANIM*) animation)->f_15c) = v25[0];
						*(float*) (v11 * 0xc0 + 0x30 + (int) ((D3_ANIM*) animation)->f_15c) = v25[1];
						*(float*) (v11 * 0xc0 + 0x34 + (int) ((D3_ANIM*) animation)->f_15c) = v25[2];
					}
					v3 = vfs_ReadStreamToken(stream);
				}
				v9 = 0;
				if (v15 > 0) {
					v29 = (int) (animation + 0x40);
					do {
						if (v3 == 0x38) {
							vfs_ReadCString(stream, (char*) v29);
							v3 = vfs_ReadStreamToken(stream);
						}
						if (v3 == 0x39) {
							vfs_ReadVec3(
								stream,
								(void*) ((int) ((D3_ANIM*) animation)->f_15c + 0x54 + (v9 + v11 * 8) * 0x18)
							);
							v3 = vfs_ReadStreamToken(stream);
						}
						if (v3 == 0x3a) {
							vfs_ReadVec3(
								stream,
								(void*) ((int) ((D3_ANIM*) animation)->f_15c + (v9 + 4 + v11 * 8) * 0x18)
							);
							v3 = vfs_ReadStreamToken(stream);
						}
						v9++;
						v29 += 0x40;
					} while (v9 < v15);
				}
			}
			if (v3 == 0x32) {
				vfs_ReadVec3(stream, v23);
				vfs_ReadVec3(stream, v25);
				v3 = vfs_ReadStreamToken(stream);
			}
			if (v3 != 0x2f) {
				ReportClientMessage(ANIM_STR_MSG4);
			}
			if (animation != 0) {
				if (v17 >= 0) {
					v22 = v17;
				}
				if (v18 >= 0) {
					v24 = v18;
				}
				if (((D3_ANIM*) animation)->f_150 < 0) {
					((D3_ANIM*) animation)->f_150 = 0;
				}
				v3 = ((D3_ANIM*) animation)->f_148;
				if (((D3_ANIM*) animation)->f_150 >= v3) {
					((D3_ANIM*) animation)->f_150 = v3 - 1;
				}
				if (((D3_ANIM*) animation)->f_154 < 0) {
					((D3_ANIM*) animation)->f_154 = 0;
				}
				if (((D3_ANIM*) animation)->f_154 >= v3) {
					((D3_ANIM*) animation)->f_154 = v3 - 1;
				}
				for (v11 = 0; v11 < frameCount - 1; v11++) {
					v3 = (int) ((D3_ANIM*) animation)->f_15c;
					v4 = v11 * 0xc0 + v3;
					*(int*) (v4 + 4) = *(int*) ((v11 * 3 + 3) * 0x40 + v3) - *(int*) v4;
				}
				v3 = frameCount * 0xc0 + (int) ((D3_ANIM*) animation)->f_15c;
				*(int*) (v3 - 0xbc) = *(int*) (v3 - 0x17c);
				for (v11 = 1; v11 < frameCount; v11++) {
					v4 = (int) ((D3_ANIM*) animation)->f_15c;
					{
						float base_x = *(float*) (v4 + 0x20);
						*(float*) (v11 * 0xc0 + 0x20 + v4) = *(float*) (v11 * 0xc0 + 0x20 + v4) - base_x;
					}
					v4 = (int) ((D3_ANIM*) animation)->f_15c;
					*(float*) (v11 * 0xc0 + 0x24 + v4) = *(float*) (v11 * 0xc0 + 0x24 + v4) - *(float*) (v4 + 0x24);
					v4 = (int) ((D3_ANIM*) animation)->f_15c;
					*(float*) (v11 * 0xc0 + 0x28 + v4) = *(float*) (v11 * 0xc0 + 0x28 + v4) - *(float*) (v4 + 0x28);
					v4 = (int) ((D3_ANIM*) animation)->f_15c;
					*(float*) (v11 * 0xc0 + 0x2c + v4) = *(float*) (v11 * 0xc0 + 0x2c + v4) - *(float*) (v4 + 0x2c);
					v4 = (int) ((D3_ANIM*) animation)->f_15c;
					*(float*) (v11 * 0xc0 + 0x30 + v4) = *(float*) (v11 * 0xc0 + 0x30 + v4) - *(float*) (v4 + 0x30);
					v4 = (int) ((D3_ANIM*) animation)->f_15c;
					*(float*) (v11 * 0xc0 + 0x34 + v4) = *(float*) (v11 * 0xc0 + 0x34 + v4) - *(float*) (v4 + 0x34);
				}
				*(int*) ((int) ((D3_ANIM*) animation)->f_15c + 0x20) = 0;
				*(int*) ((int) ((D3_ANIM*) animation)->f_15c + 0x24) = 0;
				*(int*) ((int) ((D3_ANIM*) animation)->f_15c + 0x28) = 0;
				*(int*) ((int) ((D3_ANIM*) animation)->f_15c + 0x2c) = 0;
				*(int*) ((int) ((D3_ANIM*) animation)->f_15c + 0x30) = 0;
				*(int*) ((int) ((D3_ANIM*) animation)->f_15c + 0x34) = 0;
				for (v11 = 0; v11 < ((D3_ANIM*) animation)->f_140; v11++) {
					*(int*) (*(int*) ((int) ((D3_ANIM*) animation)->f_15c + 0xbc) + v11 * 0xc) = 0;
					*(int*) (*(int*) ((int) ((D3_ANIM*) animation)->f_15c + 0xbc) + 4 + v11 * 0xc) = 0;
					*(int*) (*(int*) ((int) ((D3_ANIM*) animation)->f_15c + 0xbc) + 8 + v11 * 0xc) = 0;
				}
				for (v11 = 0; v11 < frameCount; v11++) {
					if (animation[0x169] != 0) {
						v27 = 0;
						for (v9 = 0; v9 < ((D3_ANIM*) animation)->f_140; v9++) {
							*(float*) (*(int*) ((int) ((D3_ANIM*) animation)->f_15c + v11 * 0xc0 + 0xbc) + v27) =
								*(float*) (*(int*) ((int) ((D3_ANIM*) animation)->f_15c + v11 * 0xc0 + 0xbc) + v27) -
								*(float*) (v11 * 0xc0 + 0x20 + (int) ((D3_ANIM*) animation)->f_15c);
							*(float*) (*(int*) ((int) ((D3_ANIM*) animation)->f_15c + v11 * 0xc0 + 0xbc) + 4 + v27) =
								*(float*) (*(int*) ((int) ((D3_ANIM*) animation)->f_15c + v11 * 0xc0 + 0xbc) + 4 + v27
								) -
								*(float*) (v11 * 0xc0 + 0x24 + (int) ((D3_ANIM*) animation)->f_15c);
							*(float*) (*(int*) ((int) ((D3_ANIM*) animation)->f_15c + v11 * 0xc0 + 0xbc) + 8 + v27) =
								*(float*) (*(int*) ((int) ((D3_ANIM*) animation)->f_15c + v11 * 0xc0 + 0xbc) + 8 + v27
								) -
								*(float*) (v11 * 0xc0 + 0x28 + (int) ((D3_ANIM*) animation)->f_15c);
							v27 += 0xc;
						}
						for (v9 = 0; v9 < v15; v9++) {
							*(float*) ((int) ((D3_ANIM*) animation)->f_15c + 0x54 + (v9 + v11 * 8) * 0x18) =
								*(float*) ((int) ((D3_ANIM*) animation)->f_15c + 0x54 + (v9 + v11 * 8) * 0x18) -
								*(float*) (v11 * 0xc0 + 0x20 + (int) ((D3_ANIM*) animation)->f_15c);
							*(float*) ((int) ((D3_ANIM*) animation)->f_15c + 0x58 + (v9 + v11 * 8) * 0x18) =
								*(float*) ((int) ((D3_ANIM*) animation)->f_15c + 0x58 + (v9 + v11 * 8) * 0x18) -
								*(float*) (v11 * 0xc0 + 0x24 + (int) ((D3_ANIM*) animation)->f_15c);
							*(float*) ((int) ((D3_ANIM*) animation)->f_15c + 0x5c + (v9 + v11 * 8) * 0x18) =
								*(float*) ((int) ((D3_ANIM*) animation)->f_15c + 0x5c + (v9 + v11 * 8) * 0x18) -
								*(float*) (v11 * 0xc0 + 0x28 + (int) ((D3_ANIM*) animation)->f_15c);
						}
					}
					v23[4] = 1e+10f;
					v23[5] = 1e+10f;
					v23[6] = 1e+10f;
					v25[4] = -1e+10f;
					v25[5] = -1e+10f;
					v25[6] = flt_neg_1e10;
					if (v22 > 0) {
						v4 = *(int*) (v11 * 0xc0 + 0xbc + (int) ((D3_ANIM*) animation)->f_15c);
						if (v22 > 0) {
							v9 = v22;
							do {
								if (*(float*) v4 > v23[4]) {
									v23[4] = *(float*) v4;
								}
								if (*(float*) (v4 + 4) > v23[5]) {
									v23[5] = *(float*) (v4 + 4);
								}
								if (*(float*) (v4 + 8) > v23[6]) {
									v23[6] = *(float*) (v4 + 8);
								}
								if (*(float*) v4 < v25[4]) {
									v25[4] = *(float*) v4;
								}
								if (*(float*) (v4 + 4) < v25[5]) {
									v25[5] = *(float*) (v4 + 4);
								}
								if (*(float*) (v4 + 8) < v25[6]) {
									v25[6] = *(float*) (v4 + 8);
								}
								v4 += 0xc;
								v9--;
							} while (v9 != 0);
						}
					}
					*(float*) (v11 * 0xc0 + 8 + (int) ((D3_ANIM*) animation)->f_15c) = v23[4];
					*(float*) (v11 * 0xc0 + 0xc + (int) ((D3_ANIM*) animation)->f_15c) = v23[5];
					*(float*) (v11 * 0xc0 + 0x10 + (int) ((D3_ANIM*) animation)->f_15c) = v23[6];
					v23[0] = v25[4] - v23[4];
					v23[1] = v25[5] - v23[5];
					v23[2] = v25[6] - v23[6];
					*(float*) (v11 * 0xc0 + 0x14 + (int) ((D3_ANIM*) animation)->f_15c) = v23[0] * 0.00392156886f;
					*(float*) (v11 * 0xc0 + 0x18 + (int) ((D3_ANIM*) animation)->f_15c) = v23[1] * 0.00392156886f;
					*(float*) (v11 * 0xc0 + 0x1c + (int) ((D3_ANIM*) animation)->f_15c) = v23[2] * 0.00392156886f;
					v4 = v11 * 0xc0 + 4 + (int) ((D3_ANIM*) animation)->f_15c;
					*(int*) v4 = *(int*) v4 * 3;
					v4 = (int) m_alloc(v22 * 3, ANIM_STR_ALLOC4);
					v30 = 0;
					*(int*) (v11 * 0xc0 + 0xb4 + (int) ((D3_ANIM*) animation)->f_15c) = v4;
					if (v22 > 0) {
						stream = 0;
						v29 = 0;
						do {
							v27 = v11 * 0xc0;
							v25[0] =
								*(float*) (*(int*) ((int) ((D3_ANIM*) animation)->f_15c + 0xbc + v27) + (int) stream) -
								v23[4];
							v25[1] = *(float*) (*(int*) ((int) ((D3_ANIM*) animation)->f_15c + 0xbc + v27) + 4 +
												(int) stream) -
									 v23[5];
							v25[2] = *(float*) (*(int*) ((int) ((D3_ANIM*) animation)->f_15c + 0xbc + v27) + 8 +
												(int) stream) -
									 v23[6];
							*(char*) (v29 + *(int*) ((int) ((D3_ANIM*) animation)->f_15c + 0xb4 + v27)) =
								(int) ((v25[0] * flt_255_0) / v23[0]);
							*(char*) (*(int*) (v11 * 0xc0 + 0xb4 + (int) ((D3_ANIM*) animation)->f_15c) + 1 + v29) =
								(int) ((v25[1] * flt_255_0) / v23[1]);
							v29 += 3;
							stream = (char*) ((int) stream + 0xc);
							*(char*) (*(int*) (v11 * 0xc0 + 0xb4 + (int) ((D3_ANIM*) animation)->f_15c) + -1 + v29) =
								(int) ((v25[2] * flt_255_0) / v23[2]);
							v30++;
						} while (v30 < v22);
						stream = (char*) v31;
					}
					m_FreeTracked((void*) *(int*) (v11 * 0xc0 + 0xbc + (int) ((D3_ANIM*) animation)->f_15c));
					*(int*) (v11 * 0xc0 + 0xbc + (int) ((D3_ANIM*) animation)->f_15c) = 0;
				}
			}
		}
		CloseVfsStream(stream);
	}
	return animation;
}
