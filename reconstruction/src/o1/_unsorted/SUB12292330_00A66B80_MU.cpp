// flags: o1
// Start values of the bit reader of the MPEG audio decoder
struct cMpegFrameState_00A66B80
{
    char pad_0x0000[0x249c];
    int start_0x249c;
    char pad_0x24a0[0x24a8 - 0x24a0];
    int field_0x24a8, field_0x24ac;
    char pad_0x24b0[0x24b4 - 0x24b0];
    int field_0x24b4;
    char pad_0x24b8[0x4a30 - 0x24b8];
    int field_0x4a30, current_0x4a34;
    void Reset();
};
#pragma code_seg(".text$00A66B80")
void cMpegFrameState_00A66B80::Reset()
{
    current_0x4a34 = start_0x249c;
    field_0x24ac = 0;
    field_0x24a8 = 0;
    field_0x4a30 = 0;
    field_0x24b4 = 0;
}
#pragma code_seg()
