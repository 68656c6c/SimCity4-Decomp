//@@block 004C3B10
#pragma code_seg(".text$004C3B10")
float F412i_004C3B10(unsigned a, unsigned b)
{
    float r = 1.0f;
    if (b != 0)
    {
        float fb = (float)b;
        float fa = (float)a;
        if (fa > fb * 0.8f)
        {
            unsigned d = a < b ? b - a : 0;
            r = (float)d / (fb * 0.199999988f);
        }
    }
    else
        r = 0.0f;
    return r;
}
#pragma code_seg()




