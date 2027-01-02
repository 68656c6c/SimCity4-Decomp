// flags: icl
// gen2: Gimex GIF handler remainder (giflib DGifDecompressLine etc).
#include <string.h>
typedef struct GifFile {
	int SWidth, SHeight, SColorRes, SBpp, SBg; int ImgLeft, ImgTop, ImgW, ImgH, ImgInterlace, ImgBpp; int Trans, i12, i13, i14;
	void *ColorMap; void *ImgColorMap; int i17; void *Private;
} GifFile;
extern "C" {
int gen2_A07420(GifFile *f, unsigned char *line, int len);
int gen2_A07BE0(GifFile *f, unsigned char *buf, int stride);
}
#pragma code_seg(".text$00A07BE0")
int gen2_A07BE0(GifFile *f, unsigned char *buf, int stride)
{
	int step = 8;
	int y = f->ImgTop;
	int x = f->ImgLeft;
	if (x < 0) x = 0;
	if (y < 0) y = 0;
	if (y + f->ImgH > f->SHeight) y = f->SHeight - f->ImgH;
	if (x + f->ImgW > f->SWidth) x = f->SWidth - f->ImgW;
	if (y < 0 || x < 0) return 0;
	for (int i = 0; i < f->ImgH; i++) {
		if (gen2_A07420(f, buf + x + y * stride, f->ImgW) == 0) return 0;
		if (f->ImgInterlace != 0) {
			y += step;
			if (y >= f->ImgH) {
				if ((y & (step - 1)) != 0) step >>= 1;
				y = step >> 1;
			}
		} else
			y++;
	}
	return 1;
}
#pragma code_seg()
