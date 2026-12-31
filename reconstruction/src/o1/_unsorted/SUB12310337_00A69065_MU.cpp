// flags: o1
// Origin: III_stereo of the ISO dist10 MPEG audio decoder (licence unknown) in the form of the maplay MP3 decoder (GPL-2.0-or-later).
// Written from the binary, but some guesses (names, loop forms, the order of steps) came from memory of published decoders of that
// family. Not compared with their sources.
#include <stddef.h>
struct GranuleInfo {
    unsigned part2_3_length;
    unsigned big_values;
    unsigned global_gain;
    unsigned scalefac_compress;
    unsigned window_switching_flag;
    unsigned block_type;
    unsigned mixed_block_flag;
    unsigned table_select[3];
    unsigned subblock_gain[3];
    unsigned region0_count;
    unsigned region1_count;
    unsigned preflag;
    unsigned scalefac_scale;
    unsigned count1table_select;
};
struct ChannelSideInfo {
    unsigned scfsi[4];
    GranuleInfo gr[2];
};
struct SideInfo {
    unsigned main_data_begin;
    unsigned private_bits;
    ChannelSideInfo ch[2];
};
struct ScaleFactors {
    int l[23];
    int s[3][13];
};
struct ScaleFactorBands {
    short l[23];
    short s[14];
};
class MpegDecoder {
public:
    void SetIntensityStereo(unsigned position, unsigned scale, unsigned index, float gains[][576]);
    void Stereo(int gr, float (*out)[32][18], float (*in)[32][18], float (*gains)[576]);

    char pad_0x0[0x34cc];
    SideInfo si;                  // +0x34cc
    ScaleFactors scalefac[2];     // +0x3614
    char pad_0x3804[0x4a0e - 0x3804];
    unsigned char lsf;            // +0x4a0e
    unsigned char sfreqIndexLsf;  // +0x4a0f
    char pad_0x4a10[6];
    unsigned char mode;           // +0x4a16
    unsigned char modeExt;        // +0x4a17
    char pad_0x4a18[0x28];
    int channels;                 // +0x4a40
};
#define SC4_AT(m, off) typedef char at_##m[offsetof(MpegDecoder, m) == off ? 1 : -1]
SC4_AT(scalefac, 0x3614);
SC4_AT(modeExt, 0x4a17);
SC4_AT(channels, 0x4a40);

extern ScaleFactorBands DAT_00AF5208[];   // scale factor band edges per sample rate
extern signed char DAT_00AFD608[576];     // line / 18
extern signed char DAT_00AFD848[576];     // line % 18
extern float DAT_00AFD5C8[16];            // intensity ratio per position

enum { kIllegalPosition = 7 };

#pragma code_seg(".text$00A69065")
void MpegDecoder::Stereo(int gr, float (*out)[32][18], float (*in)[32][18], float (*gains)[576])
{
    int isPos[576];
    float isRatio[576];
    int sb, ss, i, sfb, lines, lastLine;  // sb also counts lines down, i is also the first line of a band

    if (channels == 1) {
        for (sb = 0; sb < 32; sb++)
            for (int slot = 0; slot < 18; slot += 3) {
                out[0][sb][slot] = in[0][sb][slot];
                out[0][sb][slot + 1] = in[0][sb][slot + 1];
                out[0][sb][slot + 2] = in[0][sb][slot + 2];
            }
        return;
    }

    GranuleInfo *gi = &si.ch[0].gr[gr];
    bool msStereo = mode == 1 && (modeExt & 2);
    bool intensityStereo = mode == 1 && (modeExt & 1);
    int scale = gi->scalefac_compress & 1;

    for (i = 0; i < 576; i++)
        isPos[i] = kIllegalPosition;

    if (intensityStereo) {
        if (gi->window_switching_flag && gi->block_type == 2) {
            if (gi->mixed_block_flag) {
                int maxBand = 0;
                for (unsigned window = 0; window < 3; window++) {
                    int lastBand = 2;
                    for (sfb = 12; sfb >= 3; sfb--) {
                        i = DAT_00AF5208[sfreqIndexLsf].s[sfb];
                        lines = DAT_00AF5208[sfreqIndexLsf].s[sfb + 1] - i;
                        i = 3 * i + (window + 1) * lines - 1;
                        while (lines > 0) {
                            if (in[1][DAT_00AFD608[i]][DAT_00AFD848[i]] != 0.0f) {
                                lastBand = sfb;
                                sfb = -10;
                                lines = -10;
                            }
                            lines--;
                            i--;
                        }
                    }
                    sfb = lastBand + 1;
                    if (sfb > maxBand)
                        maxBand = sfb;
                    for (; sfb < 12; sfb++) {
                        i = DAT_00AF5208[sfreqIndexLsf].s[sfb];
                        sb = DAT_00AF5208[sfreqIndexLsf].s[sfb + 1] - i;
                        i = 3 * i + window * sb;
                        for (; sb > 0; sb--) {
                            isPos[i] = scalefac[1].s[window][sfb];
                            if (isPos[i] != kIllegalPosition) {
                                if (lsf)
                                    SetIntensityStereo(isPos[i], scale, i, gains);
                                else
                                    isRatio[i] = DAT_00AFD5C8[isPos[i]];
                            }
                            i++;
                        }
                    }
                    int from = DAT_00AF5208[sfreqIndexLsf].s[10];
                    sb = DAT_00AF5208[sfreqIndexLsf].s[11] - from;
                    from = 3 * from + window * sb;
                    i = DAT_00AF5208[sfreqIndexLsf].s[11];
                    sb = DAT_00AF5208[sfreqIndexLsf].s[12] - i;
                    i = 3 * i + window * sb;
                    for (; sb > 0; sb--) {
                        isPos[i] = isPos[from];
                        if (lsf) {
                            gains[0][i] = gains[0][from];
                            gains[1][i] = gains[1][from];
                        } else
                            isRatio[i] = isRatio[from];
                        i++;
                    }
                }
                if (maxBand <= 3) {
                    sb = 2;
                    ss = 17;
                    lastLine = -1;
                    while (sb >= 0) {
                        if (in[1][sb][ss] != 0.0f) {
                            lastLine = sb * 18 + ss;
                            sb = -1;
                        } else {
                            ss--;
                            if (ss < 0) {
                                sb--;
                                ss = 17;
                            }
                        }
                    }
                    i = 0;
                    while (DAT_00AF5208[sfreqIndexLsf].l[i] <= lastLine)
                        i++;
                    sfb = i;
                    i = DAT_00AF5208[sfreqIndexLsf].l[i];
                    for (; sfb < 8; sfb++) {
                        for (sb = DAT_00AF5208[sfreqIndexLsf].l[sfb + 1] - DAT_00AF5208[sfreqIndexLsf].l[sfb]; sb > 0; sb--) {
                            isPos[i] = scalefac[1].l[sfb];
                            if (isPos[i] != kIllegalPosition) {
                                if (lsf)
                                    SetIntensityStereo(isPos[i], scale, i, gains);
                                else
                                    isRatio[i] = DAT_00AFD5C8[isPos[i]];
                            }
                            i++;
                        }
                    }
                }
            } else {
                for (unsigned window = 0; window < 3; window++) {
                    int lastBand = -1;
                    for (sfb = 12; sfb >= 0; sfb--) {
                        i = DAT_00AF5208[sfreqIndexLsf].s[sfb];
                        lines = DAT_00AF5208[sfreqIndexLsf].s[sfb + 1] - i;
                        i = 3 * i + (window + 1) * lines - 1;
                        while (lines > 0) {
                            if (in[1][DAT_00AFD608[i]][DAT_00AFD848[i]] != 0.0f) {
                                lastBand = sfb;
                                sfb = -10;
                                lines = -10;
                            }
                            lines--;
                            i--;
                        }
                    }
                    sfb = lastBand + 1;
                    for (; sfb < 12; sfb++) {
                        i = DAT_00AF5208[sfreqIndexLsf].s[sfb];
                        sb = DAT_00AF5208[sfreqIndexLsf].s[sfb + 1] - i;
                        i = 3 * i + window * sb;
                        for (; sb > 0; sb--) {
                            isPos[i] = scalefac[1].s[window][sfb];
                            if (isPos[i] != kIllegalPosition) {
                                if (lsf)
                                    SetIntensityStereo(isPos[i], scale, i, gains);
                                else
                                    isRatio[i] = DAT_00AFD5C8[isPos[i]];
                            }
                            i++;
                        }
                    }
                    int from = DAT_00AF5208[sfreqIndexLsf].s[10];
                    sb = DAT_00AF5208[sfreqIndexLsf].s[11] - from;
                    from = 3 * from + window * sb;
                    i = DAT_00AF5208[sfreqIndexLsf].s[11];
                    sb = DAT_00AF5208[sfreqIndexLsf].s[12] - i;
                    i = 3 * i + window * sb;
                    for (; sb > 0; sb--) {
                        isPos[i] = isPos[from];
                        if (lsf) {
                            gains[0][i] = gains[0][from];
                            gains[1][i] = gains[1][from];
                        } else
                            isRatio[i] = isRatio[from];
                        i++;
                    }
                }
            }
        } else {
            sb = 31;
            ss = 17;
            lastLine = 0;
            while (sb >= 0) {
                if (in[1][sb][ss] != 0.0f) {
                    lastLine = sb * 18 + ss;
                    sb = -1;
                } else {
                    ss--;
                    if (ss < 0) {
                        sb--;
                        ss = 17;
                    }
                }
            }
            i = 0;
            while (DAT_00AF5208[sfreqIndexLsf].l[i] <= lastLine)
                i++;
            sfb = i;
            i = DAT_00AF5208[sfreqIndexLsf].l[i];
            for (; sfb < 21; sfb++) {
                for (sb = DAT_00AF5208[sfreqIndexLsf].l[sfb + 1] - DAT_00AF5208[sfreqIndexLsf].l[sfb]; sb > 0; sb--) {
                    isPos[i] = scalefac[1].l[sfb];
                    if (isPos[i] != kIllegalPosition) {
                        if (lsf)
                            SetIntensityStereo(isPos[i], scale, i, gains);
                        else
                            isRatio[i] = DAT_00AFD5C8[isPos[i]];
                    }
                    i++;
                }
            }
            int from = DAT_00AF5208[sfreqIndexLsf].l[20];
            for (sb = 576 - DAT_00AF5208[sfreqIndexLsf].l[21]; sb > 0 && i < 576; sb--) {
                isPos[i] = isPos[from];
                if (lsf) {
                    gains[0][i] = gains[0][from];
                    gains[1][i] = gains[1][from];
                } else
                    isRatio[i] = isRatio[from];
                i++;
            }
        }
    }

    i = 0;
    for (sb = 0; sb < 32; sb++)
        for (ss = 0; ss < 18; ss++) {
            if (isPos[i] == kIllegalPosition) {
                if (msStereo) {
                    out[0][sb][ss] = (in[0][sb][ss] + in[1][sb][ss]) * 0.707106781f;
                    out[1][sb][ss] = (in[0][sb][ss] - in[1][sb][ss]) * 0.707106781f;
                } else {
                    out[0][sb][ss] = in[0][sb][ss];
                    out[1][sb][ss] = in[1][sb][ss];
                }
            } else if (intensityStereo) {
                if (lsf) {
                    out[0][sb][ss] = in[0][sb][ss] * gains[0][i];
                    out[1][sb][ss] = in[0][sb][ss] * gains[1][i];
                } else {
                    out[1][sb][ss] = in[0][sb][ss] / (1.0f + isRatio[i]);
                    out[0][sb][ss] = out[1][sb][ss] * isRatio[i];
                }
            }
            i++;
        }
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
