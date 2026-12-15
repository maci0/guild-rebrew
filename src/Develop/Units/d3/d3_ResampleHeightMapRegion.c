/* Resample a square byte image with Hermite interpolation.
 * The power-of-two image size is both the row stride and wrap modulus. */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define CLAMP(interpolated_height) MIN(255.0f, MAX(interpolated_height, 0.0f))

/* ADDRESS: GOLDTL 0x00441f90 */
void d3_ResampleHeightMapRegion(
	unsigned char* pixels,
	int image_size,
	int first_column,
	int first_row,
	int region_size,
	int sample_spacing
)
{
	float parameter_step;
	float parameter;
	float start_height;
	float end_height;
	float start_tangent;
	float end_tangent;
	float interpolated_height;
	int wrap_mask;
	int column_limit;
	int row_limit;
	int first_sample_column;
	int first_sample_row;
	int sample_column;
	int sample_row;
	int output_row;
	int sample_offset;
	int next_wrapped_row;
	int row_offset;
	int rows_remaining;
	int segment_column;
	int image_row;
	unsigned char* output_pixel;
	unsigned char* image;

	if (sample_spacing == 1) {
		return;
	}
	first_sample_column = first_column;
	column_limit = MIN(image_size, MAX(first_sample_column + region_size, 0));
	row_limit = MIN(image_size, MAX(first_row + region_size, 0));
	parameter_step = flt_1_0 / (float) sample_spacing;
	wrap_mask = image_size - 1;
	while (first_sample_column + sample_spacing <= 0) {
		first_sample_column += sample_spacing;
	}
	first_sample_row = first_row;
	while (first_sample_row + sample_spacing <= 0) {
		first_sample_row += sample_spacing;
	}
	for (sample_column = first_sample_column; sample_column < column_limit; sample_column += sample_spacing) {
		if (sample_column >= 0) {
			for (sample_row = first_sample_row; sample_row < row_limit; sample_row += sample_spacing) {
				float parameter;
				float start_height;
				float end_height;
				float start_tangent;
				float end_tangent;
				float interpolated_height;
				int next_wrapped_row;
				int image_row;
				int sample_offset;
				int output_row;
				unsigned char* output_pixel;
				image_row = sample_row & wrap_mask;
				sample_offset = 1;
				output_pixel = pixels + (sample_row + 1) * image_size + sample_column;
				next_wrapped_row = (sample_row + 1 + sample_spacing - 1) & wrap_mask;
				start_height = pixels[image_row * image_size + sample_column];
				end_height = pixels[next_wrapped_row * image_size + sample_column];
				start_tangent =
					(pixels[((image_row + sample_spacing) & wrap_mask) * image_size + sample_column] -
					 pixels[((image_row - sample_spacing) & wrap_mask) * image_size + sample_column]);
				end_tangent =
					(pixels[((next_wrapped_row + sample_spacing) & wrap_mask) * image_size + sample_column] -
					 pixels[((next_wrapped_row - sample_spacing) & wrap_mask) * image_size + sample_column]);
				parameter = parameter_step;
				output_row = sample_row + 1;
				for (; sample_offset < sample_spacing; sample_offset++) {
					if (output_row >= image_size) {
						break;
					}
					if (output_row >= 0) {
						interpolated_height = CLAMP(
							d3_EvalHermiteSpline(start_height, end_height, start_tangent, end_tangent, parameter)
						);
						*output_pixel = (int) interpolated_height;
					}
					parameter += parameter_step;
					output_pixel += image_size;
					output_row++;
				}
			}
		}
	}
	image_row = MAX(first_sample_row, 0);
	if (image_row >= row_limit) {
		return;
	}
	row_offset = image_row * image_size;
	rows_remaining = row_limit - image_row;
	do {
		float parameter;
		float start_height;
		float end_height;
		float start_tangent;
		float end_tangent;
		float interpolated_height;
		int sample_offset;
		int wrapped_column;
		int next_wrapped_column;
		sample_column = first_sample_column;
		while (sample_column < column_limit) {
			segment_column = sample_column;
			sample_column += sample_spacing;
			wrapped_column = segment_column & wrap_mask;
			next_wrapped_column = sample_column & wrap_mask;
			start_height = pixels[row_offset + wrapped_column];
			end_height = pixels[row_offset + next_wrapped_column];
			start_tangent =
				(pixels[row_offset + ((wrapped_column + sample_spacing) & wrap_mask)] -
				 pixels[row_offset + ((wrapped_column - sample_spacing) & wrap_mask)]);
			end_tangent =
				(pixels[row_offset + ((next_wrapped_column + sample_spacing) & wrap_mask)] -
				 pixels[row_offset + ((next_wrapped_column - sample_spacing) & wrap_mask)]);
			parameter = parameter_step;
			for (sample_offset = 1; sample_offset < sample_spacing; sample_offset++) {
				if (segment_column + sample_offset >= image_size) {
					break;
				}
				if (segment_column + sample_offset >= 0) {
					interpolated_height =
						CLAMP(d3_EvalHermiteSpline(start_height, end_height, start_tangent, end_tangent, parameter));
					pixels[row_offset + sample_offset + segment_column] = (int) interpolated_height;
				}
				parameter += parameter_step;
			}
		}
		row_offset += image_size;
		rows_remaining--;
	} while (rows_remaining != 0);
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Generated by the text lead pass. */
#pragma data_seg(".text")
