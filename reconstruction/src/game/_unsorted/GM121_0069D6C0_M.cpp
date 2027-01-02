struct P121_0069D6C0 { virtual bool QueryInterface(unsigned id, void **out); virtual void AddRef(); };
struct S121_0069D6C0 { virtual void s0(); };
struct T121_0069D6C0 { virtual void s0(); };
struct D121_0069D6C0 : P121_0069D6C0, S121_0069D6C0, T121_0069D6C0 {
    bool QueryInterface(unsigned id, void **out);
};
#pragma code_seg(".text$0069D6C0")
bool D121_0069D6C0::QueryInterface(unsigned id, void **out)
{
    switch (id) {
    case 0xe4fda3d4:
        *out = (T121_0069D6C0 *)this; AddRef(); return true;
    case 0x452294aa:
        *out = (S121_0069D6C0 *)this; AddRef(); return true;
    case 1: case 0x8a41322f:
        *out = (P121_0069D6C0 *)this; AddRef(); return true;
    }
    return false;
}
#pragma code_seg()
