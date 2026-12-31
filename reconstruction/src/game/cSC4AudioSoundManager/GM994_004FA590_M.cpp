struct G994_Data {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual int Get9(); };
struct G994_Msg2 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual unsigned Type(); virtual void vfn_0x14(); virtual G994_Data* Data(); };
struct G994_ASM {
    bool SetVol(G994_Msg2*); bool H9d20(G994_Msg2*); bool Enum(G994_Msg2*); bool Reset(G994_Msg2*);
    bool UpdateAll(); bool Focus(G994_Msg2*); bool H9990(G994_Msg2*); bool Ha4c0(G994_Msg2*);
    bool Start(G994_Msg2*); void StopAll(bool);
    bool DoEvent(G994_Msg2*);
};
#pragma code_seg(".text$004FA590")
bool G994_ASM::DoEvent(G994_Msg2* m)
{
    switch (m->Type()) {
    case 0x2a5b69c0: return SetVol(m);
    case 0x4a451915: return H9d20(m);
    case 0x4a4fe6f6: return Enum(m);
    case 0x4a4d35e0: return Reset(m);
    case 0x4a8c52c8: return UpdateAll();
    case 0x6a95cba2: Focus(m); return false;
    case 2:
    case 0x6a451908: return H9990(m);
    case 0xca45190f: return Ha4c0(m);
    case 1:
    case 0xea451903: return Start(m);
    case 0xcaa44ca7: StopAll(m->Data()->Get9() != 0); break;
    }
    return false;
}
#pragma code_seg()





