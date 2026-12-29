//@@block 0069F360
struct Curve_69F_0069F360 { int d[4]; float GetOutputValue(float); };
struct cSC4CrimeSimulator_0069F360 {
    char pad_0xad[0x9c]; unsigned cnt[3][4]; float q[3]; char pad_0xd8[0xec - 0xd8];
    Curve_69F_0069F360 ca[3]; Curve_69F_0069F360 cb[3];
    int ComputeCriminalBase();
};
#pragma code_seg(".text$0069F360")
int cSC4CrimeSimulator_0069F360::ComputeCriminalBase()
{
    int total = 0;
    for (int k = 0; k < 3; k++)
    {
        int n = 0;
        float sum = 0.0f;
        for (int i = 0; i < 4; i++)
        {
            int c = cnt[k][i];
            sum += ca[k].GetOutputValue((float)(i * 25)) * c;
            n += c;
        }
        total += (int)(cb[k].GetOutputValue(q[k]) * n + sum);
    }
    return total;
}
#pragma code_seg()




