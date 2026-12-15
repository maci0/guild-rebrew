#ifndef MSX_DIG_DRIVER_H
#define MSX_DIG_DRIVER_H

/* SIZE 0x1c */
typedef struct MSX_DIG_DRIVER {
	int driver_handle;
	short format_tag;
	short channels;
	int samples_per_sec;
	int avg_bytes_per_sec;
	short block_align;
	short bits_per_sample;
	int active_handle_count;
	int sample_handle_limit;
} MSX_DIG_DRIVER;

typedef char MSX_DIG_DRIVER_size_check[(sizeof(MSX_DIG_DRIVER) == 0x1c) ? 1 : -1];

#endif
