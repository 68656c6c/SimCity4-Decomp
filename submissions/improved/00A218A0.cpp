// flags: icl
// 00A218A0 is exact here, code and data: the .data1 section of this file equals 00BBD840 to 00BBD93F of the program (53 jump addresses,
// 11 other words). ./sc4 check reports UNPLACED only because tools/check.py takes no external symbol in a section that is not COMDAT.
// 00A22780 is the integrated text; it has to stand behind 00A218A0 and call it, for the order of the jump tables.
#include <string.h>

extern "C" void *__stdcall lib_90CD3D(unsigned int bytes);
// Writes a number of n bytes at p, in the byte order of the platform.
void lib_A2DDE0(unsigned char *p, unsigned int value, int n, int platform);

// Code of the palette format that holds the given numbers of bits, per platform.
int lib_A2BB90(int alphabits, int redbits, int greenbits, int bluebits);
int lib_A2BB20(int alphabits, int redbits, int greenbits, int bluebits);
int lib_A2BC90(int alphabits, int redbits, int greenbits, int bluebits);
int lib_A2BC40(int alphabits, int redbits, int greenbits, int bluebits);
int lib_A2BCF0(int alphabits, int redbits, int greenbits, int bluebits);
int lib_A2BD30(int alphabits, int redbits, int greenbits, int bluebits);
int lib_A2DF80(int alphabits, int redbits, int greenbits, int bluebits);

typedef struct { unsigned char b, g, r, a; } ARGB;

// True for a ramp of greys, which needs no palette on platform 4.
int lib_A2BA90(ARGB *palette, int count, int packed);
// Number of colours rounded up to a palette size of platform 6.
int lib_A2BAF0(int count);

// Pack one colour into 16 bits.
unsigned short lib_A2B300(ARGB *colour);  // 1555
unsigned short lib_A2B340(ARGB *colour);  // 565
unsigned short lib_A2B3C0(ARGB *colour);
unsigned short lib_A2B410(ARGB *colour);
unsigned short lib_A2B620(ARGB *colour);
unsigned short lib_A2B670(ARGB *colour);
unsigned short lib_A2B910(ARGB *colour);

struct GINFO {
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

// The larger info that the shape reader makes, with room for two header fields of the palette.
struct ShapeInfo : GINFO {
	int paletteFlags;     // and the default x, in the low 12 bits
	int paletteDefaultY;
	char pad_0x2a78[0x214];
};

#define SHAPE_HEADER_BYTES 16
#define SIGNATURE_TIM      0x2e54494d  // '.TIM'
#define SIGNATURE_SHPP     0x53485050  // 'SHPP'
#define SHAPE_SWIZZLED     0x2000
#define ROUND_UP(n, unit)  (((n) + (unit) - 1) & ~((unit) - 1))

// Writes the colours in the format code.
__forceinline void PutColours(unsigned char *dst, ARGB *palette, int count, int code, int swizzled, int platform)
{
	int i;

	for (i = 0; i < count; i++) {
		int index;
		unsigned int packed;

		// Platform 6 stores 8 x 4 blocks: the second and third row of 8 colours change places.
		if (swizzled && (i & 31) >= 8 && (i & 31) <= 23)
			index = i ^ 0x18;
		else
			index = i;

		switch (platform) {
		case 1:
			*(unsigned short *)(dst + index * 2) = lib_A2B3C0(&palette[i]);
			break;
		case 2:
		case 5:
		case 6:
		case 7:
		case 8:
		case 9:
			switch (code) {
			case 0x20:
				*(unsigned short *)(dst + index * 2) = lib_A2B670(&palette[i]);
				break;
			case 0x21:
				dst[index * 4] = palette[i].r;
				dst[index * 4 + 1] = palette[i].g;
				dst[index * 4 + 2] = palette[i].b;
				dst[index * 4 + 3] = palette[i].a;
				break;
			case 0x22:
				dst[index * 3] = palette[i].r >> 2;
				dst[index * 3 + 1] = palette[i].g >> 2;
				dst[index * 3 + 2] = palette[i].b >> 2;
				break;
			case 0x24:
				dst[index * 3] = palette[i].r;
				dst[index * 3 + 1] = palette[i].g;
				dst[index * 3 + 2] = palette[i].b;
				break;
			case 0x29:
				*(unsigned short *)(dst + index * 2) = lib_A2B340(&palette[i]);
				break;
			case 0x2a:
				dst[index * 4] = palette[i].b;
				dst[index * 4 + 1] = palette[i].g;
				dst[index * 4 + 2] = palette[i].r;
				dst[index * 4 + 3] = palette[i].a;
				break;
			case 0x2c:
				*(unsigned short *)(dst + index * 4) = lib_A2B340(&palette[i]);
				dst[index * 4 + 2] = 0;
				dst[index * 4 + 3] = palette[i].a;
				break;
			case 0x2d:
				*(unsigned short *)(dst + index * 2) = lib_A2B300(&palette[i]);
				break;
			case 0x2e:
				*(unsigned short *)(dst + index * 4) = lib_A2B300(&palette[i]);
				dst[index * 4 + 2] = 0;
				dst[index * 4 + 3] = palette[i].a;
				break;
			case 0x30:
				packed = lib_A2B410(&palette[i]);
				dst[index * 2] = (unsigned char)(packed >> 8);
				dst[index * 2 + 1] = (unsigned char)packed;
				break;
			case 0x31:
				packed = lib_A2B340(&palette[i]);
				dst[index * 2] = (unsigned char)(packed >> 8);
				dst[index * 2 + 1] = (unsigned char)packed;
				break;
			case 0x32:
				packed = lib_A2B910(&palette[i]);
				dst[index * 2] = (unsigned char)(packed >> 8);
				dst[index * 2 + 1] = (unsigned char)packed;
				break;
			case 0x33:
				// Two planes: alpha and red, then green and blue.
				dst[index * 2] = palette[i].a;
				dst[index * 2 + 1] = palette[i].r;
				dst[ROUND_UP(count * 2, 32) + index * 2] = palette[i].g;
				dst[ROUND_UP(count * 2, 32) + index * 2 + 1] = palette[i].b;
				break;
			case 0x38:
				dst[index * 4] = palette[i].a;
				dst[index * 4 + 1] = palette[i].r;
				dst[index * 4 + 2] = palette[i].g;
				dst[index * 4 + 3] = palette[i].b;
				break;
			case 0x39:
				packed = lib_A2B300(&palette[i]);
				dst[index * 2] = (unsigned char)(packed >> 8);
				dst[index * 2 + 1] = (unsigned char)packed;
				break;
			}
			break;
		case 3:
			dst[index * 3] = palette[i].r >> 2;
			dst[index * 3 + 1] = palette[i].g >> 2;
			dst[index * 3 + 2] = palette[i].b >> 2;
			break;
		case 4:
			packed = lib_A2B620(&palette[i]);
			dst[index * 2] = (unsigned char)(packed >> 8);
			dst[index * 2 + 1] = (unsigned char)packed;
			break;
		}
	}
}

// Makes the chunk and returns its bytes; *data is 0 if there is no palette to write or no memory. Inlined into 00A218A0.
__forceinline int MakePalette(ShapeInfo *info, int count, ARGB *palette, unsigned char **data, int noPalette, int platform)
{
	int swizzled = false;
	int code;
	int bytes = 0;
	*data = 0;
	if (count > 0 && !noPalette) {
		bytes = count;
		switch (platform) {
			case 1:
				code = 0x23;
				bytes = count * 2;
				break;
			case 2:
				if (info->subtype & 0x400000)
					code = lib_A2BB90(info->alphabits, info->redbits, info->greenbits, info->bluebits);
				else
					code = lib_A2BB20(info->alphabits, info->redbits, info->greenbits, info->bluebits);
				if (code == 0x29 || code == 0x2d)
					bytes = count * 2;
				else if (code == 0x22 || code == 0x24)
					bytes = count * 3;
				else
					bytes = count * 4;
				break;
			case 3:
				code = 0x22;
				bytes = count * 3;
				break;
			case 4:
				code = 0x27;
				if (lib_A2BA90(palette, count, info->subtype & 1))
					bytes = 0;
				else
					bytes = count * 2;
				break;
			case 5:
				if (info->subtype & 0x400000)
					code = lib_A2BC90(info->alphabits, info->redbits, info->greenbits, info->bluebits);
				else
					code = lib_A2BC40(info->alphabits, info->redbits, info->greenbits, info->bluebits);
				if (code == 0x33)
					bytes = ROUND_UP(count * 2, 32) + count * 2;
				else
					bytes = count * 2;
				break;
			case 6:
				code = lib_A2BCF0(info->alphabits, info->redbits, info->greenbits, info->bluebits);
				if (info->originalbpp > 4) {
					if (!(info->subtype & 0x4000))
						swizzled = true;
					bytes = lib_A2BAF0(count);
				}
				if (code == 0x20)
					bytes *= 2;
				else
					bytes *= 4;
				break;
			case 7:
				code = lib_A2BD30(info->alphabits, info->redbits, info->greenbits, info->bluebits);
				if (code == 0x39)
					bytes = count * 2;
				else
					bytes = count * 4;
				break;
			case 8:
				code = lib_A2DF80(info->alphabits, info->redbits, info->greenbits, info->bluebits);
				if (code == 0x29 || code == 0x2d)
					bytes = count * 2;
				else
					bytes = count * 4;
				break;
			case 9:
				code = 0x20;
				bytes = count * 2;
				break;
		}
		if (bytes) {
			bytes = ROUND_UP(bytes + SHAPE_HEADER_BYTES, 16);
			*data = (unsigned char *)lib_90CD3D(bytes);
			if (!*data)
				return bytes;
			int flags = 0;
			int defaultY = 0;
			if (platform == 1)
				defaultY = 0xf0;
			if ((info->signature == SIGNATURE_TIM || info->signature == SIGNATURE_SHPP) && info->size == sizeof(ShapeInfo)) {
				flags = info->paletteFlags;
				defaultY = info->paletteDefaultY;
			}
			if (swizzled || code == 0x33)
				flags |= SHAPE_SWIZZLED;
			memset(*data, 0, bytes);
			lib_A2DDE0(*data, code, 1, platform);
			lib_A2DDE0(*data + 4, count, 2, platform);
			lib_A2DDE0(*data + 6, 1, 2, platform);
			lib_A2DDE0(*data + 8, count, 2, platform);
			lib_A2DDE0(*data + 10, 0, 2, platform);
			lib_A2DDE0(*data + 12, flags, 2, platform);
			lib_A2DDE0(*data + 14, defaultY, 2, platform);

			PutColours(*data + SHAPE_HEADER_BYTES, palette, count, code, swizzled, platform);
			return bytes;
		}
	}
	return bytes;
}

#pragma code_seg(".text$00A218A0")
// Makes the palette chunk of a shape in the format of the platform: a shape header and the colours.
// *outData is 0 if there is no palette to write.
void lib_A218A0(ShapeInfo *info, int count, ARGB *palette, unsigned char **outData, int *outBytes, int noPalette,
	int platform)
{
	unsigned char *data = 0;
	int bytes = 0;

	bytes = MakePalette(info, count, palette, &data, noPalette, platform);
	*outBytes = bytes;
	*outData = data;
}
#pragma code_seg()



struct GINFO_00A22780 {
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

// The larger info that the shape reader makes.
struct ShapeInfo_00A22780 : GINFO_00A22780 {
	int paletteFlags;     // and the default x, in the low 12 bits
	int paletteDefaultY;
	char pad_0x2a78[0x210];
	int align;  // of the image data in the file, 0 for the default
};

// A chunk of a shape and its size in bytes.
struct ShapeChunk_00A22780 {
	unsigned char *data;
	int bytes;
};

// One shape: its image and the chunks attached to it.
struct ShapeEntry_00A22780 {
	unsigned char name[4];
	ShapeChunk_00A22780 image;
	unsigned char paletteName[4];
	ShapeChunk_00A22780 palette;
	ShapeChunk_00A22780 chunk_0x18;
	ShapeChunk_00A22780 chunk_0x20;
	ShapeChunk_00A22780 longName;
	ShapeChunk_00A22780 chunk_0x30;
	ShapeChunk_00A22780 chunk_0x38;
	ShapeChunk_00A22780 chunk_0x40;
	int flags;
	int compression;
	int loadedBytes;
	int align;  // mask, 0 to keep the current one
};

struct ShapeGroup_00A22780 {
	int count;
	ShapeEntry_00A22780 entries[1];
};

// True if the image has only greys.
int lib_A2DD10_00A22780(unsigned char *pixels, GINFO_00A22780 *info);
// True for the name of a mip level ("mm" and a digit).
bool lib_A2B9F0_00A22780(const char *name, int length);
// Size of the image as platform 5 or platform 6 stores it.
void lib_A2CDE0_00A22780(int *paddedWidth, int *paddedHeight, int width, int height, int bits);
void lib_A2CE50_00A22780(int *paddedWidth, int *paddedHeight, int width, int height, int bits);
// Bytes of an image.
int lib_A1D5D0_00A22780(int width, int height, int bits, int platform, int dxt);
// Writes the shape header and the image; returns the bytes used.
int lib_A20B40_00A22780(unsigned char *shape, GINFO_00A22780 *info, int bits, unsigned char *src, int stride, int unused, int platform,
	int greyBits, int greyAlphaBits);

// These make the chunks that go with an image. *data is 0 if there is nothing to write.
void lib_A22490_00A22780(GINFO_00A22780 *info, unsigned char **data, int *bytes, int platform);
void lib_A22110_00A22780(GINFO_00A22780 *info, unsigned char **data, int *bytes, int skip, int platform);
void lib_A22210_00A22780(GINFO_00A22780 *info, unsigned char **data, int *bytes, int skip, int platform);
void lib_A226E0_00A22780(GINFO_00A22780 *info, unsigned char **data, int *bytes, int skip);
void lib_A22640_00A22780(GINFO_00A22780 *info, unsigned char **data, int *bytes, int skip, int platform);
void lib_A22340_00A22780(GINFO_00A22780 *info, unsigned char **data, int *bytes, int skip, char code);

#define SIGNATURE_SHAPE    0x53485000  // 'SHP' and any character

// GINFO::subtype
#define SUBTYPE_NO_PALETTE  1
#define SUBTYPE_NO_IMAGE    2
#define SUBTYPE_NO_CHUNK_18 4
#define SUBTYPE_NO_CHUNK_20 8
#define SUBTYPE_NO_CHUNK_30 0x10
#define SUBTYPE_NO_CHUNK_38 0x20
#define SUBTYPE_NO_LONGNAME 0x8000
#define SUBTYPE_PREFER_CODE 0x400000

// GINFO::packed
#define PACKED_REFPACK 2
#define PACKED_DXT     3
#define PACKED_DCT     4
#define PACKED_DXT_ALT 5

#define READ_ID(p) ((((unsigned char *)(p))[0] << 24) | (((unsigned char *)(p))[1] << 16) | (((unsigned char *)(p))[2] << 8) | \
	((unsigned char *)(p))[3])
#define WRITE_ID(p, id) \
	(p)[0] = (unsigned char)((id) >> 24); \
	(p)[1] = (unsigned char)((id) >> 16); \
	(p)[2] = (unsigned char)((id) >> 8); \
	(p)[3] = (unsigned char)(id);

// Only one of the colour channels has more than n bits, the others have none.
#define ONE_CHANNEL(info, n) \
	(((info)->redbits > n && (info)->greenbits == 0 && (info)->bluebits == 0) || \
	((info)->redbits == 0 && (info)->greenbits > n && (info)->bluebits == 0) || \
	((info)->redbits == 0 && (info)->greenbits == 0 && (info)->bluebits > n))
#define IN_RANGE(x, low, high) ((x) > (low) && (x) <= (high))
#define ONE_CHANNEL_IN_RANGE(info, low, high) \
	((IN_RANGE((info)->redbits, low, high) && (info)->greenbits == 0 && (info)->bluebits == 0) || \
	((info)->redbits == 0 && IN_RANGE((info)->greenbits, low, high) && (info)->bluebits == 0) || \
	((info)->redbits == 0 && (info)->greenbits == 0 && IN_RANGE((info)->bluebits, low, high)))

// Copies up to four characters and fills up with spaces.
#define COPY_NAME(dst, src) \
	for (i = 0; i < 4 && (src)[i]; i++) \
		dst[i] = (src)[i]; \
	while (i < 4) \
		dst[i++] = ' ';

#pragma code_seg(".text$00A22780")
// Makes entry index of the group from an image. False if there is no memory for the image.
int lib_A22780_00A22780(ShapeGroup_00A22780 *group, GINFO_00A22780 *info, unsigned char *pixels, int stride, int index, int platform)
{
	unsigned char *palette = 0, *chunk40 = 0, *chunk18 = 0, *chunk30 = 0, *chunk20 = 0, *longName = 0, *chunk38 = 0;
	int bits = 0;
	int paletteBytes = 0, chunk40Bytes = 0, chunk18Bytes = 0, chunk30Bytes = 0, chunk20Bytes = 0, longNameBytes = 0,
		chunk38Bytes = 0;
	int greyAlphaBits = 0;
	int greyBits = 0;
	bool isGrey = false;
	int dxt;
	int ok;
	int bytes;
	int i;
	unsigned char *shape;
	char name[5];         // the fifth character is not used
	char paletteName[5];
	unsigned int id;

	// Bits per pixel that the platform offers for this image. An image with only one channel, or only alpha, is stored as grey.
	switch (platform) {
	case 1:
		bits = 4;
		if (info->originalbpp > 4)
			bits = 8;
		if (info->originalbpp > 8)
			bits = 16;
		if (info->originalbpp > 16)
			bits = 24;
		break;
	case 2:
		bits = 4;
		if (info->originalbpp > 4)
			bits = 8;
		if (info->originalbpp > 8)
			bits = 15;
		if (info->originalbpp > 15)
			bits = 16;
		if (info->originalbpp > 16)
			bits = 24;
		if (info->originalbpp > 24)
			bits = 32;
		if (info->alphabits > 4 && info->packed < PACKED_DXT && ONE_CHANNEL(info, 4)) {
			bits = 16;
			greyAlphaBits = 8;
			greyBits = 0;
			isGrey = true;
		} else if (info->alphabits > 4 && info->redbits == 0 && info->bluebits == 0 && info->greenbits == 0 && info->packed < PACKED_DXT) {
			greyBits = 8;
			bits = 8;
			greyAlphaBits = 0;
			isGrey = true;
		}
		break;
	case 3:
		bits = 8;
		break;
	case 4:
		bits = 1;
		if (info->originalbpp > 1)
			bits = 4;
		if (info->originalbpp > 4)
			bits = 8;
		if (info->originalbpp > 8)
			bits = 15;
		if (info->originalbpp > 15)
			bits = 16;
		if (info->originalbpp > 16)
			bits = 32;
		if (info->alphabits == 8 && info->redbits == 8 && info->greenbits == 0 && info->bluebits == 0)
			bits = 16;
		break;
	case 5:
		bits = 4;
		if (info->originalbpp > 4)
			bits = 8;
		if (info->originalbpp > 8)
			bits = 15;
		if (info->originalbpp > 15)
			bits = 16;
		if (info->originalbpp > 19)
			bits = 32;
		lib_A2DD10_00A22780(pixels, info);  // the result is not used
		if ((info->alphabits > 4 && info->packed < PACKED_DXT && ONE_CHANNEL(info, 4)) ||
			(info->alphabits > 4 && info->packed < PACKED_DXT && !(info->subtype & SUBTYPE_PREFER_CODE) && info->redbits == 0 &&
			info->greenbits == 0 && info->bluebits == 0 && IN_RANGE(info->bpp, 4, 8))) {
			greyBits = 0;
			if (info->bpp == 8) {
				greyAlphaBits = 9;
			} else {
				greyAlphaBits = 8;
				bits = 16;
				isGrey = true;
			}
		} else if ((IN_RANGE(info->alphabits, 2, 4) && info->packed < PACKED_DXT && ONE_CHANNEL_IN_RANGE(info, 2, 4)) ||
			(IN_RANGE(info->alphabits, 2, 4) && info->packed < PACKED_DXT && !(info->subtype & SUBTYPE_PREFER_CODE) && info->redbits == 0 &&
			info->greenbits == 0 && info->bluebits == 0 && IN_RANGE(info->bpp, 2, 4))) {
			greyAlphaBits = 4;
			bits = 8;
			greyBits = 0;
			isGrey = true;
		} else if ((info->subtype & SUBTYPE_PREFER_CODE) && info->alphabits == 8 && info->redbits == 0 && info->greenbits == 0 &&
			info->bluebits == 0 && info->packed < PACKED_DXT) {
			greyBits = 8;
			bits = 8;
			isGrey = true;
		} else if ((info->subtype & SUBTYPE_PREFER_CODE) && info->alphabits == 8 && info->redbits == 0 && info->greenbits == 0 &&
			info->bluebits == 0 && info->packed < PACKED_DXT) {
			// Never reached: 4 was probably meant for alphabits.
			greyBits = 4;
			bits = 4;
			isGrey = true;
		} else {
			greyBits = 0;
			greyAlphaBits = 0;
			isGrey = false;
		}
		break;
	case 6:
		bits = 4;
		if (info->originalbpp > 4)
			bits = 8;
		if (info->originalbpp > 8)
			bits = 15;
		if (info->originalbpp > 16)
			bits = 24;
		if (info->originalbpp > 24)
			bits = 32;
		if (bits == 15 && info->alphabits > 2)
			bits = 32;
		break;
	case 7:
		bits = 4;
		if (info->originalbpp > 4)
			bits = 8;
		if (info->originalbpp > 8)
			bits = 15;
		if (info->originalbpp > 15)
			bits = 16;
		if (info->originalbpp > 16)
			bits = 24;
		if (info->originalbpp > 24)
			bits = 32;
		break;
	case 8:
		bits = 8;
		if (info->originalbpp > 8)
			bits = 15;
		if (info->originalbpp > 15)
			bits = 16;
		if (info->originalbpp > 16)
			bits = 32;
		if (info->alphabits > 4 && info->packed < PACKED_DXT && ONE_CHANNEL(info, 4)) {
			bits = 16;
			greyAlphaBits = 8;
			greyBits = 0;
			isGrey = true;
		} else if (info->alphabits > 4 && info->redbits == 0 && info->bluebits == 0 && info->greenbits == 0 && info->packed < PACKED_DXT) {
			greyBits = 8;
			bits = 8;
			greyAlphaBits = 0;
			isGrey = true;
		}
		break;
	case 9:
		bits = 4;
		if (info->originalbpp > 4)
			bits = 8;
		if (info->originalbpp > 8)
			bits = 15;
		break;
	}
	if (platform != 3 && info->alphabits == 0 && info->redbits == 2 && info->greenbits == 8 && info->bluebits == 2)
		bits = 16;
	dxt = info->packed == PACKED_DXT || info->packed == PACKED_DXT_ALT ? 1 : 0;
	if (dxt && info->bpp > 8)
		bits = 16;

	ok = 1;
	if (info->subtype & SUBTYPE_NO_IMAGE) {
		shape = 0;
		bytes = 0;
	} else {
		if ((platform == 5 || platform == 6) && (info->subtype & SHAPE_SWIZZLED) && !dxt) {
			int width = info->width;
			int height = info->height;

			if (platform == 5)
				lib_A2CDE0_00A22780(&width, &height, info->width, info->height, bits);
			else if (platform == 6)
				lib_A2CE50_00A22780(&width, &height, info->width, info->height, bits);
			bytes = lib_A1D5D0_00A22780(height, width, bits, platform, dxt);
		} else if (platform == 6 && ((info->subtype & SHAPE_SWIZZLED) & !dxt)) {
			// Never reached: 1 & 0x2000 is 0.
			int width = info->width;
			int height = info->height;

			lib_A2CE50_00A22780(&width, &height, info->width, info->height, bits);
			bytes = lib_A1D5D0_00A22780(height, width, bits, platform, dxt);
		} else if ((platform == 8 || platform == 2) && info->alphabits == 0 && info->redbits == 4 && info->greenbits == 8 &&
			info->bluebits == 4) {
			bytes = lib_A1D5D0_00A22780(info->height, (info->width + 1) & ~1, bits, platform, dxt);
		} else {
			bytes = lib_A1D5D0_00A22780(info->width, info->height, bits, platform, dxt);
		}
		// Room for the encoders.
		if (info->packed == PACKED_DCT)
			bytes = bytes * 4 + 1024;
		else if (info->packed >= PACKED_REFPACK)
			bytes = (int)(bytes * 1.2f + 1024.0f);
		bytes = (bytes + SHAPE_HEADER_BYTES + 15) & ~15;
		shape = (unsigned char *)lib_90CD3D(bytes);
		if (shape) {
			memset(shape, 0, bytes);
			bytes = (lib_A20B40_00A22780(shape, info, bits, pixels, stride, info->subtype & SUBTYPE_NO_IMAGE, platform, greyBits, greyAlphaBits) +
				15) & ~15;
		} else {
			ok = 0;
		}
	}

	lib_A218A0((ShapeInfo *)info, info->numcolours, info->colourtbl, &palette, &paletteBytes,
		(info->subtype & SUBTYPE_NO_PALETTE) || isGrey ? 1 : 0, platform);
	lib_A22490_00A22780(info, &chunk40, &chunk40Bytes, platform);
	lib_A22110_00A22780(info, &chunk18, &chunk18Bytes, info->subtype & SUBTYPE_NO_CHUNK_18, platform);
	lib_A22210_00A22780(info, &chunk30, &chunk30Bytes, info->subtype & SUBTYPE_NO_CHUNK_30, platform);
	lib_A226E0_00A22780(info, &longName, &longNameBytes, info->subtype & SUBTYPE_NO_LONGNAME);
	lib_A22640_00A22780(info, &chunk20, &chunk20Bytes, info->subtype & SUBTYPE_NO_CHUNK_20, platform);
	if (shape && platform == 1)
		lib_A22340_00A22780(info, &chunk38, &chunk38Bytes, info->subtype & SUBTYPE_NO_CHUNK_38, shape[0]);

	if (info->framename[0] == 0) {
		// No name: the number of the entry.
		name[0] = (char)(index / 1000 % 10 + '0');
		name[1] = (char)(index / 100 % 10 + '0');
		name[2] = (char)(index / 10 % 10 + '0');
		name[3] = (char)(index % 10 + '0');
	} else if (!lib_A2B9F0_00A22780(info->framename, 0)) {
		COPY_NAME(name, info->framename)
	} else {
		// The name of a mip level starts at "mm" and a digit.
		char *mipName = info->framename;
		int last = strlen(info->framename) - 3;

		for (i = 0; i < last; i++) {
			if (mipName[0] == 'm' && mipName[1] == 'm' && mipName[2] >= '0' && mipName[2] <= '9')
				break;
			mipName++;
		}
		for (i = 0; i < 4 && *mipName; i++)
			name[i] = *mipName++;
		while (i < 4)
			name[i++] = ' ';
	}
	paletteName[0] = '!';
	for (i = 1; i < 4; i++)
		paletteName[i] = name[i];
	// Characters 5 to 8 of the frame name are the name of the palette.
	for (i = 0; i < 4 && info->framename[i]; i++)
		;
	if (info->framename[i]) {
		COPY_NAME(paletteName, info->framename + 4)
	}

	// Through an integer, like the names that the reader handles.
	id = READ_ID(name);
	WRITE_ID(group->entries[index].name, id);
	id = READ_ID(paletteName);
	WRITE_ID(group->entries[index].paletteName, id);
	group->entries[index].image.data = shape;
	group->entries[index].image.bytes = bytes;
	group->entries[index].palette.data = palette;
	group->entries[index].palette.bytes = paletteBytes;
	group->entries[index].chunk_0x40.data = chunk40;
	group->entries[index].chunk_0x40.bytes = chunk40Bytes;
	group->entries[index].chunk_0x18.data = chunk18;
	group->entries[index].chunk_0x18.bytes = chunk18Bytes;
	group->entries[index].chunk_0x30.data = chunk30;
	group->entries[index].chunk_0x30.bytes = chunk30Bytes;
	group->entries[index].longName.data = longName;
	group->entries[index].longName.bytes = longNameBytes;
	group->entries[index].chunk_0x20.data = chunk20;
	group->entries[index].chunk_0x20.bytes = chunk20Bytes;
	group->entries[index].chunk_0x38.data = chunk38;
	group->entries[index].chunk_0x38.bytes = chunk38Bytes;
	group->entries[index].flags = info->subtype;
	if ((info->signature & 0xffffff00) == SIGNATURE_SHAPE && info->size == sizeof(ShapeInfo_00A22780) && ((ShapeInfo_00A22780 *)info)->align)
		group->entries[index].align = ((ShapeInfo_00A22780 *)info)->align - 1;
	else
		group->entries[index].align = 0;
	return ok;
}
#pragma code_seg()

// Weights of blue, green and red for the brightness of a colour. Nothing in the program uses them. The original has them at 00BBD91C,
// right behind the last jump table of 00A22780; the compiler puts a constant with external linkage there. Our name.
extern const float gLumaWeights[3] = { 0.09790586f, 0.50412965f, 0.25678843f };
// The structure (one inlined helper that returns the size) follows a note of noratheexplora on the draft of alfrothull.
// submitted: alfrothull; model claude-opus-5-6
// submitted: 68656c6c; model claude-opus-5-6
// improves: 00A218A0
