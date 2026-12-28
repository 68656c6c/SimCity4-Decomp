// flags: icl
// Origin: Gimex, the EA image library that is linked into the game (shape file code, names inferred).
#include <string.h>

void *__stdcall Gimex_Alloc_90CD3D_00A29BF0(unsigned int size);
bool __stdcall Gimex_Free_90CD4A_00A29BF0(void *memory);
// Rearranges one plane from its storage layout into plain rows, in a new buffer.
unsigned char *lib_A29130_00A29BF0(unsigned char *src, int clearRowBytes, int rowBytes, int bpp, int code,
	int storage, int width, int height);

// Frees one plane, if there is one.
__forceinline void FreePlane_00A29BF0(unsigned char *plane)
{
	if (plane)
		Gimex_Free_90CD4A_00A29BF0(plane);
}

#pragma code_seg(".text$00A29BF0")
// Rearranges a YUV 4:2:0 image (Y plane, then the quarter-size U and V planes) into plain rows.
// Returns a new buffer, or 0 when there is no memory.
unsigned char *lib_A29BF0_00A29BF0(unsigned char *src, int clearRowBytes, int code, int storage,
	int width, int height)
{
	unsigned char *out, *planeY, *planeU, *planeV;
	int planeSize, chromaSize;
	int halfRow, halfWidth, halfHeight;

	out = planeY = lib_A29130_00A29BF0(src, clearRowBytes, width, 8, code, storage, width, height);
	if (planeY) {
		planeSize = width * height;
		src += planeSize;
		halfRow = clearRowBytes / 2;
		halfWidth = width / 2;
		halfHeight = height / 2;
		planeU = lib_A29130_00A29BF0(src, halfRow, halfWidth, 8, code, storage, halfWidth, halfHeight);
		if (planeU) {
			chromaSize = planeSize / 4;
			src += chromaSize;
			planeV = lib_A29130_00A29BF0(src, halfRow, halfWidth, 8, code, storage, halfWidth, halfHeight);
			if (planeV) {
				out = (unsigned char *)Gimex_Alloc_90CD3D_00A29BF0(width * 3 * height / 2);
				if (out) {
					memcpy(out, planeY, planeSize);
					memcpy(out + planeSize, planeU, chromaSize);
					memcpy(out + planeSize + chromaSize, planeV, chromaSize);
					FreePlane_00A29BF0(planeY);
					FreePlane_00A29BF0(planeU);
					FreePlane_00A29BF0(planeV);
				} else {
					FreePlane_00A29BF0(planeY);
					FreePlane_00A29BF0(planeU);
					FreePlane_00A29BF0(planeV);
					out = 0;
				}
			} else {
				FreePlane_00A29BF0(planeY);
				FreePlane_00A29BF0(planeU);
				out = 0;
			}
		} else {
			Gimex_Free_90CD4A_00A29BF0(planeY);
			out = 0;
		}
	}
	return out;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
