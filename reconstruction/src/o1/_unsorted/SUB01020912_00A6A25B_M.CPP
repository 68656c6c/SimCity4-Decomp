// flags: o1
#include <stddef.h>
extern "C" {
extern short g_stereoWindowUp[16][17][16];    // 0x00BB65A8  [first sample][row]
extern short g_stereoWindowDown[16][15][16];  // 0x00BB47A8
extern const short g_windowDown[16][32];      // 0x00AFF920  each row twice, so that any 16 values in turn are there
extern const short g_windowUp[17][32];        // 0x00AFFD20
}
void __cdecl SynthesisMatrix(short *high, short *low, const short *bands);  // 0x00407000
class MpegDecoder {
public:
    virtual ~MpegDecoder();
    void SynthMmx(short *out, const short *bands);

    short buffer[2][2][18][16];        // +0x4     [channel][half][row][time]
    char pad_0x904[0x4a0c - 0x904];
    unsigned char bufferPos;           // +0x4a0c  newest column of the buffer
    char pad_0x4a0d[0x4a40 - 0x4a0d];
    int channels;                      // +0x4a40
};
typedef char at_pos[offsetof(MpegDecoder, bufferPos) == 0x4a0c ? 1 : -1];
typedef char at_channels[offsetof(MpegDecoder, channels) == 0x4a40 ? 1 : -1];

// The synthesis window: 32 output samples of one channel from the 17 rows of 16 buffered samples.
//   samples 0 to 15   rows 0 to 15 with the rising half of the window
//   sample 16         row 16, only the even products, each cut to its upper 16 bits
//   samples 17 to 31  rows 15 to 1 with the falling half
// Each is a sum of 16 products with 13 fraction bits, saturated. window: 1 to 15, always odd; the newest
// sample is in this column, and the window is rotated to it.
//   FilterStereo: every second short of dst; tables with the 16 rotations of the window ready
//   FilterMono:   every short of dst; tables with each row twice
// The layout of the window tables and the steps resemble the MMX synthesis of mpg123 (synth_mmx.S, LGPL 2.1);
// the assembly differs.
#ifdef SC4_SUPPORTS_MMX
// The original is inline assembly: the steps of two rows are interleaved by hand. A row uses either the even registers
// (mm0, mm2, mm4, mm6) or the odd ones. ebx: window values, ecx: samples, edx: output. It has no emms: the caller
// (00A69E86) runs one after its loop of 18 calls (00A6A23D).
#pragma warning(push)
#pragma warning(disable: 4799)  // no emms

// Ends one row (a0 to a6: its products) and begins the next (b0 to b6) at window and samples. RISING and FALLING name the
// registers of the last addition: the upper half of the sum is shifted in one and the total is in the other.
#define SC4_FILTER_STEP(a0, a2, a4, a6, b0, b2, b4, b6, upper, total, multiply, window, samples) \
	__asm paddd a0, a2 \
	__asm movq b0, qword ptr [ebx + window] \
	__asm paddd a0, a4 \
	__asm movq b2, qword ptr [ebx + window + 8] \
	__asm paddd a0, a6 \
	__asm movq b4, qword ptr [ebx + window + 16] \
	__asm movq a2, a0 \
	__asm movq b6, qword ptr [ebx + window + 24] \
	__asm psrlq upper, 32 \
	__asm multiply b0, qword ptr [ecx + samples] \
	__asm paddd total, upper \
	__asm multiply b2, qword ptr [ecx + samples + 8] \
	__asm psrad total, 13 \
	__asm multiply b4, qword ptr [ecx + samples + 16] \
	__asm packssdw total, total \
	__asm multiply b6, qword ptr [ecx + samples + 24]
#define SC4_FILTER_STORE(total, output) \
	__asm movd eax, total \
	__asm mov word ptr [edx + output], ax
// The next row in the odd or in the even registers, and the output of the row before it.
#define SC4_FILTER_RISING_ODD(window, samples, output) \
	SC4_FILTER_STEP(mm0, mm2, mm4, mm6, mm1, mm3, mm5, mm7, mm0, mm2, pmaddwd, window, samples) SC4_FILTER_STORE(mm2, output)
#define SC4_FILTER_RISING_EVEN(window, samples, output) \
	SC4_FILTER_STEP(mm1, mm3, mm5, mm7, mm0, mm2, mm4, mm6, mm1, mm3, pmaddwd, window, samples) SC4_FILTER_STORE(mm3, output)
#define SC4_FILTER_FALLING_ODD(window, samples, output) \
	SC4_FILTER_STEP(mm0, mm2, mm4, mm6, mm1, mm3, mm5, mm7, mm2, mm0, pmaddwd, window, samples) SC4_FILTER_STORE(mm0, output)
#define SC4_FILTER_FALLING_EVEN(window, samples, output) \
	SC4_FILTER_STEP(mm1, mm3, mm5, mm7, mm0, mm2, mm4, mm6, mm3, mm1, pmaddwd, window, samples) SC4_FILTER_STORE(mm1, output)
// Rows 0 to 15, the last one not yet ended. windowStride: bytes from row to row of the table, outStride: between two outputs.
#define SC4_FILTER_RISING_ROWS(windowStride, outStride) \
	/* row 0 */ \
	__asm movq mm0, qword ptr [ecx] \
	__asm pmaddwd mm0, qword ptr [ebx] \
	__asm movq mm2, qword ptr [ebx + 8] \
	__asm pmaddwd mm2, qword ptr [ecx + 8] \
	__asm movq mm4, qword ptr [ebx + 16] \
	__asm pmaddwd mm4, qword ptr [ecx + 16] \
	__asm movq mm6, qword ptr [ebx + 24] \
	__asm pmaddwd mm6, qword ptr [ecx + 24] \
	SC4_FILTER_RISING_ODD(1*windowStride, 1*32, 0*outStride) \
	SC4_FILTER_RISING_EVEN(2*windowStride, 2*32, 1*outStride) \
	SC4_FILTER_RISING_ODD(3*windowStride, 3*32, 2*outStride) \
	SC4_FILTER_RISING_EVEN(4*windowStride, 4*32, 3*outStride) \
	SC4_FILTER_RISING_ODD(5*windowStride, 5*32, 4*outStride) \
	SC4_FILTER_RISING_EVEN(6*windowStride, 6*32, 5*outStride) \
	SC4_FILTER_RISING_ODD(7*windowStride, 7*32, 6*outStride) \
	SC4_FILTER_RISING_EVEN(8*windowStride, 8*32, 7*outStride) \
	SC4_FILTER_RISING_ODD(9*windowStride, 9*32, 8*outStride) \
	SC4_FILTER_RISING_EVEN(10*windowStride, 10*32, 9*outStride) \
	SC4_FILTER_RISING_ODD(11*windowStride, 11*32, 10*outStride) \
	SC4_FILTER_RISING_EVEN(12*windowStride, 12*32, 11*outStride) \
	SC4_FILTER_RISING_ODD(13*windowStride, 13*32, 12*outStride) \
	SC4_FILTER_RISING_EVEN(14*windowStride, 14*32, 13*outStride) \
	SC4_FILTER_RISING_ODD(15*windowStride, 15*32, 14*outStride)
// Row 16, not yet ended. scaleWindow makes the offset of the falling half out of window (ebx).
#define SC4_FILTER_MIDDLE_ROW(windowStride, outStride, scaleWindow) \
	/* row 16: the upper halves of the products, moved up again (the odd ones fall out) */ \
	SC4_FILTER_STEP(mm1, mm3, mm5, mm7, mm0, mm2, mm4, mm6, mm1, mm3, pmulhw, 16*windowStride, 16*32) \
	__asm pslld mm0, 16 \
	__asm pslld mm2, 16 \
	__asm mov ebx, window \
	__asm pslld mm4, 16 \
	scaleWindow \
	__asm pslld mm6, 16 \
	SC4_FILTER_STORE(mm3, 15*outStride)
// Rows 15 to 1 with the falling half at ebx.
#define SC4_FILTER_FALLING_ROWS(windowStride, outStride) \
	/* row 15 */ \
	__asm movq mm1, qword ptr [ebx] \
	__asm paddd mm0, mm2 \
	__asm movq mm3, qword ptr [ebx + 8] \
	__asm paddd mm0, mm4 \
	__asm movq mm5, qword ptr [ebx + 16] \
	__asm paddd mm0, mm6 \
	__asm movq mm7, qword ptr [ebx + 24] \
	__asm movq mm2, mm0 \
	__asm pmaddwd mm1, qword ptr [ecx + 15*32] \
	__asm psrlq mm2, 32 \
	__asm pmaddwd mm3, qword ptr [ecx + 15*32 + 8] \
	__asm paddd mm0, mm2 \
	__asm pmaddwd mm5, qword ptr [ecx + 15*32 + 16] \
	__asm psrad mm0, 13 \
	__asm pmaddwd mm7, qword ptr [ecx + 15*32 + 24] \
	__asm packssdw mm0, mm0 \
	SC4_FILTER_STORE(mm0, 16*outStride) \
	SC4_FILTER_FALLING_EVEN(1*windowStride, 14*32, 17*outStride) \
	SC4_FILTER_FALLING_ODD(2*windowStride, 13*32, 18*outStride) \
	SC4_FILTER_FALLING_EVEN(3*windowStride, 12*32, 19*outStride) \
	SC4_FILTER_FALLING_ODD(4*windowStride, 11*32, 20*outStride) \
	SC4_FILTER_FALLING_EVEN(5*windowStride, 10*32, 21*outStride) \
	SC4_FILTER_FALLING_ODD(6*windowStride, 9*32, 22*outStride) \
	SC4_FILTER_FALLING_EVEN(7*windowStride, 8*32, 23*outStride) \
	SC4_FILTER_FALLING_ODD(8*windowStride, 7*32, 24*outStride) \
	SC4_FILTER_FALLING_EVEN(9*windowStride, 6*32, 25*outStride) \
	SC4_FILTER_FALLING_ODD(10*windowStride, 5*32, 26*outStride) \
	SC4_FILTER_FALLING_EVEN(11*windowStride, 4*32, 27*outStride) \
	SC4_FILTER_FALLING_ODD(12*windowStride, 3*32, 28*outStride) \
	SC4_FILTER_FALLING_EVEN(13*windowStride, 2*32, 29*outStride) \
	/* row 1, and the end of it */ \
	SC4_FILTER_STEP(mm0, mm2, mm4, mm6, mm1, mm3, mm5, mm7, mm2, mm0, pmaddwd, 14*windowStride, 32) \
	__asm movd eax, mm0 \
	__asm paddd mm1, mm3 \
	__asm mov word ptr [edx + 30*outStride], ax \
	__asm paddd mm1, mm5 \
	__asm paddd mm1, mm7 \
	__asm movq mm3, mm1 \
	__asm psrlq mm3, 32 \
	__asm paddd mm1, mm3 \
	__asm psrad mm1, 13 \
	__asm packssdw mm1, mm1 \
	SC4_FILTER_STORE(mm1, 31*outStride)
#define SC4_FILTER_SCALE_STEREO __asm imul ebx, ebx, 15*32
#define SC4_FILTER_SCALE_MONO   __asm neg ebx

__forceinline void FilterStereo(short *dst, const short *samples, int window)
{
    __asm {
        mov eax, window
        lea ebx, g_stereoWindowUp
        imul eax, eax, 17*32
        mov ecx, samples
        add ebx, eax
        mov edx, dst
        SC4_FILTER_RISING_ROWS(32, 4)
        SC4_FILTER_MIDDLE_ROW(32, 4, SC4_FILTER_SCALE_STEREO)
        lea ebx, g_stereoWindowDown[ebx]
        SC4_FILTER_FALLING_ROWS(32, 4)
    }
}
__forceinline void FilterMono(short *dst, const short *samples, int window)
{
    __asm {
        mov eax, window
        lea ebx, g_windowUp + 32
        add eax, eax
        mov ecx, samples
        sub ebx, eax
        mov edx, dst
        SC4_FILTER_RISING_ROWS(64, 2)
        SC4_FILTER_MIDDLE_ROW(64, 2, SC4_FILTER_SCALE_MONO)
        lea ebx, g_windowDown[ebx*2 + 32]
        SC4_FILTER_FALLING_ROWS(64, 2)
    }
}
#pragma warning(pop)
#else
__forceinline short Saturate(int value)
{
    return (short)(value > 32767 ? 32767 : value < -32768 ? -32768 : value);
}
// (Unsigned sums: pmaddwd and paddd wrap around.)
__forceinline short WindowSum(const short *window, const short *samples)
{
    unsigned sum = 0;
    for (int i = 0; i < 16; i++)
        sum += (unsigned)(window[i] * samples[i]);
    return Saturate((int)sum >> 13);
}
__forceinline short MiddleSum(const short *window, const short *samples)
{
    unsigned sum = 0;
    for (int i = 0; i < 16; i += 2)
        sum += (unsigned)(window[i] * samples[i]) & 0xffff0000u;
    return Saturate((int)sum >> 13);
}
// Rows of the two tables: windowStride shorts apart; outputs: outStride shorts apart.
inline void WindowFilter(short *dst, int outStride, const short *samples, const short *up, const short *down, int windowStride)
{
    int row;
    for (row = 0; row < 16; row++)
        dst[row * outStride] = WindowSum(up + row * windowStride, samples + row * 16);
    dst[16 * outStride] = MiddleSum(up + 16 * windowStride, samples + 16 * 16);
    for (row = 15; row > 0; row--)
        dst[(32 - row) * outStride] = WindowSum(down + (15 - row) * windowStride, samples + row * 16);
}
__forceinline void FilterStereo(short *dst, const short *samples, int window)
{
    WindowFilter(dst, 2, samples, g_stereoWindowUp[window][0], g_stereoWindowDown[window][0], 16);
}
__forceinline void FilterMono(short *dst, const short *samples, int window)
{
    WindowFilter(dst, 1, samples, g_windowUp[0] + 16 - window, g_windowDown[0] + 16 - window, 32);
}
#endif

#pragma code_seg(".text$00A6A25B")
// One step of the synthesis filter in 16-bit fixed point: 32 subband values per channel give 32 output samples per
// channel. out may be 0: then only the buffer moves on.
void MpegDecoder::SynthMmx(short *out, const short *bands)
{
    bufferPos = (bufferPos - 1) & 15;
    int odd = bufferPos & 1;
    int even = odd ^ 1;
    int window = bufferPos + even;
    for (int ch = 0; ch < channels; ch++) {
        short (*half)[18][16] = buffer[ch];
        short *samples = &half[even][0][0];
        SynthesisMatrix(&half[odd][0][(bufferPos + odd) & 15], samples + window, bands + ch * 32);
        if (out) {
            short *dst = out + ch;
            if (channels == 2) {
                FilterStereo(dst, samples, window);
            } else {
                FilterMono(dst, samples, window);
            }
        }
    }
}
#pragma code_seg()
