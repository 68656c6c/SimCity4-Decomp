// flags: vc6pp
// Origin: EA sound library (SNDSYS/AEMS), inferred; written from the binary, names inferred unless noted.
struct SndConfig_00869730 {                  // 0xB50930
    char pad_0x00[0x28];
    unsigned char channels;         // 0x28
    char pad_0x29[0x2f];
    unsigned short azimuth[4][4];   // 0x58  by channel count - 1, 0x10000 = full circle
};
extern "C" {
extern SndConfig_00869730 DAT_00b50930_00869730;
extern signed char DAT_00b50be0[256][4];      // pan table: level of each channel per direction
int F869_00869700_00869700_00869730(int x);
}
#pragma code_seg(".text$00869730")
// Fills the pan table: each direction is panned between the two channels next to it.
extern "C" void FUN_00869730(void)
{
    for (int direction = 0; direction < 256; direction++)
    {
        int angle = direction << 8;
        if (DAT_00b50930_00869730.channels == 1)
        {
            DAT_00b50be0[direction][0] = 0x7f;
            continue;
        }
        int count = DAT_00b50930_00869730.channels;
        for (int j = 0; j < count; j++)
            DAT_00b50be0[direction][j] = 0;

        unsigned short *speakers = DAT_00b50930_00869730.azimuth[count - 1];
        int toFirst, toLast;
        if (angle <= speakers[0])
        {
            toFirst = speakers[0] - angle;
            toLast = angle - speakers[count - 1] + 0x10000;
            DAT_00b50be0[direction][0] = F869_00869700_00869700_00869730(toLast * 127 / (toLast + toFirst));
            DAT_00b50be0[direction][count - 1] = F869_00869700_00869700_00869730(toFirst * 127 / (toLast + toFirst));
            continue;
        }
        if (angle >= speakers[count - 1])
        {
            toFirst = speakers[0] - angle + 0x10000;
            toLast = angle - speakers[count - 1];
            DAT_00b50be0[direction][0] = F869_00869700_00869700_00869730(toLast * 127 / (toLast + toFirst));
            DAT_00b50be0[direction][count - 1] = F869_00869700_00869700_00869730(toFirst * 127 / (toLast + toFirst));
            continue;
        }
        for (int k = 0; k < count; k++)
        {
            if (angle >= speakers[k] && angle <= speakers[k + 1])
            {
                int toThis = angle - speakers[k];
                int toNext = speakers[k + 1] - angle;
                DAT_00b50be0[direction][k] = F869_00869700_00869700_00869730(toNext * 127 / (toNext + toThis));
                DAT_00b50be0[direction][k + 1] = F869_00869700_00869700_00869730(toThis * 127 / (toNext + toThis));
            }
        }
    }
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
