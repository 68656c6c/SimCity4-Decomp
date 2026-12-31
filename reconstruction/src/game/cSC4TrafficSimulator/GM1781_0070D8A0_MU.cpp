struct G998_P_0070D8A0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void Set(unsigned __int64); };
struct G998_C_0070D8A0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual G998_P_0070D8A0* Get(int); };
__forceinline unsigned G998_R_0070D8A0(float f) { float t = f + 12582912.0f; return *(unsigned*)&t + 0xb4c00000; }
struct G998_Y_0070D8A0 {
    char pad_u1[0x724]; G998_C_0070D8A0* m724; char pad_0x728[0x740 - 0x728]; unsigned m740; unsigned m744; unsigned m748; unsigned m74c;
    char pad_0x750[0x758 - 0x750]; unsigned m758; char pad_0x75c[0x768 - 0x75c]; unsigned m768; unsigned m76c; unsigned m770;
    char pad_0x774[0xb54 - 0x774]; float mb54; float mb58; float mb5c; float mb60; char pad_0xb64[0xb6c - 0xb64]; float mb6c;
    char pad_0xb70[0xb7c - 0xb70]; float mb7c; float mb80; float mb84;
    void Update();
};
#pragma code_seg(".text$0070D8A0")
void G998_Y_0070D8A0::Update()
{
    {
        float a = (float)m740 * mb54 + 12582912.0f;
        float b = (float)m768 * mb7c + 12582912.0f;
        m724->Get(2)->Set((unsigned __int64)(*(unsigned*)&a + 0xb4c00000) + (*(unsigned*)&b + 0xb4c00000));
    }
    {
        float a = (float)m74c * mb60 + 12582912.0f;
        m724->Get(1)->Set(*(unsigned*)&a + 0xb4c00000);
    }
    {
        float a = (float)m748 * mb5c + 12582912.0f;
        float b = (float)m770 * mb84 + 12582912.0f;
        m724->Get(3)->Set((unsigned __int64)(*(unsigned*)&a + 0xb4c00000) + (*(unsigned*)&b + 0xb4c00000));
    }
    {
        float a = (float)m758 * mb6c + 12582912.0f;
        m724->Get(4)->Set(*(unsigned*)&a + 0xb4c00000);
    }
}
#pragma code_seg()




