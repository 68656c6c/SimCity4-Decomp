// flags: game
// Written from the binary only. The original is most likely assembly (ecx and edx saved, no aligned frame for the __m64 locals).
#include <mmintrin.h>
extern const __m64 oddRows[16][4];    // 0x00BBC000: 16 rows of 16 shorts
extern const __m64 evenRows[16][4];   // 0x00BBC200

// The four shorts in reverse order.
__forceinline __m64 Reversed(const __m64 &words)
{
	__m64 upper = _mm_srli_si64(_mm_unpackhi_pi32(words, words), 16);
	__m64 lower = _mm_srli_si64(_mm_unpacklo_pi32(words, words), 16);
	return _mm_unpacklo_pi32(upper, lower);
}

// Product sum of 16 shorts and one table row, divided by 2^14.
__forceinline short RowSum(const __m64 *row, const __m64 &s0, const __m64 &s1, const __m64 &s2, const __m64 &s3)
{
	__m64 even = _mm_add_pi32(_mm_madd_pi16(row[2], s2), _mm_madd_pi16(row[0], s0));
	__m64 odd = _mm_add_pi32(_mm_madd_pi16(row[3], s3), _mm_madd_pi16(row[1], s1));
	__m64 sum = _mm_add_pi32(even, odd);
	return static_cast<short>(_mm_cvtsi64_si32(_mm_srai_pi32(_mm_add_pi32(_mm_srli_si64(sum, 32), sum), 14)));
}

#pragma code_seg(".text$00407000")
// Matrixing step of an MPEG audio synthesis filter: 32 samples become 32 values, 32 shorts apart in high and low. The caller has to
// clear the MMX state (emms).
void SynthesisMatrix(short *high, short *low, const __m64 *samples)
{
	__m64 r0 = Reversed(samples[7]);
	__m64 r1 = Reversed(samples[6]);
	__m64 r2 = Reversed(samples[5]);
	__m64 r3 = Reversed(samples[4]);
	__m64 b0 = _mm_sub_pi16(samples[0], r0);
	__m64 b1 = _mm_sub_pi16(samples[1], r1);
	__m64 b2 = _mm_sub_pi16(samples[2], r2);
	__m64 b3 = _mm_sub_pi16(samples[3], r3);
	__m64 a0 = _mm_add_pi16(samples[0], r0);
	__m64 a1 = _mm_add_pi16(samples[1], r1);
	__m64 a2 = _mm_add_pi16(samples[2], r2);
	__m64 a3 = _mm_add_pi16(samples[3], r3);

	high[8 * 32] = RowSum(evenRows[0], a0, a1, a2, a3);
	high[7 * 32] = RowSum(evenRows[1], a0, a1, a2, a3);
	high[6 * 32] = RowSum(evenRows[2], a0, a1, a2, a3);
	high[5 * 32] = RowSum(evenRows[3], a0, a1, a2, a3);
	high[4 * 32] = RowSum(evenRows[4], a0, a1, a2, a3);
	high[3 * 32] = RowSum(evenRows[5], a0, a1, a2, a3);
	high[2 * 32] = RowSum(evenRows[6], a0, a1, a2, a3);
	high[1 * 32] = RowSum(evenRows[7], a0, a1, a2, a3);
	high[0 * 32] = low[0 * 32] = RowSum(evenRows[8], a0, a1, a2, a3);
	low[1 * 32] = RowSum(evenRows[9], a0, a1, a2, a3);
	low[2 * 32] = RowSum(evenRows[10], a0, a1, a2, a3);
	low[3 * 32] = RowSum(evenRows[11], a0, a1, a2, a3);
	low[4 * 32] = RowSum(evenRows[12], a0, a1, a2, a3);
	low[5 * 32] = RowSum(evenRows[13], a0, a1, a2, a3);
	low[6 * 32] = RowSum(evenRows[14], a0, a1, a2, a3);
	low[7 * 32] = RowSum(evenRows[15], a0, a1, a2, a3);

	high[7 * 32 + 16] = RowSum(oddRows[0], b0, b1, b2, b3);
	high[6 * 32 + 16] = RowSum(oddRows[1], b0, b1, b2, b3);
	high[5 * 32 + 16] = RowSum(oddRows[2], b0, b1, b2, b3);
	high[4 * 32 + 16] = RowSum(oddRows[3], b0, b1, b2, b3);
	high[3 * 32 + 16] = RowSum(oddRows[4], b0, b1, b2, b3);
	high[2 * 32 + 16] = RowSum(oddRows[5], b0, b1, b2, b3);
	high[1 * 32 + 16] = RowSum(oddRows[6], b0, b1, b2, b3);
	high[0 * 32 + 16] = RowSum(oddRows[7], b0, b1, b2, b3);
	low[0 * 32 + 16] = RowSum(oddRows[8], b0, b1, b2, b3);
	low[1 * 32 + 16] = RowSum(oddRows[9], b0, b1, b2, b3);
	low[2 * 32 + 16] = RowSum(oddRows[10], b0, b1, b2, b3);
	low[3 * 32 + 16] = RowSum(oddRows[11], b0, b1, b2, b3);
	low[4 * 32 + 16] = RowSum(oddRows[12], b0, b1, b2, b3);
	low[5 * 32 + 16] = RowSum(oddRows[13], b0, b1, b2, b3);
	low[6 * 32 + 16] = RowSum(oddRows[14], b0, b1, b2, b3);
	low[7 * 32 + 16] = RowSum(oddRows[15], b0, b1, b2, b3);
}
#pragma code_seg()
