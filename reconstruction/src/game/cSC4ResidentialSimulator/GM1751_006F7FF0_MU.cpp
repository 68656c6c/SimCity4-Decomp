struct Map_6F7FF0_006F7FF0 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0;
    virtual unsigned short Get(int a, unsigned x, unsigned z) = 0; };
extern Map_6F7FF0_006F7FF0 *g_map_6F7FF0_006F7FF0; // 0xB43D9C
#pragma code_seg(".text$006F7FF0")
unsigned __stdcall Avg_6F7FF0_006F7FF0(int a, unsigned x, unsigned z, int n)
{
    Map_6F7FF0_006F7FF0 *m = g_map_6F7FF0_006F7FF0;
    unsigned sum = 0;
    unsigned xe = x + n;
    for (; x < xe; x++)
        for (unsigned j = z; j < z + n; j++)
            sum += m->Get(a, x, j);
    return sum / (n * n);
}
#pragma code_seg()
