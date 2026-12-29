typedef unsigned int uint;

//@@block 0078D520
typedef unsigned int uint;
#pragma code_seg(".text$0078D520")
void InterpolateRampToPalette_0078D520(uint* out, int n, uint* ramp, int cnt)
{

    int j = 0;
    uint i = 0;
    while ((int)i < n && i < ramp[0])
    {
        out[i] = ramp[1];
        i++;
    }
    while ((int)i < n)
    {
        while (j < cnt - 2 && i >= ramp[j + 2])
        {
            j += 2;
        }
        if (j >= cnt - 2)
        {
            break;
        }
        uint base = ramp[j];
        uint t = ((i - base) << 8) / (ramp[j + 2] - base);
        uint c0 = ramp[j + 1];
        uint c1 = ramp[j + 3];
        uint lo = c0 & 0xff00ff;
        uint hi = c0 & 0xff00ff00;
        out[i] = (((((((c1 & 0xff00ff) - lo) * t + 0x800080) >> 8) + lo) ^ ((((c1 >> 8) & 0xffff00ff) - (hi >> 8)) * t + hi - 0x7fff80)) & 0xff00ff) ^ ((((c1 >> 8) & 0xff00ff) - (hi >> 8)) * t + hi + 0x800080);
        i++;
    }
    while ((int)i < n)
    {
        uint* c_98 = *(uint* *)&out;
        c_98[i] = ramp[cnt - 1];
        i++;
    }
}
#pragma code_seg()









