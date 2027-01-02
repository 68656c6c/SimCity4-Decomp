// flags: icl
// codegen-only: seven always-true tests, marked below; icl removes them. They are inferred from stack slots alone, the binary has no test there.
// Inferred from jump targets and one store: the body is an inline function (ReadInfo_00A09D80) and its last test returns 0 by itself.
// Inferred from stack slots: the inline YOriginR_00A09D80 and the int type of imagetype.
// Gimex cmn\tgaread.cpp: builds the frame info of a TGA from its file header and colour map.
#include <string.h>
struct ARGB_00A09D80 { unsigned char b, g, r, a; };
struct GINFO_00A09D80 {
	int signature, size, version, framenum, width, height, bpp, originalbpp, startcolour, numcolours;
	ARGB_00A09D80 colourtbl[256];
	int subtype, packed, quality, framesize, alphabits, redbits, greenbits, bluebits;
	int centerx, centery, defaultx, defaulty, numhotspots;
	char framename[512];
	char comment[1024];
	int hotspottbl[1024][2];
	float dpi, fps;
	int reserved[3];
};
struct GINSTANCE_00A09D80 { int signature, size, frames, framenum; void *gstream; void *gref; };

#define GMAKEID_00A09D80(a, b, c, d) (((int)(a) << 24) | ((int)(b) << 16) | ((int)(c) << 8) | (int)(d))
enum { GIMEX_VERSION = 345 };

#pragma pack(push, 1)
struct TGAHEADER_00A09D80 {
	unsigned char idlength, cmaptype, imagetype;
	unsigned short cmapstart, cmaplength;
	unsigned char cmapdepth;
	short xorigin, yorigin;
	unsigned short width, height;
	unsigned char bpp, descriptor;
};
#pragma pack(pop)

#define SC4_ASSERT_00A09D80(name, c) typedef char sc4_assert_##name[(c) ? 1 : -1]
SC4_ASSERT_00A09D80(header, sizeof(TGAHEADER_00A09D80) == 0x12);
SC4_ASSERT_00A09D80(info, sizeof(GINFO_00A09D80) == 0x2a70);

// TGAHEADER_00A09D80::imagetype: the low three bits, and the run-length flag
enum { TGA_MAPPED = 1, TGA_GREY = 3, TGA_TYPEMASK = 7, TGA_RLE = 8 };
// TGAHEADER_00A09D80::descriptor
enum { TGA_ALPHAMASK = 0x0f, TGA_RIGHTTOLEFT = 0x10, TGA_TOPDOWN = 0x20 };

extern "C" {
void *__stdcall Gimex_Alloc_90CD3D_00A09D80(int size);
bool __stdcall Gimex_Free_90CD4A_00A09D80(void *block);
int __stdcall Gimex_Read_90CD65_00A09D80(void *stream, void *dst, int size);
bool __stdcall Gimex_Seek_90CDB3_00A09D80(void *stream, __int64 offset);
__int64 __stdcall Gimex_Length_90CDCC_00A09D80(void *stream);
}
// The bits of alpha that the header promises, 0 to 8.
__forceinline int AlphaBits_00A09D80(const TGAHEADER_00A09D80 &header, int bpp, unsigned char cmapdepth, unsigned char descriptor)
{
	int alphabits = bpp - 24;
	if (bpp == 15 || bpp == 16 || (bpp == 8 && header.cmaptype && (cmapdepth == 15 || cmapdepth == 16))) {
		if ((descriptor & TGA_ALPHAMASK) == 1)
			alphabits = 1;
		else
			alphabits = 0;
	}
	if (alphabits <= 0)
		alphabits = 0;
	else if (alphabits > 8)
		{
		if (alphabits > 0) // codegen-only: always true, alphabits > 8 here
			alphabits = 8;
		}
	return alphabits;
}
__forceinline int YOriginR_00A09D80(int y, unsigned char descriptor)
{
	if (!(descriptor & TGA_TOPDOWN))
		y = -y;
	return y;
}
__forceinline GINFO_00A09D80 *ReadInfo_00A09D80(GINSTANCE_00A09D80 *instance)
{
	GINFO_00A09D80 *info;
	int i;
	TGAHEADER_00A09D80 header;
	int framesize;
	int ok;
	int width;
	int height;
	int bpp;
	int imagetype;
	int packed;
	int cmapstart;
	int cmaplength;
	unsigned char cmapdepth;
	int idlength;
	unsigned char descriptor;
	int xorigin;
	int yorigin;
	int alphabits;
	int numcolours;
	unsigned char palette[256 * 4];
	unsigned int colour;
	int yes = 1; // codegen-only: a constant, never changed
	info = 0;
	Gimex_Seek_90CDB3_00A09D80(instance->gstream, 0);
	framesize = static_cast<int>(Gimex_Length_90CDCC_00A09D80(instance->gstream));
	if (yes) { // codegen-only: always true, the constant
		ok = Gimex_Read_90CD65_00A09D80(instance->gstream, &header, sizeof(header));
		if (ok) {
			width = header.width;
			height = header.height;
			bpp = header.bpp;
			imagetype = header.imagetype;
			if (ok) { // codegen-only: always true, inside if (ok) and ok is not changed before this test
				if (imagetype & TGA_RLE)
					packed = 1;
				else
					packed = 0;
				cmapstart = header.cmapstart;
				cmaplength = header.cmaplength;
				cmapdepth = header.cmapdepth;
				idlength = header.idlength;
				descriptor = header.descriptor;
				xorigin = header.xorigin;
				yorigin = header.yorigin;
			}
		}
	}
	if (ok) {
		yorigin = YOriginR_00A09D80(yorigin, descriptor);
		if (ok) { // codegen-only: always true, inside if (ok) and ok is not changed before this test
			if (descriptor & TGA_RIGHTTOLEFT)
				xorigin = -xorigin;
			alphabits = AlphaBits_00A09D80(header, bpp, cmapdepth, descriptor);
			ok = Gimex_Seek_90CDB3_00A09D80(instance->gstream, sizeof(header) + idlength);
			numcolours = 0;
			imagetype &= TGA_TYPEMASK;
			if (imagetype == TGA_MAPPED) {
				if (imagetype == TGA_MAPPED) { // codegen-only: always true, the test repeated
					numcolours = cmaplength;
				}
			}
			else if (imagetype == TGA_GREY)
				numcolours = 256;
			info = static_cast<GINFO_00A09D80 *>(Gimex_Alloc_90CD3D_00A09D80(sizeof(GINFO_00A09D80)));
			if (info) {
				memset(info, 0, sizeof(GINFO_00A09D80));
				info->signature = GMAKEID_00A09D80('.', 'T', 'G', 'A');
				info->size = sizeof(GINFO_00A09D80);
				info->version = GIMEX_VERSION;
				info->framenum = 0;
				info->width = width;
				info->height = height;
				info->framesize = framesize;
				info->subtype = 0;
				info->packed = packed;
				info->quality = 100;
				info->centerx = 0;
				info->centery = 0;
				info->defaultx = xorigin;
				info->defaulty = yorigin;
				info->numhotspots = 0;
				info->framename[0] = 0;
				if (bpp >= 15) {
					if (bpp == 16) {
						bpp = 15;
					}
					info->bpp = 32;
					info->originalbpp = bpp;
					info->numcolours = 0;
					if (bpp <= 16) {
						info->redbits = info->greenbits = info->bluebits = 5;
					}
					else {
						info->redbits = info->greenbits = info->bluebits = 8;
					}
					if (bpp < 32) {
						info->alphabits = 0;
					}
					else {
						info->alphabits = alphabits;
					}
				}
				else {
					if (bpp == 0) {
						bpp = 8;
					}
					numcolours = numcolours ? numcolours : 1 << bpp;
					numcolours = numcolours > 256 ? 256 : numcolours;
					info->bpp = 8;
					info->originalbpp = bpp;
					info->numcolours = numcolours;
					info->startcolour = cmapstart;
					if (header.cmaptype) {
						if (bpp < 15) { // codegen-only: always true, else arm of bpp >= 15 (0 became 8)
							switch (cmapdepth) {
								case 32:
									info->redbits = info->greenbits = info->bluebits = 8;
									info->alphabits = 8;
									ok = Gimex_Read_90CD65_00A09D80(instance->gstream, palette, numcolours * 4);
									if (bpp < 15) { // codegen-only: always true, else arm of bpp >= 15 (0 became 8)
										for (i = 0; i < cmaplength; i++) {
											info->colourtbl[cmapstart + i].a = palette[i * 4 + 3];
											info->colourtbl[cmapstart + i].r = palette[i * 4 + 2];
											info->colourtbl[cmapstart + i].g = palette[i * 4 + 1];
											info->colourtbl[cmapstart + i].b = palette[i * 4];
										}
									}
									break;
								case 24:
									info->redbits = info->greenbits = info->bluebits = 8;
									info->alphabits = 0;
									ok = Gimex_Read_90CD65_00A09D80(instance->gstream, palette, numcolours * 3);
									for (i = 0; i < cmaplength; i++) {
										info->colourtbl[cmapstart + i].a = 255;
										info->colourtbl[cmapstart + i].r = palette[i * 3 + 2];
										info->colourtbl[cmapstart + i].g = palette[i * 3 + 1];
										info->colourtbl[cmapstart + i].b = palette[i * 3];
									}
									break;
								case 15:
								case 16:
									info->redbits = info->greenbits = info->bluebits = 5;
									info->alphabits = 0;
									ok = Gimex_Read_90CD65_00A09D80(instance->gstream, palette, numcolours * 2);
									for (i = 0; i < cmaplength; i++) {
										colour = reinterpret_cast<unsigned short *>(palette)[i];
										if (alphabits) {
											info->colourtbl[cmapstart + i].a = ((colour >> 15) & 1) * 255;
										}
										else {
											info->colourtbl[cmapstart + i].a = 255;
										}
										info->colourtbl[cmapstart + i].r = ((colour >> 10) & 31) * 255 / 31;
										info->colourtbl[cmapstart + i].g = ((colour >> 5) & 31) * 255 / 31;
										info->colourtbl[cmapstart + i].b = (colour & 31) * 255 / 31;
									}
									break;
								default:
									info->redbits = info->greenbits = info->bluebits = 8;
									info->alphabits = alphabits;
									break;
							}
						}
					}
					else {
						info->redbits = info->greenbits = info->bluebits = 8;
						info->alphabits = 0;
						for (i = 0; i < 256; i++) {
							info->colourtbl[i].a = 255;
							info->colourtbl[i].r = i;
							info->colourtbl[i].g = i;
							info->colourtbl[i].b = i;
						}
					}
				}
			}
		}
	}
	if (info && !ok) {
		Gimex_Free_90CD4A_00A09D80(info);
		return 0;
	}
	return info;
}
#pragma code_seg(".text$00A09D80")
// Returns a new description of a TGA file with its palette, or 0.
GINFO_00A09D80 *__stdcall TGA_info_00A09D80(GINSTANCE_00A09D80 *instance, int framenum)
{
	return ReadInfo_00A09D80(instance);
}
#pragma code_seg()
