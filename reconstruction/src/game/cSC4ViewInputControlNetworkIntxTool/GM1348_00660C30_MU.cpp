//@@block 00660C30
struct G143U_00660C30_00660C30 {
    virtual void u0_00660C30(); virtual void u1_00660C30(); virtual void u2_00660C30(); virtual void Do(int a); virtual void u4_00660C30();
    virtual char Check();
};
struct G143V_00660C30_00660C30 {
    virtual void v0_00660C30(); virtual void AddRef(); virtual void Release(); virtual void v3(); virtual void v4();
    virtual void v5_00660C30(); virtual void v6_00660C30(); virtual void v7_00660C30(); virtual void v8_00660C30(); virtual void v9_00660C30();
    virtual void v10_00660C30();
    virtual void Send(int a, unsigned id, int b, int c, int d);
};
extern G143V_00660C30_00660C30 *DAT_00b43cb8_00660C30;
struct cSC4ViewInputControlNetworkIntxTool_00660C30 {
    char pad_0xad[0x3c]; G143U_00660C30_00660C30 *p3c; char pad_0x40[0x88 - 0x40]; char f88;
    void Base_005FB150_00660C30();
    char OnMouseUpL(int a, int b, int c);
};
#pragma code_seg(".text$00660C30")
char cSC4ViewInputControlNetworkIntxTool_00660C30::OnMouseUpL(int a, int b, int c)
{
    Base_005FB150_00660C30();
    if (p3c && !p3c->Check())
    {
        p3c->Do(0);
    }
    G143V_00660C30_00660C30 *s;
    if (!f88 && (s = DAT_00b43cb8_00660C30) != 0)
    {
        s->AddRef();
        s->Send(1, 0xaa62c9d5, 0, 0, 0);
        s->Release();
    }
    f88 = 0;
    return false;
}
#pragma code_seg()



