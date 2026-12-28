// flags: icl
// Origin: Gimex, the EA image library that is linked into the game (pngwrite.c).
#include <setjmp.h>

// From libpng 1.0.5's png.h: the fields up to the last one used here.
struct png_struct_00A0DD60 {
	jmp_buf jmpbuf;
};
struct png_color_00A0DD60 { unsigned char red, green, blue; };
struct png_color_16_00A0DD60;
struct png_info_00A0DD60 {
	unsigned int width;
	unsigned int height;
	unsigned int valid;
	unsigned int rowbytes;
	png_color_00A0DD60 *palette;
	unsigned short num_palette;
	unsigned short num_trans;
	unsigned char bit_depth;
	unsigned char color_type;
};
#define PNG_COLOR_TYPE_GRAY 0
#define PNG_COLOR_TYPE_RGB 2
#define PNG_COLOR_TYPE_PALETTE 3
#define PNG_COLOR_TYPE_GRAY_ALPHA 4
#define PNG_COLOR_TYPE_RGB_ALPHA 6
#define PNG_INFO_PLTE 8
#define PNG_RESOLUTION_METER 1

typedef struct { unsigned char b, g, r, a; } ARGB;
struct GINFO_00A0DD60 {
	int signature, size, version, framenum, width, height, bpp, originalbpp, startcolour, numcolours;
	ARGB colourtbl[256];
	int subtype, packed, quality, framesize, alphabits, redbits, greenbits, bluebits;
	int centerx, centery, defaultx, defaulty, numhotspots;
	char framename[512];
	char comment[1024];
	int hotspottbl[1024][2];
	float dpi, fps;
	int reserved[3];
};

void *__stdcall Alloc_90CD3D_00A0DD60(int bytes);
bool __stdcall Free_90CD4A_00A0DD60(void *memory);
struct GINSTANCE_00A0DD60 {
	int signature, size, frames, framenum;
	void *gstream;
	void *gref;
};

png_struct_00A0DD60 *png_create_write_struct_2_A12A10_00A0DD60(const char *version, void *errorPtr, void *errorFn, void *warnFn,
	void *memPtr, void *mallocFn, void *freeFn);
png_info_00A0DD60 *png_create_info_struct_A122D0_00A0DD60(png_struct_00A0DD60 *png);
void png_set_write_fn_A13B60_00A0DD60(png_struct_00A0DD60 *png, void *io, void *writeFn, void *flushFn);
void png_set_pHYs_A13F60_00A0DD60(png_struct_00A0DD60 *png, png_info_00A0DD60 *info, unsigned int resX, unsigned int resY, int unitType);
void png_set_tRNS_A142A0_00A0DD60(png_struct_00A0DD60 *png, png_info_00A0DD60 *info, unsigned char *trans, int numTrans, png_color_16_00A0DD60 *transValues);
void png_write_info_A12640_00A0DD60(png_struct_00A0DD60 *png, png_info_00A0DD60 *info);
void png_set_packing_A14300_00A0DD60(png_struct_00A0DD60 *png);
void png_write_end_A12920_00A0DD60(png_struct_00A0DD60 *png, png_info_00A0DD60 *info);
void png_destroy_write_struct_A12EB0_00A0DD60(png_struct_00A0DD60 **png, png_info_00A0DD60 **info);
extern const char png_libpng_ver_AED3E8_00A0DD60[];

// The callbacks for libpng. 00A38380 does nothing.
void PngWarn_A38380_00A0DD60(png_struct_00A0DD60 *png, const char *message);
void *PngMalloc_A0DCE0_00A0DD60(png_struct_00A0DD60 *png, unsigned int size);
void PngFree_A0DCF0_00A0DD60(png_struct_00A0DD60 *png, void *memory);
void PngWrite_A0D870_00A0DD60(png_struct_00A0DD60 *png, unsigned char *data, unsigned int length);

int IsGrayPalette_A0DC90_00A0DD60(ARGB *palette, int count);
int PNG_write_gimex_A0D8B0_00A0DD60(GINFO_00A0DD60 *ginfo, png_info_00A0DD60 *info, png_struct_00A0DD60 *png, unsigned char *src, int pitch);

#pragma code_seg(".text$00A0DD60")
// Writes the image at 'src' as a PNG file to the instance's stream. Only the first frame is written.
int __stdcall PNG_write_00A0DD60(GINSTANCE_00A0DD60 *instance, GINFO_00A0DD60 *ginfo, unsigned char *src, int pitch)
{
	png_color_00A0DD60 *palette = 0;
	unsigned char *trans = 0;
	int ret = 0;
	png_struct_00A0DD60 *png;
	png_info_00A0DD60 *info;
	int bitDepth;
	int colorType;
	int i;

	if (instance->framenum == 0) {
		png = png_create_write_struct_2_A12A10_00A0DD60(png_libpng_ver_AED3E8_00A0DD60, 0, 0, PngWarn_A38380_00A0DD60, 0, PngMalloc_A0DCE0_00A0DD60, PngFree_A0DCF0_00A0DD60);
		if (png) {
			info = png_create_info_struct_A122D0_00A0DD60(png);
			if (info) {
				png_set_write_fn_A13B60_00A0DD60(png, instance->gstream, PngWrite_A0D870_00A0DD60, PngWarn_A38380_00A0DD60);
				if (setjmp(png->jmpbuf) == 0) {
					if (ginfo->bpp == 32) {
						bitDepth = 8;
						if (ginfo->alphabits)
							colorType = PNG_COLOR_TYPE_RGB_ALPHA;
						else
							colorType = PNG_COLOR_TYPE_RGB;
					} else {
						bitDepth = ginfo->originalbpp;
						if (bitDepth == 1)
							bitDepth = 1;
						else if (bitDepth == 2)
							bitDepth = 2;
						else if (bitDepth <= 4)
							bitDepth = 4;
						else
							bitDepth = 8;
						if (IsGrayPalette_A0DC90_00A0DD60(ginfo->colourtbl, ginfo->numcolours)) {
							if (ginfo->alphabits) {
								colorType = PNG_COLOR_TYPE_GRAY_ALPHA;
								bitDepth = 8;
							} else {
								colorType = PNG_COLOR_TYPE_GRAY;
							}
						} else {
							colorType = PNG_COLOR_TYPE_PALETTE;
							palette = static_cast<png_color_00A0DD60 *>(Alloc_90CD3D_00A0DD60(ginfo->numcolours * sizeof(png_color_00A0DD60)));
							for (i = 0; i < ginfo->numcolours; i++) {
								palette[i].red = ginfo->colourtbl[i].r;
								palette[i].green = ginfo->colourtbl[i].g;
								palette[i].blue = ginfo->colourtbl[i].b;
							}
						}
					}
					info->width = ginfo->width;
					info->height = ginfo->height;
					info->bit_depth = bitDepth;
					info->color_type = colorType;
					if (colorType == PNG_COLOR_TYPE_PALETTE) {
						info->valid |= PNG_INFO_PLTE;
						info->palette = palette;
						info->num_palette = ginfo->numcolours;
						if (ginfo->alphabits > 0) {
							trans = static_cast<unsigned char *>(Alloc_90CD3D_00A0DD60(info->num_palette * 4));
							if (trans) {
								for (i = 0; i < info->num_palette; i++)
									trans[i] = ginfo->colourtbl[i].a;
								png_set_tRNS_A142A0_00A0DD60(png, info, trans, info->num_palette, 0);
							}
						}
					}
					if (ginfo->dpi != 0.0f) {
						int perMeter = static_cast<int>(ginfo->dpi * 25.4f);
						png_set_pHYs_A13F60_00A0DD60(png, info, perMeter, perMeter, PNG_RESOLUTION_METER);
					}
					png_write_info_A12640_00A0DD60(png, info);
					if (info->bit_depth < 8)
						png_set_packing_A14300_00A0DD60(png);
					ret = PNG_write_gimex_A0D8B0_00A0DD60(ginfo, info, png, src, pitch);
					png_write_end_A12920_00A0DD60(png, info);
					if (palette)
						Free_90CD4A_00A0DD60(palette);
					if (trans)
						Free_90CD4A_00A0DD60(trans);
				}
				png_destroy_write_struct_A12EB0_00A0DD60(&png, &info);
			}
		}
		instance->framenum++;
	}
	return ret;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
