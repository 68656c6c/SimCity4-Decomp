// flags: icl
// Origin: Gimex, the EA image library that is linked into the game.
// Gimex JP2 driver: write one image by saving it as a temporary BMP and running the external jp2enc on it.
// In this program 90CE9E always returns 0, so nothing is ever written.
#include <stdio.h>
#include <stdlib.h>
typedef struct { unsigned char b, g, r, a; } ARGB;
typedef struct {
	int signature, size, version, framenum, width, height, bpp, originalbpp, startcolour, numcolours;
	ARGB colourtbl[256];
	int subtype, packed, quality, framesize, alphabits, redbits, greenbits, bluebits;
	int centerx, centery, defaultx, defaulty, numhotspots;
	char framename[512];
	char comment[1024];
	int hotspottbl[1024][2];
	float dpi, fps;
	int reserved[3];
} GINFO;
typedef struct { int signature, size, frames, framenum; void *gstream; void *gref; } GINSTANCE;
extern "C" {
void *__stdcall Gimex_Alloc_90CD3D_00A05810(int bytes);
bool __stdcall Gimex_Free_90CD4A_00A05810(void *block);
void __stdcall Gimex_Close_90CD59_00A05810(void *stream);
int __stdcall Gimex_Read_90CD65_00A05810(void *stream, void *dst, int bytes);
int __stdcall Gimex_Write_90CD8C_00A05810(void *stream, const void *src, int bytes);
__int64 __stdcall Gimex_Length_90CDCC_00A05810(void *stream);  // size of the stream
void *__stdcall Gimex_Open_90CE9E_00A05810(const char *name);
int __stdcall BMP_wopen_A0DD00_00A05810(GINSTANCE **instance, void *stream, const char *name, int flag);
int __stdcall BMP_write_A0B740_00A05810(GINSTANCE *instance, const GINFO *info, const unsigned char *image, int rowbytes);
int __stdcall BMP_wclose_A05AA0_00A05810(GINSTANCE *instance);
}
extern char *g_jp2enc_B1AF98_00A05810;

extern FILE g_stderr_B18EB8_00A05810;
#pragma code_seg(".text$00A05810")
int __stdcall JP2_write_A05810_00A05810(GINSTANCE *instance, const GINFO *info, const unsigned char *image, int rowbytes)
{
	int ok = 0;
	const char *base = (const char *)instance->gref;
	if (info->bpp > 8) {
		char text[512];
		GINSTANCE *bmp;
		GINFO bmpinfo;
		sprintf(text, "%s.bmp", base);
		void *bmpstream = Gimex_Open_90CE9E_00A05810(text);
		if (bmpstream) {
			ok = BMP_wopen_A0DD00_00A05810(&bmp, bmpstream, text, 0);
			if (ok) {
				bmpinfo = *info;
				bmpinfo.packed = 0;
				bmpinfo.quality = 0;
				bmpinfo.subtype = 0;
				bmpinfo.originalbpp = 24;
				bmpinfo.alphabits = 0;
				bmpinfo.redbits = 8;
				bmpinfo.greenbits = 8;
				bmpinfo.bluebits = 8;
				ok = BMP_write_A0B740_00A05810(bmp, &bmpinfo, image, rowbytes);
				BMP_wclose_A05AA0_00A05810(bmp);
			}
			Gimex_Close_90CD59_00A05810(bmpstream);
			if (ok) {
				sprintf(text, "%s.err", base);
				if (_fileno(&g_stderr_B18EB8_00A05810))
					freopen(text, "w", &g_stderr_B18EB8_00A05810);
				sprintf(text, "%s --input %s.bmp --output %s.jp2 --ratio %d --input-format bmp >%s.lst",
					g_jp2enc_B1AF98_00A05810, base, base, 101 - info->quality, base);
				system(text);
				if (_fileno(&g_stderr_B18EB8_00A05810))
					freopen("con:", "w", &g_stderr_B18EB8_00A05810);
				sprintf(text, "%s.jp2", base);
				void *jp2stream = Gimex_Open_90CE9E_00A05810(text);
				if (jp2stream) {
					int bytes = Gimex_Length_90CDCC_00A05810(jp2stream);
					if (bytes) {
						void *data = Gimex_Alloc_90CD3D_00A05810(bytes);
						if (data) {
							ok = Gimex_Read_90CD65_00A05810(jp2stream, data, bytes);
							if (ok)
								ok = Gimex_Write_90CD8C_00A05810(instance->gstream, data, bytes);
							Gimex_Free_90CD4A_00A05810(data);
						}
					}
					Gimex_Close_90CD59_00A05810(jp2stream);
				}
			}
		}
		sprintf(text, "%s.err", base);
		remove(text);
		sprintf(text, "%s.lst", base);
		remove(text);
		sprintf(text, "%s.bmp", base);
		remove(text);
		sprintf(text, "%s.jp2", base);
		remove(text);
	}
	return ok;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
