// flags: icl
#include <math.h>

// t limited to low..high without a branch
__forceinline double Clamp(double t, double low, double high)
{
    return 0.5 * (fabs(low - t) - fabs(high - t) + low + high);
}

// Inferred: with a plain += in FIT the order of the floating-point instructions is different.
__forceinline void AddTo(double &sum, double v)
{
    sum += v;
}

// Least-squares line through (level, value) for the summed squares var and products s around the means. lowPos and highPos are
// the end levels relative to the mean level; both end points are kept inside the range 0..1 (minimum..maximum, relative to
// the mean value). A free end point is low0 / var and high0 / var; the moves are what the limits add, first at one end, then
// its effect on the other. numerator / denominator is the change of the squared error (smaller is better); everything is scaled
// by the products so that no division is needed to compare.
#define FIT(var, s, numerator, denominator) \
    aLow = number * lowPos * lowPos + (var); \
    aBoth = number * lowPos * highPos + (var); \
    aHigh = number * highPos * highPos + (var); \
    aProduct = aLow * aHigh; \
    scale = (var) * aProduct * aProduct * (levels - 1.0) * (levels - 1.0); \
    minimum = -mean * (var); \
    maximum = (1.0 - mean) * (var); \
    low0 = lowPos * (s); \
    high0 = highPos * (s); \
    lowMin = minimum - low0; \
    lowMax = maximum - low0; \
    highMin = (minimum - high0) * aLow; \
    highMax = (maximum - high0) * aLow; \
    move = Clamp(0.0, lowMin, lowMax); \
    move *= aBoth; \
    lowMin *= aProduct; \
    lowMax *= aProduct; \
    move = Clamp(move, highMin, highMax); \
    lowMove = move * aBoth; \
    highMove = move * aHigh; \
    lowMove = Clamp(lowMove, lowMin, lowMax); \
    skew = lowMove - highMove; \
    offset = lowPos * highMove - highPos * lowMove; \
    numerator = (var) * skew * skew - (s) * (s) * scale; \
    AddTo(numerator, number * offset * offset); \
    denominator = (var) * scale

#pragma code_seg(".text$00A61830")
// End points for count values in 0..1 on a line of `levels` evenly spaced levels: ends receives them as 0..255, index the nearest
// level of each value (0 = ends[0], 1 = ends[1], then the levels between them); returns the squared error in 0..255 units.
// Assigns the points to the levels, fits the line, and repeats until the groups stay the same and moving a single point
// does not help either; at most 64 more rounds.
extern "C" double SearchAlphaEnds(int levels, int count, double *values, int *ends, int *index)
{
    static double centred[16];
    static double number;
    static double weight;
    static double line[2];
    static double mean;
    static double limit[7];
    static double bestDen;
    static double bestNum;
    static double meanIndex;
    static double variance;
    static double oldLine[2];
    static double product;
    static double error;
    int used[8];            // points per level
    int extreme[2][8];      // per level: point with the smallest and with the largest value
    int palette[8];
    int tries = 64;
    // codegen-only: an empty loop that the compiler removes; found by trial, it decides the order of the statics in memory
    for (int unused = 0; unused < 4; unused++)
        ;
    int one = 1;            // codegen-only: the 1 of the groups test in a variable; found by trial
    int i, k, same, groups, dir, best;
    double num, den, scale, lowPos, highPos, aLow, aBoth, aHigh, aProduct, minimum, maximum, low0, high0;
    double lowMin, lowMax, highMin, highMax, move, lowMove, highMove, skew, offset;

    if (count == 0)
        return 0.0;

    number = count;
    weight = 1.0 / number;
    mean = line[0] = line[1] = values[0];
    index[0] = 0;
    for (i = 1; i < count; i++) {
        if (values[i] < line[0])
            line[0] = values[i];
        if (values[i] > line[1])
            line[1] = values[i];
        mean += values[i];
        index[0] = 0;       // the original writes element 0 each time; the others are read uninitialised below
    }
    mean *= weight;
    for (i = 0; i < count; i++)
        centred[i] = values[i] - mean;
    line[0] -= mean;
    line[1] -= mean;

    do {
        same = 1;
        for (k = 0; k < levels - 1; k++) {
            limit[k] = (line[1] - line[0]) / (levels - 1) * (k + 0.5) + line[0];
            used[k] = 0;
        }
        used[levels - 1] = 0;
        for (i = 0; i < count; i++) {
            for (k = 0; k < levels - 1; k++)
                if (centred[i] < limit[k])
                    break;
            used[k]++;
            same = same & (index[i] == k);
            index[i] = k;
        }
        groups = 0;
        for (k = 0; k < levels; k++)
            groups += used[k] != 0;
        if (groups == one)
            break;

        product = meanIndex = variance = 0.0;
        for (i = 0; i < count; i++) {
            meanIndex += (double)index[i];
            product += centred[i] * (double)index[i];
            variance += (double)index[i] * (double)index[i];
        }
        meanIndex *= weight;
        variance -= number * meanIndex * meanIndex;
        lowPos = -meanIndex;
        highPos = levels - 1.0 - meanIndex;
        FIT(variance, product, bestNum, bestDen);
        oldLine[0] = line[0];
        oldLine[1] = line[1];
        line[0] = (low0 + lowMove / aProduct) / variance;
        line[1] = (high0 + highMove / aProduct) / variance;
        if (tries-- == 0)
            break;
        if (same) {
            // same groups as the last time: try to move one point (the largest or smallest of a group) to the next level
            for (k = 0; k < levels; k++)
                extreme[0][k] = -1;
            for (i = 0; i < count; i++) {
                k = index[i];
                if (extreme[0][k] == -1) {
                    extreme[0][k] = extreme[1][k] = i;
                } else {
                    if (centred[extreme[0][k]] > centred[i])
                        extreme[0][k] = i;
                    if (centred[extreme[1][k]] < centred[i])
                        extreme[1][k] = i;
                }
            }
            for (dir = 0; dir < 2; dir++) {
                double step = dir == 0 ? 1.0 : -1.0;
                double newMean = meanIndex + step * weight, twice = 2.0 * step;
                double baseVariance = variance + 1.0 - weight - twice * meanIndex;
                for (k = dir; k < levels + dir - 1; k++) {
                    if (used[k] != 0 && (used[k] > 1 || groups > 2)) {
                        // codegen-only: an empty loop that the compiler removes; found by trial, it exchanges two stack slots
                        for (int unused = 0; unused < 2; unused++)
                            ;
                        double newProduct = step * centred[extreme[1 - dir][k]] + product;
                        double newVariance = baseVariance + twice * k;
                        lowPos = -newMean;
                        highPos = levels - 1.0 - newMean;
                        FIT(newVariance, newProduct, num, den);
                        if (bestNum * den > num * bestDen) {
                            line[0] = (low0 + lowMove / aProduct) / newVariance;
                            line[1] = (high0 + highMove / aProduct) / newVariance;
                            bestNum = num;
                            bestDen = den;
                            same = 0;
                            break;
                        }
                    }
                }
                if (!same)
                    break;
            }
        }
    } while (!same);

    // codegen-only: the limit 2 in a variable (same is not read any more); found by trial
    same = 2;
    for (k = 0; k < same; k++) {
        i = (int)floor((line[k] + mean) * 255.0 + 0.5);
        palette[k] = i < 0 ? 0 : i > 255 ? 255 : i;
    }
    for (k = 2; k < levels; k++)
        palette[k] = ((levels - k) * palette[0] + (k - 1) * palette[1] + (levels - 2) / 2) / (levels - 1);
    ends[0] = palette[0];
    ends[1] = palette[1];
    error = 0.0;
    for (i = 0; i < count; i++) {
        best = 0;
        for (k = 1; k < levels; k++)
            if (fabs(palette[k] - values[i] * 255.0) < fabs(palette[best] - values[i] * 255.0))
                best = k;
        index[i] = best;
        error += (palette[best] - values[i] * 255.0) * (palette[best] - values[i] * 255.0);
    }
    return error;
}
#pragma code_seg()
#include <string.h>

typedef struct { unsigned char b, g, r, a; } ARGB;

// A block of up to 16 colours: 00A629A0 fills count, points, weights and maxLevels, 00A5F700 the rest.
struct ColourBlock {
    int count;
    double points[16][3];   // 0x008: red, green, blue in [0, 1]
    double weights[3];      // 0x188: importance of the channels
    int maxLevels;          // 0x1a0: 3 or 4
    int levels;             // 0x1a4: 3 or 4, the number the block uses
    int ends[2][3];         // 0x1a8: 5:6:5
    int indexes[16];        // 0x1c0
};

// An alpha block of up to 16 values in [0, 1]: 00A629A0 fills count, value and the two flags, 00A61390 the rest.
struct AlphaBlock {
    int count;
    float value[16];        // 0x04
    int exactZero;          // 0x44: nonzero: 0.0 must be kept exactly: as the fixed index 6 of the 6-level mode or as an end point
    int exactOne;           // 0x48: nonzero: meant to do the same for 1.0 (fixed index 7), but 00A61390 looks for an end point 1, not 255
    int levels;             // 0x4c: 8 or 6
    int ends[2];            // 0x50
    int index[16];          // 0x58
};

extern "C" void EncodeAlphaBlock_A61390(AlphaBlock *block);
extern "C" void CompressColourBlock_A5F700(ColourBlock *block);

#define MIN(a, b) ((a) < (b) ? (a) : (b))

// Writes a 16-bit value, high byte first if bigEndian is set.
__forceinline void PutWord(void *dst, unsigned int value, int bigEndian)
{
	unsigned char *out = (unsigned char *)dst;
	if (bigEndian) {
		out[0] = (unsigned char)(value >> 8);
		out[1] = (unsigned char)value;
	} else {
		*(unsigned short *)out = (unsigned short)value;
	}
}

#pragma code_seg(".text$00A629A0")
// Compresses an image of 32-bit pixels to DXT blocks, 4 by 4 pixels at a time, and returns the number of bytes written. stride:
// bytes per row (inside a block rounded down to whole pixels). flags: low byte 0 or 1: opaque colours, 2: pixels with alpha <=
// 0x40 become transparent; 0x100: explicit 4-bit alpha, 0x200: interpolated alpha; 0x10000 (0x20000): only encodings of the
// interpolated alpha block that keep 0 (1) exactly are allowed (for 1 see exactOne). weights: importance of red, green and
// blue. colour555 packs the end points as 1:5:5:5 with red in the low bits. bigEndian writes the end points with the high byte
// first and reverses the four indexes inside each byte. pointOf[k] is the number of pixel k in the block handed to the encoder,
// or -1 for a pixel that is transparent or outside the image.
extern "C" int EncodeImage(int width, int height, int stride, unsigned char *src, unsigned char *dst, int flags, float *weights,
                           int colour555, int bigEndian)
{
    unsigned int rowPixels = (unsigned int)stride / 4;
    unsigned char *out = dst;
    int pointOf[16];
    int x, y, i, j, n, t, value, blockWidth, blockHeight;
    int swapped;

    for (y = 0; y < height; y += 4, src += stride * 4) {
        ARGB *pixels;
        blockHeight = MIN(height - y, 4);
        pixels = (ARGB *)src;
        for (x = 0; x < width; x += 4, pixels += 4) {
            ColourBlock block = { 0 };
            unsigned int bits = 0;
            unsigned short colour[2];
            ARGB *p;

            for (i = 0; i < 3; i++)
                block.weights[i] = weights[i];
            blockWidth = MIN(width - x, 4);
            block.count = 0;

            switch (flags & 0xff00) {
            case 0:
                break;
            case 0x100:
                p = pixels;
                for (j = 0; j < 4; j++, p = p + rowPixels - 4) {
                    if (j < blockHeight) {
                        unsigned short row = 0;
                        for (i = 0; i < 4; i++) {
                            if (i < blockWidth) {
                                row = (row >> 4) | (((p->a * 15 + 128) / 255) << 12);
                            } else {
                                row >>= 4;
                            }
                            p++;
                        }
                        PutWord(out, row, 0);
                    } else {
                        PutWord(out, 0, 0);
                    }
                    out += 2;
                }
                break;
            case 0x200: {
                AlphaBlock alpha = { 0 };
                unsigned int acc;

                p = pixels;
                alpha.count = 0;
                n = 0;
                for (j = 0; j < 4; j++, p = p + rowPixels - 4) {
                    for (i = 0; i < 4; i++) {
                        if (i < blockWidth && j < blockHeight) {
                            pointOf[n++] = alpha.count;
                            value = p->a;
                            alpha.value[alpha.count++] = value == 255 ? 1.0f : (float)(value / 255.0);
                        } else {
                            pointOf[n++] = -1;
                        }
                        p++;
                    }
                }
                alpha.exactZero = flags & 0x10000;
                alpha.exactOne = flags & 0x20000;
                if (alpha.count == 0)
                    alpha.ends[0] = alpha.ends[1] = 0;
                else
                    EncodeAlphaBlock_A61390(&alpha);
                if (alpha.ends[0] == alpha.ends[1]) {
                    alpha.ends[1]++;
                    for (i = 0; i < alpha.count; i++)
                        alpha.index[i] = 0;
                    alpha.levels = 6;
                }
                if ((alpha.ends[0] > alpha.ends[1]) == (alpha.levels == 6)) {
                    t = alpha.ends[0];
                    alpha.ends[0] = alpha.ends[1];
                    alpha.ends[1] = t;
                    swapped = 1;
                } else {
                    swapped = 0;
                }
                for (i = 0; i < 2; i++)
                    *out++ = alpha.ends[i];
                acc = 0;
                n = 0;
                for (j = 0; j < 4; j++) {
                    for (i = 0; i < 4; i++) {
                        acc >>= 3;
                        t = pointOf[n + i];
                        if (t >= 0) {
                            value = alpha.index[t];
                            if (swapped) {
                                if (alpha.levels == 8) {
                                    if (value > 1)
                                        value = 9 - value;
                                    else
                                        value = value == 0 ? 1 : 0;
                                } else if (alpha.levels == 6) {
                                    if (value <= 5) {
                                        if (value > 1)
                                            value = 7 - value;
                                        else
                                            value = value == 0 ? 1 : 0;
                                    }
                                }
                            }
                            acc |= value << 21;
                        }
                    }
                    n += 4;
                    if (j & 1) {
                        out[0] = acc;
                        out[1] = acc >> 8;
                        out[2] = acc >> 16;
                        out += 3;
                        acc = 0;
                    }
                }
                break;
            }
            }

            p = pixels;
            switch (flags & 0xff) {
            case 0:
            case 1:
                n = 0;
                for (j = 0; j < 4; j++, p = p + rowPixels - 4) {
                    for (i = 0; i < 4; i++) {
                        if (i < blockWidth && j < blockHeight) {
                            double *point;
                            pointOf[n++] = block.count;
                            point = block.points[block.count++];
                            *point++ = p->r / 255.0;
                            *point++ = p->g / 255.0;
                            *point++ = p->b / 255.0;
                        } else {
                            pointOf[n++] = -1;
                        }
                        p++;
                    }
                }
                break;
            case 2:
                n = 0;
                for (j = 0; j < 4; j++, p = p + rowPixels - 4) {
                    for (i = 0; i < 4; i++) {
                        if (i < blockWidth && j < blockHeight) {
                            if (p->a > 0x40) {
                                double *point;
                                pointOf[n++] = block.count;
                                point = block.points[block.count++];
                                *point++ = p->r / 255.0;
                                *point++ = p->g / 255.0;
                                *point++ = p->b / 255.0;
                            } else {
                                pointOf[n++] = -1;
                            }
                        } else {
                            pointOf[n++] = -1;
                        }
                        p++;
                    }
                }
                break;
            }

            block.maxLevels = block.count < blockWidth * blockHeight ? 3 : 4;
            if (block.count == 0) {
                block.ends[0][0] = block.ends[0][1] = block.ends[0][2] = 0;
                block.ends[1][0] = block.ends[1][1] = block.ends[1][2] = 0;
            } else {
                CompressColourBlock_A5F700(&block);
            }
            // The two arms are not written alike: with the same spelling in both (85 forms tried) icl joins their ends and the function
            // gets 16 to 48 bytes shorter.
            if (colour555) {
                for (i = 0; i < 2; i++)
                    colour[i] = 0x8000 | (block.ends[i][2] << 10) | ((block.ends[i][1] >> 1) << 5) | block.ends[i][0];
            } else {
                colour[0] = (block.ends[0][0] << 11) | (block.ends[0][1] << 5) | block.ends[0][2];
                colour[1] = (block.ends[1][0] << 11) | (block.ends[1][1] << 5) | block.ends[1][2];
            }
            if (colour[0] == colour[1]) {
                colour[1]++;
                memset(block.indexes, 0, block.count * sizeof(int));
                block.levels = 3;
            }
            if ((colour[0] > colour[1]) == (block.levels == 3)) {
                unsigned short c = colour[0];
                colour[0] = colour[1];
                colour[1] = c;
                swapped = 1;
            } else {
                swapped = 0;
            }
            for (i = 0; i < 2; i++) {
                PutWord(out, colour[i], bigEndian);
                out += 2;
            }

            if (!bigEndian) {
                for (i = 15; i >= 0; i--) {
                    bits <<= 2;
                    t = pointOf[i];
                    if (t >= 0) {
                        bits |= block.indexes[t];
                        if (swapped) {      // levels 0 and 1 change places, with 4 levels also 2 and 3
                            if (block.levels == 4)
                                bits ^= 1;
                            else
                                bits ^= ((bits & 2) >> 1) ^ 1;
                        }
                    } else {
                        bits |= 3;
                    }
                }
            } else {
                for (j = 12; j >= 0; j -= 4)
                    for (i = 0; i < 4; i++) {
                        bits <<= 2;
                        t = pointOf[j + i];
                        if (t >= 0) {
                            bits |= block.indexes[t];
                            if (swapped) {
                                if (block.levels == 4)
                                    bits ^= 1;
                                else
                                    bits ^= ((bits & 2) >> 1) ^ 1;
                            }
                        } else {
                            bits |= 3;
                        }
                    }
            }
            *(unsigned int *)out = bits;
            out += 4;
        }
    }
    return out - dst;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// submitted: 68656c6c; model claude-opus-5-6
