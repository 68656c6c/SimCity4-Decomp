// flags: o1
// Source: modelled on III_hybrid in the ISO MPEG audio reference software
// "dist10" (ISO/IEC 11172-3 / 13818-3 Layer III decoder, file
// lsf/decoder/decode.c, headed "ISO MPEG Audio Subgroup Software Simulation
// Group (1996)"). The game's MP3 decoder follows that code; names and
// statement structure here follow the dist10 function, adapted to the game's
// binary.
// Licence: unknown. The dist10 source I could read (the cleaned-up mirror
// github.com/joncampbell123/iso-dist10) carries an attribution header and a
// change history in this file but no copyright or licence notice. I did not
// check the original dist10.tar.gz, so I cannot say whether it has a notice,
// and none is reproduced here.
#include <stddef.h>
struct GranuleInfo_00A69936 {
    unsigned part2_3_length;
    unsigned big_values;
    unsigned global_gain;
    unsigned scalefac_compress;
    unsigned window_switching_flag;  // 0x10
    unsigned block_type;             // 0x14
    unsigned mixed_block_flag;       // 0x18
    char pad_0x1c[0x48 - 0x1c];
};
struct ChannelSideInfo_00A69936 {
    unsigned scfsi[4];
    GranuleInfo_00A69936 gr[2];
};
struct SideInfo_00A69936 {
    unsigned main_data_begin;
    unsigned private_bits;
    ChannelSideInfo_00A69936 ch[2];
};
void InverseMdct_00A69936(float *in, float *out, int blockType);
class MpegDecoder_00A69936 {
public:
    void Hybrid(int ch, int gr, float *xr);
    char pad_0x0[0x34cc];
    SideInfo_00A69936 si;
    char pad_0x3614[0x3804 - 0x3614];
    float prevBlock[2][576];          // +0x3804
};
typedef char at_prevBlock[offsetof(MpegDecoder_00A69936, prevBlock) == 0x3804 ? 1 : -1];
#pragma code_seg(".text$00A69936")
void MpegDecoder_00A69936::Hybrid(int ch, int gr, float *xr)
{
    float rawout[36];
    GranuleInfo_00A69936 *gi = &si.ch[ch].gr[gr];
    int sb;
    for (sb = 0; sb < 576; sb += 18) {
        int bt = (gi->window_switching_flag && gi->mixed_block_flag && sb < 36) ? 0 : gi->block_type;
        float *out = xr + sb;
        float *prev = prevBlock[ch] + sb;
        InverseMdct_00A69936(out, rawout, bt);
        out[0] = rawout[0] + prev[0];
        prev[0] = rawout[18];
        out[1] = rawout[1] + prev[1];
        prev[1] = rawout[19];
        out[2] = rawout[2] + prev[2];
        prev[2] = rawout[20];
        out[3] = rawout[3] + prev[3];
        prev[3] = rawout[21];
        out[4] = rawout[4] + prev[4];
        prev[4] = rawout[22];
        out[5] = rawout[5] + prev[5];
        prev[5] = rawout[23];
        out[6] = rawout[6] + prev[6];
        prev[6] = rawout[24];
        out[7] = rawout[7] + prev[7];
        prev[7] = rawout[25];
        out[8] = rawout[8] + prev[8];
        prev[8] = rawout[26];
        out[9] = rawout[9] + prev[9];
        prev[9] = rawout[27];
        out[10] = rawout[10] + prev[10];
        prev[10] = rawout[28];
        out[11] = rawout[11] + prev[11];
        prev[11] = rawout[29];
        out[12] = rawout[12] + prev[12];
        prev[12] = rawout[30];
        out[13] = rawout[13] + prev[13];
        prev[13] = rawout[31];
        out[14] = rawout[14] + prev[14];
        prev[14] = rawout[32];
        out[15] = rawout[15] + prev[15];
        prev[15] = rawout[33];
        out[16] = rawout[16] + prev[16];
        prev[16] = rawout[34];
        out[17] = rawout[17] + prev[17];
        prev[17] = rawout[35];
    }
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
