struct Strm879_00811130 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual unsigned Tell();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual bool Read(void*, int); };
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
struct MC879_00811130 {
    char pad[0x120]; Strm879_00811130* s; unsigned x124; char pad2[0x170 - 0x128]; int x170;
    bool A();
    bool Cmd_00811130(unsigned, bool);
    bool C();
    bool Skip();
    bool D();
    void Stop_00811130();
    bool PlayTo(int target);
};

#pragma code_seg(".text$00811130")
#define BODY \
        bool more = target > x170 + 1; \
        idle = false; \
        unsigned tag = 0; \
        ok = st->Read(&tag, 4); \
        if (ok) { \
            switch (tag) { \
            case 0x6c434353: ok = A(); break; \
            case 0x6544414d: if (!more) ok = Cmd_00811130(0x6544414d, 0); else Skip(); break; \
            case 0x6b44414d: case 0x6d44414d: ok = Cmd_00811130(tag, more); break; \
            case 0x6c444353: ok = C(); break; \
            case 0x6c454353: { int tmp; s->Read(&tmp, 4); ok = true; break; } \
            case 0x6c484353: ok = D(); break; \
            default: Skip(); break; \
            } \
        }
bool MC879_00811130::PlayTo(int target)
{
    Strm879_00811130* st = s;
    if (st == 0) return false;
    bool ok = true; bool idle = true;
    while (x170 < target) {
        BODY
        if (st->Tell() < x124 && ok) continue;
        Stop_00811130(); return ok;
    }
    if (idle) Sleep(1);
    return ok;
}
#pragma code_seg()
