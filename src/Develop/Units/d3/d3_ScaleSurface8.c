/* Inferred: nearest-neighbor scaling of an 8-bit surface. */
/* ADDRESS: GOLD 0x0041ebc0 */
void __cdecl d3_ScaleSurface8(unsigned int* destination, unsigned int* source)
{
    unsigned int row;
    unsigned int column;
    unsigned char* output;
    unsigned char* input;
    for (row = 0; row < destination[2]; row++) {
        output = (unsigned char*) (destination[9] + destination[4] * row);
        input = (unsigned char*) (source[9] + source[4] * (source[2] * row / destination[2]));
        for (column = 0; column < destination[3]; column++) {
            output[column] = input[source[3] * column / destination[3]];
        }
    }
}
