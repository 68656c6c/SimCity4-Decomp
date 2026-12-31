struct G91K_00489A60_00489A60;
struct G91L_00489A60_00489A60 { virtual void v0_00489A60(); virtual void AddRef(); virtual void Release(); };
struct G91_00489A60_00489A60 {
    virtual void v0_00489A60(); virtual void v1_00489A60(); virtual void v2_00489A60(); virtual void v3(); virtual void v4(); virtual void v5_00489A60();
    virtual bool Insert(G91L_00489A60_00489A60 *l, int flag);
    bool Read(G91K_00489A60_00489A60 *k, G91L_00489A60_00489A60 **out);
    bool AddLotConfiguration(G91K_00489A60_00489A60 *k);
};
#pragma code_seg(".text$00489A60")
bool G91_00489A60_00489A60::AddLotConfiguration(G91K_00489A60_00489A60 *k)
{
    G91L_00489A60_00489A60 *c;
    bool r = false;
    G91L_00489A60_00489A60 *l;
    if (Read(k, &l))
    {
        r = Insert(c, 1);
        c->Release();
        c = l;
    }
    return r;
}
#pragma code_seg()
