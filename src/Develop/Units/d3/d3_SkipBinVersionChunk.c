

int fcn_004011f0(void* stream, void* dst);

void d3_SkipBinVersionChunk(void* stream)
{
	int x;

	x = 0;
	fcn_004011f0(stream, &x);
}
